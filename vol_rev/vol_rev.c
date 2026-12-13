/*
 * THIS IS THE FILE 'VOL_REV.C'
 * IT IS PART OF THE G.O.M.S. PROGRAMS
 * IT IS LINKED WITH THE OBJECT CODE:
 *	matrxfns.c
 *	ptlist.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "../common.h"
#include "../ptlist.h"
#include "../matrxfns.h"


FILE	*frd, *fwt;
Matrix	revolve;

/*
 * READS THE NEXT POLYGON INTO list1,
 * PUTS ITS REVOLVED IMAGE INTO list2
 * RETURNS 0 IF FILE IS INITIALLY AT EOF, 1 OTHERWISE
*/
int GetNextPol(PtList *list1, PtList *list2) {
	Vector		p,q;
	char		word[WORDLENGTH+1];

	while (fscanf(frd,"%s",word) != EOF && strcmp(word,"POLYGON") != 0) {
		p[0] = atof(word);
		fscanf(frd,"%lf %lf",p+1,p+2);
		p[3] = 1;
		PtListAdd(list1, p);
		Vect_Matr(p, revolve, q);
		PtListAdd(list2, q);
	}
	return !PtListIsEmpty(*list1);
}


/*
 * REVOLVES list1 INTO list2
 * Assumes list2 is empty (and fills it), iterates through list1 read-only
*/
void UpdateLists(PtList list1, PtList *list2) {
	Vector	p, q;
	PtNode	l1itr;

	l1itr = PtListItr(list1);
	while(l1itr != NULL) {
		Vect_Assign(p, l1itr->v);
		p[3] = 1;
		Vect_Matr(p, revolve, q);
		PtListAdd(list2, q);
		l1itr = l1itr->next;
	}
}


/*
 * ADDS THE POLYGON p1,p2,p3,p4	TO THE FILE fptr
*/
void AddPol (Vector p1, Vector p2, Vector p3, Vector p4) {
	fputs("POLYGON ",fwt);
	fprintf(fwt,"%lf %lf %lf ",p1[0],p1[1],p1[2]);
	fprintf(fwt,"%lf %lf %lf ",p2[0],p2[1],p2[2]);
	fprintf(fwt,"%lf %lf %lf ",p3[0],p3[1],p3[2]);
	fprintf(fwt,"%lf %lf %lf ",p4[0],p4[1],p4[2]);
	fputs("\n",fwt);
}


/* create quadrilaterals across corresponding points of the polygons
 * in list1 and list2,
 * each of the form Qn -> Pn -> Pn+1 -> Qn+1
 * Empties list1 but only iterates through list2
*/
void dochunk(PtList *list1, PtList list2) {
	Vector	p1, p2, q1, q2, Ptemp, Qtemp;
	PtNode	l2itr;
	register char	c;

	PtListGet(list1, p1);
	l2itr = PtListItr(list2);
	Vect_Assign(q1, l2itr->v);
	l2itr = l2itr->next;
	for (c=0; c<3; c++) {
		Ptemp[c] = p1[c];
		Qtemp[c] = q1[c];
	}
	while (!PtListIsEmpty(*list1)) {
		PtListPeek(*list1, p2);
		Vect_Assign(q2, l2itr->v);
		AddPol(q1, p1, p2, q2);
		PtListGet(list1, p1);
		Vect_Assign(q1, q2);
		l2itr = l2itr->next;
	}
	for (c=0; c<3; c++) {
		p2[c] = Ptemp[c];
		q2[c] = Qtemp[c];
	}
	AddPol(q1, p1, p2, q2);
}


void swap(PtList *a, PtList *b) {
	PtList	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void main(int argc, char *argv[]) {
	int		chunk,	chunks;
	double	ChunkSize;
	PtList	source=NULL, target=NULL;
	char	tmp[WORDLENGTH+1];

	if (argc==1) {
		puts("VOL_REV oldfile INTO newfile {chunks size}");
		puts("\toldfile is the name of the file from which to create newfile");
		puts("\tnewfile is the name of the revolved oldfile");
		puts("\tchunks is the number of revolution chunks to create");
		puts("\tsize is the size of each chunk (in degrees)");
		exit(1);
	}
	if (argc != 6) {
		puts("Incorrect # of arguments.");
		exit(1);
	}
	if ( (frd=fopen(argv[1],"r")) == NULL ) {
		printf("Can't read file %s\n",argv[1]);
		exit(1);
	}
	if ( (fwt=fopen(argv[3],"w")) == NULL ) {
		printf("Can't overwrite/create file %s\n",argv[3]);
		exit(1);
	}
	// Read the first POLYGON prefix to set the file pointer position
	if (fscanf(frd, "%s", tmp) == EOF || strcmp(tmp, "POLYGON") != 0) {
		printf("Invalid polygon file: %s\n", argv[1]);
		exit(1);
	}
	chunks = atof(argv[4]);
	ChunkSize = atof(argv[5]);
	Matr_Def(yd, ChunkSize, revolve);

	while(GetNextPol(&source, &target)) {
		dochunk(&source, target);
		for (chunk=1; chunk<chunks; chunk++) {
			UpdateLists(target, &source);
			swap(&source, &target);
			dochunk(&source, target);
		}
	}
	fclose(fwt);
	fclose(frd);
}
