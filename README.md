# Advent of Code solutions

My solutions to [Advent of Code](https://adventofcode.com) puzzles from 2024 and 2025, in C and C++.
Many of them build the data structure by hand (linked grids, linked lists, small state machines)
instead of going for the shortest answer.

## 2025

| Day | Puzzle | Part | Solution | Approach |
|---|---|---|---|---|
| 3 | [Lobby](https://adventofcode.com/2025/day/3) | 1 and 2 | [day03.cpp](2025/day03.cpp) | Greedy choice of the largest digit that leaves enough digits after it. |
| 4 | [Printing Department](https://adventofcode.com/2025/day/4) | 1 | [day04_part1.cpp](2025/day04_part1.cpp) | Counts neighbours on a grid stored as one string. |
| 4 | [Printing Department](https://adventofcode.com/2025/day/4) | 2 | [day04_part2.cpp](2025/day04_part2.cpp) | Repeats part 1, removing rolls until nothing changes. |
| 5 | [Cafeteria](https://adventofcode.com/2025/day/5) | 1 | [day05_part1.cpp](2025/day05_part1.cpp) | Tests each ID against the ranges. |
| 5 | [Cafeteria](https://adventofcode.com/2025/day/5) | 2 | [day05_part2.cpp](2025/day05_part2.cpp) | Merges overlapping ranges in repeated passes and adds up their lengths. |
| 6 | [Trash Compactor](https://adventofcode.com/2025/day/6) | 1 | [day06_part1.cpp](2025/day06_part1.cpp) | Reads the numbers row by row and combines them by column. |

## 2024

| Day | Puzzle | Part | Solution | Approach |
|---|---|---|---|---|
| 1 | [Historian Hysteria](https://adventofcode.com/2024/day/1) | 1 and 2 | [day01.c](2024/day01.c) | Merge sort (sorting.h), then distances and similarity of the two lists. |
| 2 | [Red-Nosed Reports](https://adventofcode.com/2024/day/2) | 1 and 2 | [day02.c](2024/day02.c) | Counts turning points in each report to decide which single level to drop. |
| 4 | [Ceres Search](https://adventofcode.com/2024/day/4) | 1 | [day04_part1.cpp](2024/day04_part1.cpp) | The grid is a web of nodes linked to their eight neighbours. "Spiders" crawl it recursively in one direction each, looking for XMAS. |
| 4 | [Ceres Search](https://adventofcode.com/2024/day/4) | 2 | [day04_part2.cpp](2024/day04_part2.cpp) | Spiders find MAS along the diagonals and leave a mark on the A; an X-MAS is an A marked twice. |
| 5 | [Print Queue](https://adventofcode.com/2024/day/5) | 2 | [day05_part2.cpp](2024/day05_part2.cpp) | Builds the correct order of each update directly from the rules that apply to it. |
| 6 | [Guard Gallivant](https://adventofcode.com/2024/day/6) | 1 | [day06_part1.cpp](2024/day06_part1.cpp) | The grid is a web of nodes linked to their eight neighbours. The guard walks it and marks the cells visited. |
| 6 | [Guard Gallivant](https://adventofcode.com/2024/day/6) | 2 | [day06_part2.cpp](2024/day06_part2.cpp) | Puts an obstacle on each cell of the original path in turn and checks whether the guard starts to loop. |
| 7 | [Bridge Repair](https://adventofcode.com/2024/day/7) | 2 | [day07_part2.cpp](2024/day07_part2.cpp) | Generates every value reachable with +, * and concatenation. |
| 8 | [Resonant Collinearity](https://adventofcode.com/2024/day/8) | 1 | [day08_part1.cpp](2024/day08_part1.cpp) | Vector arithmetic on every pair of antennas with the same frequency. |
| 8 | [Resonant Collinearity](https://adventofcode.com/2024/day/8) | 2 | [day08_part2.cpp](2024/day08_part2.cpp) | As part 1, stepping along the whole line through each pair. |
| 9 | [Disk Fragmenter](https://adventofcode.com/2024/day/9) | 1 | [day09_part1.cpp](2024/day09_part1.cpp) | Expands the disk map and moves single blocks. |
| 9 | [Disk Fragmenter](https://adventofcode.com/2024/day/9) | 2 | [day09_part2.cpp](2024/day09_part2.cpp) | The disk is a doubly linked list of files and gaps; whole files are moved. |
| 10 | [Hoof It](https://adventofcode.com/2024/day/10) | 1 | [day10_part1.cpp](2024/day10_part1.cpp) | Recursive spiders climb from 0 to 9; each trailhead marks the peaks it reached. |
| 10 | [Hoof It](https://adventofcode.com/2024/day/10) | 2 | [day10_part2.cpp](2024/day10_part2.cpp) | As part 1, counting every distinct trail. |
| 11 | [Plutonian Pebbles](https://adventofcode.com/2024/day/11) | 1 and 2 | [day11.c](2024/day11.c) | Keeps only distinct stones, each with a count, so 75 steps are as easy as 25. |
| 12 | [Garden Groups](https://adventofcode.com/2024/day/12) | 1 | [day12_part1.cpp](2024/day12_part1.cpp) | Recursive flood fill that counts area and perimeter. |
| 12 | [Garden Groups](https://adventofcode.com/2024/day/12) | 2 | [day12_part2.c](2024/day12_part2.c) | Recursive flood fill; the number of sides equals the number of corners, which are counted from the eight neighbours of each cell. |
| 13 | [Claw Contraption](https://adventofcode.com/2024/day/13) | 1 and 2 | [day13.cpp](2024/day13.cpp) | Solves each machine as a 2x2 linear system in integers (part 2 by default). |
| 14 | [Restroom Redoubt](https://adventofcode.com/2024/day/14) | 2 | [day14_part2.cpp](2024/day14_part2.cpp) | Looks for the first second at which the robots gather in a triangle. |
| 15 | [Warehouse Woes](https://adventofcode.com/2024/day/15) | 1 | [day15_part1.cpp](2024/day15_part1.cpp) | Recursive check whether a row of boxes can move. |
| 15 | [Warehouse Woes](https://adventofcode.com/2024/day/15) | 2 | [day15_part2.cpp](2024/day15_part2.cpp) | Recursive check and move for boxes two cells wide. |
| 16 | [Reindeer Maze](https://adventofcode.com/2024/day/16) | 1 and 2 | [day16.cpp](2024/day16.cpp) | Breadth-first search over position and direction, keeping the paths. |
| 18 | [RAM Run](https://adventofcode.com/2024/day/18) | 1 and 2 | [day18.cpp](2024/day18.cpp) | Recursive flood fill of the grid after every fallen byte. |
| 19 | [Linen Layout](https://adventofcode.com/2024/day/19) | 1 and 2 | [day19.cpp](2024/day19.cpp) | Strips towels from the front of each design and merges identical remainders, counting the ways to reach them. |
| 20 | [Race Condition](https://adventofcode.com/2024/day/20) | 1 | [day20_part1.cpp](2024/day20_part1.cpp) | Removes each wall in turn and repeats a recursive flood fill of the track. |

## Build and run

Needs GCC 13 or later.

```bash
make
./build/2024/day11 input.txt 75
```

The comment at the top of each file gives its arguments. Every program listed here was run on my puzzle
input and gives the correct answer. Puzzle inputs are not included, as the author of Advent of Code asks.

Claude (Anthropic) was used to organise and test the files and to make the commits.
