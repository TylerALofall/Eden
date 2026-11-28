# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x bitrev8_a.elf bitrev8_b.elf
timeout 4 env -i ./bitrev8_a.elf < ../probe_input.bin > bitrev8.p1.out 2> bitrev8.p1.err; echo $? > bitrev8.p1.exit
timeout 4 env -i ./bitrev8_b.elf < ../probe_input.bin > bitrev8.p2.out 2> bitrev8.p2.err; echo $? > bitrev8.p2.exit
timeout 4 env -i ./bitrev8_a.elf < ../probe_input.bin > bitrev8.p3.out 2> bitrev8.p3.err; echo $? > bitrev8.p3.exit
timeout 4 env -i ./bitrev8_b.elf < ../probe_input.bin > bitrev8.p4.out 2> bitrev8.p4.err; echo $? > bitrev8.p4.exit
timeout 4 env -i ./bitrev8_a.elf < ../probe_input.bin > bitrev8.p5.out 2> bitrev8.p5.err; echo $? > bitrev8.p5.exit
chmod u+x clamp_s8_a.elf clamp_s8_b.elf
timeout 4 env -i ./clamp_s8_a.elf < ../probe_input.bin > clamp_s8.p1.out 2> clamp_s8.p1.err; echo $? > clamp_s8.p1.exit
timeout 4 env -i ./clamp_s8_b.elf < ../probe_input.bin > clamp_s8.p2.out 2> clamp_s8.p2.err; echo $? > clamp_s8.p2.exit
timeout 4 env -i ./clamp_s8_a.elf < ../probe_input.bin > clamp_s8.p3.out 2> clamp_s8.p3.err; echo $? > clamp_s8.p3.exit
timeout 4 env -i ./clamp_s8_b.elf < ../probe_input.bin > clamp_s8.p4.out 2> clamp_s8.p4.err; echo $? > clamp_s8.p4.exit
timeout 4 env -i ./clamp_s8_a.elf < ../probe_input.bin > clamp_s8.p5.out 2> clamp_s8.p5.err; echo $? > clamp_s8.p5.exit
chmod u+x crc8_step_a.elf crc8_step_b.elf
timeout 4 env -i ./crc8_step_a.elf < ../probe_input.bin > crc8_step.p1.out 2> crc8_step.p1.err; echo $? > crc8_step.p1.exit
timeout 4 env -i ./crc8_step_b.elf < ../probe_input.bin > crc8_step.p2.out 2> crc8_step.p2.err; echo $? > crc8_step.p2.exit
timeout 4 env -i ./crc8_step_a.elf < ../probe_input.bin > crc8_step.p3.out 2> crc8_step.p3.err; echo $? > crc8_step.p3.exit
timeout 4 env -i ./crc8_step_b.elf < ../probe_input.bin > crc8_step.p4.out 2> crc8_step.p4.err; echo $? > crc8_step.p4.exit
timeout 4 env -i ./crc8_step_a.elf < ../probe_input.bin > crc8_step.p5.out 2> crc8_step.p5.err; echo $? > crc8_step.p5.exit
chmod u+x dither4x4_a.elf dither4x4_b.elf
timeout 4 env -i ./dither4x4_a.elf < ../probe_input.bin > dither4x4.p1.out 2> dither4x4.p1.err; echo $? > dither4x4.p1.exit
timeout 4 env -i ./dither4x4_b.elf < ../probe_input.bin > dither4x4.p2.out 2> dither4x4.p2.err; echo $? > dither4x4.p2.exit
timeout 4 env -i ./dither4x4_a.elf < ../probe_input.bin > dither4x4.p3.out 2> dither4x4.p3.err; echo $? > dither4x4.p3.exit
timeout 4 env -i ./dither4x4_b.elf < ../probe_input.bin > dither4x4.p4.out 2> dither4x4.p4.err; echo $? > dither4x4.p4.exit
timeout 4 env -i ./dither4x4_a.elf < ../probe_input.bin > dither4x4.p5.out 2> dither4x4.p5.err; echo $? > dither4x4.p5.exit
chmod u+x fnv1a_byte_a.elf fnv1a_byte_b.elf
timeout 4 env -i ./fnv1a_byte_a.elf < ../probe_input.bin > fnv1a_byte.p1.out 2> fnv1a_byte.p1.err; echo $? > fnv1a_byte.p1.exit
timeout 4 env -i ./fnv1a_byte_b.elf < ../probe_input.bin > fnv1a_byte.p2.out 2> fnv1a_byte.p2.err; echo $? > fnv1a_byte.p2.exit
timeout 4 env -i ./fnv1a_byte_a.elf < ../probe_input.bin > fnv1a_byte.p3.out 2> fnv1a_byte.p3.err; echo $? > fnv1a_byte.p3.exit
timeout 4 env -i ./fnv1a_byte_b.elf < ../probe_input.bin > fnv1a_byte.p4.out 2> fnv1a_byte.p4.err; echo $? > fnv1a_byte.p4.exit
timeout 4 env -i ./fnv1a_byte_a.elf < ../probe_input.bin > fnv1a_byte.p5.out 2> fnv1a_byte.p5.err; echo $? > fnv1a_byte.p5.exit
chmod u+x gray_enc_a.elf gray_enc_b.elf
timeout 4 env -i ./gray_enc_a.elf < ../probe_input.bin > gray_enc.p1.out 2> gray_enc.p1.err; echo $? > gray_enc.p1.exit
timeout 4 env -i ./gray_enc_b.elf < ../probe_input.bin > gray_enc.p2.out 2> gray_enc.p2.err; echo $? > gray_enc.p2.exit
timeout 4 env -i ./gray_enc_a.elf < ../probe_input.bin > gray_enc.p3.out 2> gray_enc.p3.err; echo $? > gray_enc.p3.exit
timeout 4 env -i ./gray_enc_b.elf < ../probe_input.bin > gray_enc.p4.out 2> gray_enc.p4.err; echo $? > gray_enc.p4.exit
timeout 4 env -i ./gray_enc_a.elf < ../probe_input.bin > gray_enc.p5.out 2> gray_enc.p5.err; echo $? > gray_enc.p5.exit
chmod u+x isqrt_u16_a.elf isqrt_u16_b.elf
timeout 4 env -i ./isqrt_u16_a.elf < ../probe_input.bin > isqrt_u16.p1.out 2> isqrt_u16.p1.err; echo $? > isqrt_u16.p1.exit
timeout 4 env -i ./isqrt_u16_b.elf < ../probe_input.bin > isqrt_u16.p2.out 2> isqrt_u16.p2.err; echo $? > isqrt_u16.p2.exit
timeout 4 env -i ./isqrt_u16_a.elf < ../probe_input.bin > isqrt_u16.p3.out 2> isqrt_u16.p3.err; echo $? > isqrt_u16.p3.exit
timeout 4 env -i ./isqrt_u16_b.elf < ../probe_input.bin > isqrt_u16.p4.out 2> isqrt_u16.p4.err; echo $? > isqrt_u16.p4.exit
timeout 4 env -i ./isqrt_u16_a.elf < ../probe_input.bin > isqrt_u16.p5.out 2> isqrt_u16.p5.err; echo $? > isqrt_u16.p5.exit
chmod u+x luma_rgb_a.elf luma_rgb_b.elf
timeout 4 env -i ./luma_rgb_a.elf < ../probe_input.bin > luma_rgb.p1.out 2> luma_rgb.p1.err; echo $? > luma_rgb.p1.exit
timeout 4 env -i ./luma_rgb_b.elf < ../probe_input.bin > luma_rgb.p2.out 2> luma_rgb.p2.err; echo $? > luma_rgb.p2.exit
timeout 4 env -i ./luma_rgb_a.elf < ../probe_input.bin > luma_rgb.p3.out 2> luma_rgb.p3.err; echo $? > luma_rgb.p3.exit
timeout 4 env -i ./luma_rgb_b.elf < ../probe_input.bin > luma_rgb.p4.out 2> luma_rgb.p4.err; echo $? > luma_rgb.p4.exit
timeout 4 env -i ./luma_rgb_a.elf < ../probe_input.bin > luma_rgb.p5.out 2> luma_rgb.p5.err; echo $? > luma_rgb.p5.exit
chmod u+x popcount8_a.elf popcount8_b.elf
timeout 4 env -i ./popcount8_a.elf < ../probe_input.bin > popcount8.p1.out 2> popcount8.p1.err; echo $? > popcount8.p1.exit
timeout 4 env -i ./popcount8_b.elf < ../probe_input.bin > popcount8.p2.out 2> popcount8.p2.err; echo $? > popcount8.p2.exit
timeout 4 env -i ./popcount8_a.elf < ../probe_input.bin > popcount8.p3.out 2> popcount8.p3.err; echo $? > popcount8.p3.exit
timeout 4 env -i ./popcount8_b.elf < ../probe_input.bin > popcount8.p4.out 2> popcount8.p4.err; echo $? > popcount8.p4.exit
timeout 4 env -i ./popcount8_a.elf < ../probe_input.bin > popcount8.p5.out 2> popcount8.p5.err; echo $? > popcount8.p5.exit
chmod u+x rgb565_pack_a.elf rgb565_pack_b.elf
timeout 4 env -i ./rgb565_pack_a.elf < ../probe_input.bin > rgb565_pack.p1.out 2> rgb565_pack.p1.err; echo $? > rgb565_pack.p1.exit
timeout 4 env -i ./rgb565_pack_b.elf < ../probe_input.bin > rgb565_pack.p2.out 2> rgb565_pack.p2.err; echo $? > rgb565_pack.p2.exit
timeout 4 env -i ./rgb565_pack_a.elf < ../probe_input.bin > rgb565_pack.p3.out 2> rgb565_pack.p3.err; echo $? > rgb565_pack.p3.exit
timeout 4 env -i ./rgb565_pack_b.elf < ../probe_input.bin > rgb565_pack.p4.out 2> rgb565_pack.p4.err; echo $? > rgb565_pack.p4.exit
timeout 4 env -i ./rgb565_pack_a.elf < ../probe_input.bin > rgb565_pack.p5.out 2> rgb565_pack.p5.err; echo $? > rgb565_pack.p5.exit
