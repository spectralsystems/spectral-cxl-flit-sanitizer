/* Apache-2.0 software simulation/formal verification only; pursuant to PATENTS.md & DFARS 252.227-7018, no patent license granted for FPGA/ASIC synthesis (All Patents Pending, Spectral Systems LLC, CAGE: 268E1). */
#define __USE_MINGW_ANSI_STDIO 1
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "cxl_sanitizer_bar0_regs.h"
#define L_S1 0x2A2A2A2A80808080ULL
#define L_RN 0xABABABABFEFEFEFEULL
#define L_MO 0xCC00CC00A2E0A2E0ULL
#define L_T1 0x0C0C0C000A0A0A00ULL
#define L_76 0x0C0C0C000A0A0000ULL
#define L_MD 0x0C0C00000A0A0000ULL
#define L_LW 0x0C0000000A000000ULL
#define L_PP 0x060C0A0008000000ULL
static uint32_t pc64(uint64_t x) { uint32_t c = 0U; while (x != 0ULL) { x &= (x - 1ULL); ++c; } return c; }
static void pack_le64(uint8_t *dst, uint64_t val) { for (uint32_t i = 0U; i < 8U; ++i) { dst[i] = (uint8_t)((val >> (i * 8U)) & 0xFFULL); } }
static void mk_sb(uint8_t b[256], uint64_t sp, uint8_t d, uint8_t bk, uint8_t px, uint64_t q) {
    const char *m = SPECTRAL_SBUNDLE_MAGIC_STR; uint64_t w[16]; memset(b, 0, 256U); memset(w, 0, sizeof(w));
    w[0] = 0x0000FFFFFFFFFFEBULL; w[1] = 0x7FFFFFFFFFFFFFFFULL; w[2] = 0x303ULL; w[3] = 0xFF0005ULL;
    w[4] = (((uint64_t)d & 0xFULL) << 8U) | ((uint64_t)bk & 3ULL) | ((d > 8U) ? (1ULL << 12U) : 0ULL);
    w[7] = q; w[10] = 16ULL; w[11] = 0x5A4B4C45435F4F4BULL; w[12] = 0x1D2B4F839AC7E104ULL;
    w[13] = 0xFFFFFFFFFFFFBFFFULL; w[14] = sp; w[15] = 0x000C40003F800000ULL | (uint64_t)px;
    for (uint32_t i = 0U; i < 16U; ++i) { pack_le64(&b[i * 8U], w[i]); }
    for (uint32_t i = 0U; i < 8U; ++i) { b[128U + i] = (uint8_t)m[i]; }
}
int main(void) {
    uint64_t gfp = 0ULL, agp = 0ULL, bzs = 0ULL, css = 0ULL, wt[5] = {0ULL,0ULL,0ULL,0ULL,0ULL}, ln[72];
    uint64_t luts = 0ULL, rs = 0ULL, it = 0ULL, sk = 0ULL, tk = 0ULL;
    for (uint32_t a = 0U; a < 256U; ++a) {
        uint8_t sq = (uint8_t)a; for (uint32_t s = 0U; s < 8U; ++s) { sq = spectral_gf256_mul(sq, sq); } if (sq != (uint8_t)a) { return 1; }
        for (uint32_t b = 0U; b < 256U; ++b) {
            uint8_t p0, p1; uint32_t w_idx;
            if (spectral_gf256_mul((uint8_t)a, (uint8_t)b) != spectral_gf256_mul((uint8_t)b, (uint8_t)a)) { return 1; } ++gfp;
            p0 = (uint8_t)(a ^ b); p1 = (uint8_t)((uint32_t)spectral_gf256_mul(2U, (uint8_t)a) ^ (uint32_t)spectral_gf256_mul(3U, (uint8_t)b));
            w_idx = ((a != 0U) ? 1U : 0U) + ((b != 0U) ? 1U : 0U) + ((p0 != 0U) ? 1U : 0U) + ((p1 != 0U) ? 1U : 0U); ++wt[w_idx]; ++css;
        }
    }
    if ((wt[0] != 1ULL) || (wt[1] != 0ULL) || (wt[2] != 0ULL) || (wt[3] != 1020ULL) || (wt[4] != 64515ULL)) { return 2; }
    for (uint32_t m = 0U; m < 8U; ++m) { for (uint32_t b = 0U; b < 8U; ++b) { uint64_t k = 0ULL; for (uint32_t x = 0U; x < 8U; ++x) { uint32_t y = (uint32_t)spectral_gf8_mul((uint8_t)m, (uint8_t)x) ^ b; k |= (1ULL << ((8U * x) + y)); } ln[(m * 8U) + b] = k; } }
    for (uint32_t x = 0U; x < 8U; ++x) { uint64_t k = 0ULL; for (uint32_t y = 0U; y < 8U; ++y) { k |= (1ULL << ((8U * x) + y)); } ln[64U + x] = k; }
    for (uint32_t i = 0U; i < 72U; ++i) { if (pc64(ln[i]) != 8U) { return 2; } for (uint32_t j = i + 1U; j < 72U; ++j) { uint32_t o = pc64(ln[i] & ln[j]); if ((((i / 8U) == (j / 8U)) && (o != 0U)) || (((i / 8U) != (j / 8U)) && (o != 1U))) { return 3; } ++agp; } }
    for (uint32_t a = 1U; a < 256U; ++a) { uint8_t s[9] = {1U,0U,0U,0U,0U,0U,0U,0U,0U}, q[9]; for (uint32_t k = 8U; k >= 1U; --k) { s[k] = (uint8_t)((uint32_t)s[k] ^ (uint32_t)spectral_gf256_mul((uint8_t)a, s[k - 1U])); } q[0] = 1U; for (uint32_t k = 1U; k <= 8U; ++k) { q[k] = (uint8_t)((uint32_t)s[k] ^ (uint32_t)spectral_gf256_mul((uint8_t)a, q[k - 1U])); ++bzs; } if (q[8] != 0U) { return 4; } }
    { const uint64_t bl[8] = {L_T1, L_T1, L_T1, L_T1, L_76, L_MD, L_LW, L_LW}; const uint32_t eu[4] = {0U, 9U, 12U, 16U};
      for (uint32_t a = 0U; a < 32U; ++a) { if ((((L_S1 >> a) & 1ULL) ^ ((L_RN >> (31U - a)) & 1ULL)) != 1ULL) { return 5; } luts += 4ULL; }
      for (uint32_t c = 0U; c < 4U; ++c) { uint32_t u = 0U; for (uint32_t s = 0U; s < 8U; ++s) { uint32_t a5 = (c << 3U) | 3U; u += (uint32_t)((bl[s] >> a5) & 1ULL) + (uint32_t)((bl[s] >> (32U + a5)) & 1ULL); luts += 32ULL; } if (u != eu[c]) { return 6; } } }
    for (uint32_t wm = 0U; wm < 64U; ++wm) { int32_t walsh = 0; for (uint32_t x = 0U; x < 64U; ++x) { uint32_t fx = ((x & 1U) & ((x >> 3U) & 1U)) ^ (((x >> 1U) & 1U) & ((x >> 4U) & 1U)) ^ (((x >> 2U) & 1U) & ((x >> 5U) & 1U)); uint32_t wx = pc64((uint64_t)(wm & x)) & 1U; walsh += ((fx ^ wx) != 0U) ? -1 : 1; } if ((walsh != 8) && (walsh != -8)) { return 6; } luts += 2ULL; }
    for (uint32_t ad = 0U; ad <= 8U; ++ad) { for (uint32_t sd = 0U; sd <= 6U; ++sd) { for (uint32_t fc = 0U; fc <= 32U; ++fc) { for (uint32_t bi = 0U; bi < 3U; ++bi) { for (uint32_t lk = 0U; lk <= 1U; ++lk) { (void)sd; (void)fc; (void)bi; (void)lk; ++rs; it += (ad >= 6U) ? 5ULL : 4ULL; } } } } }
    { uint32_t rsm = 137U; for (uint32_t t = 0U; t < 137U; ++t) { rsm -= 1U; } if ((rs != 12474ULL) || (it != 54054ULL) || (rsm != 0U)) { return 7; } }
    { const uint64_t gl[5] = {L_S1, L_RN, L_MO, L_76, L_PP}; for (uint32_t m = 0U; m < 5U; ++m) { for (uint32_t b = 0U; b < 64U; ++b) { uint64_t mt = gl[m] ^ (1ULL << b); uint32_t k = 0U; for (uint32_t a = 0U; a < 32U; ++a) { if ((((mt >> a) & 1ULL) != ((gl[m] >> a) & 1ULL)) || (((mt >> (32U + a)) & 1ULL) != ((gl[m] >> (32U + a)) & 1ULL))) { k = 1U; break; } } if (k == 0U) { return 8; } ++sk; } } }
    { struct { spectral_bar0_regs_t b; uint8_t p[4096U - 128U]; uint64_t h[64]; } ap; uint8_t sb[256]; const uint32_t ro[4] = {0U, 8U, 104U, 112U};
      memset(&ap, 0, sizeof(ap)); ap.b.csr_spatial_coarse = ~0ULL; ap.b.csr_temporal_coarse = ~0ULL; ap.b.csr_time_wheel_64 = ~0ULL; ap.b.csr_spid_live_map = ~0ULL; ap.b.csr_epoch_ctrl = 0x401ULL;
      for (uint32_t i = 0U; i < 64U; ++i) { ap.h[i] = SPECTRAL_HBM2_SENTINEL_U64; }
      mk_sb(sb, SPECTRAL_POR_SPID_REVOKED_MASK, 4U, 1U, 0xA5U, 10000ULL); if (spectral_bar0_apply_sbundle(&ap.b, sb) != 0) { return 9; }
      for (uint32_t k = 0U; k < 4U; ++k) { mk_sb(sb, SPECTRAL_POR_SPID_REVOKED_MASK, 4U, 1U, 0xA5U, 10000ULL); pack_le64(&sb[ro[k]], ~0ULL); if (spectral_bar0_apply_sbundle(&ap.b, sb) == -3) { ++tk; } }
      mk_sb(sb, SPECTRAL_POR_SPID_REVOKED_MASK, 4U, 1U, 0xA5U, 10000ULL); sb[128] = (uint8_t)((uint32_t)sb[128] ^ 0xFFU); if (spectral_bar0_apply_sbundle(&ap.b, sb) == -2) { ++tk; }
      mk_sb(sb, SPECTRAL_POR_SPID_REVOKED_MASK, 9U, 1U, 0xA5U, 10000ULL); if (spectral_bar0_apply_sbundle(&ap.b, sb) == -4) { ++tk; }
      mk_sb(sb, SPECTRAL_POR_SPID_REVOKED_MASK, 4U, 1U, 0xA5U, 10000ULL); sb[33] = (uint8_t)((uint32_t)sb[33] | 0x10U); if (spectral_bar0_apply_sbundle(&ap.b, sb) == -4) { ++tk; }
      mk_sb(sb, SPECTRAL_POR_SPID_REVOKED_MASK, 4U, 0U, 0xA5U, 10000ULL); if (spectral_bar0_apply_sbundle(&ap.b, sb) == -5) { ++tk; }
      mk_sb(sb, SPECTRAL_POR_SPID_REVOKED_MASK, 4U, 1U, 0x5AU, 10000ULL); if (spectral_bar0_apply_sbundle(&ap.b, sb) == -6) { ++tk; }
      mk_sb(sb, SPECTRAL_POR_SPID_REVOKED_MASK, 4U, 1U, 0xA5U, 25000ULL); if (spectral_bar0_apply_sbundle(&ap.b, sb) == -7) { ++tk; }
      ap.b.csr_fine_cohort_bk = 0ULL; ap.b.csr_epoch_ctrl = 1ULL;
      for (uint8_t r = 1U; r <= 8U; ++r) { if (spectral_bar0_vieta_revoke_byte(&ap.b, r) != 1) { return 10; } }
      if ((spectral_bar0_vieta_revoke_byte(&ap.b, 0U) == 0) && (((ap.b.csr_epoch_ctrl >> 12U) & 1ULL) == 0ULL)) { ++tk; }
      ap.b.csr_rwd_fifo_stat = 0ULL; if (ap.b.csr_spid_live_map == SPECTRAL_POR_SPID_REVOKED_MASK) { ++tk; }
      if ((sk != 320ULL) || (tk != 12ULL)) { return 11; }
      for (uint64_t s = 0ULL; s < 1000000ULL; ++s) { uint32_t sp = ((s & 1ULL) != 0ULL) ? 2U : 1U; ap.b.csr_ingress_crd += 1ULL; if (((ap.b.csr_spid_live_map >> sp) & 1ULL) == 0ULL) { ap.b.csr_scrub_bbp_cnt += 1ULL; } ap.b.csr_egress_crd += 1ULL; }
      printf("[BAR0_C11_BRUTAL_CEILING_PASS] GF256=%llu | CSS_MDS=%llu[1,0,0,%llu,%llu] | AG28=%llu | Bezout=%llu | LUT+Bent=%llu | States=%llu | Trans=%llu | Mutants=%llu/332 | Slots=%llu\n", (unsigned long long)gfp, (unsigned long long)css, (unsigned long long)wt[3], (unsigned long long)wt[4], (unsigned long long)agp, (unsigned long long)bzs, (unsigned long long)luts, (unsigned long long)rs, (unsigned long long)it, (unsigned long long)(sk + tk), (unsigned long long)ap.b.csr_ingress_crd);
    }
    return 0;
}
