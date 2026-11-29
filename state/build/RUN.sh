# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x ascii_class_a.elf ascii_class_b.elf
timeout 4 env -i ./ascii_class_a.elf < ../probe_input.bin > ascii_class.p1.out 2> ascii_class.p1.err; echo $? > ascii_class.p1.exit
timeout 4 env -i ./ascii_class_b.elf < ../probe_input.bin > ascii_class.p2.out 2> ascii_class.p2.err; echo $? > ascii_class.p2.exit
timeout 4 env -i ./ascii_class_a.elf < ../probe_input.bin > ascii_class.p3.out 2> ascii_class.p3.err; echo $? > ascii_class.p3.exit
timeout 4 env -i ./ascii_class_b.elf < ../probe_input.bin > ascii_class.p4.out 2> ascii_class.p4.err; echo $? > ascii_class.p4.exit
timeout 4 env -i ./ascii_class_a.elf < ../probe_input.bin > ascii_class.p5.out 2> ascii_class.p5.err; echo $? > ascii_class.p5.exit
chmod u+x b64_val_a.elf b64_val_b.elf
timeout 4 env -i ./b64_val_a.elf < ../probe_input.bin > b64_val.p1.out 2> b64_val.p1.err; echo $? > b64_val.p1.exit
timeout 4 env -i ./b64_val_b.elf < ../probe_input.bin > b64_val.p2.out 2> b64_val.p2.err; echo $? > b64_val.p2.exit
timeout 4 env -i ./b64_val_a.elf < ../probe_input.bin > b64_val.p3.out 2> b64_val.p3.err; echo $? > b64_val.p3.exit
timeout 4 env -i ./b64_val_b.elf < ../probe_input.bin > b64_val.p4.out 2> b64_val.p4.err; echo $? > b64_val.p4.exit
timeout 4 env -i ./b64_val_a.elf < ../probe_input.bin > b64_val.p5.out 2> b64_val.p5.err; echo $? > b64_val.p5.exit
chmod u+x bcd_enc_a.elf bcd_enc_b.elf
timeout 4 env -i ./bcd_enc_a.elf < ../probe_input.bin > bcd_enc.p1.out 2> bcd_enc.p1.err; echo $? > bcd_enc.p1.exit
timeout 4 env -i ./bcd_enc_b.elf < ../probe_input.bin > bcd_enc.p2.out 2> bcd_enc.p2.err; echo $? > bcd_enc.p2.exit
timeout 4 env -i ./bcd_enc_a.elf < ../probe_input.bin > bcd_enc.p3.out 2> bcd_enc.p3.err; echo $? > bcd_enc.p3.exit
timeout 4 env -i ./bcd_enc_b.elf < ../probe_input.bin > bcd_enc.p4.out 2> bcd_enc.p4.err; echo $? > bcd_enc.p4.exit
timeout 4 env -i ./bcd_enc_a.elf < ../probe_input.bin > bcd_enc.p5.out 2> bcd_enc.p5.err; echo $? > bcd_enc.p5.exit
chmod u+x hex_hi_a.elf hex_hi_b.elf
timeout 4 env -i ./hex_hi_a.elf < ../probe_input.bin > hex_hi.p1.out 2> hex_hi.p1.err; echo $? > hex_hi.p1.exit
timeout 4 env -i ./hex_hi_b.elf < ../probe_input.bin > hex_hi.p2.out 2> hex_hi.p2.err; echo $? > hex_hi.p2.exit
timeout 4 env -i ./hex_hi_a.elf < ../probe_input.bin > hex_hi.p3.out 2> hex_hi.p3.err; echo $? > hex_hi.p3.exit
timeout 4 env -i ./hex_hi_b.elf < ../probe_input.bin > hex_hi.p4.out 2> hex_hi.p4.err; echo $? > hex_hi.p4.exit
timeout 4 env -i ./hex_hi_a.elf < ../probe_input.bin > hex_hi.p5.out 2> hex_hi.p5.err; echo $? > hex_hi.p5.exit
chmod u+x hex_lo_a.elf hex_lo_b.elf
timeout 4 env -i ./hex_lo_a.elf < ../probe_input.bin > hex_lo.p1.out 2> hex_lo.p1.err; echo $? > hex_lo.p1.exit
timeout 4 env -i ./hex_lo_b.elf < ../probe_input.bin > hex_lo.p2.out 2> hex_lo.p2.err; echo $? > hex_lo.p2.exit
timeout 4 env -i ./hex_lo_a.elf < ../probe_input.bin > hex_lo.p3.out 2> hex_lo.p3.err; echo $? > hex_lo.p3.exit
timeout 4 env -i ./hex_lo_b.elf < ../probe_input.bin > hex_lo.p4.out 2> hex_lo.p4.err; echo $? > hex_lo.p4.exit
timeout 4 env -i ./hex_lo_a.elf < ../probe_input.bin > hex_lo.p5.out 2> hex_lo.p5.err; echo $? > hex_lo.p5.exit
chmod u+x hex_val_a.elf hex_val_b.elf
timeout 4 env -i ./hex_val_a.elf < ../probe_input.bin > hex_val.p1.out 2> hex_val.p1.err; echo $? > hex_val.p1.exit
timeout 4 env -i ./hex_val_b.elf < ../probe_input.bin > hex_val.p2.out 2> hex_val.p2.err; echo $? > hex_val.p2.exit
timeout 4 env -i ./hex_val_a.elf < ../probe_input.bin > hex_val.p3.out 2> hex_val.p3.err; echo $? > hex_val.p3.exit
timeout 4 env -i ./hex_val_b.elf < ../probe_input.bin > hex_val.p4.out 2> hex_val.p4.err; echo $? > hex_val.p4.exit
timeout 4 env -i ./hex_val_a.elf < ../probe_input.bin > hex_val.p5.out 2> hex_val.p5.err; echo $? > hex_val.p5.exit
chmod u+x is_alpha_a.elf is_alpha_b.elf
timeout 4 env -i ./is_alpha_a.elf < ../probe_input.bin > is_alpha.p1.out 2> is_alpha.p1.err; echo $? > is_alpha.p1.exit
timeout 4 env -i ./is_alpha_b.elf < ../probe_input.bin > is_alpha.p2.out 2> is_alpha.p2.err; echo $? > is_alpha.p2.exit
timeout 4 env -i ./is_alpha_a.elf < ../probe_input.bin > is_alpha.p3.out 2> is_alpha.p3.err; echo $? > is_alpha.p3.exit
timeout 4 env -i ./is_alpha_b.elf < ../probe_input.bin > is_alpha.p4.out 2> is_alpha.p4.err; echo $? > is_alpha.p4.exit
timeout 4 env -i ./is_alpha_a.elf < ../probe_input.bin > is_alpha.p5.out 2> is_alpha.p5.err; echo $? > is_alpha.p5.exit
chmod u+x is_digit_a.elf is_digit_b.elf
timeout 4 env -i ./is_digit_a.elf < ../probe_input.bin > is_digit.p1.out 2> is_digit.p1.err; echo $? > is_digit.p1.exit
timeout 4 env -i ./is_digit_b.elf < ../probe_input.bin > is_digit.p2.out 2> is_digit.p2.err; echo $? > is_digit.p2.exit
timeout 4 env -i ./is_digit_a.elf < ../probe_input.bin > is_digit.p3.out 2> is_digit.p3.err; echo $? > is_digit.p3.exit
timeout 4 env -i ./is_digit_b.elf < ../probe_input.bin > is_digit.p4.out 2> is_digit.p4.err; echo $? > is_digit.p4.exit
timeout 4 env -i ./is_digit_a.elf < ../probe_input.bin > is_digit.p5.out 2> is_digit.p5.err; echo $? > is_digit.p5.exit
chmod u+x is_space_a.elf is_space_b.elf
timeout 4 env -i ./is_space_a.elf < ../probe_input.bin > is_space.p1.out 2> is_space.p1.err; echo $? > is_space.p1.exit
timeout 4 env -i ./is_space_b.elf < ../probe_input.bin > is_space.p2.out 2> is_space.p2.err; echo $? > is_space.p2.exit
timeout 4 env -i ./is_space_a.elf < ../probe_input.bin > is_space.p3.out 2> is_space.p3.err; echo $? > is_space.p3.exit
timeout 4 env -i ./is_space_b.elf < ../probe_input.bin > is_space.p4.out 2> is_space.p4.err; echo $? > is_space.p4.exit
timeout 4 env -i ./is_space_a.elf < ../probe_input.bin > is_space.p5.out 2> is_space.p5.err; echo $? > is_space.p5.exit
chmod u+x rot13_a.elf rot13_b.elf
timeout 4 env -i ./rot13_a.elf < ../probe_input.bin > rot13.p1.out 2> rot13.p1.err; echo $? > rot13.p1.exit
timeout 4 env -i ./rot13_b.elf < ../probe_input.bin > rot13.p2.out 2> rot13.p2.err; echo $? > rot13.p2.exit
timeout 4 env -i ./rot13_a.elf < ../probe_input.bin > rot13.p3.out 2> rot13.p3.err; echo $? > rot13.p3.exit
timeout 4 env -i ./rot13_b.elf < ../probe_input.bin > rot13.p4.out 2> rot13.p4.err; echo $? > rot13.p4.exit
timeout 4 env -i ./rot13_a.elf < ../probe_input.bin > rot13.p5.out 2> rot13.p5.err; echo $? > rot13.p5.exit
chmod u+x to_lower_a.elf to_lower_b.elf
timeout 4 env -i ./to_lower_a.elf < ../probe_input.bin > to_lower.p1.out 2> to_lower.p1.err; echo $? > to_lower.p1.exit
timeout 4 env -i ./to_lower_b.elf < ../probe_input.bin > to_lower.p2.out 2> to_lower.p2.err; echo $? > to_lower.p2.exit
timeout 4 env -i ./to_lower_a.elf < ../probe_input.bin > to_lower.p3.out 2> to_lower.p3.err; echo $? > to_lower.p3.exit
timeout 4 env -i ./to_lower_b.elf < ../probe_input.bin > to_lower.p4.out 2> to_lower.p4.err; echo $? > to_lower.p4.exit
timeout 4 env -i ./to_lower_a.elf < ../probe_input.bin > to_lower.p5.out 2> to_lower.p5.err; echo $? > to_lower.p5.exit
chmod u+x to_upper_a.elf to_upper_b.elf
timeout 4 env -i ./to_upper_a.elf < ../probe_input.bin > to_upper.p1.out 2> to_upper.p1.err; echo $? > to_upper.p1.exit
timeout 4 env -i ./to_upper_b.elf < ../probe_input.bin > to_upper.p2.out 2> to_upper.p2.err; echo $? > to_upper.p2.exit
timeout 4 env -i ./to_upper_a.elf < ../probe_input.bin > to_upper.p3.out 2> to_upper.p3.err; echo $? > to_upper.p3.exit
timeout 4 env -i ./to_upper_b.elf < ../probe_input.bin > to_upper.p4.out 2> to_upper.p4.err; echo $? > to_upper.p4.exit
timeout 4 env -i ./to_upper_a.elf < ../probe_input.bin > to_upper.p5.out 2> to_upper.p5.err; echo $? > to_upper.p5.exit
