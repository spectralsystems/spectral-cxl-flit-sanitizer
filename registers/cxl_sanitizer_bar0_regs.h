/* Licensed under Apache-2.0 for software compilation, simulation, and formal verification only.
 * Pursuant to PATENTS.md and DFARS 252.227-7018 / DEAR 952.227-14, no patent license is granted
 * to synthesize, place-and-route, program onto an FPGA bitstream, or fabricate in ASIC silicon
 * (All Patents Pending, Spectral Systems LLC, CAGE: 268E1). */
#ifndef CXL_SANITIZER_BAR0_REGS_H
#define CXL_SANITIZER_BAR0_REGS_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
#define SPECTRAL_DVSEC_VENDOR_ID       0x1E98U
#define SPECTRAL_DVSEC_DEVICE_ID       0x4B4CU
#define SPECTRAL_DVSEC_CAP_ID          0x0023U
#define SPECTRAL_BAR0_SIZE_BYTES       128U
#define SPECTRAL_SBUNDLE_SIZE_BYTES    256U
#define SPECTRAL_SBUNDLE_MAGIC_U64     0x4C444E4243455053ULL
#define SPECTRAL_SBUNDLE_MAGIC_STR     "SPECBNDL"
#define SPECTRAL_VIETA_MAX_DEGREE      8U
#define SPECTRAL_BBP_SUBTRACTIVE_WALL  21845ULL
#define SPECTRAL_BBP_Q_MAX_DEFAULT     10000ULL
#define SPECTRAL_POR_SPID_REVOKED_MASK 0xFFFFFFFFFFFFFFEBULL
#define SPECTRAL_HBM2_SENTINEL_U64     0xAAAAAAAAAAAAAAAAULL
#define CSR_SPATIAL_COARSE_OFF         0x00U
#define CSR_TEMPORAL_COARSE_OFF        0x08U
#define CSR_KEY_PORTAL_LO_OFF          0x10U
#define CSR_KEY_PORTAL_HI_OFF          0x18U
#define CSR_EPOCH_CTRL_OFF             0x20U
#define CSR_INGRESS_CRD_OFF            0x28U
#define CSR_EGRESS_CRD_OFF             0x30U
#define CSR_SCRUB_BBP_CNT_OFF          0x38U
#define CSR_SELF_NAK_CNT_OFF           0x40U
#define CSR_TAMPER_TRAP_CNT_OFF        0x48U
#define CSR_RWD_FIFO_STAT_OFF          0x50U
#define CSR_CANON_EGRESS_OFF           0x58U
#define CSR_FINE_COHORT_BK_OFF         0x60U
#define CSR_TIME_WHEEL_64_OFF          0x68U
#define CSR_SPID_LIVE_MAP_OFF          0x70U
#define CSR_PORT_CFG_DMA_OFF           0x78U
typedef struct {
    uint64_t csr_spatial_coarse;  uint64_t csr_temporal_coarse;
    uint64_t csr_key_portal_lo;   uint64_t csr_key_portal_hi;
    uint64_t csr_epoch_ctrl;      uint64_t csr_ingress_crd;
    uint64_t csr_egress_crd;      uint64_t csr_scrub_bbp_cnt;
    uint64_t csr_self_nak_cnt;    uint64_t csr_tamper_trap_cnt;
    uint64_t csr_rwd_fifo_stat;   uint64_t csr_canon_egress;
    uint64_t csr_fine_cohort_bk;  uint64_t csr_time_wheel_64;
    uint64_t csr_spid_live_map;   uint64_t csr_port_cfg_dma;
} spectral_bar0_regs_t;
typedef struct {
    spectral_bar0_regs_t regs;
    uint8_t magic[8]; uint32_t version; uint32_t dvsec_id;
    uint8_t sha256[32]; uint8_t pqc_detached_envelope_sha384[48]; uint8_t provenance_tag[32];
} spectral_sbundle_t;
#if defined(__cplusplus)
static_assert(sizeof(spectral_bar0_regs_t) == 128U, "BAR0 ABI must be 128 bytes");
static_assert(sizeof(spectral_sbundle_t) == 256U, "sbundle capsule must be 256 bytes");
#else
_Static_assert(sizeof(spectral_bar0_regs_t) == 128U, "BAR0 ABI must be 128 bytes");
_Static_assert(sizeof(spectral_sbundle_t) == 256U, "sbundle capsule must be 256 bytes");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_spatial_coarse)  == 0x00U, "CSR 0x00");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_temporal_coarse) == 0x08U, "CSR 0x08");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_key_portal_lo)   == 0x10U, "CSR 0x10");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_key_portal_hi)   == 0x18U, "CSR 0x18");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_epoch_ctrl)      == 0x20U, "CSR 0x20");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_ingress_crd)     == 0x28U, "CSR 0x28");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_egress_crd)      == 0x30U, "CSR 0x30");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_scrub_bbp_cnt)   == 0x38U, "CSR 0x38");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_self_nak_cnt)    == 0x40U, "CSR 0x40");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_tamper_trap_cnt) == 0x48U, "CSR 0x48");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_rwd_fifo_stat)   == 0x50U, "CSR 0x50");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_canon_egress)    == 0x58U, "CSR 0x58");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_fine_cohort_bk)  == 0x60U, "CSR 0x60");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_time_wheel_64)   == 0x68U, "CSR 0x68");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_spid_live_map)   == 0x70U, "CSR 0x70");
_Static_assert(offsetof(spectral_bar0_regs_t, csr_port_cfg_dma)    == 0x78U, "CSR 0x78");
#endif
static inline uint64_t spectral_unpack_le64(const uint8_t *p) {
    return ((uint64_t)p[0]) | ((uint64_t)p[1] << 8U) | ((uint64_t)p[2] << 16U) | ((uint64_t)p[3] << 24U)
         | ((uint64_t)p[4] << 32U) | ((uint64_t)p[5] << 40U) | ((uint64_t)p[6] << 48U) | ((uint64_t)p[7] << 56U);
}
static inline void spectral_secure_zero(void *ptr, size_t len) {
    if (ptr != NULL) { volatile uint8_t *vp = (volatile uint8_t *)ptr; for (size_t i = 0U; i < len; ++i) { vp[i] = 0U; } }
}
static inline int32_t spectral_ct_memeq(const uint8_t *a, const uint8_t *b, size_t len) {
    uint32_t diff = 0U; if ((a == NULL) || (b == NULL)) { return 0; }
    for (size_t i = 0U; i < len; ++i) { diff |= ((uint32_t)a[i] ^ (uint32_t)b[i]); }
    return (int32_t)((uint32_t)(diff - 1U) >> 31U);
}
static inline uint8_t spectral_gf256_mul(uint8_t a, uint8_t b) {
    uint8_t p = 0U;
    for (uint32_t i = 0U; i < 8U; ++i) {
        uint32_t mask_b = 0U - ((uint32_t)b & 1U); uint32_t hi = ((uint32_t)a >> 7U) & 1U; uint32_t mask_hi = 0U - hi;
        p = (uint8_t)((uint32_t)p ^ ((uint32_t)a & mask_b));
        a = (uint8_t)((((uint32_t)a << 1U) & 0xFFU) ^ (0x1BU & mask_hi)); b = (uint8_t)((uint32_t)b >> 1U);
    }
    return p;
}
static inline uint8_t spectral_gf8_mul(uint8_t a, uint8_t b) {
    uint32_t aa = (uint32_t)a & 0x07U; uint32_t bb = (uint32_t)b & 0x07U; uint32_t p = 0U;
    for (uint32_t i = 0U; i < 3U; ++i) {
        uint32_t mask_b = 0U - (bb & 1U); uint32_t hi = (aa >> 2U) & 1U; uint32_t mask_hi = 0U - hi;
        p ^= (aa & mask_b); aa = ((aa << 1U) & 0x07U) ^ (0x03U & mask_hi); bb >>= 1U;
    }
    return (uint8_t)(p & 0x07U);
}
static inline void spectral_bar0_write64_ordered(volatile uint64_t *reg_addr, uint64_t val) {
    volatile uint32_t *lo = (volatile uint32_t *)(volatile void *)reg_addr;
    lo[0] = (uint32_t)(val & 0xFFFFFFFFULL); lo[1] = (uint32_t)((val >> 32U) & 0xFFFFFFFFULL);
}
static inline void spectral_bar0_write64(volatile void *bar0_base, uint32_t off, uint64_t val) {
    volatile uint8_t *base = (volatile uint8_t *)bar0_base;
    spectral_bar0_write64_ordered((volatile uint64_t *)(volatile void *)(base + (off & 0x78U)), val);
}
static inline uint64_t spectral_bar0_read64(const volatile void *bar0_base, uint32_t off) {
    const volatile uint8_t *base = (const volatile uint8_t *)bar0_base;
    const volatile uint32_t *lo = (const volatile uint32_t *)(const volatile void *)(base + (off & 0x78U));
    return (uint64_t)lo[0] | ((uint64_t)lo[1] << 32U);
}
static inline void spectral_bar0_cold_por_deny_all(volatile void *bar0_base) {
    if (bar0_base != NULL) {
        spectral_bar0_write64(bar0_base, CSR_SPATIAL_COARSE_OFF, 0ULL);
        spectral_bar0_write64(bar0_base, CSR_TEMPORAL_COARSE_OFF, 0ULL);
        spectral_bar0_write64(bar0_base, CSR_FINE_COHORT_BK_OFF, 0ULL);
        spectral_bar0_write64(bar0_base, CSR_TIME_WHEEL_64_OFF, 0ULL);
        spectral_bar0_write64(bar0_base, CSR_SPID_LIVE_MAP_OFF, 0ULL);
    }
}
static inline uint64_t spectral_bar0_ratchet_spid_killswitch(volatile void *bar0_base, uint64_t kill_mask) {
    volatile uint8_t *base = (volatile uint8_t *)bar0_base;
    volatile uint64_t *csr70 = (volatile uint64_t *)(volatile void *)(base + CSR_SPID_LIVE_MAP_OFF);
    spectral_bar0_write64_ordered(csr70, (*csr70) & kill_mask); return *csr70;
}
static inline void spectral_bar0_atomic_shadow_swap(volatile void *bar0_base, uint64_t sigma, uint8_t d_rev, uint8_t bank) {
    uint64_t ctrl = (((uint64_t)d_rev & 0x0FULL) << 8U) | ((uint64_t)bank & 0x03ULL);
    spectral_bar0_write64(bar0_base, CSR_FINE_COHORT_BK_OFF, sigma);
    spectral_bar0_write64(bar0_base, CSR_EPOCH_CTRL_OFF, ctrl);
}
static inline int32_t spectral_bar0_vieta_revoke_byte(volatile spectral_bar0_regs_t *bar0, uint8_t alpha) {
    uint64_t sig, d_rev, next_sig = 0ULL; uint8_t s[9]; uint8_t eval = 0U;
    if (bar0 == NULL) { return -1; } if (alpha == 0U) { return 0; }
    sig = bar0->csr_fine_cohort_bk; d_rev = (bar0->csr_epoch_ctrl >> 8U) & 0x0FULL; s[0] = 1U;
    for (uint32_t k = 1U; k <= 8U; ++k) { s[k] = (uint8_t)((sig >> ((k - 1U) * 8U)) & 0xFFULL); }
    for (uint32_t k = 0U; k <= 8U; ++k) { eval = (uint8_t)((uint32_t)spectral_gf256_mul(eval, alpha) ^ (uint32_t)s[k]); }
    if (eval == 0U) { spectral_secure_zero(s, sizeof(s)); return 0; }
    if (d_rev >= 8ULL) { bar0->csr_epoch_ctrl |= (1ULL << 12U); spectral_secure_zero(s, sizeof(s)); return -4; }
    for (uint32_t k = 8U; k >= 1U; --k) { s[k] = (uint8_t)((uint32_t)s[k] ^ (uint32_t)spectral_gf256_mul(alpha, s[k - 1U])); }
    for (uint32_t k = 1U; k <= 8U; ++k) { next_sig |= ((uint64_t)s[k] << ((k - 1U) * 8U)); }
    bar0->csr_fine_cohort_bk = next_sig;
    bar0->csr_epoch_ctrl = (bar0->csr_epoch_ctrl & ~0x0F00ULL) | ((d_rev + 1ULL) << 8U);
    spectral_secure_zero(s, sizeof(s)); return 1;
}
static inline int32_t spectral_bar0_apply_sbundle(volatile void *bar0_base, const uint8_t sbundle[256]) {
    static const uint8_t magic_ref[8] = { 0x53U, 0x50U, 0x45U, 0x43U, 0x42U, 0x4EU, 0x44U, 0x4CU };
    static const uint32_t r_idx[4] = { 0U, 1U, 13U, 14U }; volatile uint64_t *bw; uint64_t w[16];
    if ((bar0_base == NULL) || (sbundle == NULL)) { return -1; }
    if (spectral_ct_memeq(&sbundle[128U], magic_ref, 8U) == 0) { return -2; }
    for (uint32_t i = 0U; i < 16U; ++i) { w[i] = spectral_unpack_le64(&sbundle[i * 8U]); }
    bw = (volatile uint64_t *)bar0_base;
    if ((w[4] & 0x03ULL) == 0ULL) { bw[9] = bw[9] + 1ULL; spectral_secure_zero(w, sizeof(w)); return -5; }
    if ((((w[4] >> 8U) & 0x0FULL) > 8ULL) || (((w[4] >> 12U) & 1ULL) != 0ULL)) { bw[9] = bw[9] + 1ULL; spectral_secure_zero(w, sizeof(w)); return -4; }
    if (((bw[15] & 0xFFULL) != 0ULL) && ((w[15] & 0xFFULL) != (bw[15] & 0xFFULL))) { bw[9] = bw[9] + 1ULL; spectral_secure_zero(w, sizeof(w)); return -6; }
    if (w[7] > SPECTRAL_BBP_SUBTRACTIVE_WALL) { bw[9] = bw[9] + 1ULL; spectral_secure_zero(w, sizeof(w)); return -7; }
    for (uint32_t k = 0U; k < 4U; ++k) { uint32_t idx = r_idx[k]; if ((w[idx] & (~bw[idx])) != 0ULL) { bw[9] = bw[9] + 1ULL; spectral_secure_zero(w, sizeof(w)); return -3; } }
    for (uint32_t i = 0U; i < 16U; ++i) { if ((i == 5U) || (i == 6U) || (i == 8U) || (i == 9U) || (i == 10U)) { continue; } spectral_bar0_write64_ordered(&bw[i], w[i]); }
    spectral_secure_zero(w, sizeof(w)); return 0;
}
#ifdef __cplusplus
}
#endif
#endif
