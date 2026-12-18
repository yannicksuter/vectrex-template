# File name of your game, used for everything in build/
NAME = mygame

ASM       = lwasm
ASMFLAGS  = --6809 --format=raw
MAME      = mame
# The data plugin fails to load in MAME 0.289 and the game does not need it
MAMEFLAGS = -window -skip_gameinfo -noplugin data

ROM = build/$(NAME).bin
PAD = build/$(NAME)-32k.bin
SRC = $(wildcard src/*.asm src/*.inc)
MAX = 32768

all: $(ROM)

$(ROM): $(SRC) Makefile
	@mkdir -p build
	cd src && $(ASM) $(ASMFLAGS) --output=../$@ --list=../build/$(NAME).lst \
		--symbols --map=../build/$(NAME).map main.asm
	@size=$$(wc -c < $@); echo "$@: $$((size)) of $(MAX) bytes"; \
	if [ $$size -gt $(MAX) ]; then echo "ROM is too big"; rm -f $@; exit 1; fi

# Same ROM filled up to 32 KB with $FF, for an EPROM programmer
pad: $(PAD)

$(PAD): $(ROM)
	@head -c $(MAX) /dev/zero | tr '\000' '\377' > $@
	@dd if=$(ROM) of=$@ conv=notrunc 2>/dev/null
	@echo "$@"

run: $(ROM)
	$(MAME) vectrex -cart $(ROM) $(MAMEFLAGS)

debug: $(ROM)
	$(MAME) vectrex -cart $(ROM) $(MAMEFLAGS) -debug

clean:
	rm -rf build

.PHONY: all pad run debug clean
