# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x adler8_mix_a.elf adler8_mix_b.elf
timeout 4 env -i ./adler8_mix_a.elf < ../probe_input.bin > adler8_mix.p1.out 2> adler8_mix.p1.err; echo $? > adler8_mix.p1.exit
timeout 4 env -i ./adler8_mix_b.elf < ../probe_input.bin > adler8_mix.p2.out 2> adler8_mix.p2.err; echo $? > adler8_mix.p2.exit
timeout 4 env -i ./adler8_mix_a.elf < ../probe_input.bin > adler8_mix.p3.out 2> adler8_mix.p3.err; echo $? > adler8_mix.p3.exit
timeout 4 env -i ./adler8_mix_b.elf < ../probe_input.bin > adler8_mix.p4.out 2> adler8_mix.p4.err; echo $? > adler8_mix.p4.exit
timeout 4 env -i ./adler8_mix_a.elf < ../probe_input.bin > adler8_mix.p5.out 2> adler8_mix.p5.err; echo $? > adler8_mix.p5.exit
chmod u+x alpha_over_a.elf alpha_over_b.elf
timeout 4 env -i ./alpha_over_a.elf < ../probe_input.bin > alpha_over.p1.out 2> alpha_over.p1.err; echo $? > alpha_over.p1.exit
timeout 4 env -i ./alpha_over_b.elf < ../probe_input.bin > alpha_over.p2.out 2> alpha_over.p2.err; echo $? > alpha_over.p2.exit
timeout 4 env -i ./alpha_over_a.elf < ../probe_input.bin > alpha_over.p3.out 2> alpha_over.p3.err; echo $? > alpha_over.p3.exit
timeout 4 env -i ./alpha_over_b.elf < ../probe_input.bin > alpha_over.p4.out 2> alpha_over.p4.err; echo $? > alpha_over.p4.exit
timeout 4 env -i ./alpha_over_a.elf < ../probe_input.bin > alpha_over.p5.out 2> alpha_over.p5.err; echo $? > alpha_over.p5.exit
chmod u+x atan2_oct_a.elf atan2_oct_b.elf
timeout 4 env -i ./atan2_oct_a.elf < ../probe_input.bin > atan2_oct.p1.out 2> atan2_oct.p1.err; echo $? > atan2_oct.p1.exit
timeout 4 env -i ./atan2_oct_b.elf < ../probe_input.bin > atan2_oct.p2.out 2> atan2_oct.p2.err; echo $? > atan2_oct.p2.exit
timeout 4 env -i ./atan2_oct_a.elf < ../probe_input.bin > atan2_oct.p3.out 2> atan2_oct.p3.err; echo $? > atan2_oct.p3.exit
timeout 4 env -i ./atan2_oct_b.elf < ../probe_input.bin > atan2_oct.p4.out 2> atan2_oct.p4.err; echo $? > atan2_oct.p4.exit
timeout 4 env -i ./atan2_oct_a.elf < ../probe_input.bin > atan2_oct.p5.out 2> atan2_oct.p5.err; echo $? > atan2_oct.p5.exit
chmod u+x bit_spread_a.elf bit_spread_b.elf
timeout 4 env -i ./bit_spread_a.elf < ../probe_input.bin > bit_spread.p1.out 2> bit_spread.p1.err; echo $? > bit_spread.p1.exit
timeout 4 env -i ./bit_spread_b.elf < ../probe_input.bin > bit_spread.p2.out 2> bit_spread.p2.err; echo $? > bit_spread.p2.exit
timeout 4 env -i ./bit_spread_a.elf < ../probe_input.bin > bit_spread.p3.out 2> bit_spread.p3.err; echo $? > bit_spread.p3.exit
timeout 4 env -i ./bit_spread_b.elf < ../probe_input.bin > bit_spread.p4.out 2> bit_spread.p4.err; echo $? > bit_spread.p4.exit
timeout 4 env -i ./bit_spread_a.elf < ../probe_input.bin > bit_spread.p5.out 2> bit_spread.p5.err; echo $? > bit_spread.p5.exit
chmod u+x box_vol_u8_a.elf box_vol_u8_b.elf
timeout 4 env -i ./box_vol_u8_a.elf < ../probe_input.bin > box_vol_u8.p1.out 2> box_vol_u8.p1.err; echo $? > box_vol_u8.p1.exit
timeout 4 env -i ./box_vol_u8_b.elf < ../probe_input.bin > box_vol_u8.p2.out 2> box_vol_u8.p2.err; echo $? > box_vol_u8.p2.exit
timeout 4 env -i ./box_vol_u8_a.elf < ../probe_input.bin > box_vol_u8.p3.out 2> box_vol_u8.p3.err; echo $? > box_vol_u8.p3.exit
timeout 4 env -i ./box_vol_u8_b.elf < ../probe_input.bin > box_vol_u8.p4.out 2> box_vol_u8.p4.err; echo $? > box_vol_u8.p4.exit
timeout 4 env -i ./box_vol_u8_a.elf < ../probe_input.bin > box_vol_u8.p5.out 2> box_vol_u8.p5.err; echo $? > box_vol_u8.p5.exit
chmod u+x chebyshev3_a.elf chebyshev3_b.elf
timeout 4 env -i ./chebyshev3_a.elf < ../probe_input.bin > chebyshev3.p1.out 2> chebyshev3.p1.err; echo $? > chebyshev3.p1.exit
timeout 4 env -i ./chebyshev3_b.elf < ../probe_input.bin > chebyshev3.p2.out 2> chebyshev3.p2.err; echo $? > chebyshev3.p2.exit
timeout 4 env -i ./chebyshev3_a.elf < ../probe_input.bin > chebyshev3.p3.out 2> chebyshev3.p3.err; echo $? > chebyshev3.p3.exit
timeout 4 env -i ./chebyshev3_b.elf < ../probe_input.bin > chebyshev3.p4.out 2> chebyshev3.p4.err; echo $? > chebyshev3.p4.exit
timeout 4 env -i ./chebyshev3_a.elf < ../probe_input.bin > chebyshev3.p5.out 2> chebyshev3.p5.err; echo $? > chebyshev3.p5.exit
chmod u+x crc16_step_a.elf crc16_step_b.elf
timeout 4 env -i ./crc16_step_a.elf < ../probe_input.bin > crc16_step.p1.out 2> crc16_step.p1.err; echo $? > crc16_step.p1.exit
timeout 4 env -i ./crc16_step_b.elf < ../probe_input.bin > crc16_step.p2.out 2> crc16_step.p2.err; echo $? > crc16_step.p2.exit
timeout 4 env -i ./crc16_step_a.elf < ../probe_input.bin > crc16_step.p3.out 2> crc16_step.p3.err; echo $? > crc16_step.p3.exit
timeout 4 env -i ./crc16_step_b.elf < ../probe_input.bin > crc16_step.p4.out 2> crc16_step.p4.err; echo $? > crc16_step.p4.exit
timeout 4 env -i ./crc16_step_a.elf < ../probe_input.bin > crc16_step.p5.out 2> crc16_step.p5.err; echo $? > crc16_step.p5.exit
chmod u+x fog_atten_a.elf fog_atten_b.elf
timeout 4 env -i ./fog_atten_a.elf < ../probe_input.bin > fog_atten.p1.out 2> fog_atten.p1.err; echo $? > fog_atten.p1.exit
timeout 4 env -i ./fog_atten_b.elf < ../probe_input.bin > fog_atten.p2.out 2> fog_atten.p2.err; echo $? > fog_atten.p2.exit
timeout 4 env -i ./fog_atten_a.elf < ../probe_input.bin > fog_atten.p3.out 2> fog_atten.p3.err; echo $? > fog_atten.p3.exit
timeout 4 env -i ./fog_atten_b.elf < ../probe_input.bin > fog_atten.p4.out 2> fog_atten.p4.err; echo $? > fog_atten.p4.exit
timeout 4 env -i ./fog_atten_a.elf < ../probe_input.bin > fog_atten.p5.out 2> fog_atten.p5.err; echo $? > fog_atten.p5.exit
chmod u+x gcd_pair_a.elf gcd_pair_b.elf
timeout 4 env -i ./gcd_pair_a.elf < ../probe_input.bin > gcd_pair.p1.out 2> gcd_pair.p1.err; echo $? > gcd_pair.p1.exit
timeout 4 env -i ./gcd_pair_b.elf < ../probe_input.bin > gcd_pair.p2.out 2> gcd_pair.p2.err; echo $? > gcd_pair.p2.exit
timeout 4 env -i ./gcd_pair_a.elf < ../probe_input.bin > gcd_pair.p3.out 2> gcd_pair.p3.err; echo $? > gcd_pair.p3.exit
timeout 4 env -i ./gcd_pair_b.elf < ../probe_input.bin > gcd_pair.p4.out 2> gcd_pair.p4.err; echo $? > gcd_pair.p4.exit
timeout 4 env -i ./gcd_pair_a.elf < ../probe_input.bin > gcd_pair.p5.out 2> gcd_pair.p5.err; echo $? > gcd_pair.p5.exit
chmod u+x hsv_v_est_a.elf hsv_v_est_b.elf
timeout 4 env -i ./hsv_v_est_a.elf < ../probe_input.bin > hsv_v_est.p1.out 2> hsv_v_est.p1.err; echo $? > hsv_v_est.p1.exit
timeout 4 env -i ./hsv_v_est_b.elf < ../probe_input.bin > hsv_v_est.p2.out 2> hsv_v_est.p2.err; echo $? > hsv_v_est.p2.exit
timeout 4 env -i ./hsv_v_est_a.elf < ../probe_input.bin > hsv_v_est.p3.out 2> hsv_v_est.p3.err; echo $? > hsv_v_est.p3.exit
timeout 4 env -i ./hsv_v_est_b.elf < ../probe_input.bin > hsv_v_est.p4.out 2> hsv_v_est.p4.err; echo $? > hsv_v_est.p4.exit
timeout 4 env -i ./hsv_v_est_a.elf < ../probe_input.bin > hsv_v_est.p5.out 2> hsv_v_est.p5.err; echo $? > hsv_v_est.p5.exit
chmod u+x icbrt_u16_a.elf icbrt_u16_b.elf
timeout 4 env -i ./icbrt_u16_a.elf < ../probe_input.bin > icbrt_u16.p1.out 2> icbrt_u16.p1.err; echo $? > icbrt_u16.p1.exit
timeout 4 env -i ./icbrt_u16_b.elf < ../probe_input.bin > icbrt_u16.p2.out 2> icbrt_u16.p2.err; echo $? > icbrt_u16.p2.exit
timeout 4 env -i ./icbrt_u16_a.elf < ../probe_input.bin > icbrt_u16.p3.out 2> icbrt_u16.p3.err; echo $? > icbrt_u16.p3.exit
timeout 4 env -i ./icbrt_u16_b.elf < ../probe_input.bin > icbrt_u16.p4.out 2> icbrt_u16.p4.err; echo $? > icbrt_u16.p4.exit
timeout 4 env -i ./icbrt_u16_a.elf < ../probe_input.bin > icbrt_u16.p5.out 2> icbrt_u16.p5.err; echo $? > icbrt_u16.p5.exit
chmod u+x ilog2_u16_a.elf ilog2_u16_b.elf
timeout 4 env -i ./ilog2_u16_a.elf < ../probe_input.bin > ilog2_u16.p1.out 2> ilog2_u16.p1.err; echo $? > ilog2_u16.p1.exit
timeout 4 env -i ./ilog2_u16_b.elf < ../probe_input.bin > ilog2_u16.p2.out 2> ilog2_u16.p2.err; echo $? > ilog2_u16.p2.exit
timeout 4 env -i ./ilog2_u16_a.elf < ../probe_input.bin > ilog2_u16.p3.out 2> ilog2_u16.p3.err; echo $? > ilog2_u16.p3.exit
timeout 4 env -i ./ilog2_u16_b.elf < ../probe_input.bin > ilog2_u16.p4.out 2> ilog2_u16.p4.err; echo $? > ilog2_u16.p4.exit
timeout 4 env -i ./ilog2_u16_a.elf < ../probe_input.bin > ilog2_u16.p5.out 2> ilog2_u16.p5.err; echo $? > ilog2_u16.p5.exit
chmod u+x lcm_pair_a.elf lcm_pair_b.elf
timeout 4 env -i ./lcm_pair_a.elf < ../probe_input.bin > lcm_pair.p1.out 2> lcm_pair.p1.err; echo $? > lcm_pair.p1.exit
timeout 4 env -i ./lcm_pair_b.elf < ../probe_input.bin > lcm_pair.p2.out 2> lcm_pair.p2.err; echo $? > lcm_pair.p2.exit
timeout 4 env -i ./lcm_pair_a.elf < ../probe_input.bin > lcm_pair.p3.out 2> lcm_pair.p3.err; echo $? > lcm_pair.p3.exit
timeout 4 env -i ./lcm_pair_b.elf < ../probe_input.bin > lcm_pair.p4.out 2> lcm_pair.p4.err; echo $? > lcm_pair.p4.exit
timeout 4 env -i ./lcm_pair_a.elf < ../probe_input.bin > lcm_pair.p5.out 2> lcm_pair.p5.err; echo $? > lcm_pair.p5.exit
chmod u+x lz_mask8_a.elf lz_mask8_b.elf
timeout 4 env -i ./lz_mask8_a.elf < ../probe_input.bin > lz_mask8.p1.out 2> lz_mask8.p1.err; echo $? > lz_mask8.p1.exit
timeout 4 env -i ./lz_mask8_b.elf < ../probe_input.bin > lz_mask8.p2.out 2> lz_mask8.p2.err; echo $? > lz_mask8.p2.exit
timeout 4 env -i ./lz_mask8_a.elf < ../probe_input.bin > lz_mask8.p3.out 2> lz_mask8.p3.err; echo $? > lz_mask8.p3.exit
timeout 4 env -i ./lz_mask8_b.elf < ../probe_input.bin > lz_mask8.p4.out 2> lz_mask8.p4.err; echo $? > lz_mask8.p4.exit
timeout 4 env -i ./lz_mask8_a.elf < ../probe_input.bin > lz_mask8.p5.out 2> lz_mask8.p5.err; echo $? > lz_mask8.p5.exit
chmod u+x manhattan3_a.elf manhattan3_b.elf
timeout 4 env -i ./manhattan3_a.elf < ../probe_input.bin > manhattan3.p1.out 2> manhattan3.p1.err; echo $? > manhattan3.p1.exit
timeout 4 env -i ./manhattan3_b.elf < ../probe_input.bin > manhattan3.p2.out 2> manhattan3.p2.err; echo $? > manhattan3.p2.exit
timeout 4 env -i ./manhattan3_a.elf < ../probe_input.bin > manhattan3.p3.out 2> manhattan3.p3.err; echo $? > manhattan3.p3.exit
timeout 4 env -i ./manhattan3_b.elf < ../probe_input.bin > manhattan3.p4.out 2> manhattan3.p4.err; echo $? > manhattan3.p4.exit
timeout 4 env -i ./manhattan3_a.elf < ../probe_input.bin > manhattan3.p5.out 2> manhattan3.p5.err; echo $? > manhattan3.p5.exit
chmod u+x morton2d_z_a.elf morton2d_z_b.elf
timeout 4 env -i ./morton2d_z_a.elf < ../probe_input.bin > morton2d_z.p1.out 2> morton2d_z.p1.err; echo $? > morton2d_z.p1.exit
timeout 4 env -i ./morton2d_z_b.elf < ../probe_input.bin > morton2d_z.p2.out 2> morton2d_z.p2.err; echo $? > morton2d_z.p2.exit
timeout 4 env -i ./morton2d_z_a.elf < ../probe_input.bin > morton2d_z.p3.out 2> morton2d_z.p3.err; echo $? > morton2d_z.p3.exit
timeout 4 env -i ./morton2d_z_b.elf < ../probe_input.bin > morton2d_z.p4.out 2> morton2d_z.p4.err; echo $? > morton2d_z.p4.exit
timeout 4 env -i ./morton2d_z_a.elf < ../probe_input.bin > morton2d_z.p5.out 2> morton2d_z.p5.err; echo $? > morton2d_z.p5.exit
chmod u+x rgb_invert_a.elf rgb_invert_b.elf
timeout 4 env -i ./rgb_invert_a.elf < ../probe_input.bin > rgb_invert.p1.out 2> rgb_invert.p1.err; echo $? > rgb_invert.p1.exit
timeout 4 env -i ./rgb_invert_b.elf < ../probe_input.bin > rgb_invert.p2.out 2> rgb_invert.p2.err; echo $? > rgb_invert.p2.exit
timeout 4 env -i ./rgb_invert_a.elf < ../probe_input.bin > rgb_invert.p3.out 2> rgb_invert.p3.err; echo $? > rgb_invert.p3.exit
timeout 4 env -i ./rgb_invert_b.elf < ../probe_input.bin > rgb_invert.p4.out 2> rgb_invert.p4.err; echo $? > rgb_invert.p4.exit
timeout 4 env -i ./rgb_invert_a.elf < ../probe_input.bin > rgb_invert.p5.out 2> rgb_invert.p5.err; echo $? > rgb_invert.p5.exit
chmod u+x rle_tag8_a.elf rle_tag8_b.elf
timeout 4 env -i ./rle_tag8_a.elf < ../probe_input.bin > rle_tag8.p1.out 2> rle_tag8.p1.err; echo $? > rle_tag8.p1.exit
timeout 4 env -i ./rle_tag8_b.elf < ../probe_input.bin > rle_tag8.p2.out 2> rle_tag8.p2.err; echo $? > rle_tag8.p2.exit
timeout 4 env -i ./rle_tag8_a.elf < ../probe_input.bin > rle_tag8.p3.out 2> rle_tag8.p3.err; echo $? > rle_tag8.p3.exit
timeout 4 env -i ./rle_tag8_b.elf < ../probe_input.bin > rle_tag8.p4.out 2> rle_tag8.p4.err; echo $? > rle_tag8.p4.exit
timeout 4 env -i ./rle_tag8_a.elf < ../probe_input.bin > rle_tag8.p5.out 2> rle_tag8.p5.err; echo $? > rle_tag8.p5.exit
chmod u+x rotl16_k5_a.elf rotl16_k5_b.elf
timeout 4 env -i ./rotl16_k5_a.elf < ../probe_input.bin > rotl16_k5.p1.out 2> rotl16_k5.p1.err; echo $? > rotl16_k5.p1.exit
timeout 4 env -i ./rotl16_k5_b.elf < ../probe_input.bin > rotl16_k5.p2.out 2> rotl16_k5.p2.err; echo $? > rotl16_k5.p2.exit
timeout 4 env -i ./rotl16_k5_a.elf < ../probe_input.bin > rotl16_k5.p3.out 2> rotl16_k5.p3.err; echo $? > rotl16_k5.p3.exit
timeout 4 env -i ./rotl16_k5_b.elf < ../probe_input.bin > rotl16_k5.p4.out 2> rotl16_k5.p4.err; echo $? > rotl16_k5.p4.exit
timeout 4 env -i ./rotl16_k5_a.elf < ../probe_input.bin > rotl16_k5.p5.out 2> rotl16_k5.p5.err; echo $? > rotl16_k5.p5.exit
chmod u+x srgb_gamma_a.elf srgb_gamma_b.elf
timeout 4 env -i ./srgb_gamma_a.elf < ../probe_input.bin > srgb_gamma.p1.out 2> srgb_gamma.p1.err; echo $? > srgb_gamma.p1.exit
timeout 4 env -i ./srgb_gamma_b.elf < ../probe_input.bin > srgb_gamma.p2.out 2> srgb_gamma.p2.err; echo $? > srgb_gamma.p2.exit
timeout 4 env -i ./srgb_gamma_a.elf < ../probe_input.bin > srgb_gamma.p3.out 2> srgb_gamma.p3.err; echo $? > srgb_gamma.p3.exit
timeout 4 env -i ./srgb_gamma_b.elf < ../probe_input.bin > srgb_gamma.p4.out 2> srgb_gamma.p4.err; echo $? > srgb_gamma.p4.exit
timeout 4 env -i ./srgb_gamma_a.elf < ../probe_input.bin > srgb_gamma.p5.out 2> srgb_gamma.p5.err; echo $? > srgb_gamma.p5.exit
chmod u+x unmorton_x_a.elf unmorton_x_b.elf
timeout 4 env -i ./unmorton_x_a.elf < ../probe_input.bin > unmorton_x.p1.out 2> unmorton_x.p1.err; echo $? > unmorton_x.p1.exit
timeout 4 env -i ./unmorton_x_b.elf < ../probe_input.bin > unmorton_x.p2.out 2> unmorton_x.p2.err; echo $? > unmorton_x.p2.exit
timeout 4 env -i ./unmorton_x_a.elf < ../probe_input.bin > unmorton_x.p3.out 2> unmorton_x.p3.err; echo $? > unmorton_x.p3.exit
timeout 4 env -i ./unmorton_x_b.elf < ../probe_input.bin > unmorton_x.p4.out 2> unmorton_x.p4.err; echo $? > unmorton_x.p4.exit
timeout 4 env -i ./unmorton_x_a.elf < ../probe_input.bin > unmorton_x.p5.out 2> unmorton_x.p5.err; echo $? > unmorton_x.p5.exit
chmod u+x varint_len_a.elf varint_len_b.elf
timeout 4 env -i ./varint_len_a.elf < ../probe_input.bin > varint_len.p1.out 2> varint_len.p1.err; echo $? > varint_len.p1.exit
timeout 4 env -i ./varint_len_b.elf < ../probe_input.bin > varint_len.p2.out 2> varint_len.p2.err; echo $? > varint_len.p2.exit
timeout 4 env -i ./varint_len_a.elf < ../probe_input.bin > varint_len.p3.out 2> varint_len.p3.err; echo $? > varint_len.p3.exit
timeout 4 env -i ./varint_len_b.elf < ../probe_input.bin > varint_len.p4.out 2> varint_len.p4.err; echo $? > varint_len.p4.exit
timeout 4 env -i ./varint_len_a.elf < ../probe_input.bin > varint_len.p5.out 2> varint_len.p5.err; echo $? > varint_len.p5.exit
chmod u+x xorshift16_a.elf xorshift16_b.elf
timeout 4 env -i ./xorshift16_a.elf < ../probe_input.bin > xorshift16.p1.out 2> xorshift16.p1.err; echo $? > xorshift16.p1.exit
timeout 4 env -i ./xorshift16_b.elf < ../probe_input.bin > xorshift16.p2.out 2> xorshift16.p2.err; echo $? > xorshift16.p2.exit
timeout 4 env -i ./xorshift16_a.elf < ../probe_input.bin > xorshift16.p3.out 2> xorshift16.p3.err; echo $? > xorshift16.p3.exit
timeout 4 env -i ./xorshift16_b.elf < ../probe_input.bin > xorshift16.p4.out 2> xorshift16.p4.err; echo $? > xorshift16.p4.exit
timeout 4 env -i ./xorshift16_a.elf < ../probe_input.bin > xorshift16.p5.out 2> xorshift16.p5.err; echo $? > xorshift16.p5.exit
chmod u+x atbash_a.elf atbash_b.elf
timeout 4 env -i ./atbash_a.elf < ../probe_input.bin > atbash.p1.out 2> atbash.p1.err; echo $? > atbash.p1.exit
timeout 4 env -i ./atbash_b.elf < ../probe_input.bin > atbash.p2.out 2> atbash.p2.err; echo $? > atbash.p2.exit
timeout 4 env -i ./atbash_a.elf < ../probe_input.bin > atbash.p3.out 2> atbash.p3.err; echo $? > atbash.p3.exit
timeout 4 env -i ./atbash_b.elf < ../probe_input.bin > atbash.p4.out 2> atbash.p4.err; echo $? > atbash.p4.exit
timeout 4 env -i ./atbash_a.elf < ../probe_input.bin > atbash.p5.out 2> atbash.p5.err; echo $? > atbash.p5.exit
chmod u+x b64_char_a.elf b64_char_b.elf
timeout 4 env -i ./b64_char_a.elf < ../probe_input.bin > b64_char.p1.out 2> b64_char.p1.err; echo $? > b64_char.p1.exit
timeout 4 env -i ./b64_char_b.elf < ../probe_input.bin > b64_char.p2.out 2> b64_char.p2.err; echo $? > b64_char.p2.exit
timeout 4 env -i ./b64_char_a.elf < ../probe_input.bin > b64_char.p3.out 2> b64_char.p3.err; echo $? > b64_char.p3.exit
timeout 4 env -i ./b64_char_b.elf < ../probe_input.bin > b64_char.p4.out 2> b64_char.p4.err; echo $? > b64_char.p4.exit
timeout 4 env -i ./b64_char_a.elf < ../probe_input.bin > b64_char.p5.out 2> b64_char.p5.err; echo $? > b64_char.p5.exit
chmod u+x bcd_dec_a.elf bcd_dec_b.elf
timeout 4 env -i ./bcd_dec_a.elf < ../probe_input.bin > bcd_dec.p1.out 2> bcd_dec.p1.err; echo $? > bcd_dec.p1.exit
timeout 4 env -i ./bcd_dec_b.elf < ../probe_input.bin > bcd_dec.p2.out 2> bcd_dec.p2.err; echo $? > bcd_dec.p2.exit
timeout 4 env -i ./bcd_dec_a.elf < ../probe_input.bin > bcd_dec.p3.out 2> bcd_dec.p3.err; echo $? > bcd_dec.p3.exit
timeout 4 env -i ./bcd_dec_b.elf < ../probe_input.bin > bcd_dec.p4.out 2> bcd_dec.p4.err; echo $? > bcd_dec.p4.exit
timeout 4 env -i ./bcd_dec_a.elf < ../probe_input.bin > bcd_dec.p5.out 2> bcd_dec.p5.err; echo $? > bcd_dec.p5.exit
chmod u+x bit_len_a.elf bit_len_b.elf
timeout 4 env -i ./bit_len_a.elf < ../probe_input.bin > bit_len.p1.out 2> bit_len.p1.err; echo $? > bit_len.p1.exit
timeout 4 env -i ./bit_len_b.elf < ../probe_input.bin > bit_len.p2.out 2> bit_len.p2.err; echo $? > bit_len.p2.exit
timeout 4 env -i ./bit_len_a.elf < ../probe_input.bin > bit_len.p3.out 2> bit_len.p3.err; echo $? > bit_len.p3.exit
timeout 4 env -i ./bit_len_b.elf < ../probe_input.bin > bit_len.p4.out 2> bit_len.p4.err; echo $? > bit_len.p4.exit
timeout 4 env -i ./bit_len_a.elf < ../probe_input.bin > bit_len.p5.out 2> bit_len.p5.err; echo $? > bit_len.p5.exit
chmod u+x caesar3_a.elf caesar3_b.elf
timeout 4 env -i ./caesar3_a.elf < ../probe_input.bin > caesar3.p1.out 2> caesar3.p1.err; echo $? > caesar3.p1.exit
timeout 4 env -i ./caesar3_b.elf < ../probe_input.bin > caesar3.p2.out 2> caesar3.p2.err; echo $? > caesar3.p2.exit
timeout 4 env -i ./caesar3_a.elf < ../probe_input.bin > caesar3.p3.out 2> caesar3.p3.err; echo $? > caesar3.p3.exit
timeout 4 env -i ./caesar3_b.elf < ../probe_input.bin > caesar3.p4.out 2> caesar3.p4.err; echo $? > caesar3.p4.exit
timeout 4 env -i ./caesar3_a.elf < ../probe_input.bin > caesar3.p5.out 2> caesar3.p5.err; echo $? > caesar3.p5.exit
chmod u+x ctz8_a.elf ctz8_b.elf
timeout 4 env -i ./ctz8_a.elf < ../probe_input.bin > ctz8.p1.out 2> ctz8.p1.err; echo $? > ctz8.p1.exit
timeout 4 env -i ./ctz8_b.elf < ../probe_input.bin > ctz8.p2.out 2> ctz8.p2.err; echo $? > ctz8.p2.exit
timeout 4 env -i ./ctz8_a.elf < ../probe_input.bin > ctz8.p3.out 2> ctz8.p3.err; echo $? > ctz8.p3.exit
timeout 4 env -i ./ctz8_b.elf < ../probe_input.bin > ctz8.p4.out 2> ctz8.p4.err; echo $? > ctz8.p4.exit
timeout 4 env -i ./ctz8_a.elf < ../probe_input.bin > ctz8.p5.out 2> ctz8.p5.err; echo $? > ctz8.p5.exit
chmod u+x digit_sum_a.elf digit_sum_b.elf
timeout 4 env -i ./digit_sum_a.elf < ../probe_input.bin > digit_sum.p1.out 2> digit_sum.p1.err; echo $? > digit_sum.p1.exit
timeout 4 env -i ./digit_sum_b.elf < ../probe_input.bin > digit_sum.p2.out 2> digit_sum.p2.err; echo $? > digit_sum.p2.exit
timeout 4 env -i ./digit_sum_a.elf < ../probe_input.bin > digit_sum.p3.out 2> digit_sum.p3.err; echo $? > digit_sum.p3.exit
timeout 4 env -i ./digit_sum_b.elf < ../probe_input.bin > digit_sum.p4.out 2> digit_sum.p4.err; echo $? > digit_sum.p4.exit
timeout 4 env -i ./digit_sum_a.elf < ../probe_input.bin > digit_sum.p5.out 2> digit_sum.p5.err; echo $? > digit_sum.p5.exit
chmod u+x digit_val_a.elf digit_val_b.elf
timeout 4 env -i ./digit_val_a.elf < ../probe_input.bin > digit_val.p1.out 2> digit_val.p1.err; echo $? > digit_val.p1.exit
timeout 4 env -i ./digit_val_b.elf < ../probe_input.bin > digit_val.p2.out 2> digit_val.p2.err; echo $? > digit_val.p2.exit
timeout 4 env -i ./digit_val_a.elf < ../probe_input.bin > digit_val.p3.out 2> digit_val.p3.err; echo $? > digit_val.p3.exit
timeout 4 env -i ./digit_val_b.elf < ../probe_input.bin > digit_val.p4.out 2> digit_val.p4.err; echo $? > digit_val.p4.exit
timeout 4 env -i ./digit_val_a.elf < ../probe_input.bin > digit_val.p5.out 2> digit_val.p5.err; echo $? > digit_val.p5.exit
chmod u+x inv_mod256_a.elf inv_mod256_b.elf
timeout 4 env -i ./inv_mod256_a.elf < ../probe_input.bin > inv_mod256.p1.out 2> inv_mod256.p1.err; echo $? > inv_mod256.p1.exit
timeout 4 env -i ./inv_mod256_b.elf < ../probe_input.bin > inv_mod256.p2.out 2> inv_mod256.p2.err; echo $? > inv_mod256.p2.exit
timeout 4 env -i ./inv_mod256_a.elf < ../probe_input.bin > inv_mod256.p3.out 2> inv_mod256.p3.err; echo $? > inv_mod256.p3.exit
timeout 4 env -i ./inv_mod256_b.elf < ../probe_input.bin > inv_mod256.p4.out 2> inv_mod256.p4.err; echo $? > inv_mod256.p4.exit
timeout 4 env -i ./inv_mod256_a.elf < ../probe_input.bin > inv_mod256.p5.out 2> inv_mod256.p5.err; echo $? > inv_mod256.p5.exit
chmod u+x is_hex_a.elf is_hex_b.elf
timeout 4 env -i ./is_hex_a.elf < ../probe_input.bin > is_hex.p1.out 2> is_hex.p1.err; echo $? > is_hex.p1.exit
timeout 4 env -i ./is_hex_b.elf < ../probe_input.bin > is_hex.p2.out 2> is_hex.p2.err; echo $? > is_hex.p2.exit
timeout 4 env -i ./is_hex_a.elf < ../probe_input.bin > is_hex.p3.out 2> is_hex.p3.err; echo $? > is_hex.p3.exit
timeout 4 env -i ./is_hex_b.elf < ../probe_input.bin > is_hex.p4.out 2> is_hex.p4.err; echo $? > is_hex.p4.exit
timeout 4 env -i ./is_hex_a.elf < ../probe_input.bin > is_hex.p5.out 2> is_hex.p5.err; echo $? > is_hex.p5.exit
chmod u+x is_prime_a.elf is_prime_b.elf
timeout 4 env -i ./is_prime_a.elf < ../probe_input.bin > is_prime.p1.out 2> is_prime.p1.err; echo $? > is_prime.p1.exit
timeout 4 env -i ./is_prime_b.elf < ../probe_input.bin > is_prime.p2.out 2> is_prime.p2.err; echo $? > is_prime.p2.exit
timeout 4 env -i ./is_prime_a.elf < ../probe_input.bin > is_prime.p3.out 2> is_prime.p3.err; echo $? > is_prime.p3.exit
timeout 4 env -i ./is_prime_b.elf < ../probe_input.bin > is_prime.p4.out 2> is_prime.p4.err; echo $? > is_prime.p4.exit
timeout 4 env -i ./is_prime_a.elf < ../probe_input.bin > is_prime.p5.out 2> is_prime.p5.err; echo $? > is_prime.p5.exit
chmod u+x is_upper_a.elf is_upper_b.elf
timeout 4 env -i ./is_upper_a.elf < ../probe_input.bin > is_upper.p1.out 2> is_upper.p1.err; echo $? > is_upper.p1.exit
timeout 4 env -i ./is_upper_b.elf < ../probe_input.bin > is_upper.p2.out 2> is_upper.p2.err; echo $? > is_upper.p2.exit
timeout 4 env -i ./is_upper_a.elf < ../probe_input.bin > is_upper.p3.out 2> is_upper.p3.err; echo $? > is_upper.p3.exit
timeout 4 env -i ./is_upper_b.elf < ../probe_input.bin > is_upper.p4.out 2> is_upper.p4.err; echo $? > is_upper.p4.exit
timeout 4 env -i ./is_upper_a.elf < ../probe_input.bin > is_upper.p5.out 2> is_upper.p5.err; echo $? > is_upper.p5.exit
chmod u+x is_vowel_a.elf is_vowel_b.elf
timeout 4 env -i ./is_vowel_a.elf < ../probe_input.bin > is_vowel.p1.out 2> is_vowel.p1.err; echo $? > is_vowel.p1.exit
timeout 4 env -i ./is_vowel_b.elf < ../probe_input.bin > is_vowel.p2.out 2> is_vowel.p2.err; echo $? > is_vowel.p2.exit
timeout 4 env -i ./is_vowel_a.elf < ../probe_input.bin > is_vowel.p3.out 2> is_vowel.p3.err; echo $? > is_vowel.p3.exit
timeout 4 env -i ./is_vowel_b.elf < ../probe_input.bin > is_vowel.p4.out 2> is_vowel.p4.err; echo $? > is_vowel.p4.exit
timeout 4 env -i ./is_vowel_a.elf < ../probe_input.bin > is_vowel.p5.out 2> is_vowel.p5.err; echo $? > is_vowel.p5.exit
chmod u+x lowbit_a.elf lowbit_b.elf
timeout 4 env -i ./lowbit_a.elf < ../probe_input.bin > lowbit.p1.out 2> lowbit.p1.err; echo $? > lowbit.p1.exit
timeout 4 env -i ./lowbit_b.elf < ../probe_input.bin > lowbit.p2.out 2> lowbit.p2.err; echo $? > lowbit.p2.exit
timeout 4 env -i ./lowbit_a.elf < ../probe_input.bin > lowbit.p3.out 2> lowbit.p3.err; echo $? > lowbit.p3.exit
timeout 4 env -i ./lowbit_b.elf < ../probe_input.bin > lowbit.p4.out 2> lowbit.p4.err; echo $? > lowbit.p4.exit
timeout 4 env -i ./lowbit_a.elf < ../probe_input.bin > lowbit.p5.out 2> lowbit.p5.err; echo $? > lowbit.p5.exit
chmod u+x next_pow2_a.elf next_pow2_b.elf
timeout 4 env -i ./next_pow2_a.elf < ../probe_input.bin > next_pow2.p1.out 2> next_pow2.p1.err; echo $? > next_pow2.p1.exit
timeout 4 env -i ./next_pow2_b.elf < ../probe_input.bin > next_pow2.p2.out 2> next_pow2.p2.err; echo $? > next_pow2.p2.exit
timeout 4 env -i ./next_pow2_a.elf < ../probe_input.bin > next_pow2.p3.out 2> next_pow2.p3.err; echo $? > next_pow2.p3.exit
timeout 4 env -i ./next_pow2_b.elf < ../probe_input.bin > next_pow2.p4.out 2> next_pow2.p4.err; echo $? > next_pow2.p4.exit
timeout 4 env -i ./next_pow2_a.elf < ../probe_input.bin > next_pow2.p5.out 2> next_pow2.p5.err; echo $? > next_pow2.p5.exit
chmod u+x phone_key_a.elf phone_key_b.elf
timeout 4 env -i ./phone_key_a.elf < ../probe_input.bin > phone_key.p1.out 2> phone_key.p1.err; echo $? > phone_key.p1.exit
timeout 4 env -i ./phone_key_b.elf < ../probe_input.bin > phone_key.p2.out 2> phone_key.p2.err; echo $? > phone_key.p2.exit
timeout 4 env -i ./phone_key_a.elf < ../probe_input.bin > phone_key.p3.out 2> phone_key.p3.err; echo $? > phone_key.p3.exit
timeout 4 env -i ./phone_key_b.elf < ../probe_input.bin > phone_key.p4.out 2> phone_key.p4.err; echo $? > phone_key.p4.exit
timeout 4 env -i ./phone_key_a.elf < ../probe_input.bin > phone_key.p5.out 2> phone_key.p5.err; echo $? > phone_key.p5.exit
chmod u+x swap_case_a.elf swap_case_b.elf
timeout 4 env -i ./swap_case_a.elf < ../probe_input.bin > swap_case.p1.out 2> swap_case.p1.err; echo $? > swap_case.p1.exit
timeout 4 env -i ./swap_case_b.elf < ../probe_input.bin > swap_case.p2.out 2> swap_case.p2.err; echo $? > swap_case.p2.exit
timeout 4 env -i ./swap_case_a.elf < ../probe_input.bin > swap_case.p3.out 2> swap_case.p3.err; echo $? > swap_case.p3.exit
timeout 4 env -i ./swap_case_b.elf < ../probe_input.bin > swap_case.p4.out 2> swap_case.p4.err; echo $? > swap_case.p4.exit
timeout 4 env -i ./swap_case_a.elf < ../probe_input.bin > swap_case.p5.out 2> swap_case.p5.err; echo $? > swap_case.p5.exit
