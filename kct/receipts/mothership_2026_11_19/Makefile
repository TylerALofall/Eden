CC      ?= gcc
AS      ?= as
LD      ?= ld

# Freestanding C99 flags with explicit FPU/MMX/SSE/SSE2 exclusion so early C
# code never depends on uninitialized x87 or XMM register state.
KCFLAGS := -std=c99 -ffreestanding -nostdlib -fno-builtin \
           -fno-pie -fno-pic -mno-red-zone -mno-mmx -mno-sse -mno-sse2 -mno-80387 \
           -mcmodel=kernel -Wall -Wextra -Werror -pedantic -O2 -Iinclude

HOST_CFLAGS := -std=c99 -Wall -Wextra -Werror -pedantic -O2 -Iinclude

LDFLAGS := -nostdlib -z max-page-size=0x1000 -T arch/x86_64/kernel.ld

BUILD_DIR        := build
KERNEL_ELF       := $(BUILD_DIR)/shakti_kernel.elf
KERNEL_PANIC_ELF := $(BUILD_DIR)/shakti_kernel_panic.elf
TEST_DIAG        := $(BUILD_DIR)/test_diag_fmt
TEST_MMAP        := $(BUILD_DIR)/test_mem_map
TEST_RING        := $(BUILD_DIR)/test_diag_ring
TEST_OWNER       := $(BUILD_DIR)/test_mem_owner
TEST_TICK        := $(BUILD_DIR)/test_tick_clock
TEST_EXC         := $(BUILD_DIR)/test_exceptions
TEST_SHELL       := $(BUILD_DIR)/test_shell_line
TEST_FQ          := $(BUILD_DIR)/test_file_quarantine
TEST_LEX         := $(BUILD_DIR)/test_c99_lex
TEST_HB          := $(BUILD_DIR)/test_shakti_heartbeat
TEST_SLOTS       := $(BUILD_DIR)/test_shakti_slots
TEST_MAT         := $(BUILD_DIR)/test_shakti_matrix
TEST_MSHIP       := $(BUILD_DIR)/test_shakti_mothership
TEST_ED          := $(BUILD_DIR)/test_mini_ed
TEST_ARENA       := $(BUILD_DIR)/test_shakti_arena
PIN_TOOL         := $(BUILD_DIR)/shakti_manifest_pin
VERIFY_TOOL      := $(BUILD_DIR)/verify_boot_contract

COMMON_KERNEL_OBJS := \
	$(BUILD_DIR)/entry.o \
	$(BUILD_DIR)/idt_stubs.o \
	$(BUILD_DIR)/serial_com1.o \
	$(BUILD_DIR)/diag_fmt.o \
	$(BUILD_DIR)/diag_ring.o \
	$(BUILD_DIR)/mem_map.o \
	$(BUILD_DIR)/mem_owner.o \
	$(BUILD_DIR)/tick_clock.o \
	$(BUILD_DIR)/exceptions.o \
	$(BUILD_DIR)/shell_line.o \
	$(BUILD_DIR)/file_quarantine.o \
	$(BUILD_DIR)/c99_lex.o \
	$(BUILD_DIR)/shakti_heartbeat.o \
	$(BUILD_DIR)/shakti_slots.o \
	$(BUILD_DIR)/shakti_matrix.o \
	$(BUILD_DIR)/shakti_mothership.o \
	$(BUILD_DIR)/mini_ed.o \
	$(BUILD_DIR)/shakti_arena.o

KERNEL_NORMAL_OBJS := $(COMMON_KERNEL_OBJS) $(BUILD_DIR)/kmain.o
KERNEL_PANIC_OBJS  := $(COMMON_KERNEL_OBJS) $(BUILD_DIR)/kmain_panic.o

