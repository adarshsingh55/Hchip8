# PONG Game - CHIP-8 Edition

## Overview
A classic PONG game implemented in CHIP-8 bytecode. Features two paddles and a bouncing ball with collision detection.

## Game Layout

```
┌─────────────────────────┐
│ L                     R │
│ P                     P │
│ A          ●           A │
│ D                     D │
│ D                     D │
│ L                     R │
└─────────────────────────┘
```

- **Left Paddle (L)**: Fixed at X=2, Y position tracked
- **Right Paddle (R)**: Fixed at X=60, Y position tracked  
- **Ball (●)**: Starts at center (31, 15), bounces around

## How to Run

```bash
cd /home/adarsh/Documents/Project1/projects/Hchip8
./chip8 example/PONG.ch8
```

## Game Features

### Core Mechanics
- ✅ Two vertical paddles (left and right sides)
- ✅ Ball bouncing from center
- ✅ Collision detection with:
  - Top wall (Y <= 1)
  - Bottom wall (Y >= 30)
  - Left paddle (X = 2-5)
  - Right paddle (X = 60)
- ✅ Ball velocity changes on collision
- ✅ Real-time animation loop

### Display
- **Resolution**: 64x64 pixels (rendered at 640x320 window)
- **Colors**: Green pixels on black background
- **Frame Rate**: ~60 FPS with 10x pixel scaling

## CHIP-8 Implementation Details

### Registers Used
| Register | Purpose |
|----------|---------|
| V0 | Left paddle Y position |
| V1 | Right paddle Y position |
| V2 | Ball X position |
| V3 | Ball Y position |
| V4 | Ball X velocity |
| V5 | Ball Y velocity |

### Memory Layout
| Address | Content |
|---------|---------|
| 0x200   | Game initialization code |
| 0x20C   | Main game loop |
| 0x238   | Ball sprite data (2x4) |
| 0x240   | Paddle sprite data (2x4) |

### Game Loop Operations
1. **Clear Display** (0x00E0)
2. **Draw Left Paddle** at (2, V0)
3. **Draw Right Paddle** at (60, V1)
4. **Draw Ball** at (V2, V3)
5. **Update Ball Position** (V2 += V4, V3 += V5)
6. **Check Collisions**:
   - Top/Bottom walls: Reverse Y velocity
   - Left/Right paddles: Reverse X velocity
7. **Loop Back** to step 1

### Opcodes Demonstrated
- `00E0` - Clear display
- `6XNN` - Set register
- `8XYn` - Arithmetic operations
- `A2NN` - Set index register
- `DXYn` - Draw sprite
- `3XNN` - Skip if equal
- `12XX` - Jump to address

## File Specifications

- **File**: `example/PONG.ch8`
- **Size**: 512 bytes
- **Format**: Binary CHIP-8 executable
- **Start Address**: 0x200

## Extending the Game

Possible enhancements:
1. Add keyboard control to move paddles (using 0xFX0A)
2. Implement score tracking
3. Add ball speed acceleration
4. Create AI for one paddle
5. Add sound effects (using sound timer 0xFX18)
6. Multiple game difficulties
7. Ball rotation or spin effects

## Technical Notes

- Ball velocity uses simple increment/decrement (±1 per cycle)
- Collision detection uses simple boundary checking
- Paddles are static in X (only track Y for future input)
- Sprites are drawn with XOR mode (0xDXYn)
- Game runs at approximately 500 cycles/second

## Troubleshooting

If the game doesn't display:
1. Verify SDL2 library is installed: `dpkg -l | grep libsdl2`
2. Check emulator compiled successfully: `ls -la chip8`
3. Verify PONG.ch8 exists: `ls -la example/PONG.ch8`
4. Check file permissions on the executable

Enjoy your PONG game! 🎮
