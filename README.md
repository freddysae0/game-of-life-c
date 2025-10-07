# Conway's Game of Life (in C)

A colorful, terminal-based implementation of Conway's Game of Life in C with age-based coloring and dynamic terminal sizing.

![Game of Life Demo](demo.gif)

> *Watch as cells evolve through generations with beautiful age-based colors!*

## Features

- **Age-based coloring**: Cells change color based on how long they've been alive
  - 🔵 **Cyan**: Newborn (1-2 generations)
  - 🟢 **Green**: Young (3-5 generations)
  - 🟡 **Yellow**: Mature (6-10 generations)
  - 🟣 **Magenta**: Old (11-20 generations)
  - 🔴 **Red**: Ancient (20+ generations)

- **Dynamic terminal sizing**: Automatically adapts to your terminal window size
- **Clean exit**: Press `Ctrl+C` to exit gracefully with proper memory cleanup

## Rules of Conway's Game of Life

The Game of Life is a cellular automaton created by mathematician John Conway in 1970. It consists of a grid of cells that can be either alive or dead. The state of each cell evolves according to these simple rules:

1. **Survival**: Any live cell with 2 or 3 live neighbors survives to the next generation
2. **Death by isolation**: Any live cell with fewer than 2 live neighbors dies (underpopulation)
3. **Death by overcrowding**: Any live cell with more than 3 live neighbors dies (overpopulation)
4. **Birth**: Any dead cell with exactly 3 live neighbors becomes alive (reproduction)

These simple rules create complex and fascinating patterns, including:
- **Still lifes**: Patterns that don't change (e.g., blocks, beehives)
- **Oscillators**: Patterns that repeat after a few generations (e.g., blinkers, pulsars)
- **Spaceships**: Patterns that move across the grid (e.g., gliders)

## Requirements

- **C Compiler**: GCC or any C99-compatible compiler
- **Unix-like OS**: macOS, Linux, or WSL on Windows
- **Terminal**: Any terminal that supports ANSI escape codes

## Installation & Running

### Option 1: Using the start script (Recommended)

1. Give execution permissions to the start script:
```bash
chmod +x start.sh
```

2. Run the game:
```bash
./start.sh
```

### Option 2: Manual compilation

1. Compile the program:
```bash
gcc game_of_life.c -o game_of_life
```

2. Run the game:
```bash
./game_of_life
```

## Controls

- **Ctrl+C**: Exit the game and clean up memory

## How It Works

The program:
1. Detects your terminal size automatically
2. Creates a grid that fits your terminal window
3. Initializes the grid with random alive/dead cells
4. Updates the grid every 200ms following Conway's rules
5. Colors cells based on their age (how many generations they've survived)

## Technical Details

- **Language**: C
- **Memory Management**: Dynamic allocation with proper cleanup on exit
- **Signal Handling**: Captures SIGINT (Ctrl+C) for graceful shutdown
- **Display**: Uses ANSI escape codes for colors and screen clearing
- **Grid Topology**: Toroidal (edges wrap around)

## Files

- `game_of_life.c` - Main source code
- `start.sh` - Convenience script to compile and run
- `.gitignore` - Excludes the compiled binary from version control
- `README.md` - This file

## Customization

You can modify these parameters in the code:

- **Update speed**: Change `usleep(200000)` in `main_game_loop()` (value in microseconds)
- **Color thresholds**: Modify the age ranges in `get_color_for_age()`
- **Minimum grid size**: Adjust the minimum values in `get_terminal_size()`

## License

Free to use and modify.

## Author

Created as a demonstration of cellular automata and C programming.

---

**Enjoy watching life evolve! 🧬**
