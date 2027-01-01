/* sums.h: the MD5 of the data that the setup makes: of each file's name with its 0, and what is in it, one after the other
 * in the order they are made. The same discs give the same files on every system. release/build.sh makes them from the discs
 * and stops if they differ: after a change of the converter or of its lists, tools/build.sh and the new numbers go here. */
#ifndef FF7_SETUP_SUMS_H
#define FF7_SETUP_SUMS_H

#define SETUP_DATA_MD5     "73c6490eae2ad2b0101b9e9660e87b8a"    /* all but what the Japanese disc gives */
#define SETUP_JAPANESE_MD5 "b2e2a96bee93c7f6f0c52f5b823bb079"    /* that: ja/ and psx/snow/ */

#endif