TRACKED_FILES := \
	PROJECT_INSTRUCTIONS.md \
	BLUEPRINT.md \
	DECISIONS.md \
	BACKLOG.md \
	TESTS.md \
	SKILLS.md \
	WEEKLY.md \
	HANDOFF_BOOT_TEST.md \
	Makefile \
	include/boot_info.h \
	include/diag_fmt.h \
	include/diag_ring.h \
	include/serial.h \
	include/mem_map.h \
	include/mem_owner.h \
	include/tick_clock.h \
	include/exceptions.h \
	include/shell_line.h \
	include/file_quarantine.h \
	include/c99_lex.h \
	include/shakti_heartbeat.h \
	include/shakti_slots.h \
	include/shakti_matrix.h \
	include/shakti_mothership.h \
	include/mini_ed.h \
	include/shakti_arena.h \
	include/kernel.h \
	arch/x86_64/entry.S \
	arch/x86_64/idt_stubs.S \
	arch/x86_64/kernel.ld \
	arch/x86_64/serial_com1.c \
	kernel/diag_fmt.c \
	kernel/diag_ring.c \
	kernel/mem_map.c \
	kernel/mem_owner.c \
	kernel/tick_clock.c \
	kernel/exceptions.c \
	kernel/shell_line.c \
	kernel/file_quarantine.c \
	compiler/c99_lex.c \
	kernel/shakti_heartbeat.c \
	kernel/shakti_slots.c \
	kernel/shakti_matrix.c \
	kernel/shakti_mothership.c \
	kernel/mini_ed.c \
	kernel/shakti_arena.c \
	kernel/kmain.c \
	tests/test_diag_fmt.c \
	tests/test_mem_map.c \
	tests/test_diag_ring.c \
	tests/test_mem_owner.c \
	tests/test_tick_clock.c \
	tests/test_exceptions.c \
	tests/test_shell_line.c \
	tests/test_file_quarantine.c \
	tests/test_c99_lex.c \
	tests/test_shakti_heartbeat.c \
	tests/test_shakti_slots.c \
	tests/test_shakti_matrix.c \
	tests/test_shakti_mothership.c \
	tests/test_mini_ed.c \
	tests/test_shakti_arena.c \
	tools/shakti_manifest_pin.c \
	tools/verify_boot_contract.c \
	scripts/verify_elf.sh \
	scripts/qemu_boot_check.sh \
	scripts/verify_kct_atoms.sh \
	kct_atoms/README.txt \
	kct_atoms/KCT_ATOMS_TABLE.txt \
	kct_atoms/kct_isspace.c \
	kct_atoms/kct_isdigit.c \
	kct_atoms/kct_tolower.c \
	kct_atoms/kct_toupper.c \
	kct_atoms/kct_bgetc.c \
	kct_atoms/kct_bpeek.c \
	kct_atoms/kct_bputc.c \
	kct_atoms/kct_parse_u64.c \
	kct_atoms/kct_strstr.c \
	kct_atoms/kct_strcpy.c \
	kct_atoms/kct_master_atoms.c \
	kct_atoms/kct_master_defs.h \
	kct_atoms/kct_wardrobe_index.txt \
	kct_atoms/tests/atoms_driver.c

.PHONY: all clean test verify-elf verify-atoms qemu-check pin-write pin-check

all: $(KERNEL_ELF) $(KERNEL_PANIC_ELF) $(PIN_TOOL) $(VERIFY_TOOL)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/entry.o: arch/x86_64/entry.S | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/idt_stubs.o: arch/x86_64/idt_stubs.S | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/serial_com1.o: arch/x86_64/serial_com1.c include/serial.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/diag_fmt.o: kernel/diag_fmt.c include/diag_fmt.h include/boot_info.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/diag_ring.o: kernel/diag_ring.c include/diag_ring.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/mem_map.o: kernel/mem_map.c include/mem_map.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/mem_owner.o: kernel/mem_owner.c include/mem_owner.h include/mem_map.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/tick_clock.o: kernel/tick_clock.c include/tick_clock.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/exceptions.o: kernel/exceptions.c include/exceptions.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/shell_line.o: kernel/shell_line.c include/shell_line.h include/diag_fmt.h include/diag_ring.h include/mem_map.h include/mem_owner.h include/tick_clock.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/file_quarantine.o: kernel/file_quarantine.c include/file_quarantine.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/c99_lex.o: compiler/c99_lex.c include/c99_lex.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/shakti_heartbeat.o: kernel/shakti_heartbeat.c include/shakti_heartbeat.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/shakti_slots.o: kernel/shakti_slots.c include/shakti_slots.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/shakti_matrix.o: kernel/shakti_matrix.c include/shakti_matrix.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/shakti_mothership.o: kernel/shakti_mothership.c include/shakti_mothership.h include/shakti_heartbeat.h include/shakti_slots.h include/shakti_matrix.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/mini_ed.o: kernel/mini_ed.c include/mini_ed.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/shakti_arena.o: kernel/shakti_arena.c include/shakti_arena.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/kmain.o: kernel/kmain.c include/kernel.h include/serial.h include/diag_fmt.h include/diag_ring.h include/boot_info.h include/mem_map.h include/mem_owner.h include/tick_clock.h include/exceptions.h include/shell_line.h include/file_quarantine.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -c $< -o $@

