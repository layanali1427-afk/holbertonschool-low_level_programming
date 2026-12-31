#include "main.h"

/**
 * wildcmp - Compares two strings with wildcard support
 * @s1: First string
 * @s2: Second string, which may contain '*'
 *
 * Return: 1 if strings match, 0 otherwise
 */
int wildcmp(char *s1, char *s2)
{
	if (*s2 == '*')
	{
		if (wildcmp(s1, s2 + 1))
			return (1);

		if (*s1 != '\0')
			return (wildcmp(s1 + 1, s2));

		return (0);
	}

	if (*s1 != *s2)
		return (0);

	if (*s1 == '\0')
		return (1);

	return (wildcmp(s1 + 1, s2 + 1));
}
