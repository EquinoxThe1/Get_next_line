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

Compile with your own `main`. `BUFFER_SIZE` is set at compile time (default 30):

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Check for leaks:

```bash
valgrind --leak-check=full ./a.out
```

## Algorithm

`read` gives chunks of `BUFFER_SIZE` bytes that do not match line boundaries, so some text is often read but not returned yet. That leftover is kept in a `static` array called `stash`, which lives between calls.

On each call:

1. If `stash` has text, take its first piece (up to and including the `\n`) and append it to `line`. The piece is removed from `stash` (`add_to_line`, `cut_stash`).
2. If `line` now contains a `\n`, return it. The rest stays in `stash` for the next call.
3. Otherwise, `read` up to `BUFFER_SIZE` bytes into `stash` and go back to step 1.
4. If `read` returns `0` (end of file), return what `line` holds: the last line without a `\n`, or `NULL` if it is empty.
5. If `read` returns `-1` (error), free `line` and return `NULL`.

Why this way:

- A `static` variable is the only way to keep the leftover between calls, because global variables are forbidden.
- The leftover is a static array and not a `malloc`ed string, so no heap memory stays allocated between calls. A caller can stop reading in the middle of a file and nothing leaks.
- Strings cannot grow in place, so each append allocates a new string, copies, and frees the old one.
- Reading stops as soon as a full line is held, so the file is never read in advance.
- `read` fills `stash` directly, so no separate buffer is needed. It only runs when `stash` is empty, so nothing is overwritten.
- The only heap memory that leaves the function is the returned line, and the caller frees it.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- Valgrind documentation: <https://valgrind.org/docs/manual/quick-start.html>

### Use of AI

AI was used to explain how `read`, file descriptors, `static` variables and `malloc`/`free` ownership work, to help find the cause of segmentation faults and leaks in my code, to suggest test cases, and to help write this README. I tested and understand the final code.