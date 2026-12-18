.DEFAULT_GOAL := build

CONFIG := ose.conf
include $(CONFIG)
# RAM_SIZE is in bytes in both C and NASM.
RAM_SIZE := $(shell expr $(RAM_SIZE_MIB) \* 1048576)
RAM_FLAG := -DRAM_SIZE=$(RAM_SIZE)

KERNEL_C_SOURCES := $(shell find src -type f -name '*.c' ! -name '*.php.*' | sort)
BOOT_ASM_SOURCE := src/system/boot.asm
PHP_TEMPLATE_SOURCES := $(shell find src -type f -name '*.php.*' | sort)
PHP_TEMPLATE_OUTPUTS := $(foreach source,$(PHP_TEMPLATE_SOURCES),meta/$(notdir $(subst .php.,.,$(source))))
GENERATED_C_SOURCES := $(filter %.c,$(PHP_TEMPLATE_OUTPUTS))
GENERATED_ASM_SOURCES := $(filter %.asm,$(PHP_TEMPLATE_OUTPUTS))
KERNEL_ASM_SOURCES := $(shell find src -type f -name '*.asm' ! -name '*.php.*' ! -path '$(BOOT_ASM_SOURCE)' | sort)
KERNEL_HEADERS := $(shell find include -type f -name '*.h' | sort) $(filter %.h,$(PHP_TEMPLATE_OUTPUTS))
KERNEL_OBJECTS := $(patsubst src/%.c,build/%.o,$(KERNEL_C_SOURCES)) \
	$(patsubst src/%.asm,build/%.o,$(KERNEL_ASM_SOURCES)) \
	$(patsubst meta/%.c,build/meta/%.o,$(GENERATED_C_SOURCES)) \
	$(patsubst meta/%.asm,build/meta/%.o,$(GENERATED_ASM_SOURCES))
$(KERNEL_OBJECTS) build/boot.o: Makefile $(CONFIG)

DEBAG ?= 1
DEBAG_FLAG := $(if $(filter 1,$(DEBAG)),-DDEBAG,)

define PHP_TEMPLATE_RULE
meta/$(notdir $(subst .php.,.,$(1))): $(1)
	mkdir -p $$(@D)
	php $$< > $$@
endef
$(foreach source,$(PHP_TEMPLATE_SOURCES),$(eval $(call PHP_TEMPLATE_RULE,$(source))))

build/%.o: src/%.c $(KERNEL_HEADERS)
	mkdir -p $(@D)
	gcc -std=c99 -m32 -O2 -ffreestanding -no-pie -fno-pie -mno-sse -fno-stack-protector $(DEBAG_FLAG) $(RAM_FLAG) -Iinclude -Imeta -c $< -o $@

build/%.o: src/%.asm
	mkdir -p $(@D)
	nasm -f elf32 $(RAM_FLAG) $< -o $@

build/meta/%.o: meta/%.c $(KERNEL_HEADERS)
	mkdir -p $(@D)
	gcc -std=c99 -m32 -O2 -ffreestanding -no-pie -fno-pie -mno-sse -fno-stack-protector $(DEBAG_FLAG) $(RAM_FLAG) -Iinclude -Imeta -c $< -o $@

build/meta/%.o: meta/%.asm
	mkdir -p $(@D)
	nasm -f elf32 $(RAM_FLAG) $< -o $@

build/kernel_probe.elf: $(KERNEL_OBJECTS) | $(PHP_TEMPLATE_OUTPUTS)
	ld -m elf_i386 -Ttext 0x7E00 --unresolved-symbols=ignore-all --entry=0 $^ -o $@

build/kernel_probe.bin: build/kernel_probe.elf
	objcopy -O binary $< $@
	@printf 'Kernel size: %s bytes\n' "$$(stat -c %s $@)"

build/boot.o: $(BOOT_ASM_SOURCE) build/kernel_probe.bin
	nasm -f elf32 $(RAM_FLAG) -dSECTORS=$$(( ($$(stat -c %s build/kernel_probe.bin) + 511) / 512 )) $(BOOT_ASM_SOURCE) -o build/boot.o

build/os.bin: $(KERNEL_OBJECTS) build/boot.o src/link.ld | $(PHP_TEMPLATE_OUTPUTS)
	ld -m elf_i386 build/boot.o $(KERNEL_OBJECTS) -T src/link.ld -o build/os.elf
	objcopy -I elf32-i386 -O binary build/os.elf build/os.bin

build/disk.img: build/os.bin
	dd if=/dev/zero of=build/disk.img bs=512 count=2880
	dd if=build/os.bin of=build/disk.img conv=notrunc

build: build/disk.img

run: build
	qemu-system-i386 -cpu pentium2 -m $(RAM_SIZE_MIB)M -drive file=build/disk.img,format=raw,if=ide -device VGA

clean:
	rm -rf build
	rm -rf meta