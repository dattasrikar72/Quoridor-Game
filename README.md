# CPro Project — Monsoon 2026
  
### Student Details
- **Name:** Datta Upadhyayula
- **Roll Number:** 2026102026
  
---

### Project Details
The project runs on the command line interface. The game starts with showing the board layout, then Player 1 is prompted to make a move. When a a move is enterd, the compiler validates the move and takes the input as per the format (depending on if its a movement or wall placement). The action is updated and the next player is prompted to make a move.

The walls are placed 2 at a time.

The diagnol jump works when there is a player before them and they are blocked by a wall or the board's end from the other side. It allows the person to jump to the sides of the other player.


### How to run

From the project directory, compile and run using a C compiler:

gcc Game/Main.c Game/board.c -o Game/quoridor

./Game/quoridor

### Input

- E8 — move to column E, row 8.
- D4h — places a horizontal wall starting at D4.
- D4v — places a vertical wall starting at D4.

Press Ctrl+D to exit (That terminates the program whenever you want).

### Board Layout

  .   .   .   .   .   .   .   .   .   .
1                   2                  
  .   .   .   .   .   .   .   .   .   .
2                                      
  .   .   .   .   .   .   .   .   .   .
3                                      
  .   .   .   .   .   .   .   .   .   .
4                                      
  .   .   .   .   .   .   .   .   .   .
5                                      
  .   .   .   .   .   .   .   .   .   .
6                                      
  .   .   .   .   .   .   .   .   .   .
7                                      
  .   .   .   .   .   .   .   .   .   .
8                                      
  .   .   .   .   .   .   .   .   .   .
9                   1                  
  .   .   .   .   .   .   .   .   .   .
    A   B   C   D   E   F   G   H   I  


Recommended (optional) file structure:

```
├── src/        # All C source (.c) files
├── include/    # All header (.h) files
├── Makefile    # Build automation
└── README.md   # Documentation & running instructions
```
