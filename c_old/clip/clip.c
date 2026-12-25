/*
 * FILE: clip.c
 *
 * CLIPS ALL POLYGONS IN THE PICTURE FILE AGAINST A USER-SPECIFIED CLIPPING
 * PLANE
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "../common.h"
#include "../matrxfns.h"
#include "../ptlist.h"


Vector	p, v;
PtList	SourceList, ClipList;


void clip(PtList *Outlist, Vector l1, Vector l2) {
	Vector	i, v1, v2;
	double	d1, d2, t;
	unsigned register char
		c;

	for (c = 0; c < 3; c++) {
		v1[c] = l1[c] - p[c];
		v2[c] = l2[c] - p[c];
	}
	d1 = Dot_Prod(v, v1);
	d2 = Dot_Prod(v, v2);

	if (d1 >= 0 && d2 >= 0)
		PtListAdd(Outlist, l1);
	else
		if (!(d1 < 0 && d2 < 0)) {
			t = d1 / (d1 - d2);
			for (c = 0; c < 3; c++)
				i[c] = l1[c] + t * (l2[c] - l1[c]);
			if (d1 > 0)
				PtListAdd(Outlist, l1);
			PtListAdd(Outlist, i);
	  }
}


void ClipShape(PtList *Inlist, PtList *Outlist) {
	Vector	fp, l1, l2;
	register unsigned char
		c;

	if (!PtListIsEmpty(*Inlist)) {
		PtListGet(Inlist, l1);
		for (c = 0; c < 3; c++)
		fp[c] = l1[c];
	}
	while (!PtListIsEmpty(*Inlist)) {
		PtListGet(Inlist, l2);
		clip(Outlist, l1, l2);
		for (c = 0; c < 3; c++)
			l1[c] = l2[c];
	}
	clip(Outlist, l1, fp);
}


/* READ A SINGLE POLYGON INTO A POINT LIST
*/
void ReadShape(FILE *fptr, PtList *list) {
	Vector	p;
	long int LastPos;
	char	word[WORDLENGTH];

	LastPos = ftell(fptr);
	if (fscanf(fptr, "%s", word) != EOF) {
	  while (fscanf(fptr, "%s", word) != EOF &&
			strcmp(word, "POLYGON") != 0) {
	    p[0] = atof(word);
	    fscanf(fptr, "%lf %lf", p+1, p+2);
	    PtListAdd(list, p);
	    LastPos = ftell(fptr);
	  }
	  if (!feof(fptr))
		fseek(fptr, LastPos, 0);
	}
}


void WriteShape(FILE *fptr, PtList *list) {
	Vector	p;

	fputs("POLYGON ", fptr);
	while(!PtListIsEmpty(*list)) {
		PtListGet(list, p);
		fprintf(fptr, "%lf %lf %lf ", p[0], p[1], p[2]);
	}
	fputs("\n",fptr);
}


void main(int argc, char *argv[]) {
	FILE	*frd, *fwt;
	unsigned register char
		c;

	SourceList = ClipList = NULL;
	if (argc == 1) {
		puts("CLIP oldfile INTO newfile {vector point}");
		puts("newfile is the name of the clipped entity");
		puts("oldfile is the name of the file from which to create newfile");
		puts("vector is any vector perpendicular to the clipping plane");
		puts("point is any point on the clipping plane");
		exit(1);
	}
	if (argc != 10) {
		puts("Improper # of arguments.");
		exit(1);
	}
	if ((frd = fopen(argv[1], "r")) == NULL) {
		printf("Can't read file %s\n",argv[3]);
		exit(1);
	}
	if ((fwt = fopen(argv[3], "w")) == NULL) {
		printf("Can't rewrite/create file %s\n",argv[1]);
		exit(1);
	}

	for (c = 4; c < 7; c++) {
		v[c - 4] = atof(argv[c]);
		p[c - 4] = atof(argv[c+3]);
	}

	while (feof(frd) == 0) {
		ReadShape(frd, &SourceList);
		ClipShape(&SourceList, &ClipList);
		if (!PtListIsEmpty(ClipList))
			WriteShape(fwt, &ClipList);
		/* MRC: it shouldn't be necessary to clear the source list,
		 * because the above call to ClipShape empties it.
		 * But it doesn't hurt anything...
		*/
		PtListClear(&SourceList);
	}
	fclose(fwt);
	fclose(frd);
}
