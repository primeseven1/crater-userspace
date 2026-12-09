#include "init.h"

void* memcpy(void* dest, const void* src, size_t count) {
	uint8_t* d = dest;
	const uint8_t* s = src;

	while (count--)
		*d++ = *s++;

	return dest;
}

long syscall(unsigned long nr, long rdi, long rsi, long rdx, long r10, long r8, long r9) {
	long ret;
	register long r10_ __asm__("r10") = r10;
	register long r8_ __asm__("r8") = r8;
	register long r9_ __asm__("r9") = r9;
	__asm__ volatile("syscall"
			: "=a"(ret)
			: "a"(nr), "D"(rdi), "S"(rsi), "d"(rdx), "r"(r10_), "r"(r8_), "r"(r9_)
			: "rcx", "r11", "memory");
	return ret;
}

long sched_yeild(void) {
	return syscall(1, 0, 0, 0, 0, 0, 0);
}

long read(int fd, void* buf, size_t len) {
	return syscall(4, fd, (long)buf, len, 0, 0, 0);
}

long write(int fd, const void* buf, size_t len) {
	return syscall(7, fd, (long)buf, len, 0, 0, 0);
}

size_t strlen(const char* str) {
	size_t len = 0;
	while (str[len] != '\0')
		len++;
	return len;
}

static inline bool isdigit(char c) {
	return (c >= '0' && c <= '9');
}

static inline bool isxdigit(char c) {
	return (isdigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'));
}

static inline char tolower(char c) {
	return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c;
}

static inline bool isspace(char c) {
	return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r');
}

int _strtoull(const char* str, unsigned int base, unsigned long long* res) {
	if (!str)
		return -EINVAL;

	while (isspace(*str))
		str++;
	if (!*str || *str == '-')
		return -EINVAL;
	if (*str == '+')
		str++;

	if (base == 0) {
		if (*str == '0') {
			if (str[1] == 'x' || str[1] == 'X') {
				base = 16;
				str += 2;
			} else {
				base = 8;
				str++;
			}
		} else {
			base = 10;
		}
	}

	if (base < 2 || base > 16 || !*str)
		return -EINVAL;

	unsigned long long x = 0;
	for (; *str; str++) {
		int digit;
		if (isdigit(*str))
			digit = *str - '0';
		else if (isxdigit(*str))
			digit = (tolower(*str) - 'a') + 10;
		else
			return -EINVAL;

		if (digit >= (int)base)
			return -EINVAL;
		if (x > (ULLONG_MAX - digit) / (unsigned long long)base)
			return -ERANGE;
		x = x * base + digit;
	}

	*res = x;
	return 0;
}

int _strtoll(const char* str, unsigned int base, long long* res) {
	if (!str)
		return -EINVAL;
	while (isspace(*str))
		str++;
	if (!*str)
		return -EINVAL;

	int neg = 0;
	if (*str == '-') {
		neg = 1;
		str++;
	} else if (*str == '+') {
		str++;
	}

	unsigned long long tmp;
	int ret = _strtoull(str, base, &tmp);
	if (ret)
		return ret;

	if (neg) {
		if (tmp > (unsigned long long)LLONG_MAX + 1ull)
			return -ERANGE;
		*res = -(long long)tmp;
	} else {
		if (tmp > (unsigned long long)LLONG_MAX)
			return -ERANGE;
		*res = (long long)tmp;
	}

	return 0;
}

int ulltostr(char* dest, unsigned long long x, unsigned int base, size_t dsize) {
	if (dsize == 0)
		return -EOVERFLOW;
	*dest = '\0';
	if (dsize == 1)
		return -EOVERFLOW;
	const char* digits = "0123456789abcdef";
	if (base < 2 || base > __builtin_strlen(digits))
		return -EINVAL;

	/* Do the actual conversion */
	char* d = dest;
	do {
		if (dsize == 1)
			break;
		*d++ = digits[x % base];
		x /= base;
		dsize--;
	} while (x);
	*d = '\0';

	/* Make sure the conversion wasn't cut off by dsize */
	if (x)
		return -EOVERFLOW;

	/* Now reverse the string */
	d--;
	while (dest < d) {
		char tmp = *dest;
		*dest++ = *d;
		*d-- = tmp;
	}

	return 0;
}
