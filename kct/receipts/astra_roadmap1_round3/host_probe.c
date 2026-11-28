#define _POSIX_C_SOURCE 200809L
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
int main(void) {
 printf("blkcnt_t %lu %d\n",(unsigned long)sizeof(blkcnt_t), ((blkcnt_t)-1 < (blkcnt_t)1));
 printf("blksize_t %lu %d\n",(unsigned long)sizeof(blksize_t), ((blksize_t)-1 < (blksize_t)1));
 printf("clock_t %lu %d\n",(unsigned long)sizeof(clock_t), ((clock_t)-1 < (clock_t)1));
 printf("clockid_t %lu %d\n",(unsigned long)sizeof(clockid_t), ((clockid_t)-1 < (clockid_t)1));
 printf("dev_t %lu %d\n",(unsigned long)sizeof(dev_t), ((dev_t)-1 < (dev_t)1));
 printf("fsblkcnt_t %lu %d\n",(unsigned long)sizeof(fsblkcnt_t), ((fsblkcnt_t)-1 < (fsblkcnt_t)1));
 printf("fsfilcnt_t %lu %d\n",(unsigned long)sizeof(fsfilcnt_t), ((fsfilcnt_t)-1 < (fsfilcnt_t)1));
 printf("gid_t %lu %d\n",(unsigned long)sizeof(gid_t), ((gid_t)-1 < (gid_t)1));
 printf("id_t %lu %d\n",(unsigned long)sizeof(id_t), ((id_t)-1 < (id_t)1));
 printf("ino_t %lu %d\n",(unsigned long)sizeof(ino_t), ((ino_t)-1 < (ino_t)1));
 printf("int8_t %lu %d\n",(unsigned long)sizeof(int8_t), ((int8_t)-1 < (int8_t)1));
 printf("mode_t %lu %d\n",(unsigned long)sizeof(mode_t), ((mode_t)-1 < (mode_t)1));
 printf("nlink_t %lu %d\n",(unsigned long)sizeof(nlink_t), ((nlink_t)-1 < (nlink_t)1));
 printf("off_t %lu %d\n",(unsigned long)sizeof(off_t), ((off_t)-1 < (off_t)1));
 printf("pid_t %lu %d\n",(unsigned long)sizeof(pid_t), ((pid_t)-1 < (pid_t)1));
 printf("register_t %lu %d\n",(unsigned long)sizeof(register_t), ((register_t)-1 < (register_t)1));
 printf("time_t %lu %d\n",(unsigned long)sizeof(time_t), ((time_t)-1 < (time_t)1));
 printf("u_int16_t %lu %d\n",(unsigned long)sizeof(u_int16_t), ((u_int16_t)-1 < (u_int16_t)1));
 printf("u_int32_t %lu %d\n",(unsigned long)sizeof(u_int32_t), ((u_int32_t)-1 < (u_int32_t)1));
 printf("u_int64_t %lu %d\n",(unsigned long)sizeof(u_int64_t), ((u_int64_t)-1 < (u_int64_t)1));
 printf("u_int8_t %lu %d\n",(unsigned long)sizeof(u_int8_t), ((u_int8_t)-1 < (u_int8_t)1));
 printf("uid_t %lu %d\n",(unsigned long)sizeof(uid_t), ((uid_t)-1 < (uid_t)1));
#ifdef AT_EACCESS
 printf("AT_EACCESS %ld\n",(long)(AT_EACCESS));
#endif
#ifdef AT_FDCWD
 printf("AT_FDCWD %ld\n",(long)(AT_FDCWD));
#endif
#ifdef AT_REMOVEDIR
 printf("AT_REMOVEDIR %ld\n",(long)(AT_REMOVEDIR));
#endif
#ifdef AT_SYMLINK_FOLLOW
 printf("AT_SYMLINK_FOLLOW %ld\n",(long)(AT_SYMLINK_FOLLOW));
#endif
#ifdef AT_SYMLINK_NOFOLLOW
 printf("AT_SYMLINK_NOFOLLOW %ld\n",(long)(AT_SYMLINK_NOFOLLOW));
#endif
#ifdef FD_CLOEXEC
 printf("FD_CLOEXEC %ld\n",(long)(FD_CLOEXEC));
#endif
#ifdef F_DUPFD
 printf("F_DUPFD %ld\n",(long)(F_DUPFD));
#endif
#ifdef F_DUPFD_CLOEXEC
 printf("F_DUPFD_CLOEXEC %ld\n",(long)(F_DUPFD_CLOEXEC));
#endif
#ifdef F_EXLCK
 printf("F_EXLCK %ld\n",(long)(F_EXLCK));
#endif
#ifdef F_GETFD
 printf("F_GETFD %ld\n",(long)(F_GETFD));
#endif
#ifdef F_GETFL
 printf("F_GETFL %ld\n",(long)(F_GETFL));
#endif
#ifdef F_GETLK
 printf("F_GETLK %ld\n",(long)(F_GETLK));
#endif
#ifdef F_GETLK64
 printf("F_GETLK64 %ld\n",(long)(F_GETLK64));
#endif
#ifdef F_GETOWN
 printf("F_GETOWN %ld\n",(long)(F_GETOWN));
#endif
#ifdef F_RDLCK
 printf("F_RDLCK %ld\n",(long)(F_RDLCK));
#endif
#ifdef F_SETFD
 printf("F_SETFD %ld\n",(long)(F_SETFD));
#endif
#ifdef F_SETFL
 printf("F_SETFL %ld\n",(long)(F_SETFL));
#endif
#ifdef F_SETLK
 printf("F_SETLK %ld\n",(long)(F_SETLK));
#endif
#ifdef F_SETLK64
 printf("F_SETLK64 %ld\n",(long)(F_SETLK64));
#endif
#ifdef F_SETLKW
 printf("F_SETLKW %ld\n",(long)(F_SETLKW));
#endif
#ifdef F_SETLKW64
 printf("F_SETLKW64 %ld\n",(long)(F_SETLKW64));
#endif
#ifdef F_SETOWN
 printf("F_SETOWN %ld\n",(long)(F_SETOWN));
#endif
#ifdef F_SHLCK
 printf("F_SHLCK %ld\n",(long)(F_SHLCK));
#endif
#ifdef F_UNLCK
 printf("F_UNLCK %ld\n",(long)(F_UNLCK));
#endif
#ifdef F_WRLCK
 printf("F_WRLCK %ld\n",(long)(F_WRLCK));
#endif
#ifdef O_ACCMODE
 printf("O_ACCMODE %ld\n",(long)(O_ACCMODE));
#endif
#ifdef O_APPEND
 printf("O_APPEND %ld\n",(long)(O_APPEND));
#endif
#ifdef O_ASYNC
 printf("O_ASYNC %ld\n",(long)(O_ASYNC));
#endif
#ifdef O_CLOEXEC
 printf("O_CLOEXEC %ld\n",(long)(O_CLOEXEC));
#endif
#ifdef O_CREAT
 printf("O_CREAT %ld\n",(long)(O_CREAT));
#endif
#ifdef O_DIRECTORY
 printf("O_DIRECTORY %ld\n",(long)(O_DIRECTORY));
#endif
#ifdef O_DSYNC
 printf("O_DSYNC %ld\n",(long)(O_DSYNC));
#endif
#ifdef O_EXCL
 printf("O_EXCL %ld\n",(long)(O_EXCL));
#endif
#ifdef O_FSYNC
 printf("O_FSYNC %ld\n",(long)(O_FSYNC));
#endif
#ifdef O_NDELAY
 printf("O_NDELAY %ld\n",(long)(O_NDELAY));
#endif
#ifdef O_NOCTTY
 printf("O_NOCTTY %ld\n",(long)(O_NOCTTY));
#endif
#ifdef O_NOFOLLOW
 printf("O_NOFOLLOW %ld\n",(long)(O_NOFOLLOW));
#endif
#ifdef O_NONBLOCK
 printf("O_NONBLOCK %ld\n",(long)(O_NONBLOCK));
#endif
#ifdef O_RDONLY
 printf("O_RDONLY %ld\n",(long)(O_RDONLY));
#endif
#ifdef O_RDWR
 printf("O_RDWR %ld\n",(long)(O_RDWR));
#endif
#ifdef O_RSYNC
 printf("O_RSYNC %ld\n",(long)(O_RSYNC));
#endif
#ifdef O_SYNC
 printf("O_SYNC %ld\n",(long)(O_SYNC));
#endif
#ifdef O_TRUNC
 printf("O_TRUNC %ld\n",(long)(O_TRUNC));
#endif
#ifdef O_WRONLY
 printf("O_WRONLY %ld\n",(long)(O_WRONLY));
#endif
#ifdef POSIX_FADV_DONTNEED
 printf("POSIX_FADV_DONTNEED %ld\n",(long)(POSIX_FADV_DONTNEED));
#endif
#ifdef POSIX_FADV_NOREUSE
 printf("POSIX_FADV_NOREUSE %ld\n",(long)(POSIX_FADV_NOREUSE));
#endif
#ifdef POSIX_FADV_NORMAL
 printf("POSIX_FADV_NORMAL %ld\n",(long)(POSIX_FADV_NORMAL));
#endif
#ifdef POSIX_FADV_RANDOM
 printf("POSIX_FADV_RANDOM %ld\n",(long)(POSIX_FADV_RANDOM));
#endif
#ifdef POSIX_FADV_SEQUENTIAL
 printf("POSIX_FADV_SEQUENTIAL %ld\n",(long)(POSIX_FADV_SEQUENTIAL));
#endif
#ifdef POSIX_FADV_WILLNEED
 printf("POSIX_FADV_WILLNEED %ld\n",(long)(POSIX_FADV_WILLNEED));
#endif
#ifdef SEEK_CUR
 printf("SEEK_CUR %ld\n",(long)(SEEK_CUR));
#endif
#ifdef SEEK_END
 printf("SEEK_END %ld\n",(long)(SEEK_END));
#endif
#ifdef SEEK_SET
 printf("SEEK_SET %ld\n",(long)(SEEK_SET));
#endif
#ifdef S_IFBLK
 printf("S_IFBLK %ld\n",(long)(S_IFBLK));
#endif
#ifdef S_IFCHR
 printf("S_IFCHR %ld\n",(long)(S_IFCHR));
#endif
#ifdef S_IFDIR
 printf("S_IFDIR %ld\n",(long)(S_IFDIR));
#endif
#ifdef S_IFIFO
 printf("S_IFIFO %ld\n",(long)(S_IFIFO));
#endif
#ifdef S_IFLNK
 printf("S_IFLNK %ld\n",(long)(S_IFLNK));
#endif
#ifdef S_IFMT
 printf("S_IFMT %ld\n",(long)(S_IFMT));
#endif
#ifdef S_IFREG
 printf("S_IFREG %ld\n",(long)(S_IFREG));
#endif
#ifdef S_IFSOCK
 printf("S_IFSOCK %ld\n",(long)(S_IFSOCK));
#endif
#ifdef S_IRGRP
 printf("S_IRGRP %ld\n",(long)(S_IRGRP));
#endif
#ifdef S_IROTH
 printf("S_IROTH %ld\n",(long)(S_IROTH));
#endif
#ifdef S_IRUSR
 printf("S_IRUSR %ld\n",(long)(S_IRUSR));
#endif
#ifdef S_IRWXG
 printf("S_IRWXG %ld\n",(long)(S_IRWXG));
#endif
#ifdef S_IRWXO
 printf("S_IRWXO %ld\n",(long)(S_IRWXO));
#endif
#ifdef S_IRWXU
 printf("S_IRWXU %ld\n",(long)(S_IRWXU));
#endif
#ifdef S_ISGID
 printf("S_ISGID %ld\n",(long)(S_ISGID));
#endif
#ifdef S_ISUID
 printf("S_ISUID %ld\n",(long)(S_ISUID));
#endif
#ifdef S_IWGRP
 printf("S_IWGRP %ld\n",(long)(S_IWGRP));
#endif
#ifdef S_IWOTH
 printf("S_IWOTH %ld\n",(long)(S_IWOTH));
#endif
#ifdef S_IWUSR
 printf("S_IWUSR %ld\n",(long)(S_IWUSR));
#endif
#ifdef S_IXGRP
 printf("S_IXGRP %ld\n",(long)(S_IXGRP));
#endif
#ifdef S_IXOTH
 printf("S_IXOTH %ld\n",(long)(S_IXOTH));
#endif
#ifdef S_IXUSR
 printf("S_IXUSR %ld\n",(long)(S_IXUSR));
#endif
#ifdef UTIME_NOW
 printf("UTIME_NOW %ld\n",(long)(UTIME_NOW));
#endif
#ifdef UTIME_OMIT
 printf("UTIME_OMIT %ld\n",(long)(UTIME_OMIT));
#endif
#ifdef F_OK
 printf("F_OK %ld\n",(long)(F_OK));
#endif
#ifdef R_OK
 printf("R_OK %ld\n",(long)(R_OK));
#endif
#ifdef STDERR_FILENO
 printf("STDERR_FILENO %ld\n",(long)(STDERR_FILENO));
#endif
#ifdef STDIN_FILENO
 printf("STDIN_FILENO %ld\n",(long)(STDIN_FILENO));
#endif
#ifdef STDOUT_FILENO
 printf("STDOUT_FILENO %ld\n",(long)(STDOUT_FILENO));
#endif
#ifdef W_OK
 printf("W_OK %ld\n",(long)(W_OK));
#endif
#ifdef X_OK
 printf("X_OK %ld\n",(long)(X_OK));
#endif
 printf("useconds_t %lu %d\n",(unsigned long)sizeof(useconds_t), ((useconds_t)-1 < (useconds_t)1));
 return 0;
}
