# Vectrex template

A starting point for Vectrex games in 6809 assembly. It builds a cartridge ROM
that shows some text and a ship you can fly with the stick.

<p align="center">
  <img src="docs/screenshot.png" width="300" alt="Text and a ship on a Vectrex screen">
</p>

## What you need

- `make`
- [LWTOOLS](http://www.lwtools.ca/), for the assembler `lwasm`
- [MAME](https://www.mamedev.org/), to run the ROM
- The Vectrex BIOS, `exec_rom.bin`, in MAME's `roms/vectrex/` folder. It is not
  part of this repo.

## Start a game

1. Click **Use this template** on GitHub and clone your new repo.
2. Set `NAME` in the `Makefile`. It becomes the file name of the ROM.
3. Set the title in the cartridge header at the top of `src/main.asm`.
4. `make run`

| Command | Does |
| --- | --- |
| `make` | Builds `build/mygame.bin`, plus a listing and a symbol map |
| `make run` | Builds and starts it in MAME |
| `make debug` | The same, with the MAME debugger |
| `make pad` | Fills the ROM up to 32 KB for an EPROM programmer |
| `make clean` | Deletes `build/` |

In VS Code, Ctrl+Shift+B builds and marks errors in the source.

In MAME, the stick and buttons are mapped under Tab > Input Settings.

## Files

| File | Content |
| --- | --- |
| `src/main.asm` | Cartridge header, frame loop, the example |
| `src/ram.inc` | Your variables |
| `src/vectrex.inc` | BIOS routines, BIOS variables, hardware registers |

## Good to know

- The CPU is a 68A09 at 1.5 MHz. At 50 frames per second you have 30,000 cycles
  per frame for logic and drawing together. Take longer and the picture flickers.
- There is 1 KB of RAM, 874 bytes of it for you and the stack.
- The screen is redrawn every frame. Nothing stays on it by itself.
- Coordinates are y first, then x, from -128 to 127, with 0,0 in the centre.
- Moves are relative to the beam. Call `Reset0Ref` before each object, or it
  drifts on a real Vectrex. Emulators often hide this.
- A line's length is its y,x step times the scale in `VIA_t1_cnt_lo`.
- The Makefile passes `--6809` to `lwasm`. Without it, 6309 instructions build
  fine and crash on the console.
- Keep the `setdp $D0` line in `main.asm`. Without it, `lwasm` assumes page 0 and
  a `jsr` to a label below `$0100` jumps to the wrong place. If you call
  `DP_to_C8`, write `setdp $C8` after it, and `setdp $D0` once you switch back.
- The BIOS text routines cannot print a single character: it comes out wrong and
  takes half a frame. Put a blank in front.
- The Makefile stops if the ROM is over 32 KB.

## License

[MIT No Attribution](LICENSE). Use it for anything, including games you sell. No
credit needed.

`vectrex.inc` uses the names from Bruce Tomlin's BIOS disassembly.
