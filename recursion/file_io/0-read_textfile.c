#include "main.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

/**
 * read_textfile - Reads a text file and prints it to stdout
 * @filename: Name of the file
 * @letters: Number of bytes to read
 *
 * Return: Number of bytes printed, or 0 on failure
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	char *buffer;
	ssize_t nread, nwritten;

	if (filename == NULL || letters == 0)
		return (0);

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);

	buffer = malloc(letters);
	if (buffer == NULL)
	{
		close(fd);
		return (0);
	}

	nread = read(fd, buffer, letters);
	close(fd);

	if (nread == -1)
	{
		free(buffer);
		return (0);
	}

	nwritten = write(STDOUT_FILENO, buffer, nread);
	free(buffer);

	if (nwritten == -1 || nwritten != nread)
		return (0);

	return (nwritten);
}
