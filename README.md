# Get Next Line

A 42 C exercise: return the next line from a readable POSIX file descriptor.
The returned string includes its newline when present. The caller owns the
string and must free it. The function returns `NULL` at EOF or on failure.

The implementation reads chunks of `BUFFER_SIZE` bytes and tracks buffered
text in a linked list. This is the **mandatory, single-descriptor** version:
changing descriptors discards the previous descriptor's unread buffer. Do
not interleave descriptors or use it concurrently. It is intended for text,
not binary data containing NUL bytes.

## Build and test

Run the smoke suite with a POSIX shell and C compiler:

```sh
sh tests/smoke.sh
```

The suite uses buffer sizes 1, 3, 42 and 4096 and covers empty files, blank
lines, a long line, an unterminated last line, EOF, an invalid descriptor
and descriptor changes. To link the function in your own driver:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=32 -I. \
    driver.c get_next_line.c git_next_line_utiles.c -o gnl
```

Example loop after opening a descriptor successfully:

```c
char *line;
while ((line = get_next_line(fd)) != NULL)
{
    fputs(line, stdout);
    free(line);
}
close(fd);
```
