#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

/**
 * close_file - Closes a file descriptor
 * @fd: File descriptor to close
 *
 * Return: Nothing
 */
void close_file(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * copy_file - Copies content between two files
 * @from: Source file descriptor
 * @to: Destination file descriptor
 * @source: Source filename
 * @dest: Destination filename
 *
 * Return: Nothing
 */
void copy_file(int from, int to, char *source, char *dest)
{
	char buffer[1024];
	ssize_t nread, nwritten, offset;

	while ((nread = read(from, buffer, sizeof(buffer))) > 0)
	{
		offset = 0;

		while (offset < nread)
		{
			nwritten = write(to, buffer + offset, nread - offset);
			if (nwritten <= 0)
			{
				dprintf(STDERR_FILENO,
					"Error: Can't write to %s\n", dest);
				exit(99);
			}
			offset += nwritten;
		}
	}

	if (nread == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't read from file %s\n", source);
		exit(98);
	}
}

/**
 * main - Copies one file to another
 * @argc: Number of arguments
 * @argv: Array of arguments
 *
 * Return: 0 on success
 */
int main(int argc, char *argv[])
{
	int from, to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}

	from = open(argv[1], O_RDONLY);
	if (from == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}

	to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (to == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't write to %s\n", argv[2]);
		exit(99);
	}

	copy_file(from, to, argv[1], argv[2]);

	close_file(from);
	close_file(to);

	return (0);
}
