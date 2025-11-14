#ifndef MLIBC_STAT_INTERNAL_H
#define MLIBC_STAT_INTERNAL_H

#include <sys/stat.h>

struct __mlibc_kernel_stat64 {
  dev_t st_dev;
  unsigned short __pad1;
  unsigned int __st_ino;
  mode_t st_mode;
  nlink_t st_nlink;
  uid_t st_uid;
  gid_t st_gid;
  dev_t st_rdev;
  unsigned short __pad2;
  long long st_size;
  blksize_t st_blksize;
  long long st_blocks;
  struct timespec st_atim;
  struct timespec st_mtim;
  struct timespec st_ctim;
  unsigned long long st_ino;
};

static inline void
__mlibc_convert_stat(struct stat *dest,
                     const struct __mlibc_kernel_stat64 *src) {
  dest->st_dev = src->st_dev;
  dest->__pad1 = 0;
  dest->st_ino = (ino_t)src->st_ino;
  dest->st_mode = src->st_mode;
  dest->st_nlink = src->st_nlink;
  dest->st_uid = src->st_uid;
  dest->st_gid = src->st_gid;
  dest->st_rdev = src->st_rdev;
  dest->__pad2 = 0;
  dest->st_size = (off_t)src->st_size;
  dest->st_blksize = src->st_blksize;
  dest->st_blocks = (blkcnt_t)src->st_blocks;
  dest->st_atim = src->st_atim;
  dest->st_mtim = src->st_mtim;
  dest->st_ctim = src->st_ctim;
  dest->__glibc_reserved4 = 0;
  dest->__glibc_reserved5 = 0;
}

#endif /* MLIBC_STAT_INTERNAL_H */
