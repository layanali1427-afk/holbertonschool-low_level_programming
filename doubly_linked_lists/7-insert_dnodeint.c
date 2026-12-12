#include <stdlib.h>
#include "lists.h"

/**
 * insert_dnodeint_at_index - inserts a node at a given index
 * @h: pointer to the head of the list
 * @idx: index where the new node is inserted
 * @n: integer to store in the new node
 *
 * Return: address of the new node, or NULL if it fails
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h,
				     unsigned int idx, int n)
{
	dlistint_t *new_node;
	dlistint_t *current;
	dlistint_t *previous;
	unsigned int count = 0;

	if (h == NULL)
		return (NULL);

	current = *h;
	previous = NULL;

	while (current != NULL && count < idx)
	{
		previous = current;
		current = current->next;
		count++;
	}

	if (count != idx)
		return (NULL);

	new_node = malloc(sizeof(dlistint_t));
	if (new_node == NULL)
		return (NULL);

	new_node->n = n;
	new_node->prev = previous;
	new_node->next = current;

	if (previous == NULL)
		*h = new_node;
	else
		previous->next = new_node;

	if (current != NULL)
		current->prev = new_node;

	return (new_node);
}
