/* THIS IS THE FILE 'PTSTACK.H'
 * IT CONTAINS THE HEADERS FOR THE 'PTSTACK.C' MODULE,
 * WHICH IMPLEMENTS A LIFO LIST OF VECTORS
 *
 * RESTRICTIONS:
 *	THIS FILE REFERENCES THE GOMS DATA TYPES
 *	SOURCE INCLUDING THIS FILE MUST FIRST INCLUDE THE GOMS HEADER
*/


struct Stknode {
	Vector v;
	struct Stknode *next;
};

typedef
	struct Stknode *Ptstack;

void	PushPoint(Ptstack *, Vector),
	PopPoint(Ptstack *, Vector),
	PeekStk(Ptstack, Vector),
	ClearStk(Ptstack *);

int	StackEmpty(Ptstack);

