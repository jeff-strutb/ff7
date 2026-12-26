/* kept.h: variables of the port's own that belong to the game's state.
 *
 *   static KEPT int half;      goes into the quick save with the game's variables (platform/os/quick.cpp)
 *
 * They lie together in a section of their own. A pointer must not be among them, only a ref. */
#ifndef FF7_KEPT_H
#define FF7_KEPT_H
#if defined(__APPLE__)
#define KEPT __attribute__((used, section("__DATA,__ff7_kept")))
#elif defined(_WIN32)
#define KEPT __attribute__((used, section(".kept$m")))
#else
#define KEPT __attribute__((used, section("ff7_kept")))
#endif
#endif
