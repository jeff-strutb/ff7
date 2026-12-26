# What the core leaves out

`replaced.d/<part>.txt` names what the platform layer implements in place of the game's own code, one
to a line: a source file (`src/lib/graphics/dx_mat.cpp`, every function in it) or one function
(`ReadClockCounter`). `tools/nativize` leaves those out of the core, and the part named by the file
defines each of them that the rest of the core still calls. `#` starts a comment.
