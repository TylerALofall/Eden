# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x caliper_a.elf caliper_b.elf
timeout 4 env -i ./caliper_a.elf < ../probe_input.bin > caliper.p1.out 2> caliper.p1.err; echo $? > caliper.p1.exit
timeout 4 env -i ./caliper_b.elf < ../probe_input.bin > caliper.p2.out 2> caliper.p2.err; echo $? > caliper.p2.exit
timeout 4 env -i ./caliper_a.elf < ../probe_input.bin > caliper.p3.out 2> caliper.p3.err; echo $? > caliper.p3.exit
timeout 4 env -i ./caliper_b.elf < ../probe_input.bin > caliper.p4.out 2> caliper.p4.err; echo $? > caliper.p4.exit
timeout 4 env -i ./caliper_a.elf < ../probe_input.bin > caliper.p5.out 2> caliper.p5.err; echo $? > caliper.p5.exit
chmod u+x lamp_glow_a.elf lamp_glow_b.elf
timeout 4 env -i ./lamp_glow_a.elf < ../probe_input.bin > lamp_glow.p1.out 2> lamp_glow.p1.err; echo $? > lamp_glow.p1.exit
timeout 4 env -i ./lamp_glow_b.elf < ../probe_input.bin > lamp_glow.p2.out 2> lamp_glow.p2.err; echo $? > lamp_glow.p2.exit
timeout 4 env -i ./lamp_glow_a.elf < ../probe_input.bin > lamp_glow.p3.out 2> lamp_glow.p3.err; echo $? > lamp_glow.p3.exit
timeout 4 env -i ./lamp_glow_b.elf < ../probe_input.bin > lamp_glow.p4.out 2> lamp_glow.p4.err; echo $? > lamp_glow.p4.exit
timeout 4 env -i ./lamp_glow_a.elf < ../probe_input.bin > lamp_glow.p5.out 2> lamp_glow.p5.err; echo $? > lamp_glow.p5.exit
