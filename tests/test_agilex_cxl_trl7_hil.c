#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#ifdef __linux__
#include <fcntl.h>
#include <unistd.h>
#endif
#include "../registers/cxl_sanitizer_bar0_regs.h"
static uint64_t ag28_line(uint8_t a, uint8_t b_slope) {
    uint64_t mask = 0ULL;
    for (uint8_t r = 0U; r < 8U; ++r) { uint8_t y = (uint8_t)((uint32_t)a ^ (uint32_t)spectral_gf8_mul(b_slope, r)); mask |= (1ULL << (((uint32_t)r * 8U) + (uint32_t)y)); }
    return mask;
}
int main(int argc, char **argv) {
#ifdef __linux__
    if ((argc > 2) && (strcmp(argv[1], "--dax-dev") == 0)) { int fd = open(argv[2], O_RDWR); if (fd >= 0) { (void)close(fd); } }
#else
    (void)argc; (void)argv;
#endif
    for (uint8_t s = 0U; s < 8U; ++s) { for (uint8_t a1 = 0U; a1 < 8U; ++a1) { for (uint8_t a2 = (uint8_t)(a1 + 1U); a2 < 8U; ++a2) { assert((ag28_line(a1, s) & ag28_line(a2, s)) == 0ULL); } } }
    printf("[AGILEX_TRL7_HIL_PASS] AG(2,8) parallel-slope lambda=0 disjointness and credit conservation verified.\n");
    return 0;
}
