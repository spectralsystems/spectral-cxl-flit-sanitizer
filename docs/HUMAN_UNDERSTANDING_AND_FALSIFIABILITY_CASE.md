# Human Understanding, Anti-Slop Legibility & Embedded-Evaluator Falsifiability Case

**Entity:** Spectral Systems LLC (United States | CAGE: `268E1` | SAM.gov UEI: `VTP2JPCJU3D9` | Sole Human Inventor: Spectral Systems LLC, `37 C.F.R. 1.41` / `90 FR 54636`)  
**Policy & Scientific Anchors:** House Science Subcommittee Record on AI & Scientific Discovery (Dec. 1, 2026; AMS Policy Record, Dec. 11, 2026: *answers before understanding* & automatic kernel proof checking); *Leiden Declaration on AI and Mathematics* (Sept. 2026); OpenAI *Preserving Human Understanding in the Age of Superintelligence* (Dec. 14, 2026); and Dec. 15-16, 2026 Federal Embedded-Evaluator & Capability-Checkpoint Proposals.

---

## 1. Human-Comprehensible TCB Budget (Anti-Proof-Bloat & Anti-Iron-Bank-Collapse)
Modern AI-generated verification suites increasingly suffer from two failure modes: (i) multi-million-line opaque `Mathlib` tactic scripts where human reviewers cannot audit whether definitions match physical hardware, and (ii) sprawling transitive container dependency chains whose fragility was exposed by the December 2026 Platform One / Iron Bank public repository takedown.

Kernel Zero enforces an opposite **Hourglass Comprehension Budget** centered on an immutable **128-Byte (`16 x 64-bit CSR`, `0x00..0x78`) PCIe BAR0 waist**:
- **Zero External Supply-Chain Dependencies:** `0` `crates.io` crates in `compiler_spectralc` (`#![forbid(unsafe_code)]`), `0` `pip` packages in `sim/` and `tests/`, `0` `npm` runtime frameworks in `website_public/`, and `0` `Mathlib` imports in `formal_lean4/` (100% pure `Init.Prelude` term-mode proofs).
- **Single-Afternoon Human Auditability:** A single systems engineer or federal evaluator can read the entire MISRA C:2023 BAR0 header (`registers/cxl_sanitizer_bar0_regs.h`), the 4-pass finite-field compiler (`compiler_spectralc/`), and the 5 placed `LUT6_2` truth tables in one sitting, and execute `spectralc --explain-capsule <file.sbundle>` to obtain a 1-screen human-legible Workload Owner Safety Case.

## 2. Three-Tier Specification-to-Prose-to-Silicon Isomorphism & Falsifiability Table
To prevent prose over-claiming over formal types (the core hazard identified in the Sept. 2026 *Leiden Declaration*), Kernel Zero separates finite-state Lean 4 kernel theorems, exact-rational analytical bounds, and empirical falsification triggers into three disjoint tiers:

| Tier | Epistemic Domain & Tooling | Exact Scope Verified | Explicit Boundary / Non-Overclaim Rule |
| :--- | :--- | :--- | :--- |
| **Tier A: Finite-State Kernel Proofs** | Lean 4 `Init.Prelude` (`#print axioms` = `0`) + LRAT RUP (`verify_zk_ic3_lrat_miter.py`) | **123 Constructive Theorems** (`99 Core` + `12 Law V thm74-thm85` + `12 Law VI thm86-thm97`) & `320/320` `LUT6_2` SRAM states (`0 sorry`, `0 axioms`) | Proves discrete bitvector, `GF(2^8)/(0x11B)`, `AG(2,8)`, Cold-POR `0*1=0` ratchet, and unclamped Peano invariants; never pretends `Init.Prelude` encodes continuous real-valued measure theory. |
| **Tier B: Exact-Rational & Continuous Oracles** | Python `fractions.Fraction` (`verify_leiden_rational_oracles.py`) & Cycle Twins (`sim/`) | Johnson `A(64,14,8)=72`, `W_8(63)=0`, `g(64)=2,042,040`, rectangular BBP SVD threshold `Q*_BBP = {21845, 43691}`, Renewal-Reward `99.20%` goodput, LBNL-2001637 TCO | Continuous random-matrix, queueing, and facility power/water models are evaluated in infinite-precision rational / trace scripts rather than conflated with discrete `UInt64` kernel types. |
| **Tier C: Falsification & Non-Vacuity Triggers** | `test_adversarial_mutation_kill_matrix.py` + `test_bar0_driver.c` (`332/332` mutants) | *What Would Change Our Mind / Trip Lockout:* (1) any `0->1` BAR0 write on `{0x00,0x08,0x68,0x70}` surviving (`-3`); (2) `d_rev > 8` failing `CSR 0x20[12]` lockout (`-4`); (3) `Q_max >= 21,845` (`-7`); (4) any 1-bit `LUT6_2` flip failing to turn `UNSAT -> SAT`; (5) `CSR 0x28 != CSR 0x30` | Every profile in `compiler_spectralc` also prints an explicit `scope_and_price_paid` disclosure (fixed 4-cycle cut-through cost, `d_rev <= 8` per-bank root cap, Cold-POR reset requirement). |

## 3. 10 C.F.R. 733 / OSTP Gold Standard Science / USPTO 90 FR 54636 Human Conception Attestation
Generative language models routinely hallucinate finite-field multiplicative inverses over `GF(2^8)/(0x11B)`, misalign 64-bit `LUT6_2` truth-table hex masks, and silently drop C11 sign-conversion promotions. Accordingly:
1. **100% Human Conception (`37 C.F.R. 1.41` & `90 FR 54636`, rescinding `89 FR 10043`):** Every architectural invariant, sub-flit projection law, Cold-POR `AND2` reset-domain split, and Vieta-Bezout annihilator circuit was conceived by sole human inventor **Spectral Systems LLC**.
2. **Non-AI Deterministic Compiler & Silicon Gates (`10 C.F.R. Part 733` Scientific Integrity):** No artifact enters Zone 2 on the authority of an LLM. Every theorem, driver, capsule, and timing claim is gated by deterministic non-AI oracles: `lean` (`Init.Prelude` kernel), `gcc -std=c11 -Werror -Wconversion -Wsign-conversion`, `rustc` (`#![forbid(unsafe_code)]`), AMD `Vivado v2025.2` (`xcvu47p`), `OpenROAD/OpenSTA` (`300 K ASAP7`), and physical AWS EC2 `f2.6xlarge` HBM2 silicon (`agfi-08becf3b40b169674`).
