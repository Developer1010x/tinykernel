CC      = gcc
CFLAGS  = -m32 -std=gnu11 -ffreestanding -fno-pie -fno-stack-protector -fno-asynchronous-unwind-tables -mgeneral-regs-only -O2 -Wall -Wextra
OBJS    = src/boot.o src/kernel.o src/console.o src/shell.o

kernel.elf: $(OBJS) linker.ld
	ld -m elf_i386 -T linker.ld -o $@ $(OBJS)

src/%.o: src/%.c src/*.h
	$(CC) $(CFLAGS) -c $< -o $@

src/%.o: src/%.S
	$(CC) $(CFLAGS) -c $< -o $@

run: kernel.elf
	qemu-system-i386 -kernel kernel.elf -serial stdio

clean:
	rm -f $(OBJS) kernel.elf

.PHONY: run clean
