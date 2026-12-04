.data
msg:
	.string "Hello world!\n"
.equ msg_len, . - msg - 1

.text
.code64
.globl _start
_start:
	call main
	movq %rax, %rdi
	movq $0, %rax
	syscall
	int3