$(BUILD_DIR)/kmain_panic.o: kernel/kmain.c include/kernel.h include/serial.h include/diag_fmt.h include/diag_ring.h include/boot_info.h include/mem_map.h include/mem_owner.h include/tick_clock.h include/exceptions.h include/shell_line.h include/file_quarantine.h | $(BUILD_DIR)
	$(CC) $(KCFLAGS) -DSHAKTI_DELIBERATE_PANIC_TEST -c $< -o $@

$(KERNEL_ELF): $(KERNEL_NORMAL_OBJS) arch/x86_64/kernel.ld
	$(LD) $(LDFLAGS) $(KERNEL_NORMAL_OBJS) -o $@

$(KERNEL_PANIC_ELF): $(KERNEL_PANIC_OBJS) arch/x86_64/kernel.ld
	$(LD) $(LDFLAGS) $(KERNEL_PANIC_OBJS) -o $@

$(PIN_TOOL): tools/shakti_manifest_pin.c | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) $< -o $@

$(VERIFY_TOOL): tools/verify_boot_contract.c | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) $< -o $@

verify-elf: $(KERNEL_ELF) $(KERNEL_PANIC_ELF) $(VERIFY_TOOL)
	sh scripts/verify_elf.sh $(KERNEL_ELF) $(VERIFY_TOOL)
	sh scripts/verify_elf.sh $(KERNEL_PANIC_ELF) $(VERIFY_TOOL)

$(TEST_DIAG): tests/test_diag_fmt.c kernel/diag_fmt.c include/diag_fmt.h include/boot_info.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_diag_fmt.c kernel/diag_fmt.c -o $@

$(TEST_MMAP): tests/test_mem_map.c kernel/mem_map.c include/mem_map.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_mem_map.c kernel/mem_map.c -o $@

$(TEST_RING): tests/test_diag_ring.c kernel/diag_ring.c kernel/diag_fmt.c include/diag_ring.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_diag_ring.c kernel/diag_ring.c kernel/diag_fmt.c -o $@

$(TEST_OWNER): tests/test_mem_owner.c kernel/mem_owner.c kernel/mem_map.c kernel/diag_fmt.c include/mem_owner.h include/mem_map.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_mem_owner.c kernel/mem_owner.c kernel/mem_map.c kernel/diag_fmt.c -o $@

$(TEST_TICK): tests/test_tick_clock.c kernel/tick_clock.c kernel/diag_fmt.c include/tick_clock.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_tick_clock.c kernel/tick_clock.c kernel/diag_fmt.c -o $@

$(TEST_EXC): tests/test_exceptions.c kernel/exceptions.c kernel/diag_fmt.c include/exceptions.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_exceptions.c kernel/exceptions.c kernel/diag_fmt.c -o $@

$(TEST_SHELL): tests/test_shell_line.c kernel/shell_line.c kernel/diag_fmt.c kernel/diag_ring.c kernel/mem_map.c kernel/mem_owner.c kernel/tick_clock.c include/shell_line.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_shell_line.c kernel/shell_line.c kernel/diag_fmt.c kernel/diag_ring.c kernel/mem_map.c kernel/mem_owner.c kernel/tick_clock.c -o $@

