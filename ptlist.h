/* THIS IS THE FILE 'PTLIST.H'
 * IT CONTAINS THE HEADERS FOR THE 'PTLIST.C' MODULE,
 * WHICH IMPLEMENTS A FIFO LIST OF VECTORS
 *
 * RESTRICTIONS:
 *	THIS FILE REFERENCES THE GOMS DATA TYPES
 *	SOURCE INCLUDING THIS FILE MUST FIRST INCLUDE THE GOMS HEADER
 */

struct Lstnode {
	Vector v;
	struct Lstnode *next;
};
typedef struct Lstnode *Ptnode;

typedef
	struct Lst {
		Ptnode	head;
		Ptnode	tail;
	} *Ptlist;

void	AddPoint(Ptlist *, Vector),
		GetPoint(Ptlist *, Vector),
		PeekLst(Ptlist, Vector),
		ClearList(Ptlist *),
		PrintList(Ptlist);

int		ListEmpty(Ptlist);
