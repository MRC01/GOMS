/* THIS IS THE FILE 'TRANFORM.C'
 * IT APPLIES A SET OF ELEMENTARY HOMEOMORPHIC TRANSFORMATIONS TO A
 * PICTURE FILE AND OUTPUTS THE TRANSFORMED VERSION OF THE FILE
 * IT IS LINKED WITH THE OBJECT CODE:
 *	matrxfns.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "../common.h"
#include "../matrxfns.h"


/*
 * GIVEN A STRING, RETURNS THE ENUMERATED TYPE
 * REPRESENTED BY THE STRING
*/
int GetTform(char *string) {
	int	val=-1, c=-1;

	while (++c < TYPES)
		if (strcmp(string,Tlist[c])==0) return c;
	return val;
}


void main(int argc, char *argv[]) {
  FILE		*frd, *fwt;
  int 		Tform, FirstTime=1;
  Matrix	m1, m2;
  double	parm, v[4], vnew[4];
  char		word[WORDLENGTH+1], s[81];
  register char	c, d;

  if (argc == 1)
  {
    puts("TRANFORM filename {list of elementary transformations}");
    puts("\tfilename is the name of the file to be transformed");
    puts("\tTransform codes: xt,yt,zt,xs,ys,zs,us,xr,yr,zr,xd,yd,zd");
    exit(1);
  }
  if (argc < 4)
  {
    puts("Not enough arguments.");
    exit(1);
  }
  if ( (frd = fopen(argv[1],"r")) == NULL )
  {
    printf("Can't read file %s\n",argv[1]);
    exit(1);
  }
  if ( (fwt = fopen("temp.txt","w")) == NULL )
  {
    puts("Can't rewrite/create file 'temp.txt'");
    exit(1);
  }
  if (argc % 2 != 0)
  {
    puts("# of parameters must be even");
    exit(1);
  }

/*******************************
 * MAKE m1 THE IDENTITY MATRIX *
 *******************************/

  for (c=0; c<4; c++)
    for (d=0; d<4; d++)
	m1[c][d] = (c == d);

/*
 * BUILD FINAL TRANSFORMATION MATRIX
 * FROM ELEMENTARY TRANSFORMATION MATRICES
*/
  for (c=2; c<argc; c++)
  {
    if( (Tform=GetTform(argv[c])) == -1)
    {
      printf("%s is not a transform code - %s not changed.\n",argv[c],argv[1]);
      exit(1);
    }
    parm = atof(argv[++c]);
    Matr_Def(Tform,parm,m2);
    Matr_Mult(m1,m2,m1);
  }

/*
 * APPLY FINAL TRANSFORMATION MATRIX
 * TO POINTS IN THE PICTURE FILE,
 * WRITE RESULT TO THE TEMPORARY FILE
*/
  while ( fscanf(frd, "%s", word) != EOF)
    if (strcmp(word,"POLYGON")==0)
    {
      if (!FirstTime)
        fputs("\n",fwt);
      else
	FirstTime = 0;
      fprintf(fwt,"%s ",word);
    }
    else
    {
      v[0] = atof(word);
      fscanf(frd,"%lf %lf",v+1,v+2);
      v[3] = 1;
      Vect_Matr(v,m1,vnew);
      fprintf(fwt,"%lf %lf %lf ",vnew[0],vnew[1],vnew[2]);
    }
  fputs("\n", fwt);
  fclose(fwt);
  fclose(frd);
  sprintf(s,"copy temp.txt %s",argv[1]);
  system(s);
}

