#include <stddef.h>
#include <stdlib.h>
#include "linked_list.h"

struct list *list_create(void) {
	struct list *list = malloc(sizeof(struct list));
	if (!list)
		return (0);
	list->first = NULL;
	list->last = NULL;
	return (list);
}

size_t list_count(const struct list *list) {
	if (!list)
		return (0);

	size_t len = 0;
	for (struct list_node *node = list->first; node; node = node->next)
		len++;
	return (len);
}

void list_push(struct list *list, ll_data_t item_data) {
	if (!list)
		return;

	struct list_node *node = malloc(sizeof(struct list_node));
	if (!node)
		return;

	node->data = item_data;
	node->next = NULL;
	node->prev = list->last;
	if (list->last)
		list->last->next = node;
	list->last = node;
	if (!list->first)
		list->first = node;
}

ll_data_t list_pop(struct list *list) {
	if (!list)
		return (0);

	if (!list->last)
		return (0);

	struct list_node	*node = list->last;
	struct list_node	*prev = node->prev;

	list->last = prev;
	if (prev)
		prev->next = NULL;
	if (list->first == node)
		list->first = NULL;

	ll_data_t data = node->data;
	free(node);
	return (data);
}

void list_unshift(struct list *list, ll_data_t item_data) {
	if (!list)
		return;

	struct list_node *node = malloc(sizeof(struct list_node));
	if (!node)
		return;

	node->data = item_data;
	node->next = list->first;
	node->prev = NULL;
	if (list->first)
		list->first->prev = node;
	list->first = node;
	if (!list->last)
		list->last = node;
}

ll_data_t list_shift(struct list *list) {
	if (!list)
		return (0);

	if (!list->first)
		return (0);

	struct list_node	*node = list->first;
	struct list_node	*next = node->next;

	list->first = next;
	if (next)
		next->prev = NULL;
	if (list->last == node)
		list->last = NULL;

	ll_data_t data = node->data;
	free(node);
	return (data);
}

void list_delete(struct list *list, ll_data_t data) {
	if (!list)
		return;

	struct list_node	*node = list->first;
	struct list_node	*tmp;

	while (node) {
		tmp = node;
		node = node->next;
		if (tmp->data == data) {
			if (tmp->next) tmp->next->prev = tmp->prev;
			if (tmp->prev) tmp->prev->next = tmp->next;
			if (list->first == tmp) list->first = tmp->next;
			if (list->last == tmp) list->last = tmp->prev;
			free(tmp);
			return;
		}
	}
}

void list_destroy(struct list *list) {
	if (!list)
		return;

	struct list_node	*node = list->first;
	struct list_node	*tmp;

	while (node) {
		tmp = node;
		node = node->next;
		free(tmp);
	}
	free(list);
}
