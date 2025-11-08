#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include "get_next_line.h"        // for mandatory
#include "get_next_line_bonus.h" // for bonus

int main(void)
{
    int fd1, fd2, fd3;
    char *line;

    printf("=== TEST 1: Simple file read ===\n");
    fd1 = open("test1.txt", O_RDONLY);
    if (fd1 < 0)
    {
        perror("open test1.txt");
        return (1);
    }
    while ((line = get_next_line(fd1)))
    {
        printf("LINE: %s", line);
        free(line);
    }
    close(fd1);

    printf("\n=== TEST 2: Empty file ===\n");
    fd2 = open("empty.txt", O_RDONLY);
    if (fd2 < 0)
    {
        perror("open empty.txt");
        return (1);
    }
    line = get_next_line(fd2);
    if (!line)
        printf("Returned NULL as expected for empty file.\n");
    close(fd2);

    printf("\n=== TEST 3: Multiple FDs (Bonus test) ===\n");
    fd1 = open("test1.txt", O_RDONLY);
    fd2 = open("test2.txt", O_RDONLY);
    fd3 = open("test3.txt", O_RDONLY);
    if (fd1 < 0 || fd2 < 0 || fd3 < 0)
    {
        perror("open files");
        return (1);
    }

    for (int i = 0; i < 5; i++)
    {
        if ((line = get_next_line(fd1)))
        {
            printf("[fd1] %s", line);
            free(line);
        }
        if ((line = get_next_line(fd2)))
        {
            printf("[fd2] %s", line);
            free(line);
        }
        if ((line = get_next_line(fd3)))
        {
            printf("[fd3] %s", line);
            free(line);
        }
    }
    close(fd1);
    close(fd2);
    close(fd3);

    printf("\n=== TEST 4: Standard input ===\n");
    printf("Type some lines and press Ctrl+D when done:\n");
    while ((line = get_next_line(0)))
    {
        printf("STDIN: %s", line);
        free(line);
    }

    return 0;
}

