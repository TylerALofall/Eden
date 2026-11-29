# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x px_blue_field_a.elf px_blue_field_b.elf
timeout 4 env -i ./px_blue_field_a.elf < ../probe_input.bin > px_blue_field.p1.out 2> px_blue_field.p1.err; echo $? > px_blue_field.p1.exit
timeout 4 env -i ./px_blue_field_b.elf < ../probe_input.bin > px_blue_field.p2.out 2> px_blue_field.p2.err; echo $? > px_blue_field.p2.exit
timeout 4 env -i ./px_blue_field_a.elf < ../probe_input.bin > px_blue_field.p3.out 2> px_blue_field.p3.err; echo $? > px_blue_field.p3.exit
timeout 4 env -i ./px_blue_field_b.elf < ../probe_input.bin > px_blue_field.p4.out 2> px_blue_field.p4.err; echo $? > px_blue_field.p4.exit
timeout 4 env -i ./px_blue_field_a.elf < ../probe_input.bin > px_blue_field.p5.out 2> px_blue_field.p5.err; echo $? > px_blue_field.p5.exit
chmod u+x px_edge_pair_a.elf px_edge_pair_b.elf
timeout 4 env -i ./px_edge_pair_a.elf < ../probe_input.bin > px_edge_pair.p1.out 2> px_edge_pair.p1.err; echo $? > px_edge_pair.p1.exit
timeout 4 env -i ./px_edge_pair_b.elf < ../probe_input.bin > px_edge_pair.p2.out 2> px_edge_pair.p2.err; echo $? > px_edge_pair.p2.exit
timeout 4 env -i ./px_edge_pair_a.elf < ../probe_input.bin > px_edge_pair.p3.out 2> px_edge_pair.p3.err; echo $? > px_edge_pair.p3.exit
timeout 4 env -i ./px_edge_pair_b.elf < ../probe_input.bin > px_edge_pair.p4.out 2> px_edge_pair.p4.err; echo $? > px_edge_pair.p4.exit
timeout 4 env -i ./px_edge_pair_a.elf < ../probe_input.bin > px_edge_pair.p5.out 2> px_edge_pair.p5.err; echo $? > px_edge_pair.p5.exit
chmod u+x px_gray4_center_a.elf px_gray4_center_b.elf
timeout 4 env -i ./px_gray4_center_a.elf < ../probe_input.bin > px_gray4_center.p1.out 2> px_gray4_center.p1.err; echo $? > px_gray4_center.p1.exit
timeout 4 env -i ./px_gray4_center_b.elf < ../probe_input.bin > px_gray4_center.p2.out 2> px_gray4_center.p2.err; echo $? > px_gray4_center.p2.exit
timeout 4 env -i ./px_gray4_center_a.elf < ../probe_input.bin > px_gray4_center.p3.out 2> px_gray4_center.p3.err; echo $? > px_gray4_center.p3.exit
timeout 4 env -i ./px_gray4_center_b.elf < ../probe_input.bin > px_gray4_center.p4.out 2> px_gray4_center.p4.err; echo $? > px_gray4_center.p4.exit
timeout 4 env -i ./px_gray4_center_a.elf < ../probe_input.bin > px_gray4_center.p5.out 2> px_gray4_center.p5.err; echo $? > px_gray4_center.p5.exit
chmod u+x px_green_field_a.elf px_green_field_b.elf
timeout 4 env -i ./px_green_field_a.elf < ../probe_input.bin > px_green_field.p1.out 2> px_green_field.p1.err; echo $? > px_green_field.p1.exit
timeout 4 env -i ./px_green_field_b.elf < ../probe_input.bin > px_green_field.p2.out 2> px_green_field.p2.err; echo $? > px_green_field.p2.exit
timeout 4 env -i ./px_green_field_a.elf < ../probe_input.bin > px_green_field.p3.out 2> px_green_field.p3.err; echo $? > px_green_field.p3.exit
timeout 4 env -i ./px_green_field_b.elf < ../probe_input.bin > px_green_field.p4.out 2> px_green_field.p4.err; echo $? > px_green_field.p4.exit
timeout 4 env -i ./px_green_field_a.elf < ../probe_input.bin > px_green_field.p5.out 2> px_green_field.p5.err; echo $? > px_green_field.p5.exit
chmod u+x px_luma_b_a.elf px_luma_b_b.elf
timeout 4 env -i ./px_luma_b_a.elf < ../probe_input.bin > px_luma_b.p1.out 2> px_luma_b.p1.err; echo $? > px_luma_b.p1.exit
timeout 4 env -i ./px_luma_b_b.elf < ../probe_input.bin > px_luma_b.p2.out 2> px_luma_b.p2.err; echo $? > px_luma_b.p2.exit
timeout 4 env -i ./px_luma_b_a.elf < ../probe_input.bin > px_luma_b.p3.out 2> px_luma_b.p3.err; echo $? > px_luma_b.p3.exit
timeout 4 env -i ./px_luma_b_b.elf < ../probe_input.bin > px_luma_b.p4.out 2> px_luma_b.p4.err; echo $? > px_luma_b.p4.exit
timeout 4 env -i ./px_luma_b_a.elf < ../probe_input.bin > px_luma_b.p5.out 2> px_luma_b.p5.err; echo $? > px_luma_b.p5.exit
chmod u+x px_luma_g_a.elf px_luma_g_b.elf
timeout 4 env -i ./px_luma_g_a.elf < ../probe_input.bin > px_luma_g.p1.out 2> px_luma_g.p1.err; echo $? > px_luma_g.p1.exit
timeout 4 env -i ./px_luma_g_b.elf < ../probe_input.bin > px_luma_g.p2.out 2> px_luma_g.p2.err; echo $? > px_luma_g.p2.exit
timeout 4 env -i ./px_luma_g_a.elf < ../probe_input.bin > px_luma_g.p3.out 2> px_luma_g.p3.err; echo $? > px_luma_g.p3.exit
timeout 4 env -i ./px_luma_g_b.elf < ../probe_input.bin > px_luma_g.p4.out 2> px_luma_g.p4.err; echo $? > px_luma_g.p4.exit
timeout 4 env -i ./px_luma_g_a.elf < ../probe_input.bin > px_luma_g.p5.out 2> px_luma_g.p5.err; echo $? > px_luma_g.p5.exit
chmod u+x px_luma_r_a.elf px_luma_r_b.elf
timeout 4 env -i ./px_luma_r_a.elf < ../probe_input.bin > px_luma_r.p1.out 2> px_luma_r.p1.err; echo $? > px_luma_r.p1.exit
timeout 4 env -i ./px_luma_r_b.elf < ../probe_input.bin > px_luma_r.p2.out 2> px_luma_r.p2.err; echo $? > px_luma_r.p2.exit
timeout 4 env -i ./px_luma_r_a.elf < ../probe_input.bin > px_luma_r.p3.out 2> px_luma_r.p3.err; echo $? > px_luma_r.p3.exit
timeout 4 env -i ./px_luma_r_b.elf < ../probe_input.bin > px_luma_r.p4.out 2> px_luma_r.p4.err; echo $? > px_luma_r.p4.exit
timeout 4 env -i ./px_luma_r_a.elf < ../probe_input.bin > px_luma_r.p5.out 2> px_luma_r.p5.err; echo $? > px_luma_r.p5.exit
chmod u+x px_red_field_a.elf px_red_field_b.elf
timeout 4 env -i ./px_red_field_a.elf < ../probe_input.bin > px_red_field.p1.out 2> px_red_field.p1.err; echo $? > px_red_field.p1.exit
timeout 4 env -i ./px_red_field_b.elf < ../probe_input.bin > px_red_field.p2.out 2> px_red_field.p2.err; echo $? > px_red_field.p2.exit
timeout 4 env -i ./px_red_field_a.elf < ../probe_input.bin > px_red_field.p3.out 2> px_red_field.p3.err; echo $? > px_red_field.p3.exit
timeout 4 env -i ./px_red_field_b.elf < ../probe_input.bin > px_red_field.p4.out 2> px_red_field.p4.err; echo $? > px_red_field.p4.exit
timeout 4 env -i ./px_red_field_a.elf < ../probe_input.bin > px_red_field.p5.out 2> px_red_field.p5.err; echo $? > px_red_field.p5.exit
