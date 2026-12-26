# Final Fantasy VII decomp: the standard

Target: *Final Fantasy VII* for Windows, `ff7.exe` 1.00 (1998), pinned by MD5 in
the [README](../README.md). It was compiled from C++ by Visual C++ 5.0 SP3, the
game's own code with `/Od`. How a function is written is in
[WRITING.md](WRITING.md); what the compiler makes of a source is in
[IDIOMS-OD.md](IDIOMS-OD.md).

## 1. One source, certified

The right C++ fed to that compiler gives back the original's bytes, so one source
carries both proofs: it says what the game does, and it is the game's own code.

| | |
|---|---|
| **Byte exact** | every byte the compiler makes of the function is the original's, and every relocation leads where the original's does (`tools/grade.py`) |
| **Behaviour exact** | only for what was hand-written assembly in the original: C++ that does the same as the original's code, run against it (`tools/behave.py`) |
| **M1** | the code in functions that are certified: byte exact, or behaviour exact |
| **M2** | the code in byte-exact functions that are fully symbolic and documented: no placeholder in the name or the body, and a header with WHAT IT DOES and HOW |

Both are code bytes over all the code bytes of the game: class `game` in
`config/tus.csv`. `tools/progress.py` works them out, and percentages are rounded
down.

- **What the compiler made is byte exact, or not done.** Without the optimiser,
  code that differs says something else in the source. It is found and corrected.
  Behaviour exact is never a way out for it.
- **Behaviour exact never counts in M2.** No C++ gives back what a person wrote in
  assembly, so M2 stays below 100% by the size of those routines.
- **Unreached code is still code.** A function nothing is known to reach is
  decompiled like any other and stays in the count. Its header says so.
- **Libraries are outside the count.** The C runtime and other linked libraries
  are listed in `config/library.csv` and have another class in `config/tus.csv`.
- **Written is not certified.** A function that is written and not certified yet is
  counted apart and is never called M1.

Where the source and the program disagree, the program is right.

## 2. What the check compares

The compiled function against `orig/ff7.exe`, with nothing masked:

- every byte outside relocations;
- calls and globals by address. The address comes from the name
  (`func_0041FB14`, `D_00BE3A68`), the function's tag, `config/names.csv`, the
  comment beside a declaration in `include/`, or `config/library.csv`;
- imports by name, against the import table;
- strings, `float` and `double` constants and other data without a name by
  content, at the address the original uses;
- the jump tables and byte tables of a `switch`, which lie behind the function in
  `.text`, entry by entry.

A name nobody has given an address is accepted when all its uses in the tree lead
to the same one. `build/match/implied.csv` lists those names.

A certificate is for the source as it stands: a changed file is graded again. The
check is never loosened to let a function through.

What was assembly is run instead. `tools/behave.py` puts the original's program and
our compiled function into one process and calls both with the same random input,
3,000 cases for each function, half with the floating point unit at 53 bits and half
at 24. Afterwards these must be the same:

- all the memory the test has set up, and the program's globals;
- the result, the stack, the registers a function has to keep, and the floating
  point stack.

Three things are let pass, and `tools/behave/run.cpp` names them where it does: in
the routines for matrices, points and vertices one not-a-number is as good as
another; the place where some span routines keep the stack pointer is not compared;
and two routines of the original lose registers they should keep, which ours do not.
`--cover` lists every branch of our code that no case takes, and every comparison
that could be off by one unnoticed. Random cases are evidence, not proof: byte exact
says more, and is asked for wherever the compiler can give it.

## 3. The source

Readable, typed C++ as a person would have written it: parameters, locals, loops,
`switch`, records and named data. It is never instruction by instruction. There
is no inline assembly, except where the original's source plainly had it.

- **Names say what a thing is for.** A placeholder says only where it lies:
  `func_0041FB14`, `D_00BE3A68`, `unk1C`, `f34`. It keeps a draft building. So
  does a name from a machine draft: `arg0`, `param_1`, `local_8`, `iVar2`. A
  function that still uses one is not in M2.
