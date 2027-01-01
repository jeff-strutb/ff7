"""train.py WIDTH OUT STEPS [START [RATE [REAL [DETAIL]]]]: teaches the net of that width, from the checkpoint START.

START and OUT are in build/film-net/window. A lesson is eight frames in a row, and the net draws each with its own last
picture before it, as in the game. REAL is the part of the lessons that is the disc's own pictures. With DETAIL the
lessons are the taught shots, and a critic (critic.py) counts that much beside the errors. OUT gets a checkpoint
every 1000 steps, and last.safetensors.

Everything needed to go on is kept every 100 steps: the same command goes on from there. While a file named `pause` is in
OUT nothing is given to the GPU; the log says when it stands.
"""
import os
import sys
import time
from functools import partial

import mlx.core as mx
import mlx.nn as nn
import mlx.optimizers as optim
import numpy as np
from mlx.utils import tree_flatten, tree_map, tree_unflatten

from critic import Critic, shown_to_critic
from kit import FRAMES, SIDE, WORK, Feed
from net import Net, begun, carried, nothing_drawn

BATCH, CHECKS = 4, 10
# light, colour, their slopes, and how both change from frame to frame
WEIGHTS = mx.array([1, 1.5, 1, 1.5, 2, 2])
ALIKE = 2.                      # how much the critic's layers in between count beside what it says
# With detail: nobody can guess each fine line of the taught picture, and a net that is held to every one of them draws
# none. So this much of the errors is asked of the blurred picture, and of the fine part only how much of it there is.
# REACH: that is not all that the shot has. A small net cannot know it all, and asked for all of it, it makes things up.
BLURRED, AMOUNT, REACH = .75, 2., .85
# But a net can pay for an edge too soft with false lines beside it, for the amount is the same. So where the shot is flat,
# in all of the five by five dots round one, the drawing is held to it dot by dot, and so is its colour.
FLAT, FLAT_RANGE = 6., 5 / 255
# Or it pays with a mesh: a dot of each four a little lighter, all over. Real grain is another at each place and so is
# nothing in the mean of many; a mesh stays. So over eight by eight points each of the sixteen dots of a point has to be, in
# the mean, what the shot's is.
MESH = 4.


def down(a):
    return a[:, 1:] - a[:, :-1]


def across(a):
    return a[:, :, 1:] - a[:, :, :-1]


def draw(net, given, ways):
    bright, colour, frames = [], [], None
    back = nothing_drawn(given[:, 0])
    for t in range(FRAMES):
        if t:
            back = carried(bright[-1], colour[-1], frames, ways[:, t], given[:, t])
        y, c, frames = net(given[:, t], back)
        bright.append(y)
        colour.append(c)
    return bright, colour


def terms(net, given, ways, bright, colour, sure):
    return errors_of(*draw(net, given, ways), bright, colour, sure)


def errors_of(drawn, drawn_colour, bright, colour, sure):
    """The six errors. The rim of a lesson counts less, and dots whose picture is not sure do not count."""
    rim = np.ones((1, 4 * SIDE, 4 * SIDE, 1), np.float32)
    rim[:, :24] = rim[:, -24:] = .25
    rim[:, :, :24] = rim[:, :, -24:] = .25
    counts = mx.array(rim / rim.mean()) * mx.repeat(mx.repeat(sure, 4, 2), 4, 3)
    out = [0] * 6
    last = last_colour = None
    for t in range(FRAMES):
        m = counts[:, t]
        half = m[:, ::2, ::2]
        e, k = drawn[t] - bright[:, t], drawn_colour[t] - colour[:, t]
        out[0] += mx.mean(mx.abs(e) * m) / FRAMES
        out[1] += mx.mean(mx.abs(k) * half) / FRAMES
        out[2] += (mx.abs(across(e) * m[:, :, 1:]).mean() + mx.abs(down(e) * m[:, 1:]).mean()) / FRAMES
        out[3] += (mx.abs(across(k) * half[:, :, 1:]).mean() + mx.abs(down(k) * half[:, 1:]).mean()) / FRAMES
        if t:                   # it must change as the film does: where a drawing stands, not at all, least of all lines
            m = mx.minimum(m, counts[:, t - 1])
            half = m[:, ::2, ::2]
            slope = (mx.pad(mx.abs(across(bright[:, t])), ((0, 0), (0, 0), (0, 1), (0, 0)))
                     + mx.pad(mx.abs(down(bright[:, t])), ((0, 0), (0, 1), (0, 0), (0, 0))))
            lines = 1 + 3 * mx.minimum(1, 4 * slope)
            out[4] += mx.mean(mx.abs(e - last) * lines * m) / (FRAMES - 1)
            out[5] += mx.mean(mx.abs(k - last_colour) * half) / (FRAMES - 1)
        last, last_colour = e, k
    return mx.stack(out)


