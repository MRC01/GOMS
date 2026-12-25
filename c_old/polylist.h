/* THIS IS THE FILE 'polylist.h'
 * IT CONTAINS THE HEADERS FOR THE 'polylist.c' MODULE,
 * WHICH IMPLEMENTS A FIFO LIST OF polygons
 *
 * A POLYLIST IS AN ENTIRE PICTURE:
 *	A LIST OF POLYGONS
 *		EACH POLYGON IS A LIST OF POINTS
 *
 * RESTRICTIONS:
 *	THIS FILE REFERENCES THE GOMS DATA TYPES
 *	SOURCE INCLUDING THIS FILE MUST FIRST INCLUDE THE GOMS HEADER
 */

#include "ptlist.h"

struct PolyListNode {
	Polygon	p;
	struct PolyListNode *next;
};
typedef struct PolyListNode *PolyNode;

typedef
	struct PolyListMain {
		PolyNode	head;
		PolyNode	tail;
	} *PolyList;

void	PolyListAdd(PolyList *, Polygon),
		PolyListGet(PolyList *, Polygon),
		PolyListPeek(PolyList, Polygon),
		PolyListClear(PolyList *),
		PolyListPrint(PolyList);

PolyList PolyListReadFile(char *fName);

PolyNode PolyListItr(PolyList);

int		PolyListIsEmpty(PolyList);