- **Records are shared.** A record that several files use is declared once, in
  `include/`. What only one file uses is declared in that file.
- **No raw addresses.** A number cast to a pointer compiles to the same bytes and
  says nothing. Name the global.
- **Odd results and bugs are kept.** The header says that it is one.
- **Hand-written assembly becomes C++.** Some routines of the original were
  assembly. They are written as C++ that does the same, say so in HOW, carry
  `@behaves`, and count in M1 when `tools/behave.py` finds no difference. The one
  exception is `ReadClockCounter`: C++ has no word for the instruction it is made
  of, so it keeps its few lines of assembly and is byte exact.
- **A trick to match is explained.** Where the source must say something in an
  unlikely way to give the original's bytes, a comment says so.

## 4. Every function's header

Directly above the function:

```c
/* WHAT IT DOES: Runs one actor's animation script for this frame.
 * HOW: Points the shared context at the script of the actor's animation, then
 *      executes opcodes until one clears the context's active flag.
 * Entry: actor index, table of scripts, two values for the step routine.
 * Exit: nothing; the actor's record and the context are changed. */
/* @implements 0x0041FB14 ff7 RunActorScript */
```

The tag holds the address in eight capital hex digits, `ff7`, and the name as the
source writes it. What the function means to the game comes first. An address,
an instruction or a register never stands in for it. If nothing is known to reach
the function, the header says that.

`@implements` claims that the function is byte exact, `@behaves` that it was assembly
and does the same as the original. One that is neither yet carries `@draft` in their
place. `tools/grade.py` grades all three.

Code the compiler makes for a function has no source of its own: the clean-up of a
`new` when the constructor throws. It is tagged `@made` with the function it comes from,
`/* @made 0x007AB450 ff7 by func_0065023D */`, and is exact when that function is exact
and the comparison, which follows its handler and tables, took in every byte of it.

## 5. Filing and names

A function is filed in the source file it was compiled from, as far as that is
known: `config/tus.csv` gives the file and the evidence. The area is the first
directory under `src/`. Inside a file the functions stand in the order of their
addresses. A file name says what its functions do, never an address or a number.

Names are proposed in `config/names.d/*.csv` (`token,name,meaning`, and `lot` where
the writer knows whose function it is). `tools/names.py merge` folds them into
`config/names.csv` and leaves out what does not agree: two names for one thing,
one name for two things, a word of C++, a name that only says an address again.
`tools/names.py apply` puts the names in the source, and `tools/names.py left`
lists the tokens still there.

The names of locals are not free: the compiler places a local by its name
([IDIOMS-OD.md](IDIOMS-OD.md), "Frame layout"). `apply` never touches one.

## 6. The tools

| | |
|---|---|
| `python3 tools/grade.py [FILE...]` | compile and compare; `build/match/grade.csv` |
| `python3 tools/grade.py --check [FILE...]` | compile only, and print the errors |
| `python3 tools/grade.py --diffs [FILE...]` | grade, and write a diff of every function that is not exact |
| `python3 tools/grade.py --diff 0xVA` | original against compiled for one function, from the object already built |
| `python3 tools/behave.py [NAME...]` | after a grade: run what was assembly against the original; `build/match/behave.csv` |
| `python3 tools/behave.py --cover` | the same, and what the cases do not reach or would not notice |
| `python3 tools/names.py merge`, `apply`, `left` | names |
| `python3 tools/progress.py` | the README's numbers and pictures |

## 7. What is never committed

- **The game, or any part of its data:** no program, disc image, archive,
  extracted table, text, picture or music. `orig/`, `reference/` and `build/` are
  not tracked.
- **The compiler and Wine.** They are staged under `tools/` by `setup.sh`.
- **Claims the tools did not make.** A number in the README comes from
  `tools/progress.py`.
- **Credit lines and provenance.** Repository text and commit messages say what
  was found, what changed and why, and nothing else.

`.githooks/` holds commits to this: `tools/common/provcheck.py` for the text and
`tools/common/filing.py` for headers, filing, raw addresses and game data.
`python3 tools/common/install_hooks.py` turns the hooks on.
