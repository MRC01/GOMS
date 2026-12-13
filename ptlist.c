/* THIS IS THE FILE 'PTLIST.C'
 * IT IS THE MODULE THAT IMPLEMENTS
 * A FIFO LIST OF VECTORS
 *
 * All operations run in constant time, except for ClearList,
 * which frees the entire list.
 */

#include <stdio.h>
#include <stdlib.h>

#include "external.h"
#include "ptlist.h"


void PtListPrint(PtList l) {
	PtNode	n;
	int		i = 0;
	printf("PointList");
	if(l != NULL) {
		n = l->head;
		while(n != NULL) {
			printf("\nP %d: %6.2f\t%5.2f\t%5.2f\t%5.2f", ++i, n->v[0], n->v[1], n->v[2], n->v[3]);
			n = n->next;
		}
	}
	if(i == 0)
		printf(" EMPTY\n");
	else
		printf("\n");
}


PtNode PtListItr(PtList list) {
	PtNode	rc = NULL;
	if(list != NULL) {
		rc = list->head;
	}
	return rc;
}


void PtListAdd(PtList *list, Vector v) {
	PtNode	new;

	new = (PtNode)malloc(sizeof(struct PtLstNode));
	if ((*list) == NULL) {
		// The list is empty; create and initialize it
		*list = (PtList)malloc(sizeof(struct PtLstMain));
		(*list)->head = (*list)->tail = new;
		PtListSetColor((*list), NULL);
	}
	else {
		// Add to the end of the list
		(*list)->tail->next = new;
		(*list)->tail = new;
	}
	new->v[0] = v[0];
	new->v[1] = v[1];
	new->v[2] = v[2];
	new->next = NULL;
}


void PtListSetColor(PtList list, int c[]) {
	int	r,g,b;
	if(c == NULL) {
		// Use the default color, light grey
		r = g = b = 200;
	}
	else {
		r = c[0];
		g = c[1];
		b = c[2];
	}
	list->color[0] = r;
	list->color[1] = g;
	list->color[2] = b;
}


void PtListGet(PtList *list, Vector v) {
	PtNode	this;

	if ((*list) != NULL) {
		this = (*list)->head;
		if(this != NULL) {
			v[0] = this->v[0];
			v[1] = this->v[1];
			v[2] = this->v[2];
			(*list)->head = this->next;
			free(this);
		}
		if((*list)->head == NULL) {
			free(*list);
			*list = NULL;
		}
	}
}


void PtListPeek(PtList list, Vector v) {
	if(list != NULL) {
		if(list->head != NULL) {
			v[0] = list->head->v[0];
			v[1] = list->head->v[1];
			v[2] = list->head->v[2];
		}
	}
}


void PtListClear(PtList *list) {
	PtNode	n1,n2;

	if((*list) != NULL) {
		n1 = (*list)->head;
		while(n1 != NULL) {
			n2 = n1->next;
			free(n1);
			n1 = n2;
		}
		free(*list);
		(*list) = NULL;
	}
}


int PtListIsEmpty(PtList list) {
	if(list == NULL)
		return 1;
	if(list->head == NULL)
		return 1;
	return 0;
}
