/* sealed.c: opens what tools/seal_opening.py has locked; the format is told there. */
#include <stdlib.h>
#include <string.h>

#include "sealed.h"

static uint32_t turn(uint32_t x, int n) { return x >> n | x << (32 - n); }

static void mix(uint32_t h[8], const uint8_t *p)
{
    static const uint32_t k[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01,
        0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
        0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147,
        0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08,
        0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
        0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
    };
    uint32_t w[64], s[8];
    int i;
    for (i = 0; i < 16; i++, p += 4)
        w[i] = (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
    for (; i < 64; i++)
        w[i] = w[i - 16] + w[i - 7] + (turn(w[i - 15], 7) ^ turn(w[i - 15], 18) ^ w[i - 15] >> 3) +
               (turn(w[i - 2], 17) ^ turn(w[i - 2], 19) ^ w[i - 2] >> 10);
    memcpy(s, h, sizeof s);
    for (i = 0; i < 64; i++) {
        const uint32_t a = s[7] + (turn(s[4], 6) ^ turn(s[4], 11) ^ turn(s[4], 25)) + ((s[4] & s[5]) ^ (~s[4] & s[6])) + k[i] + w[i];
        const uint32_t b = (turn(s[0], 2) ^ turn(s[0], 13) ^ turn(s[0], 22)) + ((s[0] & s[1]) ^ (s[0] & s[2]) ^ (s[1] & s[2]));
        memmove(s + 1, s, 7 * sizeof *s);
        s[4] += a;
        s[0] = a + b;
    }
    for (i = 0; i < 8; i++)
        h[i] += s[i];
}

void sealed_hash(const uint8_t *p, size_t n, uint8_t out[32])
{
    uint32_t h[8] = { 0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19 };
    const uint64_t bits = (uint64_t)n * 8;
    uint8_t last[128] = { 0 };
    size_t end;
    int i;
    for (; n >= 64; n -= 64, p += 64)
        mix(h, p);
    memcpy(last, p, n);
    last[n] = 0x80;
    end = n < 56 ? 64 : 128;
    for (i = 0; i < 8; i++)
        last[end - 1 - (size_t)i] = (uint8_t)(bits >> 8 * i);
    mix(h, last);
    if (end == 128)
        mix(h, last + 64);
    for (i = 0; i < 32; i++)
        out[i] = (uint8_t)(h[i / 4] >> (24 - i % 4 * 8));
}

uint8_t *sealed_open(const uint8_t *file, size_t size, const uint8_t key[32], size_t *n)
{
    uint8_t from[52], stream[32], *out;
    size_t i;
    *n = 0;
    if (size <= 20 || memcmp(file, "FF7P", 4) || !(out = malloc(size - 20)))
        return NULL;
    memcpy(from, key, 32);
    memcpy(from + 32, file + 4, 16);
    for (i = 0; i < size - 20; i++) {
        if (i % 32 == 0) {
            const uint32_t at = (uint32_t)(i / 32);
            from[48] = (uint8_t)at;
            from[49] = (uint8_t)(at >> 8);
            from[50] = (uint8_t)(at >> 16);
            from[51] = (uint8_t)(at >> 24);
            sealed_hash(from, sizeof from, stream);
        }
        out[i] = file[20 + i] ^ stream[i % 32];
    }
    sealed_hash(out, size - 20, stream);
    if (memcmp(stream, file + 4, 16)) {          /* another key */
        free(out);
        return NULL;
    }
    *n = size - 20;
    return out;
}
