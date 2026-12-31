#include "main.h"

/**
 * palindrome_length - Finds the length of a string recursively
 * @s: String to measure
 *
 * Return: Length of the string
 */
int palindrome_length(char *s)
{
	if (*s == '\0')
		return (0);

	return (1 + palindrome_length(s + 1));
}

/**
 * palindrome_check - Compares characters recursively
 * @s: String to check
 * @start: First character index
 * @end: Last character index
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
 * is_palindrome - Checks if a string is a palindrome
 * @s: String to check
 *
 * Return: 1 if palindrome, 0 otherwise
 */
int is_palindrome(char *s)
{
	int len = palindrome_length(s);

	return (palindrome_check(s, 0, len - 1));
}
