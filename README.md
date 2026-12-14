# Mini Web Browser — M1 AIDA, Advanced Algorithms (Project 3)

A console mini-browser in C that simulates:

- **Back / Forward navigation** with two stacks (`backStack`, `forwardStack`) and a separate `currentPage`;
- a **download manager** with a queue (`downloadQueue`).

Extras (menu 7 and 8): clear the history, cancel the last requested download. The state display (menu 6) also shows the number of pages in each stack and the total size of pending downloads.

## Files

| File | Role |
|---|---|
| `types.h` / `types.c` | `Page` and `Download` structures, `displayPage`, `displayDownload` |
| `stack.h` / `stack.c` | stack of `Page` (linked list): `createStack`, `isEmptyStack`, `push`, `pop`, `topStack` + helpers |
| `queue.h` / `queue.c` | queue of `Download` (linked list): `createQueue`, `isEmptyQueue`, `enqueue`, `dequeue`, `frontQueue` + helpers (`backQueue`, `removeLast`, ...) |
| `browser.h` / `browser.c` | browser state, the menu actions and `simulateBrowser()` |
| `main.c` | calls `simulateBrowser()` |
| `ProjetAlgoAV.cbp` | Code::Blocks project |

## Build and run

**Code::Blocks:** open `ProjetAlgoAV.cbp`, then Build and run (F9).

**Command line (gcc):**

```
gcc -Wall -Wextra -o browser main.c browser.c stack.c queue.c types.c
./browser
```
