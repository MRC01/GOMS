/*
 * THIS IS THE FILE 'PURGE.C'
 * IT REMOVES THE BACK-FACING SURFACES FROM A PICTURE FILE
 * IT IS LINKED WITH THE OBJECT CODE:
 *	matrxfns.c
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#include "../common.h"
#include "../matrxfns.h"


void GetNormVect(FILE *fptr, Vector vector) {
	register char	c;
	long int	OldPos;
	Vector		p1, p2, p3, v1, v2;

	OldPos = ftell(fptr);
	fscanf(fptr,"%lf %lf %lf",p1,p1+1,p1+2);
	fscanf(fptr,"%lf %lf %lf",p2,p2+1,p2+2);
	fscanf(fptr,"%lf %lf %lf",p3,p3+1,p3+2);
	fseek(fptr,OldPos,SEEK_SET);
	for (c=0; c<3; c++) {
		v1[c] = p2[c] - p1[c];
		v2[c] = p3[c] - p2[c];
	}
	vector[0] = v1[1]*v2[2] - v1[2]*v2[1];
	vector[1] = v1[2]*v2[0] - v1[0]*v2[2];
	vector[2] = v1[0]*v2[1] - v1[1]*v2[0];
}


void WriteShape (FILE *frd, FILE *fwt) {
	long int	OldPos;
	Vector		p;
	char		word[WORDLENGTH+1];

	fputs("POLYGON ",fwt);
	OldPos = ftell(frd);
	while( fscanf(frd,"%s",word) != EOF && strcmp(word,"POLYGON") != 0 ) {
		p[0] = atof(word);
		fscanf(frd,"%lf %lf",p+1,p+2);
		fprintf(fwt,"%lf %lf %lf ",p[0],p[1],p[2]);
		OldPos = ftell(frd);
	}
	fputs("\n",fwt);
	if(feof(frd) == 0)
		fseek(frd,OldPos,0);
}


void GoToNextPol(FILE *fptr) {
	long int	LastPos;
	char		word[WORDLENGTH+1];

	while (fscanf(fptr,"%s",word) != EOF && strcmp(word,"POLYGON") != 0)
		LastPos = ftell(fptr);
	if (feof(fptr) == 0)
		fseek(fptr,LastPos,0);
}


void main(int argc, char *argv[]) {
	FILE	*frd, *fwt;
	int	c;
	Vector	vector, v;
	char	word[WORDLENGTH+1];

	if (argc == 1) {
	  puts("PURGE oldfile INTO newfile {vector}");
	  puts("\tnewfile is the name of the purged entity");
	  puts("\toldfile is the name of the file from which to create newfile");
	  puts("\tvector is a vector pointing in the direction of the line of sight");
	  exit(1);
	}
	if (argc != 7) {
	  puts("Improper # of arguments.");
	  exit(1);
	}
	if ((frd = fopen(argv[1],"r")) == NULL) {
	  printf("Can't read file %s\n",argv[3]);
	  exit(1);
	}
	if ((fwt = fopen(argv[3],"w")) == NULL) {
	  printf("Can't rewrite/create file %s\n",argv[1]);
	  exit(1);
	}

	for (c=4; c<7; c++) {
	  v[c-4] = atof(argv[c]);
	}
	while (fscanf(frd,"%s",word) != EOF) {
		GetNormVect(frd,vector);
		if (Dot_Prod(v,vector) <= 0)
			WriteShape(frd,fwt);
		else
			GoToNextPol(frd);
	}
	fclose(fwt);
	fclose(frd);
}

