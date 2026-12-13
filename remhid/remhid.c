/*
 * FILE: remhid.c
 *
 * REMOVES HIDDEN LINES FROM A POLYGON FILE
 * ASSUMES CAMERA IS AT +INFINITY ON Z AXIS, LOOKING TOWARD ORIGIN
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <values.h>
#include <string.h>

#include "../common.h"
#include "../matrxfns.h"
#include "../edgelist.h"
#include "../graphics.h"

#define COLOR	1
#define StoWx(x)	(((x) - sXhalf) * S_Wxrat)
#define StoWy(y)	((sYhalf - (y)) * S_Wyrat)
#define WtoSx(x)	(((x) + ASPECT_RATIO) * W_Sxrat)
#define WtoSy(y)	((1 - (y)) * W_Syrat)

int		x, y,
		sXmax, sYmax,
		sXhalf, sYhalf;
double	S_Wxrat, S_Wyrat,
		W_Sxrat, W_Syrat;
FILE	*v_file;
GrWin   gr = { .win = NULL, .ren = NULL };

long	find_closest(e_lst);
void	flush_pol(e_lst *, long, Vector, unsigned char),
		build_S(e_lst *);
unsigned char
	chk_seg(Vector, Vector, Vector, Vector, Vector, unsigned char);


void SetWorldScreenRatios() {
	int		*scrSiz;

	scrSiz = gr_get_size();
	sXmax = scrSiz[0];
	sYmax = scrSiz[1];
	sXhalf = sXmax / 2;
	sYhalf = sYmax / 2;
	S_Wyrat = 2.0 / sYmax;
	W_Syrat = sYmax / 2.0;
	S_Wxrat = ASPECT_RATIO / sXhalf;
	W_Sxrat = sXhalf / ASPECT_RATIO;
}


/*
 * ALGORITHM VARIABLES:
 * a:	EDGE-LIST OF CURRENTLY ACTIVE POLYGON INTERSECTION SEGMENTS
 * s:	EDGE-LIST OF ALL POLYGONS THAT INTERSECT THIS SCAN LINE
 * currID: POLYGON THAT IS CURRENTLY CLOSEST TO CAMERA (VISIBLE)
 * newID:  RESULT OF RE-COMPUTING THE CLOSEST POLYGON TO THE CAMERA
 *
 * ALGORITHM:
 * FOR EACH SCAN LINE
 *	GENERATE EDGE-LIST s
 *	GO FROM LEFT TO RIGHT
 *		IF THE LEFT EDGE OF A POLYGON IN s IS CROSSED
 *			ADD THE POLYGON TO EDGE-LIST a
 *		IF THE RIGHT EDGE OF A POLYGON IS CROSSED
 *			REMOVE THE POLYGON FROM BOTH s AND a
 *		COMPUTE THE POLYGON IN a CLOSEST TO CAMERA
 *		IF IT CHANGED, PLOT A POINT
*/
void main (int argc, char *argv[]) {
	e_lst	a = NULL, s = NULL, p = NULL;
	long	currID, newID;
	int		oldx;

	if (argc != 2) {
		fputs("Use: remhid VIEW_FILE\n", stderr);
		fputs("\tremoves hidden lines from VIEW_FILE\n", stderr);
		exit(1);
	}
	if ((v_file = fopen(argv[1], "r")) == NULL) {
		fputs("remhid: can't open input file\n", stderr);
		exit(2);
	}
	gr_init(&gr);
	gr_clear(&gr);
	/* Set the ratios after initializing the screen,
	 * because we have to know the screen size & aspect ratio.
	*/
	SetWorldScreenRatios();
	for (y = 0; y < sYmax; y++) {
		build_S(&s);
		if (s != NULL) {
			oldx = 0;
			currID = -1;
			for (x = 0; x < sXmax; x++) {
				while ((p = e_lst_next(s)) != NULL)
					if (!e_lst_chk(a, p->id) && x >= WtoSx(p->x1))
						e_lst_add(&a, p);
				while ((p = e_lst_next(a)) != NULL)
					if (x >= WtoSx(p->x2)) {
						e_lst_del(&a, p->id);
						e_lst_del(&s, p->id);
					}
				if ((newID = find_closest(a)) != currID) {
					if (currID != -1 && x > oldx) {
						gr_line(&gr, oldx, y, x - 1, y);
					}
					if (newID != -1)
						oldx = x + 1;
					currID = newID;
				}
			}
			e_lst_fre(&s);
			e_lst_fre(&a);
		}
	}
	fclose(v_file);
	gr_show(&gr);
	// wait for user keyboard entry
	getc(stdin);
	gr_close(&gr);
}


