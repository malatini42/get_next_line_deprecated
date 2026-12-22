#include "get_next_line.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static int allocations, live, fail_at, reads, interrupt_at, error_at;
static size_t remaining;

void *gnl_alloc(size_t bytes)
{
    void *ptr;
    if (++allocations == fail_at)
        return NULL;
    ptr = malloc(bytes);
    assert(ptr);
    ++live;
    return ptr;
}

void gnl_free(void *ptr)
{
    if (ptr)
        assert(--live >= 0);
    free(ptr);
}

ssize_t gnl_input(int fd, void *bytes, size_t count)
{
    assert(fd == 10240);
    assert(count == BUFFER_SIZE);
    ++reads;
    if (reads == interrupt_at || reads == error_at)
    {
        errno = reads == interrupt_at ? EINTR : EIO;
        return -1;
    }
    if (count > remaining)
        count = remaining;
    memset(bytes, 'x', count);
    remaining -= count;
    return count;
}

static int trial(int failure, int interrupt, int error)
{
    char *line = (char *)"unchanged";
    remaining = 65537;
    reads = allocations = 0;
    fail_at = failure;
    interrupt_at = interrupt;
    error_at = error;
    int status = get_next_line(10240, &line);
    if (failure || error)
        assert(status == ERROR && line == NULL);
    else
    {
        assert(status == SUCCESS && strlen(line) == 65537);
        gnl_free(line);
    }
    assert(live == 0);
    return allocations;
}

int main(void)
{
    int total = trial(0, 0, 0);
    assert(total <= 21);
    for (int i = 1; i <= total; ++i)
        trial(i, 0, 0);
    trial(0, 1, 0);
    trial(0, 2, 0);
    trial(0, 0, 1);
    trial(0, 0, 2);
    printf("%d allocation failures, interrupted reads and I/O errors passed\n", total);
    return 0;
}
