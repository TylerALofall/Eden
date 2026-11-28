Round 11-C / Astra / blind return for r18
Derived from the published contract without reading part A or the stand-in.
From hypervision in a temporary approval tree, concatenate head.c, Gemini's
atom source, then driver.c, in that order. Build with stage 1.3, m0 and
hex2_gen2; require 0 0 0 and mark the binary executable. Give run.sh its
absolute binary path and a new output directory. Each invocation receives a
one-byte selector on fd 3. The real atom queries fd 0.

Each expected/*.bin is the entire 16-byte destination backing array.
The record starts at byte 1. Untouched bytes are hex A5. On failure all
16 bytes must remain A5. Both descriptor fields must retain their values.
The size below occupies eight bytes, least significant byte first.

Key   fd 0/setup                      return    kind    size
R     258-byte regular file            0         1       258
E     empty regular file               0         1       0
P     pipe with X                      0         2       0
N     /dev/null                        0         3       0
C     closed, valid destination        -9        unchanged
O     100-byte file at position 99     0         1       100
H     closed, null handle              -4101     unchanged
B     closed, null base and cap 0      -4101     unchanged
S     closed, valid base and cap 8     -4102     unchanged
Z     closed, valid base and cap 0     -4102     unchanged
L     regular file as R, cap 14        0         1       258

Default cap is 9. P and O must still yield X then EOF. E and N yield EOF.
Driver exits 10 for missing selector, 11 for wrong return, 12 for descriptor
mutation, 13-16 for wrong follow-up read and 17 for failed capture.
A wrong destination byte fails cmp. This behavioral runner does not measure
syscall counts; that contract check requires separate observation.

Receipt: all 11 fixtures and expected arrays passed against an independent
host C99 witness using native fstat. Stage 1.3 compiled the driver with
its forward declaration to M0. Actual part A linkage, approval and testing
are pending. Host witness included as native_reference.c, test equipment only.
