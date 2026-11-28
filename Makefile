# Build with SGDK (Sega Genesis Development Kit)
# Set SGDK to your SGDK root (e.g. /opt/sgdk)
SGDK ?= /opt/sgdk

CC = $(SGDK)/bin/m68k-elf-gcc
INCLUDES = -I$(SGDK)/inc -Isrc
CFLAGS = -m68000 -Wall -O2 -c $(INCLUDES)
LDFLAGS = -T$(SGDK)/md.ld -nostdlib

SRC = src/main.c src/rotlib.c
OBJ = $(SRC:.c=.o)

rom.bin: $(OBJ)
	$(CC) $(LDFLAGS) $(OBJ) -o rom.elf
	$(SGDK)/bin/m68k-elf-objcopy -O binary rom.elf rom.bin

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f src/*.o rom.elf rom.bin