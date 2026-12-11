/* THIS IS THE FILE 'PTLIST.C'
 * IT IS THE MODULE THAT IMPLEMENTS
 * A FIFO LIST OF VECTORS
 */

#include <stdlib.h>

#include "external.h"
#include "ptlist.h"


void AddPoint(Ptlist *list, Vector v) {
	Ptlist		this, new;

	new = (Ptlist)malloc(sizeof(struct Lstnode));
	if (*list == NULL)
		*list = this = new;
	else {
		this = *list;
		while (this->next != NULL)
			this = this->next;
		this->next = new;
		this = new;
	}
	this->v[0] = v[0];
	this->v[1] = v[1];
	this->v[2] = v[2];
	this->next = NULL;
}


void GetPoint(Ptlist *list, Vector v) {
	Ptlist	this;

	if (*list != NULL) {
		v[0] = (*list)->v[0];
		v[1] = (*list)->v[1];
		v[2] = (*list)->v[2];
		this = *list;
		*list = (*list)->next;
		free(this);
	}
}


void PeekLst(Ptlist list, Vector v) {
	if (list != NULL) {
		v[0] = (list)->v[0];
		v[1] = (list)->v[1];
		v[2] = (list)->v[2];
	}
}


void ClearList(Ptlist *list) {
	Ptlist	this;

	while (*list != NULL) {
		this = *list;
		*list = (*list)->next;
		free(this);
	}
}


int ListEmpty(Ptlist list) {
	return list == NULL;
}

