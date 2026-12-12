/*
 * THIS IS THE FILE VIEW_DYN.C
 * IT APPLIES THE CAMERA TRANSFORMATION TO A PICTURE FILE, WITHOUT CLIPPING.
 * IT COMBINES THE TRANSFORMATION WITH THE VIEW,
 * AND ALLOWS THE USER TO SHIFT THE PERSPECTIVE WHILE VIEWING.
 * IT IS LINKED WITH THE FOLLOWING OBJECT CODE:
 *	matrxfns.o
 *	graphics.o
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "../common.h"
#include "../matrxfns.h"
#include "../polylist.h"
#include "../graphics.h"

int 		FirstTime=1,
			ch,
			Sxsize, Sysize, error;
double		theta,phi,cpos[4],catt[4],DirView[4],v[4],vnew[4],
			fov,npd,fpd,
			xInc,yInc,zInc,fovInc,
			sx, sy, xe, ye, W_Sxrat, W_Syrat;
Matrix		m[6];
char		word[WORDLENGTH+1],s[81],
			c,d;
PolyList	pollSrc, pollView;
GrWin		gr = { .win = NULL, .ren = NULL };

/*
 * BUILD CAMERA TRANSFORMATION MATRIX
*/
void build_view_matrix() {
	for(c = 0; c < 3; c++)
		DirView[c] = catt[c] - cpos[c];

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
}

/*
 * APPLY CAMERA TRANSFORMATION MATRIX TO ALL THE POLYGONS IN THE PICTURE
 * READS FROM pollSrc, WIPES & REPLACES pollTgt
*/
void apply_view_matrix() {
	PolyNode	polNode;
	Polygon		polSrc, polTgt;
	PtNode		vec;
	Vector		vSrc, vTgt;

	PolyListClear(&pollView);
	polNode = PolyListItr(pollSrc);
	while(polNode != NULL) {
		polSrc = polNode->p;
		if(polSrc != NULL) {
			polTgt = NULL;
			vec = PtListItr(polSrc);
			while(vec != NULL) {
				Vect_Assign(vSrc, vec->v);
				vSrc[3] = 1.0;
				Vect_Matr(vSrc, m[5], vTgt);
				PtListAdd(&polTgt, vTgt);
				vec = vec->next;
			}
			PolyListAdd(&pollView, polTgt);
		}
		polNode = polNode->next;
	}
}

/* CONVERTS WORLD COORDINATES TO SCREEN COORDINATES
 * INVERTS THE Y-COORDINATE
*/
void DrawLine(GrWin *gr, double wp1[], double wp2[]) {
	double sp1[2], sp2[2];

	sp1[0] = (wp1[0]-sx) * W_Sxrat;
	sp2[0] = (wp2[0]-sx) * W_Sxrat;
	sp1[1] = (sy-wp1[1]) * W_Syrat + Sysize;
	sp2[1] = (sy-wp2[1]) * W_Syrat + Sysize;

	gr_line(gr, sp1[0], sp1[1], sp2[0], sp2[1]);
}

/*
 * DRAW THE GIVEN PolyList, USING THE ALREADY-DEFINED VIEW XFORM
*/
void draw(GrWin *g)
{
	PolyNode	polNode;
	Polygon		pol;
	PtNode		vec;
	Vector		Wvold, Wfv, Wv;

	gr_clear(g);
	// Iterate through the transformed (view) polygons
	polNode = PolyListItr(pollView);
	while(polNode != NULL) {
		pol = polNode->p;
		if(pol != NULL) {
			// Iterate through the points/vectors in this polygon
			vec = PtListItr(pol);
			// remember the first point/vector
			if(vec != NULL) {
				Vect_Assign(Wfv, vec->v);
				Vect_Assign(Wvold, vec->v);
				//for(c = 0; c < 3; c++)
				//	Wfv[c] = Wvold[c] = vec->v[c];
				vec = vec->next;
			}
			while(vec != NULL) {
				Vect_Assign(Wv, vec->v);
				//for(c = 0; c < 3; c++)
				//	Wv[c] = vec->v[c];
				DrawLine(g, Wvold, Wv);
				Vect_Assign(Wvold, Wv);
				//for(c = 0; c < 3; c++)
				//	Wvold[c] = Wv[c];
				vec = vec->next;
			}
			DrawLine(g, Wvold, Wfv);
		}
		polNode = polNode->next;
	}
	gr_show(g);
}


void main(int argc, char *argv[]) {
	if (argc==1) {
		puts("VIEW_DYN filename {camera center field near far}");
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
	if((pollSrc = PolyListReadFile(argv[1])) == NULL) {
		printf("Can't read file %s\n",argv[1]);
		exit(1);
	}
	if((pollView = PolyListReadFile(argv[1])) == NULL) {
		printf("Can't read file %s\n",argv[1]);
		exit(1);
	}

	for (c=0; c<3; c++) {
		cpos[c] = atof(argv[c+2]);
		catt[c] = atof(argv[c+5]);
	}
	fov = atof(argv[8])*PI/180.0;
	npd = atof(argv[9]);
	fpd = atof(argv[10]);
	if (fpd<=npd) {
		puts("Depth of field must greater than zero");
		exit(1);
	}
	Sxsize = GR_WIDTH;
	Sysize = GR_HEIGHT;
	sx = -ASPECT_RATIO;
	xe = ASPECT_RATIO;
	sy = -1.0;
	ye = 1.0;
	xInc = (xe-sx)/20.0;
	yInc = (ye-sy)/20.0;
	zInc = yInc;
	fovInc = PI/180.0;
	W_Sxrat = Sxsize/(xe-sx);
	W_Syrat = Sysize/(ye-sy);

	gr_init(&gr);
	ch = 0;
	// turn off input buffering
	system("/bin/stty raw -echo");
	// Re-compute & re-draw the view based on user input
	while( ch != 'Q' )
	{
		build_view_matrix();
		apply_view_matrix();

		draw(&gr);

		ch = toupper(getchar());
		switch(ch)
		{
		case 'Q': break;
		case 'H':
			cpos[0] -= xInc;
			break;
		case 'L':
			cpos[0] += xInc;
			break;
		case 'J':
			cpos[1] -= yInc;
			break;
		case 'K':
			cpos[1] += yInc;
			break;
		case 'U':
			cpos[2] += zInc;
			break;
		case 'M':
			cpos[2] -= zInc;
			break;
		case 'W':
			fov += fovInc;
			break;
		case 'N':
			fov -= fovInc;
			break;
		}
	}
	// restore input buffering
	system("/bin/stty cooked echo");
	gr_close(&gr);
}
