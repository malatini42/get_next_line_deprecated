#include "get_next_line.h"
#include <assert.h>

int main(void)
{
    char *line = (char *)"unchanged";
    assert(get_next_line(0, &line) == ERROR && !line);
    return 0;
}
