#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * create_node - creates a new hash node
 * @key: key to store
 * @value: value to store
 *
 * Return: pointer to new node, or NULL on failure
 */
static hash_node_t *create_node(const char *key, const char *value)
{
	hash_node_t *new_node;

	new_node = malloc(sizeof(hash_node_t));
	if (new_node == NULL)
		return (NULL);

	new_node->key = strdup(key);
	if (new_node->key == NULL)
	{
		free(new_node);
		return (NULL);
	}

	new_node->value = strdup(value);
	if (new_node->value == NULL)
	{
		free(new_node->key);
		free(new_node);
		return (NULL);
	}

	return (new_node);
}

/**
 * update_value - updates an existing key
 * @node: first node in the list
 * @key: key to search for
 * @value: new value
 *
 * Return: 1 if updated, 0 if not found, -1 on failure
 */
static int update_value(hash_node_t *node, const char *key,
			const char *value)
{
	char *new_value;

	while (node != NULL)
	{
		if (strcmp(node->key, key) == 0)
		{
			new_value = strdup(value);
			if (new_value == NULL)
				return (-1);

			free(node->value);
			node->value = new_value;
			return (1);
		}
		node = node->next;
	}

	return (0);
}

/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: hash table
 * @key: key to add or update
 * @value: value associated with the key
 *
 * Return: 1 if successful, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *new_node;
	int result;

	if (ht == NULL || ht->array == NULL || ht->size == 0)
		return (0);
	if (key == NULL || key[0] == '\0' || value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	result = update_value(ht->array[index], key, value);
	if (result == 1)
		return (1);
	if (result == -1)
		return (0);

	new_node = create_node(key, value);
	if (new_node == NULL)
		return (0);

	new_node->next = ht->array[index];
	ht->array[index] = new_node;

	return (1);
}
