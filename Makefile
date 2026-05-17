AS = nasm
CXX ?= i686-elf-g++
LD ?= i686-elf-ld
ISO_TOOL ?= xorriso -as mkisofs


CXXFLAGS = -Wall -m32 -ffreestanding -fno-asynchronous-unwind-tables -fno-pie -fno-stack-protector -fno-exceptions -fno-rtti -c
LDFLAGS = -m elf_i386 -T link.ld --oformat binary

# Automatically generate lists of sources using wildcards .
AS_SOURCES = $(wildcard kernel/core/*.asm kernel/drivers/*.asm)
C_SOURCES = $(wildcard kernel/*.cpp kernel/core/*.cpp kernel/drivers/*.cpp kernel/mm/*.cpp kernel/proc/*.cpp kernel/sys/*.cpp)
HEADERS = $(wildcard kernel/*.h kernel/core/*.h kernel/drivers/*.h kernel/mm/*.h kernel/proc/*.h kernel/sys/*.h)
# TODO : Make sources dep on all header files .


# Convert the *.cpp filenames to *.o to give a list of object files to build
OBJ = ${C_SOURCES:.cpp=.o}
ASOBJ = ${AS_SOURCES:.asm=.o}

all : os.iso

os.iso : kernel.img
	mkdir -p iso
	cp $< iso
	$(ISO_TOOL) -o $@ -V MiniOS -b $< iso

# Run qemu to simulate booting of our code .
run : all
	qemu-system-x86_64 -monitor stdio -boot d -cdrom os.iso -m 1024M

# This is the actual disk image that the computer loads ,
# which is the combination of our compiled bootsector and kernel cat $^ > kernel.img
kernel.img : bin/bootsect.bin bin/kernel.bin
	dd if=/dev/zero of=kernel.img bs=512 count=2880

	# seek=N: skip N obs-sized (default 512b) blocks at start of output
	dd seek=0 conv=notrunc if=bin/bootsect.bin of=kernel.img bs=512 count=1
	dd seek=1 conv=notrunc if=bin/kernel.bin of=kernel.img bs=512 count=31

# This builds the binary of our kernel from two object files :
# - the kernel_entry , which jumps to main() in our kernel
# - the compiled C++ kernel
bin/kernel.bin : kernel/kernel_entry.o ${ASOBJ} ${OBJ}
	mkdir -p bin
	$(LD) $(LDFLAGS) $^ -o $@

# Build our kernel object file .
%.o : %.cpp ${HEADERS}
	$(CXX) $(CXXFLAGS) $< -o $@

%.o : %.asm
	$(AS) -f elf32 $< -o $@
# Build our kernel entry object file .
kernel/kernel_entry.o : kernel/kernel_entry.asm
	$(AS) -f elf32 $< -o $@

# Assemble the boot sector to raw machine code
# The -I options tells nasm where to find our useful assembly
# routines that we include in bootsect.asm
bin/%.bin : boot/%.asm
	mkdir -p bin
	$(AS) $< -f bin -o $@

# Clear away all generated files . // Change it to work on windows
clean :
	rm -fr bin/*.bin bin/*.elf *.dis kernel.img iso/kernel.img os.iso
	rm -fr kernel/kernel_entry.o ${OBJ} ${ASOBJ}

# Disassemble our kernel - might be useful for debugging .
image.dis : kernel.img
	ndisasm -b 32 $< > $@
