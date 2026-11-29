# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x px_peak_decay_a.elf px_peak_decay_b.elf
timeout 4 env -i ./px_peak_decay_a.elf < ../probe_input.bin > px_peak_decay.p1.out 2> px_peak_decay.p1.err; echo $? > px_peak_decay.p1.exit
timeout 4 env -i ./px_peak_decay_b.elf < ../probe_input.bin > px_peak_decay.p2.out 2> px_peak_decay.p2.err; echo $? > px_peak_decay.p2.exit
timeout 4 env -i ./px_peak_decay_a.elf < ../probe_input.bin > px_peak_decay.p3.out 2> px_peak_decay.p3.err; echo $? > px_peak_decay.p3.exit
timeout 4 env -i ./px_peak_decay_b.elf < ../probe_input.bin > px_peak_decay.p4.out 2> px_peak_decay.p4.err; echo $? > px_peak_decay.p4.exit
timeout 4 env -i ./px_peak_decay_a.elf < ../probe_input.bin > px_peak_decay.p5.out 2> px_peak_decay.p5.err; echo $? > px_peak_decay.p5.exit
