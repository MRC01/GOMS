/* THIS IS THE FILE MATRXFNS.C
 * IT IS THE MODULE THAT INCLUDES ALL THE MATRIX MANIPULATION ROUTINES
 * ITS HEADER FILE IS CALLED "matrxfns.h"
 */

#include <math.h>
#include <string.h>

#include "external.h"

/* FILLS THE GIVEN MATRIX WITH ZEROS, IN PLACE.
*/

void Matr_Zero(Matrix m)
{
	char	c,d;
	for (c=0; c<4; c++)
		for (d=0; d<4; d++)
			m[c][d] = 0;
}


void Vect_Assign(Vector vTgt, Vector vSrc) {
	register char c;
	for(c = 0; c < 4; c++)
		vTgt[c] = vSrc[c];
}


/* MULTIPLIES TWO MATRICES m1 & m2
 * PUTS THE PRODUCT MATRIX product IN THE PARAMETER
 * INTERNAL MATRIX VARIABLE ALLOWS THE FUNCTION TO BE CALLED THUS:
 * Matr_Mult (a, b, b); IN ADDITION TO Matr_Mult (a, b, c);
 */

void Matr_Mult(Matrix m1, Matrix m2, Matrix product) {
	register	char i,j;
	Matrix		local;

	for (i=0; i<4; i++)
		for (j=0; j<4; j++)
			local[i][j] = m1[i][0]*m2[0][j] +
					m1[i][1]*m2[1][j] +
					m1[i][2]*m2[2][j] +
					m1[i][3]*m2[3][j];
	memcpy(product, local, 16*sizeof(double));
}


/* MULTIPLIES VECTOR v BY MATRIX m
 * USES HOMOGENEOUS COORDINATES -- DIVIDES EACH COORDINATE OF THE PRODUCT
 * VECTOR BY ITS 4th COORDINATE
 * PUTS THE PRODUCT VECTOR product INTO THE PARAMETER
 * LOCAL VECTOR ALLOWS FUNCTION TO BE CALLED THUS:
 * Vect_Matr (v, m, v); IN ADDITION TO Vect_Matr (v1, m, v2);
 */

void Vect_Matr(Vector v, Matrix m, Vector product) {
	register char	i;
	Vector		local;

	for (i=0; i<4; i++)
		local[i] = v[0]*m[0][i] + v[1]*m[1][i] +
				v[2]*m[2][i] + v[3]*m[3][i];
	for (i=0; i<4; i++)
		product[i] = local[i]/local[3];
}


/* GIVEN A MATRIX TYPE AND A PARAMETER, BUILDS A MATRIX OF THE SPECIFIED
 * TYPE USING THE GIVEN PARAMETER
 * PUTS THE MATRIX INTO THE PARAMETER
 */

void Matr_Def(enum transform type, double parm, Matrix product) {
	register char i,j;

	for (i=0; i<4; i++)
		for (j=0; j<4; j++)
			product[i][j] = 0;
	product[3][3] = 1;

	switch(type) {
	case xt:
		product[3][0] = parm;
		product[0][0] = product[1][1] = product[2][2]=1;
		break;
	case yt:
		product[3][1] = parm;
		product[0][0] = product[1][1] = product[2][2] = 1;
		break;
	case zt:
		product[3][2] = parm;
		product[0][0] = product[1][1] = product[2][2] = 1;
		break;
	case xs:
		product[0][0] = parm;
		product[1][1] = product[2][2] = 1;
		break;
	case ys:
		product[1][1] = parm;
		product[0][0] = product[2][2] = 1;
		break;
	case zs:
		product[2][2] = parm;
		product[0][0] = product[1][1] = 1;
		break;
	case us:
		product[0][0] = product[1][1] = product[2][2] = parm;
		break;
	case xd:
		parm *= PI/180;
	case xr:
		product[0][0] = 1;
		product[1][1] = product[2][2] = cos(parm);
		product[1][2] = sin(parm);
		product[2][1] = -product[1][2];
		break;
	case yd:
		parm *= PI/180;
	case yr:
		product[1][1] = 1;
		product[0][0] = product[2][2] = cos(parm);
		product[2][0] = sin(parm);
		product[0][2] = -product[2][0];
		break;
	case zd:
		parm *= PI/180;
	case zr:
		product[2][2] = 1;
		product[0][0] = product[1][1] = cos(parm);
		product[0][1] = sin(parm);
		product[1][0] = -product[0][1];
		break;
	default:
		product[0][0] = product[1][1] = product[2][2] = 1;
		break;
	}
 }


double Dot_Prod(Vector v1, Vector v2) {
	return (v1[0]*v2[0] + v1[1]*v2[1] + v1[2]*v2[2]);
}


double norm(Vector v) {
	return sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
}

