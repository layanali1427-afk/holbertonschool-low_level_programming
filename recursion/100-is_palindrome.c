#include "main.h"

/**
 * palindrome_check - Checks matching characters recursively
 * @s: String to check
 * @start: Index of first character
 * @end: Index of last character
 *
 * Return: 1 if palindrome, 0 otherwise
 */
int palindrome_check(char *s, int start, int end)
{
	if (start >= end)
		return (1);

	if (s[start] != s[end])
		return (0);

	return (palindrome_check(s, start + 1, end - 1));
}

/**
 * is_palindrome - Checks whether a string is a palindrome
 * @s: String to check
 *
 * Return: 1 if palindrome, 0 otherwise
 */
int is_palindrome(char *s)
{
	int len = 0;

	while (s[len] != '\0')
		len++;

	return (palindrome_check(s, 0, len - 1));
}
