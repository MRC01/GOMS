/* THIS IS THE FILE 'PTLIST.H'
 * IT CONTAINS THE HEADERS FOR THE 'PTLIST.C' MODULE,
 * WHICH IMPLEMENTS A FIFO LIST OF VECTORS
 *
 * A PTLIST (POINT LIST) IS A LIST OF POINTS,
 *	ALSO CALLED A POLYGON
 *
 * RESTRICTIONS:
 *	THIS FILE REFERENCES THE GOMS DATA TYPES
 *	SOURCE INCLUDING THIS FILE MUST FIRST INCLUDE THE GOMS HEADER
 */

struct PtLstNode {
	Vector	v;
	struct PtLstNode *next;
};
typedef struct PtLstNode *PtNode;

typedef
	struct PtLstMain {
		PtNode	head;
		PtNode	tail;
		int		color[3];
	} *PtList;

typedef PtList Polygon;

void	PtListAdd(PtList *, Vector),
		PtListGet(PtList *, Vector),
		PtListPeek(PtList, Vector),
		PtListSetColor(PtList, int[]),
		PtListClear(PtList *),
		PtListPrint(PtList);

PtNode	PtListItr(PtList);

int		PtListIsEmpty(PtList);
