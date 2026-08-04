#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(int argc, char const *argv[])
{
	int	fd = open("talha", O_CREAT | O_RDWR, 0777);
	printf("%s", get_next_line(fd));
}
