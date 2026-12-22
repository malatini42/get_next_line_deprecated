#define _POSIX_C_SOURCE 200809L
#include "get_next_line.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>

static void expect(int fd, const char *text)
{
    char *line = (char *)"unchanged";
    int result = get_next_line(fd, &line);
    if (!text)
    {
        assert(result == DONE && line == NULL);
        return;
    }
    assert(result == SUCCESS && line && !strcmp(line, text));
    free(line);
}

static void interleaved(void)
{
    FILE *files[24];
    char expected[64];
    for (int i = 0; i < 24; ++i)
    {
        files[i] = tmpfile();
        assert(files[i]);
        for (int j = 0; j < 19; ++j)
            fprintf(files[i], "%d/%d\n", i, j);
        rewind(files[i]);
    }
    for (int j = 0; j < 19; ++j)
        for (int i = 0; i < 24; ++i)
        {
            snprintf(expected, sizeof(expected), "%d/%d", i, j);
            expect(fileno(files[i]), expected);
        }
    for (int i = 0; i < 24; ++i)
    {
        expect(fileno(files[i]), NULL);
        expect(fileno(files[i]), NULL);
        fclose(files[i]);
    }
}

static void reused_descriptor(void)
{
    int p[2];
    assert(pipe(p) == 0);
    assert(write(p[1], "A\ntail", 6) == 6);
    expect(p[0], "A");
    gnl_clear(p[0]);
    gnl_clear(p[0]);
    close(p[0]);
    close(p[1]);
    assert(pipe(p) == 0);
    assert(write(p[1], "B\n\n\r\n", 5) == 5);
    expect(p[0], "B");
    expect(p[0], "");
    expect(p[0], "\r");
    close(p[1]);
    expect(p[0], NULL);
    close(p[0]);
}

static void boundaries(void)
{
    FILE *file = tmpfile();
    size_t sizes[] = {0, 1, BUFFER_SIZE - 1, BUFFER_SIZE, BUFFER_SIZE + 1,
                      2 * BUFFER_SIZE, 65537, 1048576};
    char *text = malloc(1048577 + 2 * (size_t)BUFFER_SIZE);
    assert(file && text);
    for (size_t i = 0; i < sizeof(sizes) / sizeof(*sizes); ++i)
    {
        for (size_t j = 0; j < sizes[i]; ++j)
            fputc('a' + j % 26, file);
        fputc('\n', file);
    }
    fputs("été 🙂", file);
    rewind(file);
    for (size_t i = 0; i < sizeof(sizes) / sizeof(*sizes); ++i)
    {
        for (size_t j = 0; j < sizes[i]; ++j)
            text[j] = 'a' + j % 26;
        text[sizes[i]] = 0;
        expect(fileno(file), text);
    }
    expect(fileno(file), "été 🙂");
    expect(fileno(file), NULL);
    fclose(file);
    free(text);
}

int main(void)
{
    char *line = (char *)"unchanged";
    int fd = open("/dev/null", O_RDONLY);
    assert(fd >= 0);
    assert(get_next_line(fd, NULL) == ERROR);
    assert(get_next_line(-1, &line) == ERROR && !line);
    expect(fd, NULL);
    close(fd);
    assert(get_next_line(fd, &line) == ERROR && !line);
    int high = fcntl(STDOUT_FILENO, F_DUPFD, 10240);
    if (high >= 0)
    {
        close(high);
        assert(get_next_line(high, &line) == ERROR && !line);
    }
    alarm(30);
    interleaved();
    reused_descriptor();
    boundaries();
    puts("24 streams, pipe, EOF, UTF-8, invalid inputs and 1 MiB line passed");
    return 0;
}
