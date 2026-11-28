#ifndef blkcnt_t
#error missing_type
#endif
#ifndef blksize_t
#error missing_type
#endif
#ifndef clock_t
#error missing_type
#endif
#ifndef clockid_t
#error missing_type
#endif
#ifndef dev_t
#error missing_type
#endif
#ifndef fsblkcnt_t
#error missing_type
#endif
#ifndef fsfilcnt_t
#error missing_type
#endif
#ifndef gid_t
#error missing_type
#endif
#ifndef id_t
#error missing_type
#endif
#ifndef ino_t
#error missing_type
#endif
#ifndef mode_t
#error missing_type
#endif
#ifndef nlink_t
#error missing_type
#endif
#ifndef off_t
#error missing_type
#endif
#ifndef pid_t
#error missing_type
#endif
#ifndef time_t
#error missing_type
#endif
#ifndef uid_t
#error missing_type
#endif
#if !defined(AT_EACCESS) || (AT_EACCESS) != (512)
#error failed_AT_EACCESS
#endif
#if !defined(AT_FDCWD) || (AT_FDCWD) != (-100)
#error failed_AT_FDCWD
#endif
#if !defined(AT_REMOVEDIR) || (AT_REMOVEDIR) != (512)
#error failed_AT_REMOVEDIR
#endif
#if !defined(AT_SYMLINK_FOLLOW) || (AT_SYMLINK_FOLLOW) != (1024)
#error failed_AT_SYMLINK_FOLLOW
#endif
#if !defined(AT_SYMLINK_NOFOLLOW) || (AT_SYMLINK_NOFOLLOW) != (256)
#error failed_AT_SYMLINK_NOFOLLOW
#endif
#if !defined(FD_CLOEXEC) || (FD_CLOEXEC) != (1)
#error failed_FD_CLOEXEC
#endif
#if !defined(F_DUPFD) || (F_DUPFD) != (0)
#error failed_F_DUPFD
#endif
#if !defined(F_DUPFD_CLOEXEC) || (F_DUPFD_CLOEXEC) != (1030)
#error failed_F_DUPFD_CLOEXEC
#endif
#if !defined(F_EXLCK) || (F_EXLCK) != (4)
#error failed_F_EXLCK
#endif
#if !defined(F_GETFD) || (F_GETFD) != (1)
#error failed_F_GETFD
#endif
#if !defined(F_GETFL) || (F_GETFL) != (3)
#error failed_F_GETFL
#endif
#if !defined(F_GETLK) || (F_GETLK) != (5)
#error failed_F_GETLK
#endif
#if !defined(F_GETLK64) || (F_GETLK64) != (5)
#error failed_F_GETLK64
#endif
#if !defined(F_GETOWN) || (F_GETOWN) != (9)
#error failed_F_GETOWN
#endif
#if !defined(F_RDLCK) || (F_RDLCK) != (0)
#error failed_F_RDLCK
#endif
#if !defined(F_SETFD) || (F_SETFD) != (2)
#error failed_F_SETFD
#endif
#if !defined(F_SETFL) || (F_SETFL) != (4)
#error failed_F_SETFL
#endif
#if !defined(F_SETLK) || (F_SETLK) != (6)
#error failed_F_SETLK
#endif
#if !defined(F_SETLK64) || (F_SETLK64) != (6)
#error failed_F_SETLK64
#endif
#if !defined(F_SETLKW) || (F_SETLKW) != (7)
#error failed_F_SETLKW
#endif
#if !defined(F_SETLKW64) || (F_SETLKW64) != (7)
#error failed_F_SETLKW64
#endif
#if !defined(F_SETOWN) || (F_SETOWN) != (8)
#error failed_F_SETOWN
#endif
#if !defined(F_SHLCK) || (F_SHLCK) != (8)
#error failed_F_SHLCK
#endif
#if !defined(F_UNLCK) || (F_UNLCK) != (2)
#error failed_F_UNLCK
#endif
#if !defined(F_WRLCK) || (F_WRLCK) != (1)
#error failed_F_WRLCK
#endif
#if !defined(O_ACCMODE) || (O_ACCMODE) != (3)
#error failed_O_ACCMODE
#endif
#if !defined(O_APPEND) || (O_APPEND) != (1024)
#error failed_O_APPEND
#endif
#if !defined(O_ASYNC) || (O_ASYNC) != (8192)
#error failed_O_ASYNC
#endif
#if !defined(O_CLOEXEC) || (O_CLOEXEC) != (524288)
#error failed_O_CLOEXEC
#endif
#if !defined(O_CREAT) || (O_CREAT) != (64)
#error failed_O_CREAT
#endif
#if !defined(O_DIRECTORY) || (O_DIRECTORY) != (65536)
#error failed_O_DIRECTORY
#endif
#if !defined(O_DSYNC) || (O_DSYNC) != (4096)
#error failed_O_DSYNC
#endif
#if !defined(O_EXCL) || (O_EXCL) != (128)
#error failed_O_EXCL
#endif
#if !defined(O_FSYNC) || (O_FSYNC) != (1052672)
#error failed_O_FSYNC
#endif
#if !defined(O_NDELAY) || (O_NDELAY) != (2048)
#error failed_O_NDELAY
#endif
#if !defined(O_NOCTTY) || (O_NOCTTY) != (256)
#error failed_O_NOCTTY
#endif
#if !defined(O_NOFOLLOW) || (O_NOFOLLOW) != (131072)
#error failed_O_NOFOLLOW
#endif
#if !defined(O_NONBLOCK) || (O_NONBLOCK) != (2048)
#error failed_O_NONBLOCK
#endif
#if !defined(O_RDONLY) || (O_RDONLY) != (0)
#error failed_O_RDONLY
#endif
#if !defined(O_RDWR) || (O_RDWR) != (2)
#error failed_O_RDWR
#endif
#if !defined(O_RSYNC) || (O_RSYNC) != (1052672)
#error failed_O_RSYNC
#endif
#if !defined(O_SYNC) || (O_SYNC) != (1052672)
#error failed_O_SYNC
#endif
#if !defined(O_TRUNC) || (O_TRUNC) != (512)
#error failed_O_TRUNC
#endif
#if !defined(O_WRONLY) || (O_WRONLY) != (1)
#error failed_O_WRONLY
#endif
#if !defined(POSIX_FADV_DONTNEED) || (POSIX_FADV_DONTNEED) != (4)
#error failed_POSIX_FADV_DONTNEED
#endif
#if !defined(POSIX_FADV_NOREUSE) || (POSIX_FADV_NOREUSE) != (5)
#error failed_POSIX_FADV_NOREUSE
#endif
#if !defined(POSIX_FADV_NORMAL) || (POSIX_FADV_NORMAL) != (0)
#error failed_POSIX_FADV_NORMAL
#endif
#if !defined(POSIX_FADV_RANDOM) || (POSIX_FADV_RANDOM) != (1)
#error failed_POSIX_FADV_RANDOM
#endif
#if !defined(POSIX_FADV_SEQUENTIAL) || (POSIX_FADV_SEQUENTIAL) != (2)
#error failed_POSIX_FADV_SEQUENTIAL
#endif
#if !defined(POSIX_FADV_WILLNEED) || (POSIX_FADV_WILLNEED) != (3)
#error failed_POSIX_FADV_WILLNEED
#endif
#if !defined(SEEK_CUR) || (SEEK_CUR) != (1)
#error failed_SEEK_CUR
#endif
#if !defined(SEEK_END) || (SEEK_END) != (2)
#error failed_SEEK_END
#endif
#if !defined(SEEK_SET) || (SEEK_SET) != (0)
#error failed_SEEK_SET
#endif
#if !defined(S_IFBLK) || (S_IFBLK) != (24576)
#error failed_S_IFBLK
#endif
#if !defined(S_IFCHR) || (S_IFCHR) != (8192)
#error failed_S_IFCHR
#endif
#if !defined(S_IFDIR) || (S_IFDIR) != (16384)
#error failed_S_IFDIR
#endif
#if !defined(S_IFIFO) || (S_IFIFO) != (4096)
#error failed_S_IFIFO
#endif
#if !defined(S_IFLNK) || (S_IFLNK) != (40960)
#error failed_S_IFLNK
#endif
#if !defined(S_IFMT) || (S_IFMT) != (61440)
#error failed_S_IFMT
#endif
#if !defined(S_IFREG) || (S_IFREG) != (32768)
#error failed_S_IFREG
#endif
#if !defined(S_IFSOCK) || (S_IFSOCK) != (49152)
#error failed_S_IFSOCK
#endif
#if !defined(S_IRGRP) || (S_IRGRP) != (32)
#error failed_S_IRGRP
#endif
#if !defined(S_IROTH) || (S_IROTH) != (4)
#error failed_S_IROTH
#endif
#if !defined(S_IRUSR) || (S_IRUSR) != (256)
#error failed_S_IRUSR
#endif
#if !defined(S_IRWXG) || (S_IRWXG) != (56)
#error failed_S_IRWXG
#endif
#if !defined(S_IRWXO) || (S_IRWXO) != (7)
#error failed_S_IRWXO
#endif
#if !defined(S_IRWXU) || (S_IRWXU) != (448)
#error failed_S_IRWXU
#endif
#if !defined(S_ISGID) || (S_ISGID) != (1024)
#error failed_S_ISGID
#endif
#if !defined(S_ISUID) || (S_ISUID) != (2048)
#error failed_S_ISUID
#endif
#if !defined(S_IWGRP) || (S_IWGRP) != (16)
#error failed_S_IWGRP
#endif
#if !defined(S_IWOTH) || (S_IWOTH) != (2)
#error failed_S_IWOTH
#endif
#if !defined(S_IWUSR) || (S_IWUSR) != (128)
#error failed_S_IWUSR
#endif
#if !defined(S_IXGRP) || (S_IXGRP) != (8)
#error failed_S_IXGRP
#endif
#if !defined(S_IXOTH) || (S_IXOTH) != (1)
#error failed_S_IXOTH
#endif
#if !defined(S_IXUSR) || (S_IXUSR) != (64)
#error failed_S_IXUSR
#endif
#if !defined(STDERR_FILENO) || (STDERR_FILENO) != (2)
#error failed_STDERR_FILENO
#endif
#if !defined(STDIN_FILENO) || (STDIN_FILENO) != (0)
#error failed_STDIN_FILENO
#endif
#if !defined(STDOUT_FILENO) || (STDOUT_FILENO) != (1)
#error failed_STDOUT_FILENO
#endif
#ifndef useconds_t
#error missing_type
#endif
long main(void) {
    { blkcnt_t v287; v287 = -1; if (sizeof(blkcnt_t) != 8 || (v287 < 1) != 1) return 1; }
    { blksize_t v288; v288 = -1; if (sizeof(blksize_t) != 8 || (v288 < 1) != 1) return 1; }
    { clock_t v289; v289 = -1; if (sizeof(clock_t) != 8 || (v289 < 1) != 1) return 1; }
    { clockid_t v290; v290 = -1; if (sizeof(clockid_t) != 4 || (v290 < 1) != 1) return 1; }
    { dev_t v291; v291 = -1; if (sizeof(dev_t) != 8 || (v291 < 1) != 0) return 1; }
    { fsblkcnt_t v292; v292 = -1; if (sizeof(fsblkcnt_t) != 8 || (v292 < 1) != 0) return 1; }
    { fsfilcnt_t v293; v293 = -1; if (sizeof(fsfilcnt_t) != 8 || (v293 < 1) != 0) return 1; }
    { gid_t v294; v294 = -1; if (sizeof(gid_t) != 4 || (v294 < 1) != 0) return 1; }
    { id_t v295; v295 = -1; if (sizeof(id_t) != 4 || (v295 < 1) != 0) return 1; }
    { ino_t v296; v296 = -1; if (sizeof(ino_t) != 8 || (v296 < 1) != 0) return 1; }
    { mode_t v297; v297 = -1; if (sizeof(mode_t) != 4 || (v297 < 1) != 0) return 1; }
    { nlink_t v298; v298 = -1; if (sizeof(nlink_t) != 8 || (v298 < 1) != 0) return 1; }
    { off_t v299; v299 = -1; if (sizeof(off_t) != 8 || (v299 < 1) != 1) return 1; }
    { pid_t v300; v300 = -1; if (sizeof(pid_t) != 4 || (v300 < 1) != 1) return 1; }
    { time_t v301; v301 = -1; if (sizeof(time_t) != 8 || (v301 < 1) != 1) return 1; }
    { uid_t v302; v302 = -1; if (sizeof(uid_t) != 4 || (v302 < 1) != 0) return 1; }
    if (AT_EACCESS != (512)) return 1;
    if (AT_FDCWD != (-100)) return 1;
    if (AT_REMOVEDIR != (512)) return 1;
    if (AT_SYMLINK_FOLLOW != (1024)) return 1;
    if (AT_SYMLINK_NOFOLLOW != (256)) return 1;
    if (FD_CLOEXEC != (1)) return 1;
    if (F_DUPFD != (0)) return 1;
    if (F_DUPFD_CLOEXEC != (1030)) return 1;
    if (F_EXLCK != (4)) return 1;
    if (F_GETFD != (1)) return 1;
    if (F_GETFL != (3)) return 1;
    if (F_GETLK != (5)) return 1;
    if (F_GETLK64 != (5)) return 1;
    if (F_GETOWN != (9)) return 1;
    if (F_RDLCK != (0)) return 1;
    if (F_SETFD != (2)) return 1;
    if (F_SETFL != (4)) return 1;
    if (F_SETLK != (6)) return 1;
    if (F_SETLK64 != (6)) return 1;
    if (F_SETLKW != (7)) return 1;
    if (F_SETLKW64 != (7)) return 1;
    if (F_SETOWN != (8)) return 1;
    if (F_SHLCK != (8)) return 1;
    if (F_UNLCK != (2)) return 1;
    if (F_WRLCK != (1)) return 1;
    if (O_ACCMODE != (3)) return 1;
    if (O_APPEND != (1024)) return 1;
    if (O_ASYNC != (8192)) return 1;
    if (O_CLOEXEC != (524288)) return 1;
    if (O_CREAT != (64)) return 1;
    if (O_DIRECTORY != (65536)) return 1;
    if (O_DSYNC != (4096)) return 1;
    if (O_EXCL != (128)) return 1;
    if (O_FSYNC != (1052672)) return 1;
    if (O_NDELAY != (2048)) return 1;
    if (O_NOCTTY != (256)) return 1;
    if (O_NOFOLLOW != (131072)) return 1;
    if (O_NONBLOCK != (2048)) return 1;
    if (O_RDONLY != (0)) return 1;
    if (O_RDWR != (2)) return 1;
    if (O_RSYNC != (1052672)) return 1;
    if (O_SYNC != (1052672)) return 1;
    if (O_TRUNC != (512)) return 1;
    if (O_WRONLY != (1)) return 1;
    if (POSIX_FADV_DONTNEED != (4)) return 1;
    if (POSIX_FADV_NOREUSE != (5)) return 1;
    if (POSIX_FADV_NORMAL != (0)) return 1;
    if (POSIX_FADV_RANDOM != (1)) return 1;
    if (POSIX_FADV_SEQUENTIAL != (2)) return 1;
    if (POSIX_FADV_WILLNEED != (3)) return 1;
    if (SEEK_CUR != (1)) return 1;
    if (SEEK_END != (2)) return 1;
    if (SEEK_SET != (0)) return 1;
    if (S_IFBLK != (24576)) return 1;
    if (S_IFCHR != (8192)) return 1;
    if (S_IFDIR != (16384)) return 1;
    if (S_IFIFO != (4096)) return 1;
    if (S_IFLNK != (40960)) return 1;
    if (S_IFMT != (61440)) return 1;
    if (S_IFREG != (32768)) return 1;
    if (S_IFSOCK != (49152)) return 1;
    if (S_IRGRP != (32)) return 1;
    if (S_IROTH != (4)) return 1;
    if (S_IRUSR != (256)) return 1;
    if (S_IRWXG != (56)) return 1;
    if (S_IRWXO != (7)) return 1;
    if (S_IRWXU != (448)) return 1;
    if (S_ISGID != (1024)) return 1;
    if (S_ISUID != (2048)) return 1;
    if (S_IWGRP != (16)) return 1;
    if (S_IWOTH != (2)) return 1;
    if (S_IWUSR != (128)) return 1;
    if (S_IXGRP != (8)) return 1;
    if (S_IXOTH != (1)) return 1;
    if (S_IXUSR != (64)) return 1;
    if (STDERR_FILENO != (2)) return 1;
    if (STDIN_FILENO != (0)) return 1;
    if (STDOUT_FILENO != (1)) return 1;
    { useconds_t v381; v381 = -1; if (sizeof(useconds_t) != 4 || (v381 < 1) != 0) return 1; }
    return 0;
}
