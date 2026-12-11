/* THIS IS THE FILE 'EXTERNAL.H'
 * IT CONTAINS THE VARIABLE DECLARATIONS WHICH ARE COMMON TO MOST OF THE
 * G.O.M.S. PROGRAMS
 */

#define PI M_PI
#define WORDLENGTH 20
#define ASPECT_RATIO 1.325
#define TYPES 13

typedef
	double Matrix[4][4];
typedef
	double Vector[4];

extern
	enum transform { xt,yt,zt,xs,ys,zs,us,xd,yd,zd,xr,yr,zr };

extern
	char *Tlist[];

