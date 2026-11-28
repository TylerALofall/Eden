# Test Procedures & Actual Results

## Test Suite Overview & Scope Statement
> **Freestanding kernel scaffold builds and passes the recorded host checks. Kernel execution and boot behavior remain unverified.**

- **Tested Revision (`TREE_PIN`)**: Updated per `manifests/baseline_2026_11_19.pin` (50 tracked files and ELF binaries).
- **Normal Kernel ELF (`build/shakti_kernel.elf`) SHA-256**: `a79d0551c09445951d2393f9af63f06df3cd25d88e37c7e86199753cec4a6e0f`
- **Deliberate-Panic Kernel ELF (`build/shakti_kernel_panic.elf`) SHA-256**: `0ff38256d73269d74c98dbc0f572f182a7877afedfdbbd6c49fd2d4909dfd49b`

### 1. Native C99 Manifest & Revision Pin (`make pin-check`)
- **Actual Result (2026-11-19)**: **PASS** (`manifests/baseline_2026_11_18.pin` `TREE_PIN=2ECE3D5B18B89AC3` passed overnight persistence check before updating to `manifests/baseline_2026_11_19.pin`).

### 2. Deep ELF64, Multiboot2 v2.0 Header, and Zero-SIMD Verification (`make verify-elf`)
- **Actual Result (2026-11-19)**: **PASS**
  ```text
  VERIFY_BOOT_CONTRACT: PASS (file=build/shakti_kernel.elf e_entry=0x100020 mb2_off=0x1000 mb2_len=24 cksum=0x17ADAF12 sum=0x00000000 end_tag=0:0:8)
  VERIFY_ELF: PASS (file=build/shakti_kernel.elf undef=0 fp_simd=0)
  VERIFY_BOOT_CONTRACT: PASS (file=build/shakti_kernel_panic.elf e_entry=0x100020 mb2_off=0x1000 mb2_len=24 cksum=0x17ADAF12 sum=0x00000000 end_tag=0:0:8)
  VERIFY_ELF: PASS (file=build/shakti_kernel_panic.elf undef=0 fp_simd=0)
  ```

### 3. Host Unit & Adversarial Suites (Total: 1,602 Assertions — All PASS)
- `./build/test_diag_fmt`: **PASS** (`54/54`)
- `./build/test_mem_map`: **PASS** (`29/29`)
- `./build/test_diag_ring`: **PASS** (`145/145`)
- `./build/test_mem_owner`: **PASS** (`60/60`)
- `./build/test_tick_clock`: **PASS** (`1167/1167`)
- `./build/test_exceptions`: **PASS** (`51/51`)
- `./build/test_shell_line`: **PASS** (`30/30`)
- `./build/test_file_quarantine`: **PASS** (`41/41`)
- `./build/test_c99_lex` (also run with `-fsanitize=address,undefined` and `ASAN_OPTIONS=detect_leaks=0`): **PASS** (`25/25`), verifying valid C99 subset tokenization, line/column tracking, hex/decimal parsing, and explicit rejection of preprocessor `#` directives, float keywords/literals, unterminated comments/strings, uint64 overflow, oversized tokens, and 256-token capacity exhaustion.

### 4. Automated Multiboot2 ISO & QEMU Boot Checks (`make qemu-check`)
- **Actual Result (2026-11-19)**: **NOT RUN (`BLOCKED_MISSING_PREREQUISITES`)** (`MISSING_HOST_TOOLS: grub-mkrescue, xorriso, mformat, qemu-system-x86_64`).
