# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides
ulimit -f 64
chmod u+x fixture_steady_a.elf fixture_steady_b.elf
timeout 4 env -i ./fixture_steady_a.elf < ../probe_input.bin > fixture_steady.p1.out 2> fixture_steady.p1.err; echo $? > fixture_steady.p1.exit
timeout 4 env -i ./fixture_steady_b.elf < ../probe_input.bin > fixture_steady.p2.out 2> fixture_steady.p2.err; echo $? > fixture_steady.p2.exit
timeout 4 env -i ./fixture_steady_a.elf < ../probe_input.bin > fixture_steady.p3.out 2> fixture_steady.p3.err; echo $? > fixture_steady.p3.exit
timeout 4 env -i ./fixture_steady_b.elf < ../probe_input.bin > fixture_steady.p4.out 2> fixture_steady.p4.err; echo $? > fixture_steady.p4.exit
timeout 4 env -i ./fixture_steady_a.elf < ../probe_input.bin > fixture_steady.p5.out 2> fixture_steady.p5.err; echo $? > fixture_steady.p5.exit
