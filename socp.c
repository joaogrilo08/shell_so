#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

void socp(const char *source, const char *dest)
{
    socp_with_blocksize(source, dest, 4096); // Default blocksize
}

void socp_with_blocksize(const char *source, const char *dest, size_t blocksize)
{
    int fd_source, fd_dest;
    char *buffer;
    ssize_t bytes_read;

    // Open source file for reading
    fd_source = open(source, O_RDONLY);
    if (fd_source < 0) {
        perror("Error opening source file");
        return;
    }

    // Open destination file for writing
    fd_dest = open(dest, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_dest < 0) {
        perror("Error opening destination file");
        close(fd_source);
        return;
    }

    // Allocate buffer
    buffer = malloc(blocksize);
    if (!buffer) {
        perror("Memory allocation failed");
        close(fd_source);
        close(fd_dest);
        return;
    }

    // Copy data
    while ((bytes_read = read(fd_source, buffer, blocksize)) > 0) {
        if (write(fd_dest, buffer, bytes_read) != bytes_read) {
            perror("Write error");
            break;
        }
    }

    // Cleanup
    free(buffer);
    close(fd_source);
    close(fd_dest);
}