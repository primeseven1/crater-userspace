OUTPUT := ../../root/sbin/init

$(OUTPUT): start.S main.c util.c
	clang -g start.S main.c util.c -o $@ -nostdlib -fno-stack-protector -static -Wall -Wextra
