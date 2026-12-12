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
#include <string.h>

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
			++i;
			PtListPrint(n->p);
			n = n->next;
		}
	}
	if(i == 0)
		printf(" EMPTY\n");
	else
		printf("\n");
}


/* Read the given file of polygons,
 * create and return a list containing the entire file contents.
*/
PolyList PolyListReadFile(char *fName) {
	FILE		*frd;
	PolyList	rc = NULL;
	Polygon		pol = NULL;
	Vector		v;
	char		word[WORDLENGTH + 1];
	int			firstTime = 1;

	if((frd=fopen(fName,"r")) == NULL) {
		fprintf(stderr, "Can't read file %s\n",fName);
		return NULL;
	}
	while(fscanf(frd, "%s", word) != EOF) {
		if(strcmp(word,"POLYGON") == 0) {
			if(firstTime)
				firstTime = 0;
			else {
				PolyListAdd(&rc, pol);
				/* After adding the polygon to the list,
				 * don't clear it, because it's added by reference.
				*/
				pol = NULL;
			}
		}
		else {
			v[0] = atof(word);
			fscanf(frd,"%lf %lf",v+1,v+2);
			v[3] = 1;
			PtListAdd(&pol, v);
		}
	}
	fclose(frd);
	// Reached end of file; add the last polygon (if there is one).
	if(pol != NULL)
		PolyListAdd(&rc, pol);
	return rc;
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
