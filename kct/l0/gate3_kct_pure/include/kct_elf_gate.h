#ifndef KCT_ELF_GATE_H
#define KCT_ELF_GATE_H

long elf_verify_range(char *day, char *night, long len);
long elf_diff_count(char *old_night, char *new_day, char *diff_out, long len);
void elf_seal_pair(char *day, char *night, long len);
void elf_seal_write(char *dst_day, char *dst_night, char *src, long len);

#endif
