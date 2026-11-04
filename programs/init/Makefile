OUTPUT := ../../root/sbin/init

$(OUTPUT): init.S
	clang $< -o $@ -nostdlib -static
