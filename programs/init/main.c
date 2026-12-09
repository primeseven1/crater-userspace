#include "errno.h"
#include "init.h"

static inline uint64_t read_tsc(void) {
	uint32_t lo, hi;
	__asm__ __volatile__("rdtsc" : "=a"(lo), "=d"(hi));
	return ((uint64_t)hi << 32) | lo;
}

static inline uint64_t mix64(uint64_t x) {
	x += 0x9E3779B97F4A7C15ull;
	x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull;
	x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
	return x ^ (x >> 31);
}

int main(void) {
	char buf[128];
	while (1) {
		const char* guess_msg = "Guess a number between 1 and 100 (5 retries): ";
		write(1, guess_msg, __builtin_strlen(guess_msg));

		int retries = 5;
		int64_t random = mix64(read_tsc()) % 100;
		while (1) {
			long count = read(0, buf, sizeof(buf) - 1);
			if (count <= 0) {
				const char* failed_read_msg = "Failed to read\n";
				write(1, failed_read_msg, __builtin_strlen(failed_read_msg));
				return 1;
			}

			buf[count] = '\0';
			buf[count - 1] = '\0';

			long long num;
			int err = _strtoll(buf, 10, &num);
			if (err == -ERANGE) {
				const char* why_big_number_msg = "Why such a big number?\nTry again: ";
				write(1, why_big_number_msg, __builtin_strlen(why_big_number_msg));
				continue;
			} else if (err == -EINVAL) {
				const char* inval_number_msg = "Invalid number\nTry again: ";
				write(1, inval_number_msg, __builtin_strlen(inval_number_msg));
				continue;
			}

			if (num == random) {
				const char* gotit = "You got it\n";
				write(1, gotit, __builtin_strlen(gotit));
				break;
			}

			if (retries-- == 0) {
				char buf[128] = "you failed, the number was ";
				size_t len = strlen(buf);
				ulltostr(buf + len, random, 10, sizeof(buf) - len);
				len = strlen(buf);
				buf[len] = '\n';
				buf[len + 1] = '\0';
				write(1, buf, len + 1);
				break;
			}

			if (num > random) {
				const char* less = "The number is less\nTry again: ";
				write(1, less, __builtin_strlen(less));
			} else {
				const char* more = "The number is more\nTry again: ";
				write(1, more, __builtin_strlen(more));
			}
		}
	}
	return 0;
}
