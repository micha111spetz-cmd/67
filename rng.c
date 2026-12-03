#include "rng.h"

typedef struct { uint64_t state; uint64_t inc; } pcg32_random_t;
static pcg32_random_t pcg32_global = {0x853c49e6748fea9bULL, 0xda3e39cb94b95bdbULL};

static uint32_t pcg32_random_r(pcg32_random_t *rng) {
  uint64_t oldstate = rng->state;
  rng->state = oldstate * 6364136223846793005ULL + (rng->inc | 1);
  uint32_t xorshifted = ((oldstate >> 18u) ^ oldstate) >> 27u;
  uint32_t rot = oldstate >> 59u;
  return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}

uint32_t rng_u(void) { return pcg32_random_r(&pcg32_global); }
float rng_f(void) { return rng_u() / (UINT32_MAX + 1.0); }

void rng_seed(uint64_t seed) {
  pcg32_global.state = 0;
  pcg32_global.inc = (seed << 1u) | 1u;
  rng_u();
  pcg32_global.state += seed;
  rng_u();
}

uint32_t rng_range(uint32_t n) {
  uint32_t threshold = -n % n;
  for (;;) {
    uint32_t r = rng_u();
    if (r >= threshold) return r % n;
  }
}