/*
 * BUILDS EDGE-LIST s BY FINDING ENDPOINTS OF INTERSECTIONS OF EACH POLYGON
 * 	IN FILE vfile WITH SCAN LINE y
 * id FIELD:	THE lseek LOCATION OF THAT POLYGON'S POINTS
 * x1, z1:	LEFTMOST INTERSECTION OF POLYGON WITH SCAN LINE
 * x2, z2:	RIGHTMOST
 * dz FIELD:	THE Z-X SLOPE OF THE POLYGON (z2 -z1)/(x2 - x1)
 *
 * CAVEATS: IF THE CLIPPING POINT ON THE SCAN LINE LIES IN THE PLANE OF ONE
 *	OF THE POLYGONS IN THE PICTURE FILE, THIS PROGRAM WILL CRASH!
*/
void build_S(e_lst *s) {
	static Vector	v = {0, 1, 0},
					p = {0, 0, 0};
	Vector	FirstV,
			t1, t2, w, i;
	unsigned char
		num_int,
		c,
		first_time = 1;
	long	pol_id;
	char	word[WORDLENGTH];

	p[1] = StoWy(y);
	while (fscanf(v_file, "%s", word) != EOF)
		if (strcmp(word, "POLYGON") == 0) {
			if (first_time)
				first_time = 0;
			else
				if ((num_int += chk_seg(t1, FirstV, v, p, i, num_int)) > 0)
					flush_pol(s, pol_id, i, num_int);
			num_int = 0;
			pol_id = ftell(v_file);
			fscanf(v_file, "%lf %lf %lf", t1, t1+1, t1+2);
			for (c = 0; c < 3; c++)
				FirstV[c] = t1[c];
		}
		else {
			t2[0] = atof(word);
			fscanf(v_file, "%lf %lf", t2+1, t2+2);
			num_int += chk_seg(t1, t2, v, p, i, num_int);
			for (c = 0; c < 3; c++)
				t1[c] = t2[c];
		}
	if ((num_int += chk_seg(t1, FirstV, v, p, i, num_int)) > 0)
		flush_pol(s, pol_id, i, num_int);
	rewind(v_file);
}


/*
 * RETURNS THE FILE ID OF THE POLYGON IN EDGELIST 'S' THAT IS CLOSEST TO
 * THE OBSERVER (THE ONE WITH THE MAXIMAL Z VALUE FOR THE CURRENT X).
*/
long find_closest(e_lst s) {
	double	Zmax = -MAXDOUBLE,
		z;
	long	IDmax = -1;
	e_lst	p;

	while ((p = e_lst_next(s)) != NULL)
		if ((z = p->z1 + p->dz * (StoWx(x) - p->x1)) > Zmax) {
			Zmax = z;
			IDmax = p->id;
		}
	return IDmax;
}


/*
 * CHECKS TO SEE IF THE SEGMENT BETWEEN POLYGON VERTICES t1 & t2 CROSSES THE
 * SCAN-LINE PLANE.  IF IT DOES, COMPUTES INTERSECTION POINT AND PLACES INTO
 * VECTOR i.
*/
unsigned char chk_seg(Vector t1, Vector t2, Vector v, Vector p, Vector i,
			unsigned char num_int) {
	unsigned register char
		c;
	Vector	w1, w2;
	double	d1, d2,
		i_loc;

	if ((t1[1] - p[1]) * (t2[1] - p[1]) < 0) {
		for (c = 0; c < 3; c++) {
			w1[c] = t1[c] - p[c];
			w2[c] = t2[c] - p[c];
		}
		d1 = Dot_Prod(v, w1);
		d2 = Dot_Prod(v, w2);
		i_loc = fabs(d1 / (d1 - d2));
		i[num_int] = t1[0] + i_loc * (t2[0] - t1[0]);
		i[num_int + 1] = t1[2] + i_loc * (t2[2] - t1[2]);
		return 2;
	}
	else return 0;
}


/*
 * ADDS THE POLYGON'S INTERSECTION POINTS TO THE EDGELIST s
*/
void flush_pol (e_lst *s, long pol_id, Vector i, unsigned char num_int) {
	e_lst_node
		e;
	unsigned register char
		c;

	if (num_int == 2) {
		e.x1 = e.x2 = i[0];
		e.z1 = e.z2 = i[1];
		e.dz = 0;
	}
	else {
		if (i[0] < i[2])
			c = 0;
		else
			c = 2;
		e.x1 = i[c];
		e.z1 = i[c + 1];
		e.x2 = i[2 - c];
		e.z2 = i[3 - c];
		e.dz = (e.z2 - e.z1) / (e.x2 - e.x1);
	}
	e.id = pol_id;
	e_lst_add(s, &e);
}
