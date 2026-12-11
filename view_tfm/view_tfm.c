/*
 * THIS IS THE FILE VIEW_TFM.C
 * IT APPLIES THE CAMERA TRANSFORMATION TO A PICTURE FILE, WITHOUT CLIPPING.
 * IT IS BUILT WITH THE PROJECT FILE, "VIEW_TFM.PRJ"
 * IT IS LINKED WITH THE FOLLOWING OBJECT CODE:
 *	matrxfns.obj
 *
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "../common.h"
#include "../matrxfns.h"


void main(int argc, char *argv[]) {
	FILE		*frd,*fwt;
	int 		FirstTime=1;
	double		theta,phi,cpos[4],catt[4],DirView[4],v[4],vnew[4],
			fov,npd,fpd;
	Matrix		m[6];
	char		word[WORDLENGTH+1],s[81];
	register char	c,d;

	if (argc==1) {
		puts("VIEW_TFM filename {camera center field near far}");
		puts("\tfilename is the name of the file to be transformed");
		puts("\tcamera is the position of the camera (3 coordinates)");
		puts("\tcenter is the center of attention (3 coordinates)");
		puts("\tfield is the field of view (in degrees)");
		puts("\tnear is the distance to the near plane");
		puts("\tfar is the distance to the far plane");
		exit(1);
	}
	if (argc != 11) {
		puts("Incorrect # of arguments.");
		exit(1);
	}
	if ( (frd=fopen(argv[1],"r")) == NULL ) {
		printf("Can't read file %s\n",argv[1]);
		exit(1);
	}
	if ( (fwt=fopen("temp.txt","w")) == NULL ) {
		puts("Can't overwrite/create file 'temp.txt'");
		exit(1);
	}

	for (c=0; c<3; c++) {
		cpos[c] = atof(argv[c+2]);
		catt[c] = atof(argv[c+5]);
		DirView[c] = catt[c] - cpos[c];
	}
	fov = atof(argv[8])*PI/180;
	npd = atof(argv[9]);
	fpd = atof(argv[10]);
	if (fpd<=npd) {
		puts("Depth of field must greater than zero");
		exit(1);
	}

/*******************************************************************
 * BUILD CAMERA TRANSFORMATION MATRIX FROM THE VALUES GIVEN IN THE *
 * COMMAND-LINE PARAMETERS                                         *
 *******************************************************************/

	Matr_Def(xt,-cpos[0],m[0]);
	Matr_Def(yt,-cpos[1],m[1]);
	Matr_Def(zt,-cpos[2],m[2]);

	if (DirView[0]==0 && DirView[2]==0) {
		if (DirView[1]>0) phi = 90;
		else phi = -90;
		for (c=0; c<4; c++)
			for (d=0; d<4; d++)
				m[3][c][d] = (c == d);
		Matr_Def(xd,-phi,m[4]);
	  }
	else
	{
		phi = atan(DirView[1] /
			sqrt(pow(DirView[0],2) + pow(DirView[2],2)));
		if (DirView[2] == 0) {
			if (DirView[0]>0) theta = 90;
			else theta = -90;
			Matr_Def(yd,theta,m[3]);
			Matr_Def(xr,-phi,m[4]);
		}
		else {
			theta = atan(DirView[0] / DirView[2]);
			Matr_Def(xr,-phi,m[4]);
			if (DirView[2] > 0) Matr_Def(yr, -theta+PI, m[3]);
			else Matr_Def(yr, -theta, m[3]);
		}
	}

	Matr_Zero(m[5]);
	m[5][0][0] = 1 / tan(fov/2);
	m[5][1][1] = 1 / tan(fov/2);
	m[5][2][2] = (fpd+npd) / (fpd-npd);
	m[5][3][2] = 2 * fpd * npd / (fpd-npd);
	m[5][2][3] = -1;

	for (c=0; c<5; c++)
		Matr_Mult(m[c],m[c+1],m[c+1]);

/******************************************************************************
 * APPLY CAMERA TRANSFORMATION MATRIX TO ALL THE POLYGONS IN THE PICTURE FILE *
 ******************************************************************************/

	while ( fscanf(frd, "%s", word) != EOF)
		if (strcmp(word,"POLYGON")==0) {
			if (!FirstTime) fputs("\n",fwt);
			else FirstTime = 0;
			fprintf(fwt,"%s ",word);
		}
		else {
			v[0] = atof(word);
			fscanf(frd,"%lf %lf",v+1,v+2);
			v[3] = 1;
			Vect_Matr(v,m[5],vnew);
			fprintf(fwt,"%lf %lf %lf ",vnew[0],vnew[1],vnew[2]);
		}
	fputs("\n",fwt);
	fclose(fwt);
	fclose(frd);
	sprintf(s,"cp temp.txt %s",argv[1]);
	system(s);
}
