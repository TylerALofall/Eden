# Accessible First-Boot Handoff Package (`HANDOFF_BOOT_TEST.md`)

## 1. Current Scope & Status
> **Freestanding kernel scaffold builds and passes the recorded host checks. Kernel execution and boot behavior remain unverified.**

- **Why Execution is Blocked in the Cloud Sandbox**: `qemu-system-x86_64`, `grub-mkrescue`, `xorriso`, and `mtools` (`mformat`) are not installed in the sandbox VM.
- **Why an ELF File Alone Is Not Yet a Ready-to-Boot Multiboot2 Image**: QEMU's direct `-kernel` command-line loader implements the legacy Multiboot v1 (`0x1BADB002`) and Linux `bzImage` protocols, **not** the [GNU Multiboot2 v2.0 (`0xE85250D6`) protocol](https://www.gnu.org/software/grub/manual/multiboot2/multiboot.html). Therefore, booting `build/shakti_kernel.elf` requires wrapping it into a bootable GRUB2 Multiboot2 ISO image (`build/shakti_boot_normal.iso` and `build/shakti_boot_panic.iso`) via `grub-mkrescue` before invoking `qemu-system-x86_64 -cdrom`.

## 2. Chosen Boot Contract (Legacy BIOS / SeaBIOS GRUB2 Multiboot2 v2.0)
| Contract Element | Specification |
|---|---|
| **Bootloader & Protocol** | GRUB 2.02+ loading an ELF64 image via the `multiboot2` command ([Multiboot2 Specification v2.0](https://www.gnu.org/software/grub/manual/multiboot2/multiboot.html)). Native UEFI (`BOOTX64.EFI`) for the 2023 Dell XPS 9530 is a separate downstream milestone and is not mixed into this bootstrap. |
| **Firmware Environment** | QEMU default x86-64 PC BIOS (SeaBIOS) booting an El Torito / hybrid ISO produced by `grub-mkrescue`. |
| **CPU Mode at `_start` Entry** | 32-bit flat protected mode (`CR0.PE = 1`, `CR0.PG = 0`, `CS`/`DS`/`ES`/`SS` flat 0..4 GiB, `IF = 0`, `DF` cleared immediately by `cld`). |
| **Entry Register Meanings** | `EAX = 0x36D76289` (Multiboot2 bootloader magic); `EBX = 32-bit physical address` of the 8-byte aligned Multiboot2 boot information structure. Preserved immediately in `%esi` (`EAX`) and `%ebp` (`EBX`). |
| **Physical vs. Virtual Load Addresses** | Identity-mapped (`p_vaddr == p_paddr`). Loaded at physical `0x00100000` (1 MiB): `.text` at `0x00100000` (with `.multiboot2` header at `0x00100000..0x00100018`, file offset `0x1000`, `_start` at `0x00100020`), `.rodata` at `0x00102000`, `.bss` at `0x00103000..0x0010DA58`, `__kernel_phys_end` at `0x0010E000`. |
| **BSS Initialization & Bootstrap Safety** | `.code32` `_start` zeroes `[__bss_start, __bss_end)` (`0x00103000..0x0010DA58`) via `rep stosl` before touching page tables or stack. GRUB places the Multiboot2 boot information structure outside the ELF's `PT_LOAD` `[0x00100000, 0x0010E000)` range, so zeroing `.bss` never overwrites live bootloader data. |
| **Page-Table Setup & 64-Bit Transition** | `.code32` builds a 4-level identity-mapped page table in `.bss` (`boot_pml4` at `0x00103000`, `boot_pdpt` at `0x00104000`, and 4 page directories `boot_pd` at `0x00105000..0x00108FFF`) mapping the entire first **4 GiB** (`0x00000000..0xFFFFFFFF`) using `2048 x 2 MiB` huge pages (`0x83`). Thus code, stack, page tables, and the Multiboot2 info structure anywhere in 32-bit physical space remain identity-mapped across `CR0.PG = 1`. Enables `CR4.PAE`, `IA32_EFER.LME`, `CR0.PG`, loads 64-bit GDT (`gdt64_desc`), and executes `ljmp $0x08, $long_mode_entry`. |
| **Initial Stack & C Calling Convention** | 16 KiB stack in `.bss` (`boot_stack_bottom` `0x00109230` .. `boot_stack_top` `0x0010D230`, 16-byte aligned). `long_mode_entry` sets `%rsp = boot_stack_top`, populates `boot_info_record` (`%rdi`), and executes `call kmain` (pushing an 8-byte return address so `%rsp % 16 == 8` on entry to `kmain`, satisfying the x86-64 System V ABI). |
| **FPU / SIMD Exclusion** | All kernel C units compile with `-mno-mmx -mno-sse -mno-sse2 -mno-80387 -mno-red-zone`, and `scripts/verify_elf.sh` verifies via `objdump -d` that zero `%xmm`, `%ymm`, `%mm`, or `%st` instructions exist in the linked ELF. |
| **Early Exception Diagnostic Strategy** | Before calling `kmain`, `long_mode_entry` populates and loads a 32-vector 64-bit IDT (`boot_idt`, vectors `0..31`) pointing to `early_exception_isr`, which outputs `\r\nPANIC: reason=EARLY_CPU_EXCEPTION_DURING_BOOTSTRAP\r\n` directly to COM1 (`0x3F8`) with a bounded spin-wait and halts. |

## 3. Required Tools & Exact Commands on Host
### Required Host Tools
- `gcc` (or `x86_64-elf-gcc`), GNU `ld`, GNU `as`, `objdump`, `readelf`, `nm`, `make`
- `grub-mkrescue` (from `grub-pc-bin` / `grub2-tools`), `xorriso`, `mformat` (from `mtools`)
- `qemu-system-x86_64`

### Build, Verify, and Run Commands
```sh
# 1. Clean build of normal kernel, deliberate-panic kernel, and C99 verification tools
make clean && make all

# 2. Run host unit/adversarial tests and ELF64/Multiboot2/no-SIMD structural checks
make test

# 3. Verify native C99 FNV-1a manifest revision pin
make pin-check

# 4. Build GRUB2 Multiboot2 ISOs and run both normal and deliberate-panic QEMU checks (5s timeout each)
make qemu-check
```

## 4. Expected Plain-Text Outputs
- **Plain-Text Results File**: `build/boot_test_results.txt`
- **Expected Serial Output - Normal Boot (`build/qemu_serial_normal.log`)**:
  ```text
  SHAKTI_HOME: boot=OK arch=x86_64 kernel_start=0x0000000000100000 kernel_end=0x000000000010E000 avail_ram=0x...
  SHAKTI_HOME: status=READY halt=expected_m1
  ```
- **Expected Serial Output - Deliberate Panic-and-Halt Test (`build/qemu_serial_panic.log`)**:
  ```text
  PANIC: file=kernel/kmain.c line=39 code=0x00000000DEAD0001 reason=deliberate panic-and-halt verification test
  ```
