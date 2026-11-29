# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x px_edge_strength_a.elf px_edge_strength_b.elf
timeout 4 env -i ./px_edge_strength_a.elf < ../probe_input.bin > px_edge_strength.p1.out 2> px_edge_strength.p1.err; echo $? > px_edge_strength.p1.exit
timeout 4 env -i ./px_edge_strength_b.elf < ../probe_input.bin > px_edge_strength.p2.out 2> px_edge_strength.p2.err; echo $? > px_edge_strength.p2.exit
timeout 4 env -i ./px_edge_strength_a.elf < ../probe_input.bin > px_edge_strength.p3.out 2> px_edge_strength.p3.err; echo $? > px_edge_strength.p3.exit
timeout 4 env -i ./px_edge_strength_b.elf < ../probe_input.bin > px_edge_strength.p4.out 2> px_edge_strength.p4.err; echo $? > px_edge_strength.p4.exit
timeout 4 env -i ./px_edge_strength_a.elf < ../probe_input.bin > px_edge_strength.p5.out 2> px_edge_strength.p5.err; echo $? > px_edge_strength.p5.exit
