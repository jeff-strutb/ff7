/* sealed.h: a file that only the player's own copy of the game opens (sealed.c, tools/seal_opening.py) */
#ifndef FF7_SEALED_H
#define FF7_SEALED_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
void sealed_hash(const uint8_t *p, size_t n, uint8_t out[32]);           /* SHA-256 */
/* what is in it, for the caller to free, and its size; 0 when the key is another one or there is no memory */
uint8_t *sealed_open(const uint8_t *file, size_t size, const uint8_t key[32], size_t *n);
/* opening_key.cpp: the key of native/pictures/opening.ff7p, from the game's archive of the opening, which must be open */
int opening_key(uint8_t key[32]);
#ifdef __cplusplus
}
#endif
#endif
