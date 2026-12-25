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

int 		ch,
			Sxsize, Sysize, error;
Vector		cpos[4],catt[4],v[4],vnew[4];
double		fov,npd,fpd,
			xInc,yInc,zInc,fovInc,
			sx, sy, xe, ye, W_Sxrat, W_Syrat;
char		c,d;
PolyList	pollSrc, pollView;
GrWin		gr = { .win = NULL, .ren = NULL };

/*
 * BUILD CAMERA TRANSFORMATION MATRIX
*/
void build_view_matrix(Matrix viewTForm, Vector cpos, Vector catt, double fov, double npd, double fpd) {
	double	theta, phi, DirView[4];
	Matrix	m[6];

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
	// copy results to the view transform matrix
	memcpy(viewTForm, m[5], 16*sizeof(double));
}

/*
 * APPLY CAMERA TRANSFORMATION MATRIX TO ALL THE POLYGONS IN THE PICTURE
 * READS FROM pollSrc, WIPES & REPLACES pollTgt
*/
void apply_view_matrix(Matrix viewTform) {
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
				Vect_Matr(vSrc, viewTform, vTgt);
				PtListAdd(&polTgt, vTgt);
				vec = vec->next;
			}
			PtListSetColor(polTgt, polSrc->color);
			PolyListAdd(&pollView, polTgt);
		}
		polNode = polNode->next;
	}
}

/* Create a polygon consisting of the line defined by points a1 & a2.
 * Add it to the given PolyList.
*/
void AddAxisLine(PolyList pl, Vector a1, Vector a2, int c[]) {
	Polygon	p = NULL;

	PtListAdd(&p, a1);
	PtListAdd(&p, a2);
	PtListSetColor(p, c);
	PolyListAdd(&pl, p);
}

/* CONVERTS WORLD COORDINATES TO SCREEN COORDINATES
 * INVERTS THE Y-COORDINATE
*/
void DrawLine(GrWin *gr, double wp1[], double wp2[], int c[]) {
	double sp1[2], sp2[2];

	sp1[0] = (wp1[0]-sx) * W_Sxrat;
	sp2[0] = (wp2[0]-sx) * W_Sxrat;
	sp1[1] = (sy-wp1[1]) * W_Syrat + Sysize;
	sp2[1] = (sy-wp2[1]) * W_Syrat + Sysize;
	gr_setColor(gr, c);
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
	int			*c;

	gr_clear(g);
	// Iterate through the transformed (view) polygons
	polNode = PolyListItr(pollView);
	while(polNode != NULL) {
		pol = polNode->p;
		if(pol != NULL) {
			c = pol->color;
			// Iterate through the points/vectors in this polygon
			vec = PtListItr(pol);
			// remember the first point/vector
			if(vec != NULL) {
				Vect_Assign(Wfv, vec->v);
				Vect_Assign(Wvold, vec->v);
				vec = vec->next;
			}
			while(vec != NULL) {
				Vect_Assign(Wv, vec->v);
				DrawLine(g, Wvold, Wv, c);
				Vect_Assign(Wvold, Wv);
				vec = vec->next;
			}
			DrawLine(g, Wvold, Wfv, c);
		}
		polNode = polNode->next;
	}
	gr_show(g);
}


void main(int argc, char *argv[]) {
	Vector	cpos = {1.0, 1.0, 20.0},
			catt = {0.0, 0.0, 0.0},
			ctrPos = {0.0, 0.0, 0.0, 1.0},
			xAxis = {10.0, 0.0, 0.0, 1.0},
			yAxis = {0.0, 10.0, 0.0, 1.0},
			zAxis = {0.0, 0.0, 10.0, 1.0};
	double	fov = 75.0*PI/180.0,
			npd = 0.1,
			fpd = 20;
	Matrix	viewTForm;
	int		cRed[3] = {128, 64, 64},
			cBlue[3] = {64, 64, 128},
			cGreen[3] = {64, 128, 64};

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
	if ((argc != 2) && (argc != 11)) {
		puts("Incorrect # of arguments.");
		exit(1);
	}
	if((pollSrc = PolyListReadFile(argv[1])) == NULL) {
		printf("Can't read file %s\n",argv[1]);
		exit(1);
	}

	// Add X, Y, Z axes to the drawing
	AddAxisLine(pollSrc, ctrPos, xAxis, cRed);
	AddAxisLine(pollSrc, ctrPos, yAxis, cGreen);
	AddAxisLine(pollSrc, ctrPos, zAxis, cBlue);

	if(argc > 2) {
		// Parameters provided, so override the defaults.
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
	while( toupper(ch) != 'Q' )
	{
		build_view_matrix(viewTForm, cpos, catt, fov, npd, fpd);
		apply_view_matrix(viewTForm);

		draw(&gr);

		ch = getchar();
		switch(ch)
		{
		case 'h':
			cpos[0] -= xInc;
			break;
		case 'H':
			cpos[0] -= xInc*10.0;
			break;
		case 'l':
			cpos[0] += xInc;
			break;
		case 'L':
			cpos[0] += xInc*10.0;
			break;
		case 'j':
			cpos[1] -= yInc;
			break;
		case 'J':
			cpos[1] -= yInc*10.0;
			break;
		case 'k':
			cpos[1] += yInc;
			break;
		case 'K':
			cpos[1] += yInc*10.0;
			break;
		case 'u':
			cpos[2] += zInc;
			break;
		case 'U':
			cpos[2] += zInc*10.0;
			break;
		case 'm':
			cpos[2] -= zInc;
			break;
		case 'M':
			cpos[2] -= zInc*10.0;
			break;
		case 'w':
			fov += fovInc;
			break;
		case 'n':
			fov -= fovInc;
			break;
		}
	}
	// restore input buffering
	system("/bin/stty cooked echo");
	gr_close(&gr);
	printf("CPos: %.2f, %.2f, %.2f\tFOV: %.2f\n",cpos[0], cpos[1], cpos[2], fov*180.0/PI);
}
