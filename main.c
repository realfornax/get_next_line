#include "get_next_line.h"
#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int o = open("test.txt", O_RDONLY);
	int o2 = open("test2.txt", O_RDONLY);
	char	*line = get_next_line(o);
	char	*line2 = get_next_line(o2);
	printf("%s", line);
	free(line);
	printf("%s", line2);
	free(line2);
	return (0);
}
