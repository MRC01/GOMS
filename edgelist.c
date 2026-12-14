/*
 * FILE: edgelist.c
 *
 * THE SUBROUTINES TO IMPLEMENT THE EDGE LIST DATA STRUCTURE
 *
 * NOTE: THIS CODE IS SPEED CRITICAL TO HIDDEN SURFACE REMOVAL (REMHID).
 * YET DELETING AND CHECKING RUN IN O(N) TIME.
 * USING A LINKED HASHMAP WOULD MAKE THEM RUN IN AMORTIZED CONSTANT TIME.
*/

#include <malloc.h>

#include "edgelist.h"

void e_lst_print(e_lst list) {
	e_lst	n;
	puts("Edge List: ");
	while(list != NULL) {
		printf("%l\t", list->id);
		list = list->next;
	}
}

int e_lst_add(e_lst *list, e_lst node) {
	e_lst	n;

	if ((n = malloc(sizeof(e_lst_node))) == NULL)
		return -1;
	else {
		*n = *node;
		n->next = *list;
		*list = n;
		return 0;
	}
}


int e_lst_del(e_lst *list, long id) {
	e_lst	n = *list;

	if (n->id == id) {
		*list = n->next;
		free(n);
		return 0;
	}
	else {
		e_lst	m;

		while (n->next != NULL)
			if (n->next->id == id) {
				m = n->next;
				n->next = m->next;
				free(m);
				return 0;
			}
			else
				n = n->next;
	}
	return -1;
}


int e_lst_emp(e_lst list) {
	return list == NULL;
}


int e_lst_chk(e_lst list, long id) {
	while (list != NULL)
		if (list->id == id)
			return 1;
		else
			list = list->next;
	return 0;
}


void e_lst_fre(e_lst *list) {
	e_lst	n;

	while (*list != NULL) {
		n = *list;
		*list = (*list)->next;
		free(n);
	}
}


e_lst e_lst_next(e_lst list) {
	static e_lst	n = NULL;

	if (n == NULL)
		n = list;
	else
		n = n->next;
	return n;
}
