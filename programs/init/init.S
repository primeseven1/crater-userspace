.data
msg:
	.string "Hello world!\n"
.equ msg_len, . - msg - 1

.text
.code64
.globl _start
_start:
	movq $2, %rax /* write syscall */
	movq $1, %rdi /* stdout */
	leaq msg(%rip), %rsi
	movq $msg_len, %rdx
	syscall
1:
	jmp 1b
