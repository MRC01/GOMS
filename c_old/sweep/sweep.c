/*
 * THIS IS THE FILE 'SWEEP.C'
 * IT SWEEPS THE POLYGONS IN A PICTURE FILE IN THE DIRECTION
 * OF OF THEIR CROSS-PRODUCT
 * IT IS LINKED WITH THE OBJECT CODE:
 *	matrxfns.c
 *	ptstack.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "../common.h"
#include "../matrxfns.h"
#include "../ptstack.h"
#include "../ptlist.h"


Ptstack	stack1=NULL, stack2=NULL, FaceStk=NULL;
PtList	FaceLst=NULL;


/*
 * SETS vec EQUAL TO A VECTOR NORMAL TO THE POLYGON IN stack
 * WITH LENGTH len
*/
void GetNormVec(Vector p1, Vector p2, Vector p3, Vector vec, double len) {
	register char	c;
	Vector		v1, v2;
	double		tmp;

	for (c=0; c<3; c++) {
		v1[c] = p2[c]-p1[c];
		v2[c] = p3[c]-p2[c];
        }
	vec[0] = v1[1]*v2[2]-v1[2]*v2[1];
	vec[1] = v1[2]*v2[0]-v1[0]*v2[2];
	vec[2] = v1[0]*v2[1]-v1[1]*v2[0];
	tmp = len/norm(vec);
	for (c=0; c<3; c++)
		vec[c] *= tmp;
}



/*
 * READS THE NEXT POLYGON FROM frd
*/
int GetNextPol(FILE *frd, Vector fP1, Vector fP2, double dist, int DoFaces) {
	register char c;
	char	word[WORDLENGTH+1];
	Vector	NormVec, p1, p2, p3, v1, v2, v3;

	if (fscanf(frd, "%lf %lf %lf %lf %lf %lf %lf %lf %lf",
			p1, p1+1, p1+2, p2, p2+1, p2+2, p3, p3+1, p3+2) != EOF) {
		GetNormVec(p1, p2, p3, NormVec, dist);
		for (c=0; c<3; c++) {
			v1[c] = p1[c] + NormVec[c];
			v2[c] = p2[c] + NormVec[c];
			v3[c] = p3[c] + NormVec[c];
		}
		PushPoint(&stack1, p1);
		PushPoint(&stack1, p2);
		PushPoint(&stack1, p3);
		PushPoint(&stack2, v1);
		PushPoint(&stack2, v2);
		PushPoint(&stack2, v3);
		if (DoFaces) {
			PushPoint(&FaceStk, p1);
			PushPoint(&FaceStk, p2);
			PushPoint(&FaceStk, p3);
			PtListAdd(&FaceLst, v1);
			PtListAdd(&FaceLst, v2);
			PtListAdd(&FaceLst, v3);
		}
		while (fscanf(frd, "%s", word) != EOF && strcmp(word, "POLYGON") != 0) {
			p3[0] = atof(word);
			fscanf(frd, "%lf %lf", p3+1, p3+2);
			for (c=0; c<3; c++)
				v3[c] = p3[c] + NormVec[c];
			PushPoint(&stack1, p3);
			PushPoint(&stack2, v3);
			if (DoFaces) {
				PushPoint(&FaceStk, p3);
				PtListAdd(&FaceLst, v3);
			}
		}
		for (c=0; c<3; c++) {
			fP1[c] = p3[c];
			fP2[c] = v3[c];
		}
		return 1;
	}
	else return 0;
}



/*
 * ADDS THE POLYGON p1,p2,p3,p4	TO THE FILE fptr
*/
void AddPol (FILE *fptr, Vector p1, Vector p2, Vector p3, Vector p4) {
	fputs("POLYGON ",fptr);
	fprintf(fptr,"%lf %lf %lf ",p1[0],p1[1],p1[2]);
	fprintf(fptr,"%lf %lf %lf ",p2[0],p2[1],p2[2]);
	fprintf(fptr,"%lf %lf %lf ",p3[0],p3[1],p3[2]);
	fprintf(fptr,"%lf %lf %lf ",p4[0],p4[1],p4[2]);
	fputs("\n",fptr);
}



/*
 * ADDS THE POLYGON FACES TO THE SWEPT FIGURE
*/
void AddFaces(FILE *fwt) {
	Vector	p;

	fputs("POLYGON ",fwt);
	while (!StackEmpty(FaceStk)) {
		PopPoint(&FaceStk, p);
		fprintf(fwt, "%lf %lf %lf ", p[0], p[1], p[2]);
	}
	fputs("\nPOLYGON ", fwt);
	while (!PtListIsEmpty(FaceLst)) {
		PtListGet(&FaceLst, p);
		fprintf(fwt, "%lf %lf %lf ", p[0], p[1], p[2]);
	}
	fputs("\n", fwt);
}



void main(int argc, char *argv[]) {
	FILE		*frd, *fwt;
	register char	c;
	char		tmp[WORDLENGTH+1];
	Vector		p1, p2, p3, p4, firstP1, firstP2;
	double		dist;
	int		done, DoFaces;

	if (argc == 1) {
		puts("SWEEP oldfile INTO newfile [dis] [-t]");
		puts("\tnewfile is the name of the file to be created");
		puts("\toldfile is the name of the file from which to create newfile");
		puts("\tdis is the distance to sweep oldfile");
		puts("\t-t adds the front and back surfaces to the swept picture");
		exit(1);
        }
	if (argc < 5 || argc > 6) {
		puts("Improper # of arguments.");
		exit(1);
	}
	if ((frd = fopen(argv[1],"r")) == NULL) {
		printf("Can't read file %s\n",argv[3]);
		exit(1);
	}
	if ((fwt = fopen(argv[3],"w")) == NULL ) {
		printf("Can't change/create file %s\n",argv[1]);
		exit(1);
	}
	DoFaces = (argc == 6 && strcmp(argv[5], "-t") == 0);
	if (fscanf(frd, "%s", tmp) == EOF || strcmp(tmp, "POLYGON") != 0) {
		printf("Invalid polygon file: %s\n", argv[1]);
		exit(1);
	}
	dist = atof(argv[4]);
	while (GetNextPol(frd, firstP1, firstP2, dist, DoFaces)) {
		done = 0;
		while (!done) {
			PopPoint(&stack1, p1);
			PopPoint(&stack2, p2);
			if (StackEmpty(stack1)) {
				done = 1;
				for (c=0; c<3; c++) {
					p3[c] = firstP2[c];
					p4[c] = firstP1[c];
				}
			}
			else {
				PeekStk(stack2, p3);
				PeekStk(stack1, p4);
			}
			AddPol(fwt, p1, p2, p3, p4);
		}
		if (DoFaces)
			AddFaces(fwt);
	}
	fclose(fwt);
	fclose(frd);
}

