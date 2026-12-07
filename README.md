*This project has been created as part
of the 42 curriculum by yaozhou.*
# get_next_line

## Description

**get_next_line** is a C function that reads and returns a single line (terminated by `\n` or EOF) from a given file descriptor on each successive call. 

Instead of resizing a single string on every `read()` call—which degrades to $O(n^2)$ copying when `BUFFER_SIZE` is small—this implementation uses a **chunked singly linked list (`t_chunk`)** with pre-allocated `4096`-byte blocks (capacity `cap = 4096`). Small reads append directly into the tail chunk in $O(1)$ amortized time until the block fills up, minimizing `malloc` and `free` overhead. Only when the last chunk in the linked list is full, a new chunk will be allocated, just as the other with data capacity `4096 B`. Only when `BUFFER_SIZE` is larger than predetermined `cap = 4096`, new larger capacity size will be allocated.

### Key Features
* **Chunked Dynamic Stash (`t_chunk`):** Pre-allocates `4096` bytes per node (or `len` if `BUFFER_SIZE > 4096`) to reduce heap allocations and memory fragmentation.
* **Configurable `BUFFER_SIZE`:** Works seamlessly across any valid buffer size (`1`, `41`, `42`, `10000000`, etc.) defined at compile time (`-D BUFFER_SIZE=n`).
* **Multi-FD Support (Bonus):** Uses a static array of chunk lists (`static t_chunk *stash[1024]`) so multiple file descriptors can be read in parallel without losing state between calls.
* **Leak-Free Error & EOF Cleanup:** Automatically frees all consumed chunks and releases memory immediately upon reaching EOF or encountering a `read`/`malloc` error.

---

## Project Structure

### Mandatory
* `get_next_line.h` — Struct definition (`t_chunk`), default `BUFFER_SIZE`, and function prototypes.
* `get_next_line.c` — Core reading (`readfrom`), line assembly (`extractnl`, `fillnl`), and leftover trimming (`trimstash`).
* `get_next_line_utils.c` — Chunk allocation (`newchunk`), appending (`append`), cleanup (`freestash`), newline scanning (`findnl`), and byte copying (`move`).

### Bonus
* `get_next_line_bonus.h` — Header for multi-FD support.
* `get_next_line_bonus.c` — Independent stash tracking per file descriptor.
* `get_next_line_utils_bonus.c` — Chunk management utilities for the bonus build.

---

## Instructions

### Compilation

Compile the mandatory files alongside your own `main.c` using `-D BUFFER_SIZE=<size>`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

To compile the **bonus** version (multiple file descriptors):

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

*(Note: If `-D BUFFER_SIZE` is omitted, it defaults to `42` as defined in the header.)*

### Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("example.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

### Memory Check (Valgrind)

```bash
valgrind --leak-check=full --show-leak-kinds=all ./gnl
```

---

## Algorithm Overview

1. **Read (`readfrom`):** Continuously reads `BUFFER_SIZE` bytes into a temporary buffer and appends them to the tail `t_chunk` until `\n` is found, EOF is reached, or a read error occurs.
2. **Extract (`extractnl` & `fillnl`):** Traverses the linked list to calculate the exact length up to and including the next `\n` (or EOF), allocates the return string once, and copies the bytes across chunks.
3. **Trim (`trimstash`):** Frees all fully consumed chunks before the newline. Any remaining bytes after `\n` in the active chunk are shifted to the front of its buffer (`cur->data`) for the next call.

---

## Resources

* `man 2 read` / `man 3 malloc` / `man 3 free`
* 42 `get_next_line` Subject PDF & Norminette v3 documentation
* AI was used to test code snippets and formatting README.md.