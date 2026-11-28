# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x genie_lantern_a.elf genie_lantern_b.elf
timeout 4 env -i ./genie_lantern_a.elf < ../probe_input.bin > genie_lantern.p1.out 2> genie_lantern.p1.err; echo $? > genie_lantern.p1.exit
timeout 4 env -i ./genie_lantern_b.elf < ../probe_input.bin > genie_lantern.p2.out 2> genie_lantern.p2.err; echo $? > genie_lantern.p2.exit
timeout 4 env -i ./genie_lantern_a.elf < ../probe_input.bin > genie_lantern.p3.out 2> genie_lantern.p3.err; echo $? > genie_lantern.p3.exit
timeout 4 env -i ./genie_lantern_b.elf < ../probe_input.bin > genie_lantern.p4.out 2> genie_lantern.p4.err; echo $? > genie_lantern.p4.exit
timeout 4 env -i ./genie_lantern_a.elf < ../probe_input.bin > genie_lantern.p5.out 2> genie_lantern.p5.err; echo $? > genie_lantern.p5.exit
chmod u+x rotl8_mix_a.elf rotl8_mix_b.elf
timeout 4 env -i ./rotl8_mix_a.elf < ../probe_input.bin > rotl8_mix.p1.out 2> rotl8_mix.p1.err; echo $? > rotl8_mix.p1.exit
timeout 4 env -i ./rotl8_mix_b.elf < ../probe_input.bin > rotl8_mix.p2.out 2> rotl8_mix.p2.err; echo $? > rotl8_mix.p2.exit
timeout 4 env -i ./rotl8_mix_a.elf < ../probe_input.bin > rotl8_mix.p3.out 2> rotl8_mix.p3.err; echo $? > rotl8_mix.p3.exit
timeout 4 env -i ./rotl8_mix_b.elf < ../probe_input.bin > rotl8_mix.p4.out 2> rotl8_mix.p4.err; echo $? > rotl8_mix.p4.exit
timeout 4 env -i ./rotl8_mix_a.elf < ../probe_input.bin > rotl8_mix.p5.out 2> rotl8_mix.p5.err; echo $? > rotl8_mix.p5.exit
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
chmod u+x hopper_a.elf hopper_b.elf
timeout 4 env -i ./hopper_a.elf < ../probe_input.bin > hopper.p1.out 2> hopper.p1.err; echo $? > hopper.p1.exit
timeout 4 env -i ./hopper_b.elf < ../probe_input.bin > hopper.p2.out 2> hopper.p2.err; echo $? > hopper.p2.exit
timeout 4 env -i ./hopper_a.elf < ../probe_input.bin > hopper.p3.out 2> hopper.p3.err; echo $? > hopper.p3.exit
timeout 4 env -i ./hopper_b.elf < ../probe_input.bin > hopper.p4.out 2> hopper.p4.err; echo $? > hopper.p4.exit
timeout 4 env -i ./hopper_a.elf < ../probe_input.bin > hopper.p5.out 2> hopper.p5.err; echo $? > hopper.p5.exit
chmod u+x lovelace_a.elf lovelace_b.elf
timeout 4 env -i ./lovelace_a.elf < ../probe_input.bin > lovelace.p1.out 2> lovelace.p1.err; echo $? > lovelace.p1.exit
timeout 4 env -i ./lovelace_b.elf < ../probe_input.bin > lovelace.p2.out 2> lovelace.p2.err; echo $? > lovelace.p2.exit
timeout 4 env -i ./lovelace_a.elf < ../probe_input.bin > lovelace.p3.out 2> lovelace.p3.err; echo $? > lovelace.p3.exit
timeout 4 env -i ./lovelace_b.elf < ../probe_input.bin > lovelace.p4.out 2> lovelace.p4.err; echo $? > lovelace.p4.exit
timeout 4 env -i ./lovelace_a.elf < ../probe_input.bin > lovelace.p5.out 2> lovelace.p5.err; echo $? > lovelace.p5.exit
chmod u+x ritchie_a.elf ritchie_b.elf
timeout 4 env -i ./ritchie_a.elf < ../probe_input.bin > ritchie.p1.out 2> ritchie.p1.err; echo $? > ritchie.p1.exit
timeout 4 env -i ./ritchie_b.elf < ../probe_input.bin > ritchie.p2.out 2> ritchie.p2.err; echo $? > ritchie.p2.exit
timeout 4 env -i ./ritchie_a.elf < ../probe_input.bin > ritchie.p3.out 2> ritchie.p3.err; echo $? > ritchie.p3.exit
timeout 4 env -i ./ritchie_b.elf < ../probe_input.bin > ritchie.p4.out 2> ritchie.p4.err; echo $? > ritchie.p4.exit
timeout 4 env -i ./ritchie_a.elf < ../probe_input.bin > ritchie.p5.out 2> ritchie.p5.err; echo $? > ritchie.p5.exit
chmod u+x shannon_a.elf shannon_b.elf
timeout 4 env -i ./shannon_a.elf < ../probe_input.bin > shannon.p1.out 2> shannon.p1.err; echo $? > shannon.p1.exit
timeout 4 env -i ./shannon_b.elf < ../probe_input.bin > shannon.p2.out 2> shannon.p2.err; echo $? > shannon.p2.exit
timeout 4 env -i ./shannon_a.elf < ../probe_input.bin > shannon.p3.out 2> shannon.p3.err; echo $? > shannon.p3.exit
timeout 4 env -i ./shannon_b.elf < ../probe_input.bin > shannon.p4.out 2> shannon.p4.err; echo $? > shannon.p4.exit
timeout 4 env -i ./shannon_a.elf < ../probe_input.bin > shannon.p5.out 2> shannon.p5.err; echo $? > shannon.p5.exit
chmod u+x turing_a.elf turing_b.elf
timeout 4 env -i ./turing_a.elf < ../probe_input.bin > turing.p1.out 2> turing.p1.err; echo $? > turing.p1.exit
timeout 4 env -i ./turing_b.elf < ../probe_input.bin > turing.p2.out 2> turing.p2.err; echo $? > turing.p2.exit
timeout 4 env -i ./turing_a.elf < ../probe_input.bin > turing.p3.out 2> turing.p3.err; echo $? > turing.p3.exit
timeout 4 env -i ./turing_b.elf < ../probe_input.bin > turing.p4.out 2> turing.p4.err; echo $? > turing.p4.exit
timeout 4 env -i ./turing_a.elf < ../probe_input.bin > turing.p5.out 2> turing.p5.err; echo $? > turing.p5.exit
