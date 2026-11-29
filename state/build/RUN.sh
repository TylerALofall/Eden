# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x abs_diff128_a.elf abs_diff128_b.elf
timeout 4 env -i ./abs_diff128_a.elf < ../probe_input.bin > abs_diff128.p1.out 2> abs_diff128.p1.err; echo $? > abs_diff128.p1.exit
timeout 4 env -i ./abs_diff128_b.elf < ../probe_input.bin > abs_diff128.p2.out 2> abs_diff128.p2.err; echo $? > abs_diff128.p2.exit
timeout 4 env -i ./abs_diff128_a.elf < ../probe_input.bin > abs_diff128.p3.out 2> abs_diff128.p3.err; echo $? > abs_diff128.p3.exit
timeout 4 env -i ./abs_diff128_b.elf < ../probe_input.bin > abs_diff128.p4.out 2> abs_diff128.p4.err; echo $? > abs_diff128.p4.exit
timeout 4 env -i ./abs_diff128_a.elf < ../probe_input.bin > abs_diff128.p5.out 2> abs_diff128.p5.err; echo $? > abs_diff128.p5.exit
chmod u+x base32_c_a.elf base32_c_b.elf
timeout 4 env -i ./base32_c_a.elf < ../probe_input.bin > base32_c.p1.out 2> base32_c.p1.err; echo $? > base32_c.p1.exit
timeout 4 env -i ./base32_c_b.elf < ../probe_input.bin > base32_c.p2.out 2> base32_c.p2.err; echo $? > base32_c.p2.exit
timeout 4 env -i ./base32_c_a.elf < ../probe_input.bin > base32_c.p3.out 2> base32_c.p3.err; echo $? > base32_c.p3.exit
timeout 4 env -i ./base32_c_b.elf < ../probe_input.bin > base32_c.p4.out 2> base32_c.p4.err; echo $? > base32_c.p4.exit
timeout 4 env -i ./base32_c_a.elf < ../probe_input.bin > base32_c.p5.out 2> base32_c.p5.err; echo $? > base32_c.p5.exit
chmod u+x bayer8_step_a.elf bayer8_step_b.elf
timeout 4 env -i ./bayer8_step_a.elf < ../probe_input.bin > bayer8_step.p1.out 2> bayer8_step.p1.err; echo $? > bayer8_step.p1.exit
timeout 4 env -i ./bayer8_step_b.elf < ../probe_input.bin > bayer8_step.p2.out 2> bayer8_step.p2.err; echo $? > bayer8_step.p2.exit
timeout 4 env -i ./bayer8_step_a.elf < ../probe_input.bin > bayer8_step.p3.out 2> bayer8_step.p3.err; echo $? > bayer8_step.p3.exit
timeout 4 env -i ./bayer8_step_b.elf < ../probe_input.bin > bayer8_step.p4.out 2> bayer8_step.p4.err; echo $? > bayer8_step.p4.exit
timeout 4 env -i ./bayer8_step_a.elf < ../probe_input.bin > bayer8_step.p5.out 2> bayer8_step.p5.err; echo $? > bayer8_step.p5.exit
chmod u+x box_blur3_a.elf box_blur3_b.elf
timeout 4 env -i ./box_blur3_a.elf < ../probe_input.bin > box_blur3.p1.out 2> box_blur3.p1.err; echo $? > box_blur3.p1.exit
timeout 4 env -i ./box_blur3_b.elf < ../probe_input.bin > box_blur3.p2.out 2> box_blur3.p2.err; echo $? > box_blur3.p2.exit
timeout 4 env -i ./box_blur3_a.elf < ../probe_input.bin > box_blur3.p3.out 2> box_blur3.p3.err; echo $? > box_blur3.p3.exit
timeout 4 env -i ./box_blur3_b.elf < ../probe_input.bin > box_blur3.p4.out 2> box_blur3.p4.err; echo $? > box_blur3.p4.exit
timeout 4 env -i ./box_blur3_a.elf < ../probe_input.bin > box_blur3.p5.out 2> box_blur3.p5.err; echo $? > box_blur3.p5.exit
chmod u+x crc4_itu_a.elf crc4_itu_b.elf
timeout 4 env -i ./crc4_itu_a.elf < ../probe_input.bin > crc4_itu.p1.out 2> crc4_itu.p1.err; echo $? > crc4_itu.p1.exit
timeout 4 env -i ./crc4_itu_b.elf < ../probe_input.bin > crc4_itu.p2.out 2> crc4_itu.p2.err; echo $? > crc4_itu.p2.exit
timeout 4 env -i ./crc4_itu_a.elf < ../probe_input.bin > crc4_itu.p3.out 2> crc4_itu.p3.err; echo $? > crc4_itu.p3.exit
timeout 4 env -i ./crc4_itu_b.elf < ../probe_input.bin > crc4_itu.p4.out 2> crc4_itu.p4.err; echo $? > crc4_itu.p4.exit
timeout 4 env -i ./crc4_itu_a.elf < ../probe_input.bin > crc4_itu.p5.out 2> crc4_itu.p5.err; echo $? > crc4_itu.p5.exit
chmod u+x div_cnt_u8_a.elf div_cnt_u8_b.elf
timeout 4 env -i ./div_cnt_u8_a.elf < ../probe_input.bin > div_cnt_u8.p1.out 2> div_cnt_u8.p1.err; echo $? > div_cnt_u8.p1.exit
timeout 4 env -i ./div_cnt_u8_b.elf < ../probe_input.bin > div_cnt_u8.p2.out 2> div_cnt_u8.p2.err; echo $? > div_cnt_u8.p2.exit
timeout 4 env -i ./div_cnt_u8_a.elf < ../probe_input.bin > div_cnt_u8.p3.out 2> div_cnt_u8.p3.err; echo $? > div_cnt_u8.p3.exit
timeout 4 env -i ./div_cnt_u8_b.elf < ../probe_input.bin > div_cnt_u8.p4.out 2> div_cnt_u8.p4.err; echo $? > div_cnt_u8.p4.exit
timeout 4 env -i ./div_cnt_u8_a.elf < ../probe_input.bin > div_cnt_u8.p5.out 2> div_cnt_u8.p5.err; echo $? > div_cnt_u8.p5.exit
chmod u+x fletcher8_a.elf fletcher8_b.elf
timeout 4 env -i ./fletcher8_a.elf < ../probe_input.bin > fletcher8.p1.out 2> fletcher8.p1.err; echo $? > fletcher8.p1.exit
timeout 4 env -i ./fletcher8_b.elf < ../probe_input.bin > fletcher8.p2.out 2> fletcher8.p2.err; echo $? > fletcher8.p2.exit
timeout 4 env -i ./fletcher8_a.elf < ../probe_input.bin > fletcher8.p3.out 2> fletcher8.p3.err; echo $? > fletcher8.p3.exit
timeout 4 env -i ./fletcher8_b.elf < ../probe_input.bin > fletcher8.p4.out 2> fletcher8.p4.err; echo $? > fletcher8.p4.exit
timeout 4 env -i ./fletcher8_a.elf < ../probe_input.bin > fletcher8.p5.out 2> fletcher8.p5.err; echo $? > fletcher8.p5.exit
chmod u+x gauss_blur3_a.elf gauss_blur3_b.elf
timeout 4 env -i ./gauss_blur3_a.elf < ../probe_input.bin > gauss_blur3.p1.out 2> gauss_blur3.p1.err; echo $? > gauss_blur3.p1.exit
timeout 4 env -i ./gauss_blur3_b.elf < ../probe_input.bin > gauss_blur3.p2.out 2> gauss_blur3.p2.err; echo $? > gauss_blur3.p2.exit
timeout 4 env -i ./gauss_blur3_a.elf < ../probe_input.bin > gauss_blur3.p3.out 2> gauss_blur3.p3.err; echo $? > gauss_blur3.p3.exit
timeout 4 env -i ./gauss_blur3_b.elf < ../probe_input.bin > gauss_blur3.p4.out 2> gauss_blur3.p4.err; echo $? > gauss_blur3.p4.exit
timeout 4 env -i ./gauss_blur3_a.elf < ../probe_input.bin > gauss_blur3.p5.out 2> gauss_blur3.p5.err; echo $? > gauss_blur3.p5.exit
chmod u+x hamming74_a.elf hamming74_b.elf
timeout 4 env -i ./hamming74_a.elf < ../probe_input.bin > hamming74.p1.out 2> hamming74.p1.err; echo $? > hamming74.p1.exit
timeout 4 env -i ./hamming74_b.elf < ../probe_input.bin > hamming74.p2.out 2> hamming74.p2.err; echo $? > hamming74.p2.exit
timeout 4 env -i ./hamming74_a.elf < ../probe_input.bin > hamming74.p3.out 2> hamming74.p3.err; echo $? > hamming74.p3.exit
timeout 4 env -i ./hamming74_b.elf < ../probe_input.bin > hamming74.p4.out 2> hamming74.p4.err; echo $? > hamming74.p4.exit
timeout 4 env -i ./hamming74_a.elf < ../probe_input.bin > hamming74.p5.out 2> hamming74.p5.err; echo $? > hamming74.p5.exit
chmod u+x hex_nibble_a.elf hex_nibble_b.elf
timeout 4 env -i ./hex_nibble_a.elf < ../probe_input.bin > hex_nibble.p1.out 2> hex_nibble.p1.err; echo $? > hex_nibble.p1.exit
timeout 4 env -i ./hex_nibble_b.elf < ../probe_input.bin > hex_nibble.p2.out 2> hex_nibble.p2.err; echo $? > hex_nibble.p2.exit
timeout 4 env -i ./hex_nibble_a.elf < ../probe_input.bin > hex_nibble.p3.out 2> hex_nibble.p3.err; echo $? > hex_nibble.p3.exit
timeout 4 env -i ./hex_nibble_b.elf < ../probe_input.bin > hex_nibble.p4.out 2> hex_nibble.p4.err; echo $? > hex_nibble.p4.exit
timeout 4 env -i ./hex_nibble_a.elf < ../probe_input.bin > hex_nibble.p5.out 2> hex_nibble.p5.err; echo $? > hex_nibble.p5.exit
chmod u+x hex_num_a.elf hex_num_b.elf
timeout 4 env -i ./hex_num_a.elf < ../probe_input.bin > hex_num.p1.out 2> hex_num.p1.err; echo $? > hex_num.p1.exit
timeout 4 env -i ./hex_num_b.elf < ../probe_input.bin > hex_num.p2.out 2> hex_num.p2.err; echo $? > hex_num.p2.exit
timeout 4 env -i ./hex_num_a.elf < ../probe_input.bin > hex_num.p3.out 2> hex_num.p3.err; echo $? > hex_num.p3.exit
timeout 4 env -i ./hex_num_b.elf < ../probe_input.bin > hex_num.p4.out 2> hex_num.p4.err; echo $? > hex_num.p4.exit
timeout 4 env -i ./hex_num_a.elf < ../probe_input.bin > hex_num.p5.out 2> hex_num.p5.err; echo $? > hex_num.p5.exit
chmod u+x laplacian3_a.elf laplacian3_b.elf
timeout 4 env -i ./laplacian3_a.elf < ../probe_input.bin > laplacian3.p1.out 2> laplacian3.p1.err; echo $? > laplacian3.p1.exit
timeout 4 env -i ./laplacian3_b.elf < ../probe_input.bin > laplacian3.p2.out 2> laplacian3.p2.err; echo $? > laplacian3.p2.exit
timeout 4 env -i ./laplacian3_a.elf < ../probe_input.bin > laplacian3.p3.out 2> laplacian3.p3.err; echo $? > laplacian3.p3.exit
timeout 4 env -i ./laplacian3_b.elf < ../probe_input.bin > laplacian3.p4.out 2> laplacian3.p4.err; echo $? > laplacian3.p4.exit
timeout 4 env -i ./laplacian3_a.elf < ../probe_input.bin > laplacian3.p5.out 2> laplacian3.p5.err; echo $? > laplacian3.p5.exit
chmod u+x lfsr8_gal_a.elf lfsr8_gal_b.elf
timeout 4 env -i ./lfsr8_gal_a.elf < ../probe_input.bin > lfsr8_gal.p1.out 2> lfsr8_gal.p1.err; echo $? > lfsr8_gal.p1.exit
timeout 4 env -i ./lfsr8_gal_b.elf < ../probe_input.bin > lfsr8_gal.p2.out 2> lfsr8_gal.p2.err; echo $? > lfsr8_gal.p2.exit
timeout 4 env -i ./lfsr8_gal_a.elf < ../probe_input.bin > lfsr8_gal.p3.out 2> lfsr8_gal.p3.err; echo $? > lfsr8_gal.p3.exit
timeout 4 env -i ./lfsr8_gal_b.elf < ../probe_input.bin > lfsr8_gal.p4.out 2> lfsr8_gal.p4.err; echo $? > lfsr8_gal.p4.exit
timeout 4 env -i ./lfsr8_gal_a.elf < ../probe_input.bin > lfsr8_gal.p5.out 2> lfsr8_gal.p5.err; echo $? > lfsr8_gal.p5.exit
chmod u+x luhn_step_a.elf luhn_step_b.elf
timeout 4 env -i ./luhn_step_a.elf < ../probe_input.bin > luhn_step.p1.out 2> luhn_step.p1.err; echo $? > luhn_step.p1.exit
timeout 4 env -i ./luhn_step_b.elf < ../probe_input.bin > luhn_step.p2.out 2> luhn_step.p2.err; echo $? > luhn_step.p2.exit
timeout 4 env -i ./luhn_step_a.elf < ../probe_input.bin > luhn_step.p3.out 2> luhn_step.p3.err; echo $? > luhn_step.p3.exit
timeout 4 env -i ./luhn_step_b.elf < ../probe_input.bin > luhn_step.p4.out 2> luhn_step.p4.err; echo $? > luhn_step.p4.exit
timeout 4 env -i ./luhn_step_a.elf < ../probe_input.bin > luhn_step.p5.out 2> luhn_step.p5.err; echo $? > luhn_step.p5.exit
chmod u+x morse_len_a.elf morse_len_b.elf
timeout 4 env -i ./morse_len_a.elf < ../probe_input.bin > morse_len.p1.out 2> morse_len.p1.err; echo $? > morse_len.p1.exit
timeout 4 env -i ./morse_len_b.elf < ../probe_input.bin > morse_len.p2.out 2> morse_len.p2.err; echo $? > morse_len.p2.exit
timeout 4 env -i ./morse_len_a.elf < ../probe_input.bin > morse_len.p3.out 2> morse_len.p3.err; echo $? > morse_len.p3.exit
timeout 4 env -i ./morse_len_b.elf < ../probe_input.bin > morse_len.p4.out 2> morse_len.p4.err; echo $? > morse_len.p4.exit
timeout 4 env -i ./morse_len_a.elf < ../probe_input.bin > morse_len.p5.out 2> morse_len.p5.err; echo $? > morse_len.p5.exit
chmod u+x mult_u8_a.elf mult_u8_b.elf
timeout 4 env -i ./mult_u8_a.elf < ../probe_input.bin > mult_u8.p1.out 2> mult_u8.p1.err; echo $? > mult_u8.p1.exit
timeout 4 env -i ./mult_u8_b.elf < ../probe_input.bin > mult_u8.p2.out 2> mult_u8.p2.err; echo $? > mult_u8.p2.exit
timeout 4 env -i ./mult_u8_a.elf < ../probe_input.bin > mult_u8.p3.out 2> mult_u8.p3.err; echo $? > mult_u8.p3.exit
timeout 4 env -i ./mult_u8_b.elf < ../probe_input.bin > mult_u8.p4.out 2> mult_u8.p4.err; echo $? > mult_u8.p4.exit
timeout 4 env -i ./mult_u8_a.elf < ../probe_input.bin > mult_u8.p5.out 2> mult_u8.p5.err; echo $? > mult_u8.p5.exit
chmod u+x pack_xyz6_a.elf pack_xyz6_b.elf
timeout 4 env -i ./pack_xyz6_a.elf < ../probe_input.bin > pack_xyz6.p1.out 2> pack_xyz6.p1.err; echo $? > pack_xyz6.p1.exit
timeout 4 env -i ./pack_xyz6_b.elf < ../probe_input.bin > pack_xyz6.p2.out 2> pack_xyz6.p2.err; echo $? > pack_xyz6.p2.exit
timeout 4 env -i ./pack_xyz6_a.elf < ../probe_input.bin > pack_xyz6.p3.out 2> pack_xyz6.p3.err; echo $? > pack_xyz6.p3.exit
timeout 4 env -i ./pack_xyz6_b.elf < ../probe_input.bin > pack_xyz6.p4.out 2> pack_xyz6.p4.err; echo $? > pack_xyz6.p4.exit
timeout 4 env -i ./pack_xyz6_a.elf < ../probe_input.bin > pack_xyz6.p5.out 2> pack_xyz6.p5.err; echo $? > pack_xyz6.p5.exit
chmod u+x pearson8_a.elf pearson8_b.elf
timeout 4 env -i ./pearson8_a.elf < ../probe_input.bin > pearson8.p1.out 2> pearson8.p1.err; echo $? > pearson8.p1.exit
timeout 4 env -i ./pearson8_b.elf < ../probe_input.bin > pearson8.p2.out 2> pearson8.p2.err; echo $? > pearson8.p2.exit
timeout 4 env -i ./pearson8_a.elf < ../probe_input.bin > pearson8.p3.out 2> pearson8.p3.err; echo $? > pearson8.p3.exit
timeout 4 env -i ./pearson8_b.elf < ../probe_input.bin > pearson8.p4.out 2> pearson8.p4.err; echo $? > pearson8.p4.exit
timeout 4 env -i ./pearson8_a.elf < ../probe_input.bin > pearson8.p5.out 2> pearson8.p5.err; echo $? > pearson8.p5.exit
chmod u+x pent_num_a.elf pent_num_b.elf
timeout 4 env -i ./pent_num_a.elf < ../probe_input.bin > pent_num.p1.out 2> pent_num.p1.err; echo $? > pent_num.p1.exit
timeout 4 env -i ./pent_num_b.elf < ../probe_input.bin > pent_num.p2.out 2> pent_num.p2.err; echo $? > pent_num.p2.exit
timeout 4 env -i ./pent_num_a.elf < ../probe_input.bin > pent_num.p3.out 2> pent_num.p3.err; echo $? > pent_num.p3.exit
timeout 4 env -i ./pent_num_b.elf < ../probe_input.bin > pent_num.p4.out 2> pent_num.p4.err; echo $? > pent_num.p4.exit
timeout 4 env -i ./pent_num_a.elf < ../probe_input.bin > pent_num.p5.out 2> pent_num.p5.err; echo $? > pent_num.p5.exit
chmod u+x premul_u8_a.elf premul_u8_b.elf
timeout 4 env -i ./premul_u8_a.elf < ../probe_input.bin > premul_u8.p1.out 2> premul_u8.p1.err; echo $? > premul_u8.p1.exit
timeout 4 env -i ./premul_u8_b.elf < ../probe_input.bin > premul_u8.p2.out 2> premul_u8.p2.err; echo $? > premul_u8.p2.exit
timeout 4 env -i ./premul_u8_a.elf < ../probe_input.bin > premul_u8.p3.out 2> premul_u8.p3.err; echo $? > premul_u8.p3.exit
timeout 4 env -i ./premul_u8_b.elf < ../probe_input.bin > premul_u8.p4.out 2> premul_u8.p4.err; echo $? > premul_u8.p4.exit
timeout 4 env -i ./premul_u8_a.elf < ../probe_input.bin > premul_u8.p5.out 2> premul_u8.p5.err; echo $? > premul_u8.p5.exit
chmod u+x rgb332_pack_a.elf rgb332_pack_b.elf
timeout 4 env -i ./rgb332_pack_a.elf < ../probe_input.bin > rgb332_pack.p1.out 2> rgb332_pack.p1.err; echo $? > rgb332_pack.p1.exit
timeout 4 env -i ./rgb332_pack_b.elf < ../probe_input.bin > rgb332_pack.p2.out 2> rgb332_pack.p2.err; echo $? > rgb332_pack.p2.exit
timeout 4 env -i ./rgb332_pack_a.elf < ../probe_input.bin > rgb332_pack.p3.out 2> rgb332_pack.p3.err; echo $? > rgb332_pack.p3.exit
timeout 4 env -i ./rgb332_pack_b.elf < ../probe_input.bin > rgb332_pack.p4.out 2> rgb332_pack.p4.err; echo $? > rgb332_pack.p4.exit
timeout 4 env -i ./rgb332_pack_a.elf < ../probe_input.bin > rgb332_pack.p5.out 2> rgb332_pack.p5.err; echo $? > rgb332_pack.p5.exit
chmod u+x rgb444_pack_a.elf rgb444_pack_b.elf
timeout 4 env -i ./rgb444_pack_a.elf < ../probe_input.bin > rgb444_pack.p1.out 2> rgb444_pack.p1.err; echo $? > rgb444_pack.p1.exit
timeout 4 env -i ./rgb444_pack_b.elf < ../probe_input.bin > rgb444_pack.p2.out 2> rgb444_pack.p2.err; echo $? > rgb444_pack.p2.exit
timeout 4 env -i ./rgb444_pack_a.elf < ../probe_input.bin > rgb444_pack.p3.out 2> rgb444_pack.p3.err; echo $? > rgb444_pack.p3.exit
timeout 4 env -i ./rgb444_pack_b.elf < ../probe_input.bin > rgb444_pack.p4.out 2> rgb444_pack.p4.err; echo $? > rgb444_pack.p4.exit
timeout 4 env -i ./rgb444_pack_a.elf < ../probe_input.bin > rgb444_pack.p5.out 2> rgb444_pack.p5.err; echo $? > rgb444_pack.p5.exit
chmod u+x screen_u8_a.elf screen_u8_b.elf
timeout 4 env -i ./screen_u8_a.elf < ../probe_input.bin > screen_u8.p1.out 2> screen_u8.p1.err; echo $? > screen_u8.p1.exit
timeout 4 env -i ./screen_u8_b.elf < ../probe_input.bin > screen_u8.p2.out 2> screen_u8.p2.err; echo $? > screen_u8.p2.exit
timeout 4 env -i ./screen_u8_a.elf < ../probe_input.bin > screen_u8.p3.out 2> screen_u8.p3.err; echo $? > screen_u8.p3.exit
timeout 4 env -i ./screen_u8_b.elf < ../probe_input.bin > screen_u8.p4.out 2> screen_u8.p4.err; echo $? > screen_u8.p4.exit
timeout 4 env -i ./screen_u8_a.elf < ../probe_input.bin > screen_u8.p5.out 2> screen_u8.p5.err; echo $? > screen_u8.p5.exit
chmod u+x sobel_gx1_a.elf sobel_gx1_b.elf
timeout 4 env -i ./sobel_gx1_a.elf < ../probe_input.bin > sobel_gx1.p1.out 2> sobel_gx1.p1.err; echo $? > sobel_gx1.p1.exit
timeout 4 env -i ./sobel_gx1_b.elf < ../probe_input.bin > sobel_gx1.p2.out 2> sobel_gx1.p2.err; echo $? > sobel_gx1.p2.exit
timeout 4 env -i ./sobel_gx1_a.elf < ../probe_input.bin > sobel_gx1.p3.out 2> sobel_gx1.p3.err; echo $? > sobel_gx1.p3.exit
timeout 4 env -i ./sobel_gx1_b.elf < ../probe_input.bin > sobel_gx1.p4.out 2> sobel_gx1.p4.err; echo $? > sobel_gx1.p4.exit
timeout 4 env -i ./sobel_gx1_a.elf < ../probe_input.bin > sobel_gx1.p5.out 2> sobel_gx1.p5.err; echo $? > sobel_gx1.p5.exit
chmod u+x sq_pyram_a.elf sq_pyram_b.elf
timeout 4 env -i ./sq_pyram_a.elf < ../probe_input.bin > sq_pyram.p1.out 2> sq_pyram.p1.err; echo $? > sq_pyram.p1.exit
timeout 4 env -i ./sq_pyram_b.elf < ../probe_input.bin > sq_pyram.p2.out 2> sq_pyram.p2.err; echo $? > sq_pyram.p2.exit
timeout 4 env -i ./sq_pyram_a.elf < ../probe_input.bin > sq_pyram.p3.out 2> sq_pyram.p3.err; echo $? > sq_pyram.p3.exit
timeout 4 env -i ./sq_pyram_b.elf < ../probe_input.bin > sq_pyram.p4.out 2> sq_pyram.p4.err; echo $? > sq_pyram.p4.exit
timeout 4 env -i ./sq_pyram_a.elf < ../probe_input.bin > sq_pyram.p5.out 2> sq_pyram.p5.err; echo $? > sq_pyram.p5.exit
chmod u+x tetra_num_a.elf tetra_num_b.elf
timeout 4 env -i ./tetra_num_a.elf < ../probe_input.bin > tetra_num.p1.out 2> tetra_num.p1.err; echo $? > tetra_num.p1.exit
timeout 4 env -i ./tetra_num_b.elf < ../probe_input.bin > tetra_num.p2.out 2> tetra_num.p2.err; echo $? > tetra_num.p2.exit
timeout 4 env -i ./tetra_num_a.elf < ../probe_input.bin > tetra_num.p3.out 2> tetra_num.p3.err; echo $? > tetra_num.p3.exit
timeout 4 env -i ./tetra_num_b.elf < ../probe_input.bin > tetra_num.p4.out 2> tetra_num.p4.err; echo $? > tetra_num.p4.exit
timeout 4 env -i ./tetra_num_a.elf < ../probe_input.bin > tetra_num.p5.out 2> tetra_num.p5.err; echo $? > tetra_num.p5.exit
chmod u+x totient_u8_a.elf totient_u8_b.elf
timeout 4 env -i ./totient_u8_a.elf < ../probe_input.bin > totient_u8.p1.out 2> totient_u8.p1.err; echo $? > totient_u8.p1.exit
timeout 4 env -i ./totient_u8_b.elf < ../probe_input.bin > totient_u8.p2.out 2> totient_u8.p2.err; echo $? > totient_u8.p2.exit
timeout 4 env -i ./totient_u8_a.elf < ../probe_input.bin > totient_u8.p3.out 2> totient_u8.p3.err; echo $? > totient_u8.p3.exit
timeout 4 env -i ./totient_u8_b.elf < ../probe_input.bin > totient_u8.p4.out 2> totient_u8.p4.err; echo $? > totient_u8.p4.exit
timeout 4 env -i ./totient_u8_a.elf < ../probe_input.bin > totient_u8.p5.out 2> totient_u8.p5.err; echo $? > totient_u8.p5.exit
chmod u+x tri_num_a.elf tri_num_b.elf
timeout 4 env -i ./tri_num_a.elf < ../probe_input.bin > tri_num.p1.out 2> tri_num.p1.err; echo $? > tri_num.p1.exit
timeout 4 env -i ./tri_num_b.elf < ../probe_input.bin > tri_num.p2.out 2> tri_num.p2.err; echo $? > tri_num.p2.exit
timeout 4 env -i ./tri_num_a.elf < ../probe_input.bin > tri_num.p3.out 2> tri_num.p3.err; echo $? > tri_num.p3.exit
timeout 4 env -i ./tri_num_b.elf < ../probe_input.bin > tri_num.p4.out 2> tri_num.p4.err; echo $? > tri_num.p4.exit
timeout 4 env -i ./tri_num_a.elf < ../probe_input.bin > tri_num.p5.out 2> tri_num.p5.err; echo $? > tri_num.p5.exit
chmod u+x wrap_140_a.elf wrap_140_b.elf
timeout 4 env -i ./wrap_140_a.elf < ../probe_input.bin > wrap_140.p1.out 2> wrap_140.p1.err; echo $? > wrap_140.p1.exit
timeout 4 env -i ./wrap_140_b.elf < ../probe_input.bin > wrap_140.p2.out 2> wrap_140.p2.err; echo $? > wrap_140.p2.exit
timeout 4 env -i ./wrap_140_a.elf < ../probe_input.bin > wrap_140.p3.out 2> wrap_140.p3.err; echo $? > wrap_140.p3.exit
timeout 4 env -i ./wrap_140_b.elf < ../probe_input.bin > wrap_140.p4.out 2> wrap_140.p4.err; echo $? > wrap_140.p4.exit
timeout 4 env -i ./wrap_140_a.elf < ../probe_input.bin > wrap_140.p5.out 2> wrap_140.p5.err; echo $? > wrap_140.p5.exit
chmod u+x wrap_200_a.elf wrap_200_b.elf
timeout 4 env -i ./wrap_200_a.elf < ../probe_input.bin > wrap_200.p1.out 2> wrap_200.p1.err; echo $? > wrap_200.p1.exit
timeout 4 env -i ./wrap_200_b.elf < ../probe_input.bin > wrap_200.p2.out 2> wrap_200.p2.err; echo $? > wrap_200.p2.exit
timeout 4 env -i ./wrap_200_a.elf < ../probe_input.bin > wrap_200.p3.out 2> wrap_200.p3.err; echo $? > wrap_200.p3.exit
timeout 4 env -i ./wrap_200_b.elf < ../probe_input.bin > wrap_200.p4.out 2> wrap_200.p4.err; echo $? > wrap_200.p4.exit
timeout 4 env -i ./wrap_200_a.elf < ../probe_input.bin > wrap_200.p5.out 2> wrap_200.p5.err; echo $? > wrap_200.p5.exit
