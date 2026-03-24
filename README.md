*This project has been created as part of the 42 curriculum by mmelo.*
# get_next_line
## What is get_next_line?

`get_next_line` is a 42 school project that challenges you to implement a function that reads and returns one line at a time from a file descriptor. Each successive call picks up exactly where the last one left off, making it suitable for processing files, stdin, or any readable fd without loading the entire content into memory.

### Function prototype

```c
char *get_next_line(int fd);
```

**Returns:** A heap-allocated string containing the next line (including the trailing `\n` if present), or `NULL` on end-of-file or error.



## Files

| File | Description |
|---|---|
| `get_next_line.c` | Core logic: entry point, read loop, line building, state management |
| `get_next_line_utils.c` | Helper functions: `ft_strlen`, `ft_strchr`, `ft_memmove`, `ft_strjoin_alt`, `ft_strdup` |
| `get_next_line.h` | Header — prototypes and used libraries.



## How it works

The implementation uses a `static char *rest` inside `get_next_line` to carry unprocessed data between calls. Each call goes through three clearly separated stages: **read**, **copy**, **advance**.

### Entry point — `get_next_line()`

```c
char *get_next_line(int fd)
```

Guards against invalid input (`fd < 0` or a negative `BUFFER_SIZE`), then delegates to the three stages in sequence:

```c
rest = read_line(rest, fd);   // 1. fill rest until a '\n' is found or EOF
str  = return_string(rest);   // 2. copy out just the current line
rest = extract(rest);         // 3. advance rest past the line just returned
return (str);
```

This separation of concerns makes each function small, testable, and easy to reason about independently.


### Stage 1 — `read_line()`: fill the buffer

```c
char *read_line(char *rest, int fd)
```

Allocates a single `BUFFER_SIZE` scratch buffer and loops, calling `read()` and appending into `rest` via `ft_strjoin_alt`, until either:

- a `\n` is found somewhere in `rest` (a complete line is available), or
- `read()` returns `0` (EOF), meaning no more data is coming.

On a `read()` error (return value `< 0`), both `rest` and `buf` are freed and `NULL` is returned immediately.

Key point: `ft_strjoin_alt` always frees its first argument (`s1`) before returning the newly joined string. This means `rest` is never leaked across iterations — each `read()` round produces a fresh, longer string and the previous one is gone.

The scratch buffer is allocated once before the loop and freed once after, avoiding repeated malloc/free overhead per iteration.



### Stage 2 — `return_string()`: get the current line

```c
static char *return_string(char *rest)
```

Builds and returns the string that will be handed back to the caller. Two cases:

- **No `\n` in rest** (EOF tail): duplicates all of `rest` as-is — this is the last partial line of the file.
- **`\n` found**: walks to the newline index `i`, then `malloc`s exactly `i + 2` bytes (the line up to and including `\n`, plus the null terminator), copies with `ft_memmove`, and terminates.

This function never touches `rest` itself — it only reads from it. Ownership of `rest` stays with `get_next_line` and is handled separately in the next stage.

Note: if `rest` is an empty string (`!*rest`), `NULL` is returned, which is the correct signal for end-of-file.



### Stage 3 — `extract()`: advance past the returned line

```c
static char *extract(char *rest)
```

Figures out what should be carried over into the next call:

- If a `\n` exists **and** there are characters after it: duplicates the remainder starting at `nl + 1`.
- Otherwise (newline is the last character, or no newline at all): returns `NULL` — nothing to carry over.

Crucially, `extract()` **always frees `rest`** before returning. Since `rest` was the heap string produced by `read_line`, this is the point where it is cleaned up. The next call to `get_next_line` will start with either a fresh partial string or `NULL`.



## Helper functions (`get_next_line_utils.c`)

| Function | Purpose |
|---|---|
| `ft_strlen` | Standard null-terminated string length |
| `ft_strchr` | Locate a character in a string; returns a pointer or `NULL`. Handles searching for `'\0'` correctly by checking after the loop. The `c % 256` cast normalises the int parameter to a valid `char` range. |
| `ft_memmove` | Safe byte-copy that handles overlapping regions. Copies forwards if `src > dest`, backwards otherwise. |
| `ft_strjoin_alt` | Join `s1` and `s2`, where only `count` bytes of `s2` are used (not `strlen`). Frees `s1` on success. If `s1` is `NULL`, treats it as an empty string — this handles the very first call when `rest` has not been initialised yet. |
| `ft_strdup` | Standard string duplicate using `ft_memmove`. |



## Design decisions & justifications

### Why separate return_string and extract?

Both functions need to inspect `rest`, but they have different ownership semantics — `return_string` only reads, `extract` reads and then frees. Keeping them separate makes it impossible to accidentally use `rest` after it has been freed, and makes the ownership flow explicit in `get_next_line`'s call sequence.

### Why does extract free rest?

`rest` is the accumulated heap string from `read_line`. Once `return_string` has copied out the current line and `extract` has duplicated the remainder, the original `rest` has no further use. Having `extract` own the free keeps all cleanup in one place and avoids needing to free `rest` as a separate step in `get_next_line`.

### BUFFER_SIZE

Controls how many bytes are requested per `read()` call. Defaults to `30`, overridable at compile time:

```bash
cc -D BUFFER_SIZE=4096 get_next_line.c get_next_line_utils.c
```

Larger values mean fewer syscalls (better throughput on large files); smaller values use less memory per call. The implementation is correct for any positive value.



## Usage example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int   fd;
    char  *line;

    fd = open("file.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
}
```



## Compilation

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
   get_next_line.c get_next_line_utils.c <files>.c
```



## Resources
 
- man pages — standard Unix manual pages (man 3 <function>) consulted for the exact specification and behaviour of each reimplemented libc function
- [C Standard Library reference — cppreference.com](https://en.cppreference.com/w/c)
 
**AI usage**: Claude (claude.ai) was used for debugging and error handling — specifically for dealing with leaked memory indicated by valgrind.
