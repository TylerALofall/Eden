# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x sol_floor_feet_a.elf sol_floor_feet_b.elf
timeout 4 env -i ./sol_floor_feet_a.elf < ../probe_input.bin > sol_floor_feet.p1.out 2> sol_floor_feet.p1.err; echo $? > sol_floor_feet.p1.exit
timeout 4 env -i ./sol_floor_feet_b.elf < ../probe_input.bin > sol_floor_feet.p2.out 2> sol_floor_feet.p2.err; echo $? > sol_floor_feet.p2.exit
timeout 4 env -i ./sol_floor_feet_a.elf < ../probe_input.bin > sol_floor_feet.p3.out 2> sol_floor_feet.p3.err; echo $? > sol_floor_feet.p3.exit
timeout 4 env -i ./sol_floor_feet_b.elf < ../probe_input.bin > sol_floor_feet.p4.out 2> sol_floor_feet.p4.err; echo $? > sol_floor_feet.p4.exit
timeout 4 env -i ./sol_floor_feet_a.elf < ../probe_input.bin > sol_floor_feet.p5.out 2> sol_floor_feet.p5.err; echo $? > sol_floor_feet.p5.exit
chmod u+x sol_sight_slot_a.elf sol_sight_slot_b.elf
timeout 4 env -i ./sol_sight_slot_a.elf < ../probe_input.bin > sol_sight_slot.p1.out 2> sol_sight_slot.p1.err; echo $? > sol_sight_slot.p1.exit
timeout 4 env -i ./sol_sight_slot_b.elf < ../probe_input.bin > sol_sight_slot.p2.out 2> sol_sight_slot.p2.err; echo $? > sol_sight_slot.p2.exit
timeout 4 env -i ./sol_sight_slot_a.elf < ../probe_input.bin > sol_sight_slot.p3.out 2> sol_sight_slot.p3.err; echo $? > sol_sight_slot.p3.exit
timeout 4 env -i ./sol_sight_slot_b.elf < ../probe_input.bin > sol_sight_slot.p4.out 2> sol_sight_slot.p4.err; echo $? > sol_sight_slot.p4.exit
timeout 4 env -i ./sol_sight_slot_a.elf < ../probe_input.bin > sol_sight_slot.p5.out 2> sol_sight_slot.p5.err; echo $? > sol_sight_slot.p5.exit
chmod u+x sol_wing_lift_a.elf sol_wing_lift_b.elf
timeout 4 env -i ./sol_wing_lift_a.elf < ../probe_input.bin > sol_wing_lift.p1.out 2> sol_wing_lift.p1.err; echo $? > sol_wing_lift.p1.exit
timeout 4 env -i ./sol_wing_lift_b.elf < ../probe_input.bin > sol_wing_lift.p2.out 2> sol_wing_lift.p2.err; echo $? > sol_wing_lift.p2.exit
timeout 4 env -i ./sol_wing_lift_a.elf < ../probe_input.bin > sol_wing_lift.p3.out 2> sol_wing_lift.p3.err; echo $? > sol_wing_lift.p3.exit
timeout 4 env -i ./sol_wing_lift_b.elf < ../probe_input.bin > sol_wing_lift.p4.out 2> sol_wing_lift.p4.err; echo $? > sol_wing_lift.p4.exit
timeout 4 env -i ./sol_wing_lift_a.elf < ../probe_input.bin > sol_wing_lift.p5.out 2> sol_wing_lift.p5.err; echo $? > sol_wing_lift.p5.exit
chmod u+x pcm8_energy_a.elf pcm8_energy_b.elf
timeout 4 env -i ./pcm8_energy_a.elf < ../probe_input.bin > pcm8_energy.p1.out 2> pcm8_energy.p1.err; echo $? > pcm8_energy.p1.exit
timeout 4 env -i ./pcm8_energy_b.elf < ../probe_input.bin > pcm8_energy.p2.out 2> pcm8_energy.p2.err; echo $? > pcm8_energy.p2.exit
timeout 4 env -i ./pcm8_energy_a.elf < ../probe_input.bin > pcm8_energy.p3.out 2> pcm8_energy.p3.err; echo $? > pcm8_energy.p3.exit
timeout 4 env -i ./pcm8_energy_b.elf < ../probe_input.bin > pcm8_energy.p4.out 2> pcm8_energy.p4.err; echo $? > pcm8_energy.p4.exit
timeout 4 env -i ./pcm8_energy_a.elf < ../probe_input.bin > pcm8_energy.p5.out 2> pcm8_energy.p5.err; echo $? > pcm8_energy.p5.exit
chmod u+x pcm8_peak_a.elf pcm8_peak_b.elf
timeout 4 env -i ./pcm8_peak_a.elf < ../probe_input.bin > pcm8_peak.p1.out 2> pcm8_peak.p1.err; echo $? > pcm8_peak.p1.exit
timeout 4 env -i ./pcm8_peak_b.elf < ../probe_input.bin > pcm8_peak.p2.out 2> pcm8_peak.p2.err; echo $? > pcm8_peak.p2.exit
timeout 4 env -i ./pcm8_peak_a.elf < ../probe_input.bin > pcm8_peak.p3.out 2> pcm8_peak.p3.err; echo $? > pcm8_peak.p3.exit
timeout 4 env -i ./pcm8_peak_b.elf < ../probe_input.bin > pcm8_peak.p4.out 2> pcm8_peak.p4.err; echo $? > pcm8_peak.p4.exit
timeout 4 env -i ./pcm8_peak_a.elf < ../probe_input.bin > pcm8_peak.p5.out 2> pcm8_peak.p5.err; echo $? > pcm8_peak.p5.exit
chmod u+x pcm8_to_s16_a.elf pcm8_to_s16_b.elf
timeout 4 env -i ./pcm8_to_s16_a.elf < ../probe_input.bin > pcm8_to_s16.p1.out 2> pcm8_to_s16.p1.err; echo $? > pcm8_to_s16.p1.exit
timeout 4 env -i ./pcm8_to_s16_b.elf < ../probe_input.bin > pcm8_to_s16.p2.out 2> pcm8_to_s16.p2.err; echo $? > pcm8_to_s16.p2.exit
timeout 4 env -i ./pcm8_to_s16_a.elf < ../probe_input.bin > pcm8_to_s16.p3.out 2> pcm8_to_s16.p3.err; echo $? > pcm8_to_s16.p3.exit
timeout 4 env -i ./pcm8_to_s16_b.elf < ../probe_input.bin > pcm8_to_s16.p4.out 2> pcm8_to_s16.p4.err; echo $? > pcm8_to_s16.p4.exit
timeout 4 env -i ./pcm8_to_s16_a.elf < ../probe_input.bin > pcm8_to_s16.p5.out 2> pcm8_to_s16.p5.err; echo $? > pcm8_to_s16.p5.exit
chmod u+x rgb332_blue_a.elf rgb332_blue_b.elf
timeout 4 env -i ./rgb332_blue_a.elf < ../probe_input.bin > rgb332_blue.p1.out 2> rgb332_blue.p1.err; echo $? > rgb332_blue.p1.exit
timeout 4 env -i ./rgb332_blue_b.elf < ../probe_input.bin > rgb332_blue.p2.out 2> rgb332_blue.p2.err; echo $? > rgb332_blue.p2.exit
timeout 4 env -i ./rgb332_blue_a.elf < ../probe_input.bin > rgb332_blue.p3.out 2> rgb332_blue.p3.err; echo $? > rgb332_blue.p3.exit
timeout 4 env -i ./rgb332_blue_b.elf < ../probe_input.bin > rgb332_blue.p4.out 2> rgb332_blue.p4.err; echo $? > rgb332_blue.p4.exit
timeout 4 env -i ./rgb332_blue_a.elf < ../probe_input.bin > rgb332_blue.p5.out 2> rgb332_blue.p5.err; echo $? > rgb332_blue.p5.exit
chmod u+x rgb332_green_a.elf rgb332_green_b.elf
timeout 4 env -i ./rgb332_green_a.elf < ../probe_input.bin > rgb332_green.p1.out 2> rgb332_green.p1.err; echo $? > rgb332_green.p1.exit
timeout 4 env -i ./rgb332_green_b.elf < ../probe_input.bin > rgb332_green.p2.out 2> rgb332_green.p2.err; echo $? > rgb332_green.p2.exit
timeout 4 env -i ./rgb332_green_a.elf < ../probe_input.bin > rgb332_green.p3.out 2> rgb332_green.p3.err; echo $? > rgb332_green.p3.exit
timeout 4 env -i ./rgb332_green_b.elf < ../probe_input.bin > rgb332_green.p4.out 2> rgb332_green.p4.err; echo $? > rgb332_green.p4.exit
timeout 4 env -i ./rgb332_green_a.elf < ../probe_input.bin > rgb332_green.p5.out 2> rgb332_green.p5.err; echo $? > rgb332_green.p5.exit
chmod u+x rgb332_red_a.elf rgb332_red_b.elf
timeout 4 env -i ./rgb332_red_a.elf < ../probe_input.bin > rgb332_red.p1.out 2> rgb332_red.p1.err; echo $? > rgb332_red.p1.exit
timeout 4 env -i ./rgb332_red_b.elf < ../probe_input.bin > rgb332_red.p2.out 2> rgb332_red.p2.err; echo $? > rgb332_red.p2.exit
timeout 4 env -i ./rgb332_red_a.elf < ../probe_input.bin > rgb332_red.p3.out 2> rgb332_red.p3.err; echo $? > rgb332_red.p3.exit
timeout 4 env -i ./rgb332_red_b.elf < ../probe_input.bin > rgb332_red.p4.out 2> rgb332_red.p4.err; echo $? > rgb332_red.p4.exit
timeout 4 env -i ./rgb332_red_a.elf < ../probe_input.bin > rgb332_red.p5.out 2> rgb332_red.p5.err; echo $? > rgb332_red.p5.exit
