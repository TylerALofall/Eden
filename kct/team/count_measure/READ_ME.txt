Sol's Count and Measure - KCT library hand-in
Source ZIP SHA-256
5ea1836785147bde58cf1e65682c389535461390c890f0a638677f040c020914

Stage the two kct/lib files in an Eden review checkout. Run the frozen
lane from its normal root with kct/menu present. The witness includes the
core. The core includes the header. The host CLI is omitted. The standard
is retained as originally issued. The only source edits are the two
include spellings. The original functions and signatures are preserved.

Build transcript (scratch bench paths, each pass in fresh output files)
bench/kct_cc_lane < Sol-Count-Measure/proof/core_witness.c > witness-a.m1
bench/m0 < witness-a.m1 > witness-a.hex
bench/hex2_gen2 < witness-a.hex > witness-a.elf
chmod +x witness-a.elf
./witness-a.elf
All five exit 0. Repeated with b in each output name, all exit 0.
cmp witness-a.elf witness-b.elf exits 0. Both ELF files hash to
cd9067350ef2db3739e733d7378b3402a9e8b91f6a7534d9f51d482a9c469f52

Without the lane menu the compiler exits 66. With the menu and no count
library installed the original witness exits 64 on eden_count.c. With
the KCT library staged, even the original witness compiles (exit 0).
The original CLI in the clean bench exits 64 on limits.h.
The supplied witness checks all ten geometries and explicitly checks
the names cube and billion plus rejection of level ten.
