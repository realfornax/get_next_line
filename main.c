#include "get_next_line.h"
#include "get_next_line_bonus.h"
#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int o = open("test.txt", O_RDONLY);
	char	*line;

	while ((line = get_next_line(o)))
	{
		printf("%s", line);
		free(line);
	}
	return (0);
}
