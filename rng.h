#ifndef RNG_H
#define RNG_H
#include <stdint.h>

void     rng_seed(uint64_t seed);
uint32_t rng_u(void);
float    rng_f(void);
uint32_t rng_range(uint32_t n);

#endif