$(TEST_FQ): tests/test_file_quarantine.c kernel/file_quarantine.c kernel/diag_fmt.c include/file_quarantine.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_file_quarantine.c kernel/file_quarantine.c kernel/diag_fmt.c -o $@

$(TEST_LEX): tests/test_c99_lex.c compiler/c99_lex.c kernel/diag_fmt.c include/c99_lex.h include/diag_fmt.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_c99_lex.c compiler/c99_lex.c kernel/diag_fmt.c -o $@

$(TEST_HB): tests/test_shakti_heartbeat.c kernel/shakti_heartbeat.c include/shakti_heartbeat.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_shakti_heartbeat.c kernel/shakti_heartbeat.c -o $@

$(TEST_SLOTS): tests/test_shakti_slots.c kernel/shakti_slots.c include/shakti_slots.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_shakti_slots.c kernel/shakti_slots.c -o $@

$(TEST_MAT): tests/test_shakti_matrix.c kernel/shakti_matrix.c include/shakti_matrix.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_shakti_matrix.c kernel/shakti_matrix.c -o $@

$(TEST_MSHIP): tests/test_shakti_mothership.c kernel/shakti_mothership.c kernel/shakti_heartbeat.c kernel/shakti_slots.c kernel/shakti_matrix.c kernel/diag_fmt.c include/shakti_mothership.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_shakti_mothership.c kernel/shakti_mothership.c kernel/shakti_heartbeat.c kernel/shakti_slots.c kernel/shakti_matrix.c kernel/shakti_arena.c kernel/mini_ed.c kernel/diag_fmt.c -o $@

$(TEST_ED): tests/test_mini_ed.c kernel/mini_ed.c kernel/diag_fmt.c include/mini_ed.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_mini_ed.c kernel/mini_ed.c kernel/diag_fmt.c -o $@

$(TEST_ARENA): tests/test_shakti_arena.c kernel/shakti_arena.c kernel/diag_fmt.c include/shakti_arena.h | $(BUILD_DIR)
	$(CC) $(HOST_CFLAGS) tests/test_shakti_arena.c kernel/shakti_arena.c kernel/diag_fmt.c -o $@

test: $(TEST_DIAG) $(TEST_MMAP) $(TEST_RING) $(TEST_OWNER) $(TEST_TICK) $(TEST_EXC) $(TEST_SHELL) $(TEST_FQ) $(TEST_LEX) $(TEST_HB) $(TEST_SLOTS) $(TEST_MAT) $(TEST_MSHIP) $(TEST_ED) $(TEST_ARENA) $(PIN_TOOL) verify-elf verify-atoms
	./$(PIN_TOOL) selftest
	./$(TEST_DIAG)
	./$(TEST_MMAP)
	./$(TEST_RING)
	./$(TEST_OWNER)
	./$(TEST_TICK)
	./$(TEST_EXC)
	./$(TEST_SHELL)
	./$(TEST_FQ)
	./$(TEST_LEX)
	./$(TEST_HB)
	./$(TEST_SLOTS)
	./$(TEST_MAT)
	./$(TEST_MSHIP)
	./$(TEST_ED)
	./$(TEST_ARENA)

pin-write: $(PIN_TOOL) $(KERNEL_ELF) $(KERNEL_PANIC_ELF)
	./$(PIN_TOOL) write manifests/baseline_2026_11_19_final.pin $(TRACKED_FILES) $(KERNEL_ELF) $(KERNEL_PANIC_ELF)

pin-check: $(PIN_TOOL) $(KERNEL_ELF) $(KERNEL_PANIC_ELF)
	./$(PIN_TOOL) check manifests/baseline_2026_11_19_final.pin $(TRACKED_FILES) $(KERNEL_ELF) $(KERNEL_PANIC_ELF)

verify-atoms:
	sh scripts/verify_kct_atoms.sh

qemu-check: $(KERNEL_ELF) $(KERNEL_PANIC_ELF)
	sh scripts/qemu_boot_check.sh all

clean:
	rm -rf $(BUILD_DIR)
