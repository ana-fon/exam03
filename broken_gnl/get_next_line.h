#ifndef GNL
# define GNL

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 10

#endif

char *get_next_line(int fd);

#endif