def blurred(a, size):
    """The mean of a square around each dot, twice."""
    kernel = mx.ones((1, size, size, 1)) / size**2
    for _ in range(2):
        a = mx.conv2d(mx.pad(a, ((0, 0), (size // 2,) * 2, (size // 2,) * 2, (0, 0)), mode='edge'), kernel)
    return a


def mesh_of(ours, true):
    """How far the fine parts of the two are apart in the mean of each of a point's sixteen dots over eight by eight points."""
    n, h, w, _ = ours.shape
    apart = (ours - true).reshape(n, h // 4, 4, w // 4, 4).transpose(0, 1, 3, 2, 4).reshape(n, h // 4, w // 4, 16)
    return mx.mean(mx.abs(nn.AvgPool2d(8, 4)(apart)))


def errors_of_detail(drawn, drawn_colour, bright, colour, sure):
    """The six errors, most of them of the blurred picture, and how far the amount of fine detail is from the shot's. What
    stands in the shot has to stand in the drawing, the finest line as well, and what is flat has to be flat."""
    true = [bright[:, t] for t in range(FRAMES)]
    ours_low, true_low = [blurred(a, 5) for a in drawn], [blurred(a, 5) for a in true]
    out = (1 - BLURRED) * errors_of(drawn, drawn_colour, bright, colour, sure)
    out += BLURRED * errors_of(ours_low, drawn_colour, mx.stack(true_low, 1), colour, sure)
    amount = steady = false = 0
    most = nn.MaxPool2d(5, 1, 2)
    for t in range(FRAMES):
        ours, asked = (mx.sqrt(blurred((a[t] - b[t])**2, 9) + 1e-6) for a, b in ((drawn, ours_low), (true, true_low)))
        amount += mx.mean(mx.abs(ours - REACH * asked)) / FRAMES
        false += MESH / FLAT * mesh_of(drawn[t] - ours_low[t], true[t] - true_low[t]) / FRAMES
        flat = most(true[t]) + most(-true[t]) < FLAT_RANGE
        false += mx.mean(mx.abs(drawn[t] - true[t]) * flat) / FRAMES
        even = most(colour[:, t]) + most(-colour[:, t]) < FLAT_RANGE
        false += mx.mean(mx.abs(drawn_colour[t] - colour[:, t]) * even) / FRAMES
        if t:
            stands = blurred(mx.abs(true[t] - true[t - 1]), 9) < .008
            steady += mx.mean(mx.abs(drawn[t] - drawn[t - 1]) * stands) / (FRAMES - 1)
    return out, amount, steady, false


def fooled(critic, drawn, drawn_colour, given, bright, colour, moments):
    """How far the critic tells the drawing from the real shot: by what it says, and by what its layers see."""
    true, true_colour = [bright[:, t] for t in range(FRAMES)], [colour[:, t] for t in range(FRAMES)]
    said = alike = 0
    for t in moments:
        real, seen_real = critic(shown_to_critic(true, true_colour, given, t))
        false, seen = critic(shown_to_critic(drawn, drawn_colour, given, t))
        said += mx.mean(nn.softplus(mx.stop_gradient(real) - false))
        alike += sum(mx.mean(mx.abs(a - b)) / mx.mean(mx.abs(b))
                     for a, b in zip(seen, map(mx.stop_gradient, seen_real))) / len(seen)
    return mx.stack([said, alike]) / len(moments)


def caught(critic, drawn, drawn_colour, given, bright, colour, moments):
    """The critic's own error, and how often it is right. Its slope at the real shots is held low, by a small shift."""
    true, true_colour = [bright[:, t] for t in range(FRAMES)], [colour[:, t] for t in range(FRAMES)]
    out = right = 0
    for t in moments:
        shown = shown_to_critic(true, true_colour, given, t)
        real = critic(shown)[0]
        near = critic(shown + .02 * mx.random.normal(shown.shape))[0]
        false = critic(shown_to_critic(drawn, drawn_colour, given, t))[0]
        out += mx.mean(nn.softplus(false - real)) + 2 * mx.mean((near - real)**2)
        right += mx.mean(real > false)
    return out / len(moments), right / len(moments)


def ready(batch):
    given, ways, bright, colour, sure = batch
    return (mx.array(given), mx.array(ways), mx.array(bright[..., None]).astype(mx.float32) / 255,
            mx.array(colour).astype(mx.float32) / 255, mx.array(sure[..., None]).astype(mx.float32))


def main(width, out, steps, start='', rate='2.5e-4', real='0', detail='0'):
    width, steps, rate, detail = int(width), int(steps), float(rate), float(detail)
    out = WORK / out
    out.mkdir(parents=True, exist_ok=True)
    sys.path.append(str(WORK)); from alone import alone; alone('training')
    mx.set_cache_limit(4 * 2**30)
    mx.set_memory_limit(16 * 2**30)
    net = begun(str(WORK / start), width) if start else Net(width)
    mean = Net(width)           # the mean of the last steps' weights: this one is kept
    mean.still = True
    mean.update(tree_map(lambda a: a + 0, net.parameters()))
    mx.eval(mean.parameters())
    warm = min(300, steps // 4)
    schedule = optim.join_schedules([optim.linear_schedule(rate / 50, rate, warm),
                                     optim.cosine_decay(rate, steps - warm, rate / 40)], [warm])
    optimizer = optim.Adam(learning_rate=schedule)
    critic, critics = Critic(), optim.Adam(learning_rate=2e-4, betas=[.5, .95])
    before = (WORK / start).with_name('going.safetensors')
    if start and detail and before.exists():        # the critic that START learnt with goes on as well
        critic.update(tree_unflatten([(k.removeprefix('critic.'), v) for k, v in mx.load(str(before)).items()
                                      if k.startswith('critic.')]))
    critics.init(critic.trainable_parameters())
    state = [net.state, optimizer.state, critic.state, critics.state, mx.random.state]

    def loss(model, *batch):
        errors = terms(model, *batch)
        return (errors * WEIGHTS).sum(), errors

    def with_critic(model, part, moments, given, ways, bright, colour, sure):
        drawn, drawn_colour = draw(model, given, ways)
        errors, amount, steady, false = errors_of_detail(drawn, drawn_colour, bright, colour, sure)
        said = fooled(critic, drawn, drawn_colour, given, bright, colour, moments)
        total = (errors * WEIGHTS).sum() + AMOUNT * amount + 2 * steady + FLAT * false + part * (said[0] + ALIKE * said[1])
        return total, (drawn, drawn_colour, mx.concatenate([said, mx.stack([amount, steady, false]) * 255]))

    slopes = nn.value_and_grad(net, loss)
    detail_slopes = nn.value_and_grad(net, with_critic)
    critic_slopes = nn.value_and_grad(critic, caught)

    @partial(mx.compile, inputs=state, outputs=state)
    def step(*batch):
        _, by_weight = slopes(net, *batch)
        by_weight, _ = optim.clip_grad_norm(by_weight, .5)
        optimizer.update(net, by_weight)

    def detail_step_at(moments):
        @partial(mx.compile, inputs=state, outputs=state)
        def step(part, *batch):
            (_, (drawn, drawn_colour, said)), by_weight = detail_slopes(net, part, moments, *batch)
            by_weight, _ = optim.clip_grad_norm(by_weight, .5)
            optimizer.update(net, by_weight)
            given, _, bright, colour, _ = batch
            (_, right), by_weight = critic_slopes(critic, drawn, drawn_colour, given, bright, colour, moments)
            critics.update(critic, by_weight)
            return mx.concatenate([said, right[None]])
        return step
    # the first frames have little behind them: the critic sees a middle one and a late one, not always the same
    detail_steps = [detail_step_at(moments) for moments in ((2, 6), (3, 7), (4, 7))]

    check = mx.compile(lambda *batch: terms(mean, *batch), inputs=[mean.state])
    held = Feed(('valid',), 2, 5 * 10**8, real=float(real) if detail else 0, taught=detail > 0)
    checks = [ready(held.batch(BATCH)) for _ in range(CHECKS)]
    held.stop()
    feed = Feed(workers=8 if detail else 5, start=10**6 * (1 + int(time.time()) % 1000), real=float(real), taught=detail > 0)
    began = time.time()
    first, going = 0, out / 'going.safetensors'
    if going.exists():
        kept = mx.load(str(going))
        first = int(kept.pop('step'))
        optimizer.init(net.parameters())    # or its first step would do it, over what is loaded here
        for part, target in (('net.', net), ('mean.', mean), ('optimizer.', optimizer), ('critic.', critic),
                             ('critics.', critics)):
            values = tree_unflatten([(k.removeprefix(part), v) for k, v in kept.items() if k.startswith(part)])
            if target in (optimizer, critics):
                target.state.update(values)
            else:
                target.update(values)
        mx.eval(state, mean.parameters())
    told, tells = np.zeros(6), 0
    for i in range(first, steps + 1):
        if (out / 'pause').exists():
            print('stands', flush=True)
            while (out / 'pause').exists():
                time.sleep(1)
        if i % int(os.environ.get("TELL", 500)) == 0:
            e = np.mean([np.array(check(*batch)) for batch in checks], 0) * 255
            mean.save_weights(str(out / 'last.safetensors'))
            if i % 1000 == 0:
                mean.save_weights(str(out / f'{i}.safetensors'))
            critic_says = ''
            if tells:
                said = told / tells
                critic_says = (f' amount {said[2]:.3f} steady {said[3]:.3f} false {said[4]:.3f} critic {said[0]:.3f} alike {said[1]:.3f} '
                               f'right {said[5]:.0%},')
                told, tells = np.zeros(6), 0
            print(f'{i / steps:.0%} step {i}: light {e[0]:.3f} colour {e[1]:.3f} slope {e[2]:.3f} {e[3]:.3f} '
                  f'change {e[4]:.3f} {e[5]:.3f},{critic_says} {time.time() - began:.0f} s', flush=True)
        if i % 100 == 0 and i > first:
            parts = (('net.', net.parameters()), ('mean.', mean.parameters()), ('optimizer.', optimizer.state),
                     ('critic.', critic.parameters()), ('critics.', critics.state))
            fresh = {name + key: value for name, tree in parts for key, value in tree_flatten(tree)}
            mx.save_safetensors(str(out / 'fresh.safetensors'), fresh | {'step': mx.array(i)})
            (out / 'fresh.safetensors').replace(going)
        batch = ready(feed.batch(BATCH))
        if detail:
            said = detail_steps[i % 3](mx.array(detail * min(1, i / 500)), *batch)      # the critic learns first
            mx.eval(state, said)
            if i % 10 == 0:
                told, tells = told + np.array(said), tells + 1
        else:
            step(*batch)
            mx.eval(state)
        if i % 5 == 4:
            keep = min(.98, i / (i + 200))
            mean.update(tree_map(lambda a, b: keep * a + (1 - keep) * b, mean.parameters(), net.parameters()))
            mx.eval(mean.parameters())
    feed.stop()


if __name__ == '__main__':
    main(*sys.argv[1:])
