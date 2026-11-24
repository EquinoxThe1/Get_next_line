*This project has been created as part of the 42 curriculum by matduart.*

# get_next_line

## Description

`get_next_line` returns one line from a file descriptor each time it is called.
Call it in a loop to read a file line by line. It returns `NULL` at the end of the file or on error.

```c
char	*get_next_line(int fd);
```

- The line includes the `\n`, except the last line if the file does not end with one.
- The line is allocated with `malloc`, so the caller must `free` it.
- Allowed functions: `read`, `malloc`, `free`.

## Instructions

Compile with your own `main`. `BUFFER_SIZE` is set at compile time (default 42):

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Check for leaks:

```bash
valgrind --leak-check=full ./a.out
```

## Algorithm

`read` gives chunks of `BUFFER_SIZE` bytes that do not match line boundaries, so a `static` string called `holder` keeps the text that was read but not returned yet.

On each call:

1. Read chunks and append them to `holder` until it contains a `\n`, or `read` returns `0` (end of file).
2. If `read` returns `-1`, free `holder` and return `NULL`.
3. Copy the first line out of `holder` (`get_line`). This copy is what the function returns.
4. Keep only the text after the `\n` in `holder` (`trim_holder`). If nothing is left, `holder` becomes `NULL`.

Why this way:

- A `static` variable is the only way to keep the leftover between calls, because global variables are forbidden.
- Strings cannot grow in place, so each append allocates a new string, copies, and frees the old one.
- Reading stops as soon as a full line is held, so the file is never read in advance.
- The returned line is a separate copy, so the caller can free it without breaking `holder`.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- Valgrind documentation: <https://valgrind.org/docs/manual/quick-start.html>

### Use of AI

AI was used to explain how `read`, `static` variables and `malloc`/`free` ownership work, to help find the cause of segmentation faults and leaks in my code, test cases, and to help write this README. I tested and understand the final code.
