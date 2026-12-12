/* THIS IS THE FILE 'polylist.c'
 * IT IS THE MODULE THAT IMPLEMENTS
 * A FIFO LIST OF POLYGONS
 *
 * A POLYLIST IS AN ENTIRE PICTURE:
 *	A LIST OF POLYGONS
 *		EACH POLYGON IS A LIST OF POINTS
 *
 * All operations run in constant time, except for ClearList,
 * which frees the entire list.
 */

#include <stdio.h>
#include <stdlib.h>

#include "external.h"
#include "polylist.h"


void PolyListPrint(PolyList l) {
	PolyNode	n;
	Polygon		g;
	int		i = 0;
	printf("PolyList");
	if(l != NULL) {
		n = l->head;
		while(n != NULL) {
			PtListPrint(n->p);
			n = n->next;
		}
	}
	if(i == 0)
		printf(" EMPTY\n");
	else
		printf("\n");
}


PolyNode PolyListItr(PolyList list) {
	PolyNode	rc = NULL;
	if(list != NULL) {
		rc = list->head;
	}
	return rc;
}


/* Adds a pointer to the given Polygon - does not copy it.
*/
void PolyListAdd(PolyList *list, Polygon p) {
	PolyNode	new;

	new = (PolyNode)malloc(sizeof(struct PolyListNode));
	if ((*list) == NULL) {
		// The list is empty; create and initialize it
		*list = (PolyList)malloc(sizeof(struct PolyListMain));
		(*list)->head = (*list)->tail = new;
	}
	else {
		// Add to the end of the list
		(*list)->tail->next = new;
		(*list)->tail = new;
	}
	new->p = p;
	new->next = NULL;
}


void PolyListGet(PolyList *list, Polygon p) {
	PolyNode	this;

	if ((*list) != NULL) {
		this = (*list)->head;
		if(this != NULL) {
			p->head = this->p->head;
			p->tail = this->p->tail;
			(*list)->head = this->next;
			free(this);
		}
		if((*list)->head == NULL) {
			free(*list);
			*list = NULL;
		}
	}
}


void PolyListPeek(PolyList list, Polygon p) {
	if(list != NULL) {
		if(list->head != NULL) {
			p->head = list->head->p->head;
			p->tail = list->head->p->tail;
		}
	}
}


/* Deep: wipes this list and each list (polygon) it has
*/
void PolyListClear(PolyList *list) {
	PolyNode	n1,n2;

	if((*list) != NULL) {
		n1 = (*list)->head;
		while(n1 != NULL) {
			PtListClear(&(n1->p));
			n2 = n1->next;
			free(n1);
			n1 = n2;
		}
		free(*list);
		(*list) = NULL;
	}
}


int PolyListIsEmpty(PolyList list) {
	if(list == NULL)
		return 1;
	if(list->head == NULL)
		return 1;
	return 0;
}
