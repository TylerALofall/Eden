Gate 3 kernel integration draft

Copy kct/receipts/mothership_2026_11_19 from Eden revision 0053caba2275b4b842eb8c036825d9989ee12228 to a working directory. From inside the copy, apply mothership.patch with git apply. The patch adds the gate3-kernel and gate3-write-test Make targets. Supply EDEN_ROOT, the qualified normal kernel objects expected by the source Makefile, and its approved VERIFY_TOOL. Each variant writes a separate TREE_PIN.candidate. Compare the ELF with an independently approved pin before boot.

Fixture results: the frozen KCT lane compiled the generator and range verifier. The normal link had 4284 Light and Night bytes each. The planted-write link had 4312 each. Both passed final link size, byte comparisons and fixture layout inspection. The patch applied cleanly to the source copy.

Acceptance outstanding: full KCT kernel build, original boot contract verification, independent root authentication, and QEMU COM1 receipts for clean boot and the expected page fault. Slot twins and Ring 3 remain separate work. Keep this change in draft.
