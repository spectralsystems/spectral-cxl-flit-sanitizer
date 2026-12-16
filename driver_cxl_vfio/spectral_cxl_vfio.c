#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include "../registers/cxl_sanitizer_bar0_regs.h"
int main(void) {
    spectral_bar0_regs_t dev; memset((void *)&dev, 0, sizeof(dev));
    dev.csr_spatial_coarse = 0xFFFFFFFFFFFFFFFFULL;
    dev.csr_fine_cohort_bk = 0xFFFFFFFFFFFFFFFFULL;
    dev.csr_spid_live_map  = 0xFFFFFFFFFFFFFFFFULL;
    dev.csr_port_cfg_dma   = 0x00000000000000A5ULL;
    (void)spectral_bar0_ratchet_spid_killswitch(&dev, ~(1ULL << 3U));
    assert((spectral_bar0_read64(&dev, CSR_SPID_LIVE_MAP_OFF) & (1ULL << 3U)) == 0ULL);
    printf("[VFIO_DRIVER_PASS] Userspace VFIO CXL BAR0 ratchet sequence verified.\n");
    return 0;
}
