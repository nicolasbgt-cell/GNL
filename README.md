*This activity has been created as part of the 42 curriculum by <nbigot>.*

# Get Next Line

## Description

A function that reads a file descriptor line by line. Each call to
`get_next_line()` returns the next line from the file, until EOF or
an error occurs.

The project introduces **static variables** to persist state across
function calls, careful **memory management** with `malloc` / `free`,
and reading via `read()` with a configurable buffer size.

## Instructions

Compile with the standard 42 flags and an optional `-D BUFFER_SIZE`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
   get_next_line.c get_next_line_utils.c main.c -o gnl
```

Without `-D BUFFER_SIZE`, the default value defined in
`get_next_line.h` is used (set to **[X]** in this project).

Basic usage:

```c
int   fd = open("file.txt", O_RDONLY);
char *line;

while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}
close(fd);
```

The function also works on standard input (`fd = 0`).

## Resources

- `man 2 read`, `man 3 malloc`
- 42 official subject (`get_next_line.pdf`)
- ADD: one or two articles/videos that actually helped you]

**AI usage:** Claude (Anthropic) was used as a learning tool for:
- ADD: e.g. understanding static variables in C]

The final code was written and debugged by me. AI was not used to
generate the submitted source files.

## Algorithm

The function uses a **static variable** to keep unread data between
calls. On each call it:

1. Reads `BUFFER_SIZE` bytes with `read()` and appends them to the
   static buffer.
2. Repeats until a `\n` is found in the buffer, or `read()` returns
   0 (EOF) or -1 (error).
3. Splits the buffer at the first `\n`: the part before (with `\n`
   included) is returned as the current line; the rest is kept in
   the static for the next call.
4. On EOF, if the static still holds content with no trailing `\n`,
   it is returned as the last line.
5. On error or invalid fd, returns `NULL` after freeing internal
   memory.

**Why this works for any `BUFFER_SIZE`:** the static buffer
decouples the read chunk size from the line size. Whether
`BUFFER_SIZE` is 1 or 9999, the algorithm only changes how many
`read()` calls are needed before a `\n` is found.

**Why a string buffer rather than a linked list:** a single growing
string is simpler to reason about and debug. A linked list would
avoid repeated reallocations but adds complexity this project
doesn't require.
