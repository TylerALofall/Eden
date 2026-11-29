# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x bayer2x2_a.elf bayer2x2_b.elf
timeout 4 env -i ./bayer2x2_a.elf < ../probe_input.bin > bayer2x2.p1.out 2> bayer2x2.p1.err; echo $? > bayer2x2.p1.exit
timeout 4 env -i ./bayer2x2_b.elf < ../probe_input.bin > bayer2x2.p2.out 2> bayer2x2.p2.err; echo $? > bayer2x2.p2.exit
timeout 4 env -i ./bayer2x2_a.elf < ../probe_input.bin > bayer2x2.p3.out 2> bayer2x2.p3.err; echo $? > bayer2x2.p3.exit
timeout 4 env -i ./bayer2x2_b.elf < ../probe_input.bin > bayer2x2.p4.out 2> bayer2x2.p4.err; echo $? > bayer2x2.p4.exit
timeout 4 env -i ./bayer2x2_a.elf < ../probe_input.bin > bayer2x2.p5.out 2> bayer2x2.p5.err; echo $? > bayer2x2.p5.exit
chmod u+x bezier_q8_a.elf bezier_q8_b.elf
timeout 4 env -i ./bezier_q8_a.elf < ../probe_input.bin > bezier_q8.p1.out 2> bezier_q8.p1.err; echo $? > bezier_q8.p1.exit
timeout 4 env -i ./bezier_q8_b.elf < ../probe_input.bin > bezier_q8.p2.out 2> bezier_q8.p2.err; echo $? > bezier_q8.p2.exit
timeout 4 env -i ./bezier_q8_a.elf < ../probe_input.bin > bezier_q8.p3.out 2> bezier_q8.p3.err; echo $? > bezier_q8.p3.exit
timeout 4 env -i ./bezier_q8_b.elf < ../probe_input.bin > bezier_q8.p4.out 2> bezier_q8.p4.err; echo $? > bezier_q8.p4.exit
timeout 4 env -i ./bezier_q8_a.elf < ../probe_input.bin > bezier_q8.p5.out 2> bezier_q8.p5.err; echo $? > bezier_q8.p5.exit
chmod u+x clz_byte_a.elf clz_byte_b.elf
timeout 4 env -i ./clz_byte_a.elf < ../probe_input.bin > clz_byte.p1.out 2> clz_byte.p1.err; echo $? > clz_byte.p1.exit
timeout 4 env -i ./clz_byte_b.elf < ../probe_input.bin > clz_byte.p2.out 2> clz_byte.p2.err; echo $? > clz_byte.p2.exit
timeout 4 env -i ./clz_byte_a.elf < ../probe_input.bin > clz_byte.p3.out 2> clz_byte.p3.err; echo $? > clz_byte.p3.exit
timeout 4 env -i ./clz_byte_b.elf < ../probe_input.bin > clz_byte.p4.out 2> clz_byte.p4.err; echo $? > clz_byte.p4.exit
timeout 4 env -i ./clz_byte_a.elf < ../probe_input.bin > clz_byte.p5.out 2> clz_byte.p5.err; echo $? > clz_byte.p5.exit
chmod u+x collatz_len_a.elf collatz_len_b.elf
timeout 4 env -i ./collatz_len_a.elf < ../probe_input.bin > collatz_len.p1.out 2> collatz_len.p1.err; echo $? > collatz_len.p1.exit
timeout 4 env -i ./collatz_len_b.elf < ../probe_input.bin > collatz_len.p2.out 2> collatz_len.p2.err; echo $? > collatz_len.p2.exit
timeout 4 env -i ./collatz_len_a.elf < ../probe_input.bin > collatz_len.p3.out 2> collatz_len.p3.err; echo $? > collatz_len.p3.exit
timeout 4 env -i ./collatz_len_b.elf < ../probe_input.bin > collatz_len.p4.out 2> collatz_len.p4.err; echo $? > collatz_len.p4.exit
timeout 4 env -i ./collatz_len_a.elf < ../probe_input.bin > collatz_len.p5.out 2> collatz_len.p5.err; echo $? > collatz_len.p5.exit
chmod u+x cos_q8_v2_a.elf cos_q8_v2_b.elf
timeout 4 env -i ./cos_q8_v2_a.elf < ../probe_input.bin > cos_q8_v2.p1.out 2> cos_q8_v2.p1.err; echo $? > cos_q8_v2.p1.exit
timeout 4 env -i ./cos_q8_v2_b.elf < ../probe_input.bin > cos_q8_v2.p2.out 2> cos_q8_v2.p2.err; echo $? > cos_q8_v2.p2.exit
timeout 4 env -i ./cos_q8_v2_a.elf < ../probe_input.bin > cos_q8_v2.p3.out 2> cos_q8_v2.p3.err; echo $? > cos_q8_v2.p3.exit
timeout 4 env -i ./cos_q8_v2_b.elf < ../probe_input.bin > cos_q8_v2.p4.out 2> cos_q8_v2.p4.err; echo $? > cos_q8_v2.p4.exit
timeout 4 env -i ./cos_q8_v2_a.elf < ../probe_input.bin > cos_q8_v2.p5.out 2> cos_q8_v2.p5.err; echo $? > cos_q8_v2.p5.exit
chmod u+x ctz_byte_a.elf ctz_byte_b.elf
timeout 4 env -i ./ctz_byte_a.elf < ../probe_input.bin > ctz_byte.p1.out 2> ctz_byte.p1.err; echo $? > ctz_byte.p1.exit
timeout 4 env -i ./ctz_byte_b.elf < ../probe_input.bin > ctz_byte.p2.out 2> ctz_byte.p2.err; echo $? > ctz_byte.p2.exit
timeout 4 env -i ./ctz_byte_a.elf < ../probe_input.bin > ctz_byte.p3.out 2> ctz_byte.p3.err; echo $? > ctz_byte.p3.exit
timeout 4 env -i ./ctz_byte_b.elf < ../probe_input.bin > ctz_byte.p4.out 2> ctz_byte.p4.err; echo $? > ctz_byte.p4.exit
timeout 4 env -i ./ctz_byte_a.elf < ../probe_input.bin > ctz_byte.p5.out 2> ctz_byte.p5.err; echo $? > ctz_byte.p5.exit
chmod u+x djb2_step_a.elf djb2_step_b.elf
timeout 4 env -i ./djb2_step_a.elf < ../probe_input.bin > djb2_step.p1.out 2> djb2_step.p1.err; echo $? > djb2_step.p1.exit
timeout 4 env -i ./djb2_step_b.elf < ../probe_input.bin > djb2_step.p2.out 2> djb2_step.p2.err; echo $? > djb2_step.p2.exit
timeout 4 env -i ./djb2_step_a.elf < ../probe_input.bin > djb2_step.p3.out 2> djb2_step.p3.err; echo $? > djb2_step.p3.exit
timeout 4 env -i ./djb2_step_b.elf < ../probe_input.bin > djb2_step.p4.out 2> djb2_step.p4.err; echo $? > djb2_step.p4.exit
timeout 4 env -i ./djb2_step_a.elf < ../probe_input.bin > djb2_step.p5.out 2> djb2_step.p5.err; echo $? > djb2_step.p5.exit
chmod u+x dot3_q4_a.elf dot3_q4_b.elf
timeout 4 env -i ./dot3_q4_a.elf < ../probe_input.bin > dot3_q4.p1.out 2> dot3_q4.p1.err; echo $? > dot3_q4.p1.exit
timeout 4 env -i ./dot3_q4_b.elf < ../probe_input.bin > dot3_q4.p2.out 2> dot3_q4.p2.err; echo $? > dot3_q4.p2.exit
timeout 4 env -i ./dot3_q4_a.elf < ../probe_input.bin > dot3_q4.p3.out 2> dot3_q4.p3.err; echo $? > dot3_q4.p3.exit
timeout 4 env -i ./dot3_q4_b.elf < ../probe_input.bin > dot3_q4.p4.out 2> dot3_q4.p4.err; echo $? > dot3_q4.p4.exit
timeout 4 env -i ./dot3_q4_a.elf < ../probe_input.bin > dot3_q4.p5.out 2> dot3_q4.p5.err; echo $? > dot3_q4.p5.exit
chmod u+x fib_mod251_a.elf fib_mod251_b.elf
timeout 4 env -i ./fib_mod251_a.elf < ../probe_input.bin > fib_mod251.p1.out 2> fib_mod251.p1.err; echo $? > fib_mod251.p1.exit
timeout 4 env -i ./fib_mod251_b.elf < ../probe_input.bin > fib_mod251.p2.out 2> fib_mod251.p2.err; echo $? > fib_mod251.p2.exit
timeout 4 env -i ./fib_mod251_a.elf < ../probe_input.bin > fib_mod251.p3.out 2> fib_mod251.p3.err; echo $? > fib_mod251.p3.exit
timeout 4 env -i ./fib_mod251_b.elf < ../probe_input.bin > fib_mod251.p4.out 2> fib_mod251.p4.err; echo $? > fib_mod251.p4.exit
timeout 4 env -i ./fib_mod251_a.elf < ../probe_input.bin > fib_mod251.p5.out 2> fib_mod251.p5.err; echo $? > fib_mod251.p5.exit
chmod u+x hamming_d4_a.elf hamming_d4_b.elf
timeout 4 env -i ./hamming_d4_a.elf < ../probe_input.bin > hamming_d4.p1.out 2> hamming_d4.p1.err; echo $? > hamming_d4.p1.exit
timeout 4 env -i ./hamming_d4_b.elf < ../probe_input.bin > hamming_d4.p2.out 2> hamming_d4.p2.err; echo $? > hamming_d4.p2.exit
timeout 4 env -i ./hamming_d4_a.elf < ../probe_input.bin > hamming_d4.p3.out 2> hamming_d4.p3.err; echo $? > hamming_d4.p3.exit
timeout 4 env -i ./hamming_d4_b.elf < ../probe_input.bin > hamming_d4.p4.out 2> hamming_d4.p4.err; echo $? > hamming_d4.p4.exit
timeout 4 env -i ./hamming_d4_a.elf < ../probe_input.bin > hamming_d4.p5.out 2> hamming_d4.p5.err; echo $? > hamming_d4.p5.exit
chmod u+x is_prime_u8_a.elf is_prime_u8_b.elf
timeout 4 env -i ./is_prime_u8_a.elf < ../probe_input.bin > is_prime_u8.p1.out 2> is_prime_u8.p1.err; echo $? > is_prime_u8.p1.exit
timeout 4 env -i ./is_prime_u8_b.elf < ../probe_input.bin > is_prime_u8.p2.out 2> is_prime_u8.p2.err; echo $? > is_prime_u8.p2.exit
timeout 4 env -i ./is_prime_u8_a.elf < ../probe_input.bin > is_prime_u8.p3.out 2> is_prime_u8.p3.err; echo $? > is_prime_u8.p3.exit
timeout 4 env -i ./is_prime_u8_b.elf < ../probe_input.bin > is_prime_u8.p4.out 2> is_prime_u8.p4.err; echo $? > is_prime_u8.p4.exit
timeout 4 env -i ./is_prime_u8_a.elf < ../probe_input.bin > is_prime_u8.p5.out 2> is_prime_u8.p5.err; echo $? > is_prime_u8.p5.exit
chmod u+x lerp_u8_a.elf lerp_u8_b.elf
timeout 4 env -i ./lerp_u8_a.elf < ../probe_input.bin > lerp_u8.p1.out 2> lerp_u8.p1.err; echo $? > lerp_u8.p1.exit
timeout 4 env -i ./lerp_u8_b.elf < ../probe_input.bin > lerp_u8.p2.out 2> lerp_u8.p2.err; echo $? > lerp_u8.p2.exit
timeout 4 env -i ./lerp_u8_a.elf < ../probe_input.bin > lerp_u8.p3.out 2> lerp_u8.p3.err; echo $? > lerp_u8.p3.exit
timeout 4 env -i ./lerp_u8_b.elf < ../probe_input.bin > lerp_u8.p4.out 2> lerp_u8.p4.err; echo $? > lerp_u8.p4.exit
timeout 4 env -i ./lerp_u8_a.elf < ../probe_input.bin > lerp_u8.p5.out 2> lerp_u8.p5.err; echo $? > lerp_u8.p5.exit
chmod u+x mod97_hash_a.elf mod97_hash_b.elf
timeout 4 env -i ./mod97_hash_a.elf < ../probe_input.bin > mod97_hash.p1.out 2> mod97_hash.p1.err; echo $? > mod97_hash.p1.exit
timeout 4 env -i ./mod97_hash_b.elf < ../probe_input.bin > mod97_hash.p2.out 2> mod97_hash.p2.err; echo $? > mod97_hash.p2.exit
timeout 4 env -i ./mod97_hash_a.elf < ../probe_input.bin > mod97_hash.p3.out 2> mod97_hash.p3.err; echo $? > mod97_hash.p3.exit
timeout 4 env -i ./mod97_hash_b.elf < ../probe_input.bin > mod97_hash.p4.out 2> mod97_hash.p4.err; echo $? > mod97_hash.p4.exit
timeout 4 env -i ./mod97_hash_a.elf < ../probe_input.bin > mod97_hash.p5.out 2> mod97_hash.p5.err; echo $? > mod97_hash.p5.exit
chmod u+x murmur_fmix_a.elf murmur_fmix_b.elf
timeout 4 env -i ./murmur_fmix_a.elf < ../probe_input.bin > murmur_fmix.p1.out 2> murmur_fmix.p1.err; echo $? > murmur_fmix.p1.exit
timeout 4 env -i ./murmur_fmix_b.elf < ../probe_input.bin > murmur_fmix.p2.out 2> murmur_fmix.p2.err; echo $? > murmur_fmix.p2.exit
timeout 4 env -i ./murmur_fmix_a.elf < ../probe_input.bin > murmur_fmix.p3.out 2> murmur_fmix.p3.err; echo $? > murmur_fmix.p3.exit
timeout 4 env -i ./murmur_fmix_b.elf < ../probe_input.bin > murmur_fmix.p4.out 2> murmur_fmix.p4.err; echo $? > murmur_fmix.p4.exit
timeout 4 env -i ./murmur_fmix_a.elf < ../probe_input.bin > murmur_fmix.p5.out 2> murmur_fmix.p5.err; echo $? > murmur_fmix.p5.exit
chmod u+x parity_even_a.elf parity_even_b.elf
timeout 4 env -i ./parity_even_a.elf < ../probe_input.bin > parity_even.p1.out 2> parity_even.p1.err; echo $? > parity_even.p1.exit
timeout 4 env -i ./parity_even_b.elf < ../probe_input.bin > parity_even.p2.out 2> parity_even.p2.err; echo $? > parity_even.p2.exit
timeout 4 env -i ./parity_even_a.elf < ../probe_input.bin > parity_even.p3.out 2> parity_even.p3.err; echo $? > parity_even.p3.exit
timeout 4 env -i ./parity_even_b.elf < ../probe_input.bin > parity_even.p4.out 2> parity_even.p4.err; echo $? > parity_even.p4.exit
timeout 4 env -i ./parity_even_a.elf < ../probe_input.bin > parity_even.p5.out 2> parity_even.p5.err; echo $? > parity_even.p5.exit
chmod u+x quant_6bit_a.elf quant_6bit_b.elf
timeout 4 env -i ./quant_6bit_a.elf < ../probe_input.bin > quant_6bit.p1.out 2> quant_6bit.p1.err; echo $? > quant_6bit.p1.exit
timeout 4 env -i ./quant_6bit_b.elf < ../probe_input.bin > quant_6bit.p2.out 2> quant_6bit.p2.err; echo $? > quant_6bit.p2.exit
timeout 4 env -i ./quant_6bit_a.elf < ../probe_input.bin > quant_6bit.p3.out 2> quant_6bit.p3.err; echo $? > quant_6bit.p3.exit
timeout 4 env -i ./quant_6bit_b.elf < ../probe_input.bin > quant_6bit.p4.out 2> quant_6bit.p4.err; echo $? > quant_6bit.p4.exit
timeout 4 env -i ./quant_6bit_a.elf < ../probe_input.bin > quant_6bit.p5.out 2> quant_6bit.p5.err; echo $? > quant_6bit.p5.exit
chmod u+x reflect_1d_a.elf reflect_1d_b.elf
timeout 4 env -i ./reflect_1d_a.elf < ../probe_input.bin > reflect_1d.p1.out 2> reflect_1d.p1.err; echo $? > reflect_1d.p1.exit
timeout 4 env -i ./reflect_1d_b.elf < ../probe_input.bin > reflect_1d.p2.out 2> reflect_1d.p2.err; echo $? > reflect_1d.p2.exit
timeout 4 env -i ./reflect_1d_a.elf < ../probe_input.bin > reflect_1d.p3.out 2> reflect_1d.p3.err; echo $? > reflect_1d.p3.exit
timeout 4 env -i ./reflect_1d_b.elf < ../probe_input.bin > reflect_1d.p4.out 2> reflect_1d.p4.err; echo $? > reflect_1d.p4.exit
timeout 4 env -i ./reflect_1d_a.elf < ../probe_input.bin > reflect_1d.p5.out 2> reflect_1d.p5.err; echo $? > reflect_1d.p5.exit
chmod u+x rgb_sepia_a.elf rgb_sepia_b.elf
timeout 4 env -i ./rgb_sepia_a.elf < ../probe_input.bin > rgb_sepia.p1.out 2> rgb_sepia.p1.err; echo $? > rgb_sepia.p1.exit
timeout 4 env -i ./rgb_sepia_b.elf < ../probe_input.bin > rgb_sepia.p2.out 2> rgb_sepia.p2.err; echo $? > rgb_sepia.p2.exit
timeout 4 env -i ./rgb_sepia_a.elf < ../probe_input.bin > rgb_sepia.p3.out 2> rgb_sepia.p3.err; echo $? > rgb_sepia.p3.exit
timeout 4 env -i ./rgb_sepia_b.elf < ../probe_input.bin > rgb_sepia.p4.out 2> rgb_sepia.p4.err; echo $? > rgb_sepia.p4.exit
timeout 4 env -i ./rgb_sepia_a.elf < ../probe_input.bin > rgb_sepia.p5.out 2> rgb_sepia.p5.err; echo $? > rgb_sepia.p5.exit
chmod u+x rotr3_xor_a.elf rotr3_xor_b.elf
timeout 4 env -i ./rotr3_xor_a.elf < ../probe_input.bin > rotr3_xor.p1.out 2> rotr3_xor.p1.err; echo $? > rotr3_xor.p1.exit
timeout 4 env -i ./rotr3_xor_b.elf < ../probe_input.bin > rotr3_xor.p2.out 2> rotr3_xor.p2.err; echo $? > rotr3_xor.p2.exit
timeout 4 env -i ./rotr3_xor_a.elf < ../probe_input.bin > rotr3_xor.p3.out 2> rotr3_xor.p3.err; echo $? > rotr3_xor.p3.exit
timeout 4 env -i ./rotr3_xor_b.elf < ../probe_input.bin > rotr3_xor.p4.out 2> rotr3_xor.p4.err; echo $? > rotr3_xor.p4.exit
timeout 4 env -i ./rotr3_xor_a.elf < ../probe_input.bin > rotr3_xor.p5.out 2> rotr3_xor.p5.err; echo $? > rotr3_xor.p5.exit
chmod u+x sdbm_step_a.elf sdbm_step_b.elf
timeout 4 env -i ./sdbm_step_a.elf < ../probe_input.bin > sdbm_step.p1.out 2> sdbm_step.p1.err; echo $? > sdbm_step.p1.exit
timeout 4 env -i ./sdbm_step_b.elf < ../probe_input.bin > sdbm_step.p2.out 2> sdbm_step.p2.err; echo $? > sdbm_step.p2.exit
timeout 4 env -i ./sdbm_step_a.elf < ../probe_input.bin > sdbm_step.p3.out 2> sdbm_step.p3.err; echo $? > sdbm_step.p3.exit
timeout 4 env -i ./sdbm_step_b.elf < ../probe_input.bin > sdbm_step.p4.out 2> sdbm_step.p4.err; echo $? > sdbm_step.p4.exit
timeout 4 env -i ./sdbm_step_a.elf < ../probe_input.bin > sdbm_step.p5.out 2> sdbm_step.p5.err; echo $? > sdbm_step.p5.exit
chmod u+x sin_q8_v2_a.elf sin_q8_v2_b.elf
timeout 4 env -i ./sin_q8_v2_a.elf < ../probe_input.bin > sin_q8_v2.p1.out 2> sin_q8_v2.p1.err; echo $? > sin_q8_v2.p1.exit
timeout 4 env -i ./sin_q8_v2_b.elf < ../probe_input.bin > sin_q8_v2.p2.out 2> sin_q8_v2.p2.err; echo $? > sin_q8_v2.p2.exit
timeout 4 env -i ./sin_q8_v2_a.elf < ../probe_input.bin > sin_q8_v2.p3.out 2> sin_q8_v2.p3.err; echo $? > sin_q8_v2.p3.exit
timeout 4 env -i ./sin_q8_v2_b.elf < ../probe_input.bin > sin_q8_v2.p4.out 2> sin_q8_v2.p4.err; echo $? > sin_q8_v2.p4.exit
timeout 4 env -i ./sin_q8_v2_a.elf < ../probe_input.bin > sin_q8_v2.p5.out 2> sin_q8_v2.p5.err; echo $? > sin_q8_v2.p5.exit
chmod u+x smoothstep8_a.elf smoothstep8_b.elf
timeout 4 env -i ./smoothstep8_a.elf < ../probe_input.bin > smoothstep8.p1.out 2> smoothstep8.p1.err; echo $? > smoothstep8.p1.exit
timeout 4 env -i ./smoothstep8_b.elf < ../probe_input.bin > smoothstep8.p2.out 2> smoothstep8.p2.err; echo $? > smoothstep8.p2.exit
timeout 4 env -i ./smoothstep8_a.elf < ../probe_input.bin > smoothstep8.p3.out 2> smoothstep8.p3.err; echo $? > smoothstep8.p3.exit
timeout 4 env -i ./smoothstep8_b.elf < ../probe_input.bin > smoothstep8.p4.out 2> smoothstep8.p4.err; echo $? > smoothstep8.p4.exit
timeout 4 env -i ./smoothstep8_a.elf < ../probe_input.bin > smoothstep8.p5.out 2> smoothstep8.p5.err; echo $? > smoothstep8.p5.exit
chmod u+x swap_nibbles_a.elf swap_nibbles_b.elf
timeout 4 env -i ./swap_nibbles_a.elf < ../probe_input.bin > swap_nibbles.p1.out 2> swap_nibbles.p1.err; echo $? > swap_nibbles.p1.exit
timeout 4 env -i ./swap_nibbles_b.elf < ../probe_input.bin > swap_nibbles.p2.out 2> swap_nibbles.p2.err; echo $? > swap_nibbles.p2.exit
timeout 4 env -i ./swap_nibbles_a.elf < ../probe_input.bin > swap_nibbles.p3.out 2> swap_nibbles.p3.err; echo $? > swap_nibbles.p3.exit
timeout 4 env -i ./swap_nibbles_b.elf < ../probe_input.bin > swap_nibbles.p4.out 2> swap_nibbles.p4.err; echo $? > swap_nibbles.p4.exit
timeout 4 env -i ./swap_nibbles_a.elf < ../probe_input.bin > swap_nibbles.p5.out 2> swap_nibbles.p5.err; echo $? > swap_nibbles.p5.exit
chmod u+x tri_area2_a.elf tri_area2_b.elf
timeout 4 env -i ./tri_area2_a.elf < ../probe_input.bin > tri_area2.p1.out 2> tri_area2.p1.err; echo $? > tri_area2.p1.exit
timeout 4 env -i ./tri_area2_b.elf < ../probe_input.bin > tri_area2.p2.out 2> tri_area2.p2.err; echo $? > tri_area2.p2.exit
timeout 4 env -i ./tri_area2_a.elf < ../probe_input.bin > tri_area2.p3.out 2> tri_area2.p3.err; echo $? > tri_area2.p3.exit
timeout 4 env -i ./tri_area2_b.elf < ../probe_input.bin > tri_area2.p4.out 2> tri_area2.p4.err; echo $? > tri_area2.p4.exit
timeout 4 env -i ./tri_area2_a.elf < ../probe_input.bin > tri_area2.p5.out 2> tri_area2.p5.err; echo $? > tri_area2.p5.exit
chmod u+x yuv_cb_est_a.elf yuv_cb_est_b.elf
timeout 4 env -i ./yuv_cb_est_a.elf < ../probe_input.bin > yuv_cb_est.p1.out 2> yuv_cb_est.p1.err; echo $? > yuv_cb_est.p1.exit
timeout 4 env -i ./yuv_cb_est_b.elf < ../probe_input.bin > yuv_cb_est.p2.out 2> yuv_cb_est.p2.err; echo $? > yuv_cb_est.p2.exit
timeout 4 env -i ./yuv_cb_est_a.elf < ../probe_input.bin > yuv_cb_est.p3.out 2> yuv_cb_est.p3.err; echo $? > yuv_cb_est.p3.exit
timeout 4 env -i ./yuv_cb_est_b.elf < ../probe_input.bin > yuv_cb_est.p4.out 2> yuv_cb_est.p4.err; echo $? > yuv_cb_est.p4.exit
timeout 4 env -i ./yuv_cb_est_a.elf < ../probe_input.bin > yuv_cb_est.p5.out 2> yuv_cb_est.p5.err; echo $? > yuv_cb_est.p5.exit
chmod u+x yuv_cr_est_a.elf yuv_cr_est_b.elf
timeout 4 env -i ./yuv_cr_est_a.elf < ../probe_input.bin > yuv_cr_est.p1.out 2> yuv_cr_est.p1.err; echo $? > yuv_cr_est.p1.exit
timeout 4 env -i ./yuv_cr_est_b.elf < ../probe_input.bin > yuv_cr_est.p2.out 2> yuv_cr_est.p2.err; echo $? > yuv_cr_est.p2.exit
timeout 4 env -i ./yuv_cr_est_a.elf < ../probe_input.bin > yuv_cr_est.p3.out 2> yuv_cr_est.p3.err; echo $? > yuv_cr_est.p3.exit
timeout 4 env -i ./yuv_cr_est_b.elf < ../probe_input.bin > yuv_cr_est.p4.out 2> yuv_cr_est.p4.err; echo $? > yuv_cr_est.p4.exit
timeout 4 env -i ./yuv_cr_est_a.elf < ../probe_input.bin > yuv_cr_est.p5.out 2> yuv_cr_est.p5.err; echo $? > yuv_cr_est.p5.exit
chmod u+x zigzag_u8_a.elf zigzag_u8_b.elf
timeout 4 env -i ./zigzag_u8_a.elf < ../probe_input.bin > zigzag_u8.p1.out 2> zigzag_u8.p1.err; echo $? > zigzag_u8.p1.exit
timeout 4 env -i ./zigzag_u8_b.elf < ../probe_input.bin > zigzag_u8.p2.out 2> zigzag_u8.p2.err; echo $? > zigzag_u8.p2.exit
timeout 4 env -i ./zigzag_u8_a.elf < ../probe_input.bin > zigzag_u8.p3.out 2> zigzag_u8.p3.err; echo $? > zigzag_u8.p3.exit
timeout 4 env -i ./zigzag_u8_b.elf < ../probe_input.bin > zigzag_u8.p4.out 2> zigzag_u8.p4.err; echo $? > zigzag_u8.p4.exit
timeout 4 env -i ./zigzag_u8_a.elf < ../probe_input.bin > zigzag_u8.p5.out 2> zigzag_u8.p5.err; echo $? > zigzag_u8.p5.exit
