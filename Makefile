# Spectral Systems LLC - Deterministic Local Verification Makefile (v1.1.0)
export PATH := $(HOME)/.elan/bin:$(USERPROFILE)/.elan/bin:$(PATH)
export PYTHONDONTWRITEBYTECODE := 1
PYTHON ?= $(shell command -v python3 2>/dev/null || command -v python 2>/dev/null || echo python)
CC     ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Werror -pedantic -Wconversion -Wsign-conversion -Wshadow -Wundef -Wvla -Wcast-qual -fno-strict-aliasing -I. -Iregisters
.PHONY: all verify audit sim tco lean cdriver rust test
all: verify
audit:
	$(PYTHON) VERIFY_ALL_ONE_CLICK.py
sim:
	$(PYTHON) sim/cxl_subflit_sanitizer_twin.py
tco:
	$(PYTHON) sim/cluster_tco_calculator.py
lean:
	lean formal_lean4/CxlSubflitSanitizerFormal.lean
	lean formal_lean4/CxlSubflitSanitizerExtensions.lean
	lean formal_lean4/CxlSubflitLawVClosure.lean
	lean formal_lean4/CxlSubflitLawVIQuantumClosure.lean
cdriver:
	$(CC) $(CFLAGS) tests/test_bar0_driver.c -o build_t1 && ./build_t1 && rm -f build_t1 build_t1.exe
	$(CC) $(CFLAGS) driver_cxl_vfio/spectral_cxl_vfio.c -o build_t2 && ./build_t2 && rm -f build_t2 build_t2.exe
	$(CC) $(CFLAGS) tests/test_aws_f2_trl6_hil.c -o build_t3 && ./build_t3 && rm -f build_t3 build_t3.exe
	$(CC) $(CFLAGS) tests/test_agilex_cxl_trl7_hil.c -o build_t4 && ./build_t4 && rm -f build_t4 build_t4.exe
rust:
	cargo check --manifest-path compiler_spectralc/Cargo.toml
test:
	$(PYTHON) -m pytest -q -p no:cacheprovider || $(PYTHON) -m unittest discover -s tests
verify: audit sim tco cdriver test
	@echo '[OK] All Spectral Systems local verification gates passed.'
