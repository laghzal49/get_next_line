#define _POSIX_C_SOURCE 200809L
#include "get_next_line.h"
#include <assert.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>

static int fixture(const char *data)
{
	char path[] = "/tmp/gnl-smoke.XXXXXX";
	int fd = mkstemp(path);
	assert(fd >= 0);
	assert(unlink(path) == 0);
	assert(write(fd, data, strlen(data)) == (ssize_t)strlen(data));
	assert(lseek(fd, 0, SEEK_SET) == 0);
	return fd;
}

static void expect_line(int fd, const char *expected)
{
	char *line = get_next_line(fd);
	assert(line && strcmp(line, expected) == 0);
	free(line);
}

int main(void)
{
	int a;
	int b;
	char long_line[4098];

	assert(get_next_line(-1) == NULL);
	a = fixture("");
	assert(get_next_line(a) == NULL);
	close(a);
	a = fixture("first\n\nlast");
	expect_line(a, "first\n");
	expect_line(a, "\n");
	expect_line(a, "last");
	assert(get_next_line(a) == NULL);
	assert(get_next_line(a) == NULL);
	close(a);
	memset(long_line, 'x', sizeof(long_line) - 2);
	long_line[sizeof(long_line) - 2] = '\n';
	long_line[sizeof(long_line) - 1] = '\0';
	a = fixture(long_line);
	expect_line(a, long_line);
	assert(get_next_line(a) == NULL);
	close(a);
	a = fixture("A\nA-old\n");
	b = fixture("B\n");
	expect_line(a, "A\n");
	expect_line(b, "B\n");
	assert(get_next_line(b) == NULL);
	close(a);
	close(b);
	puts("get_next_line smoke tests passed");
	return 0;
}
