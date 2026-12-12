/* THIS IS THE FILE 'PTLIST.C'
 * IT IS THE MODULE THAT IMPLEMENTS
 * A FIFO LIST OF VECTORS
 */

#include <stdlib.h>

#include "external.h"
#include "ptlist.h"


void AddPoint(Ptlist *list, Vector v) {
	Ptnode	new;

	new = (Ptnode)malloc(sizeof(struct Lstnode));
	if ((*list) == NULL) {
		// The list is empty; create and initialize it
		*list = (Ptlist)malloc(sizeof(struct Lst));
		(*list)->head = (*list)->tail = new;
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


void GetPoint(Ptlist *list, Vector v) {
	Ptnode	this;

	if ((*list) != NULL) {
		this = (*list)->head;
		if(this != NULL) {
			v[0] = this->v[0];
			v[1] = this->v[1];
			v[2] = this->v[2];
			(*list)->head = this->next;
			free(this);
			if((*list)->head == NULL) {
				// We removed the last item in the list
				free(*list);
				*list = NULL;
			}
		}
	}
}


void PeekLst(Ptlist list, Vector v) {
	if(list != NULL) {
		if(list->head != NULL) {
			v[0] = list->head->v[0];
			v[1] = list->head->v[1];
			v[2] = list->head->v[2];
		}
	}
}


void ClearList(Ptlist *list) {
	Ptnode	n1,n2;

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


int ListEmpty(Ptlist list) {
	if(list == NULL) {
		if(list->head == NULL)
			return 0;
	}
	return 1;
}
