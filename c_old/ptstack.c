/* THIS IS THE FILE 'PTSTACK.C'
 * IT IS THE MODULE THAT IMPLEMENTS
 * A LIFO LIST OF VECTORS
 */

#include <stdlib.h>

#include "external.h"
#include "ptstack.h"


void PushPoint(Ptstack *stack, Vector v) {
	Ptstack		new;

	new = (Ptstack)malloc(sizeof(struct Stknode));
	new->v[0] = v[0];
	new->v[1] = v[1];
	new->v[2] = v[2];
	new->next = (*stack != NULL ? *stack : NULL);
	*stack = new;
}


void PopPoint(Ptstack *stack, Vector v) {
	Ptstack	this;

	if (*stack != NULL) {
		v[0] = (*stack)->v[0];
		v[1] = (*stack)->v[1];
		v[2] = (*stack)->v[2];
		this = *stack;
		*stack = (*stack)->next;
		free(this);
	}
}


void PeekStk(Ptstack stack, Vector v) {
	if (stack !=NULL) {
		v[0] = stack->v[0];
		v[1] = stack->v[1];
		v[2] = stack->v[2];
	}
}



void ClearStk(Ptstack *stack) {
	Ptstack this;

	while (*stack != NULL) {
		this = *stack;
		*stack = (*stack)->next;
		free(this);
	}
}



int StackEmpty(Ptstack stack) {
	return stack==NULL;
}

