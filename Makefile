KERNEL_IMAGE := ./crater/crater

ISO_ROOT := tools/testing/iso
ISO_OUTPUT := tools/testing/crater.iso

.PHONY: all kernel kmenuconfig iso clean init

all: init initrd iso

initrd:
	./scripts/initrd.sh

init:
	make -C programs/init

kernel:
	make -C crater all

kmenuconfig:
	make -C crater menuconfig

iso: kernel
	@cp $(KERNEL_IMAGE) $(ISO_ROOT)
	@xorriso -as mkisofs -b boot/limine/limine-bios-cd.bin -no-emul-boot \
		-no-emul-boot -boot-load-size 4 -boot-info-table --efi-boot boot/limine/limine-uefi-cd.bin \
		--efi-boot-part --efi-boot-image --protective-msdos-label $(ISO_ROOT) -o $(ISO_OUTPUT) &> /dev/null
	@./tools/limine/limine bios-install $(ISO_OUTPUT) &> /dev/null
	@echo "[ISO] $(ISO_OUTPUT)"

clean:
	make -C crater clean
