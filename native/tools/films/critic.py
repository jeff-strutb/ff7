"""What tells a net's drawing from a shot with real detail, so that the net has to draw detail and not the mean of what it
could be, which is a smooth surface. It is used in training only."""
import mlx.core as mx
import mlx.nn as nn

from net import enlarged

WIDTHS = (48, 96, 192, 192)


class Critic(nn.Module):
    """Sees two pictures in a row with their colour, so that detail that jumps gives a drawing away as well, and beside
    them what the disc shows there. It says of each patch how real it is; its layers in between are compared too."""

    def __init__(self):
        super().__init__()
        self.a = nn.Conv2d(7, WIDTHS[0], 4, 2, 1)
        self.b = [nn.Conv2d(m, n, 4, 2 if i < 2 else 1, 1) for i, (m, n) in enumerate(zip(WIDTHS, WIDTHS[1:]))]
        self.c = nn.Conv2d(WIDTHS[-1], 1, 3, 1, 1)

    def __call__(self, x):
        x = nn.leaky_relu(self.a(x), .2)
        seen = [x]
        for layer in self.b:
            x = layer(x)
            # each dot's numbers are put to one size: no layer can grow without end
            x = nn.leaky_relu(x / mx.sqrt(mx.mean(x * x, -1, keepdims=True) + 1e-6), .2)
            seen.append(x)
        return self.c(x), seen


def shown_to_critic(bright, colour, given, t):
    """Frame t and the one before, as a list of planes: light, colour, light before, colour before, and the disc's light."""
    rough = given[:, t, :, :, 1:2]
    for _ in range(2):
        rough = enlarged(rough)
    return mx.concatenate([bright[t], enlarged(colour[t]), bright[t - 1], enlarged(colour[t - 1]), rough], -1)
