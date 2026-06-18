# CHIP-8 Game: CUBE8.ch8

## Overview
A simple interactive CHIP-8 game demonstrating the emulator's capabilities with sprite drawing, animation loops, and game logic.

## Game Features

### What the Game Does:
- **Player Paddle**: A horizontal line at the bottom of the screen (position V0, V1)
- **Falling Block**: A moving block that falls from the top of the screen (position V2, V3)
- **Animation Loop**: Continuous rendering with real-time display updates
- **Collision Detection**: Uses CHIP-8 sprite drawing with VF carry flag for collision

## How to Run

```bash
./chip8 ./example/CUBE8.ch8
```

## Controls
- Press any key to see the game respond
- The block will continuously fall and reset

## CHIP-8 Bytecode

The game is written in CHIP-8 machine code and includes:

### Initialization (0x200-0x208)
```
60 1F  - V0 = 31 (player X position)
61 1F  - V1 = 31 (player Y position)
62 10  - V2 = 16 (block X position)
63 00  - V3 = 0  (block Y position)
```

### Main Game Loop (0x20A)
1. Clear display
2. Draw player paddle sprite at (V0, V1)
3. Draw falling block sprite at (V2, V3)
4. Move block downward (V3 += 5)
5. Check if block reached bottom
6. Reset block and loop

### Sprites
- **Block Sprite** (0x228): 4x4 solid square
- **Player Sprite** (0x230): 8x4 horizontal paddle

## Display
- Screen Resolution: 64x64 pixels (displayed at 640x320 in window with 10x scale)
- Rendered in green pixels on black background

## Emulator Features Used
- ✅ Program counter (PC) and instruction fetch
- ✅ Registers (V0-V3 for game logic)
- ✅ Index register (I) for sprite addressing
- ✅ Opcode execution and decoding
- ✅ Display memory management
- ✅ Sprite drawing with collision detection

## Extension Ideas

To enhance the game, you could:
1. Add keyboard input to move the paddle (using 0xFX0A opcode)
2. Implement score tracking with registers
3. Add multiple falling blocks
4. Implement classic games like PONG or BREAKOUT

## Technical Details

| Component | Value |
|-----------|-------|
| File Size | 256 bytes |
| Program Start | 0x200 |
| Sprite Data | 0x228 onwards |
| Memory Used | < 1KB |
