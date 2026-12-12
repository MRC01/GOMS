/* THIS IS THE FILE 'COMMON.H'
 * IT CONTAINS THE VARIABLE DECLARATIONS WHICH ARE COMMON TO MOST OF THE
 * G.O.M.S. PROGRAMS
 * This file declares and allocates the global vars.
 */

#define PI M_PI
#define WORDLENGTH 20
#define ASPECT_RATIO 1.325
#define TYPES 13

typedef
	double Matrix[4][4];
typedef
	double Vector[4];

enum transform { xt,yt,zt,xs,ys,zs,us,xd,yd,zd,xr,yr,zr };

char *Tlist[TYPES] = { "xt", "yt", "zt", "xs", "ys", "zs", "us",
		"xd", "yd", "zd", "xr", "yr", "zr" };
