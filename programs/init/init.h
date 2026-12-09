#pragma once

#include "errno.h"

typedef __INT8_TYPE__ int8_t;
typedef __UINT8_TYPE__ uint8_t;
typedef __INT32_TYPE__ int32_t;
typedef __UINT32_TYPE__ uint32_t;
typedef __INT64_TYPE__ int64_t;
typedef __UINT64_TYPE__ uint64_t;

typedef long ssize_t;
typedef unsigned long size_t;
#define bool _Bool

#define ULLONG_MAX ((unsigned long long)-1)
#define LLONG_MAX ((long long)(ULLONG_MAX >> 1))
#define LLONG_MIN (-LLONG_MAX - 1)

long syscall(unsigned long nr, long rdi, long rsi, long rdx, long r10, long r8, long r9);
long sched_yeild(void);
long read(int fd, void* buf, size_t len);
long write(int fd, const void* buf, size_t len);

size_t strlen(const char* str);
int _strtoull(const char* str, unsigned int base, unsigned long long* res);
int _strtoll(const char* str, unsigned int base, long long* res);

int ulltostr(char* dest, unsigned long long x, unsigned int base, size_t dsize);
