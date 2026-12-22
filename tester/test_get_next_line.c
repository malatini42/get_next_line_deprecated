#define _POSIX_C_SOURCE 200809L
#ifdef GNL_BONUS
# include "get_next_line_bonus.h"
#else
# include "get_next_line.h"
#endif
#include <stdio.h>
#include <string.h>

static int	check_case(const char *content, const char **expected, int count)
{
	FILE	*file;
	char	*line;
	int		result;
	int		i;

	file = tmpfile();
	if (!file)
		return (1);
	if (fwrite(content, 1, strlen(content), file) != strlen(content))
		return (fclose(file), 1);
	rewind(file);
	i = 0;
	line = NULL;
	while ((result = get_next_line(fileno(file), &line)) == SUCCESS)
	{
		if (i >= count || !line || strcmp(line, expected[i]) != 0)
			return (free(line), fclose(file), 1);
		free(line);
		line = NULL;
		i++;
	}
	if (result != DONE || line != NULL || i != count)
		return (free(line), fclose(file), 1);
	return (free(line), fclose(file), 0);
}

#ifdef GNL_BONUS
static int	check_multiple_fds(void)
{
	FILE	*first;
	FILE	*second;
	char	*line;
	int		failed;

	first = tmpfile();
	second = tmpfile();
	if (!first || !second)
		return (1);
	fputs("first-a\nsecond-a\n", first);
	fputs("first-b\nsecond-b\n", second);
	rewind(first);
	rewind(second);
	line = NULL;
	failed = get_next_line(fileno(first), &line) != SUCCESS
		|| strcmp(line, "first-a") != 0;
	free(line);
	line = NULL;
	failed |= get_next_line(fileno(second), &line) != SUCCESS
		|| strcmp(line, "first-b") != 0;
	free(line);
	line = NULL;
	failed |= get_next_line(fileno(first), &line) != SUCCESS
		|| strcmp(line, "second-a") != 0;
	free(line);
	line = NULL;
	failed |= get_next_line(fileno(second), &line) != SUCCESS
		|| strcmp(line, "second-b") != 0;
	free(line);
	fclose(first);
	fclose(second);
	return (failed);
}
#endif

int	main(void)
{
	static const char *blank[] = {""};
	static const char *blank2[] = {"", ""};
	static const char *blank4[] = {"", "", "", ""};
	static const char *one[] = {"one"};
	static const char *one_empty[] = {""};
	static const char *two[] = {"one", "two"};
	static const char *one_blank[] = {"one", ""};
	static const char *mixed[] = {"", "one", ""};
	static const char *varied[] = {"a", "bb", "ccc", "dddd", "eeeee"};
	static const char *long_pair[] = {"short", "longer than one buffer"};
	static const char *tail_pair[] = {"first", "trailing-without-newline"};
	static const char *triple[] = {"first", "second", "third"};
	static const char *xyz[] = {"x", "y", "z"};
	static const char *boundary[] = {"boundary1234567890", "last"};
	static const char *nine[] = {"123456789"};
	static const char *ten[] = {"1234567890"};
	static const char *eleven[] = {"12345678901"};
	static const char *tail[] = {"tail without newline"};
	static const char *cases[] = {
		"", "\n", "one", "one\n", "one\ntwo", "one\ntwo\n",
		"\none\n", "one\n\n", "\n\n", "a\nbb\nccc\ndddd\neeeee\n",
		"123456789\n", "1234567890\n", "12345678901\n",
		"short\nlonger than one buffer\n", "tail without newline",
		"first\ntrailing-without-newline", "first\nsecond\nthird",
		"\n\n\n\n", "x\ny\nz\n", "boundary1234567890\nlast"
	};
	const char	**expected[20];
	int			counts[20];
	int			i;
	int			failures;

	expected[0] = one_empty; counts[0] = 0;
	expected[1] = blank; counts[1] = 1;
	expected[2] = one; counts[2] = 1;
	expected[3] = one; counts[3] = 1;
	expected[4] = two; counts[4] = 2;
	expected[5] = two; counts[5] = 2;
	expected[6] = mixed; counts[6] = 2;
	expected[7] = one_blank; counts[7] = 2;
	expected[8] = blank2; counts[8] = 2;
	expected[9] = varied; counts[9] = 5;
	expected[10] = nine; counts[10] = 1;
	expected[11] = ten; counts[11] = 1;
	expected[12] = eleven; counts[12] = 1;
	expected[13] = long_pair; counts[13] = 2;
	expected[14] = tail; counts[14] = 1;
	expected[15] = tail_pair; counts[15] = 2;
	expected[16] = triple; counts[16] = 3;
	expected[17] = blank4; counts[17] = 4;
	expected[18] = xyz; counts[18] = 3;
	expected[19] = boundary; counts[19] = 2;
	i = 0;
	failures = 0;
	while (i < 20)
	{
		if (check_case(cases[i], expected[i], counts[i]))
		{
			printf("case %d failed\n", i + 1);
			failures++;
		}
		i++;
	}
	if (failures)
		return (1);
#ifdef GNL_BONUS
	if (check_multiple_fds())
		return (printf("multiple file descriptors failed\n"), 1);
#endif
	printf("20 get_next_line cases passed (BUFFER_SIZE=%d)\n", BUFFER_SIZE);
	return (0);
}
