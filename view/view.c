/* THIS IS THE FILE 'VIEW.C'
 * IT DISPLAYS A PICTURE FILE ON THE GRAPHICS SCREEN
 * IT IS LINKED WITH THE OBJECT CODE:
 *	graphics.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#include "../common.h"
#include "../graphics.h"

double	sx, sy, xe, ye, W_Sxrat, W_Syrat;
int		Sxsize, Sysize, error;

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


void draw(GrWin *g, FILE *frd)
{
	int		FirstTime=1;
	double	Wvold[3], Wfv[3], Wv[3];
	char	i, word[WORDLENGTH+1];

	gr_clear(g);
	while (fscanf(frd,"%s",word) != EOF)
		if (strcmp(word,"POLYGON") == 0)
		{
			if (!FirstTime)
			{
				DrawLine(g, Wvold, Wfv);
			}
			else
				FirstTime = 0;
			fscanf(frd,"%lf %lf %lf",Wfv,Wfv+1,Wfv+2);
			for (i=0; i<3; i++) Wvold[i]=Wfv[i];
		}
		else
		{
			Wv[0]=atof(word);
			fscanf(frd,"%lf %lf",Wv+1,Wv+2);
			DrawLine(g, Wvold, Wv);
			for (i=0; i<3; i++) Wvold[i]=Wv[i];
		}
	DrawLine(g, Wvold, Wfv);
	gr_show(g);
}


void main(int argc,char *argv[])
{
	FILE	*frd;
	int		ch;
	double	xInc, yInc;
	GrWin   gr = { .win = NULL, .ren = NULL };
	register char	c;

	if (argc==1)
	{
		puts("VIEW filename [sx xe sy ye]");
		puts("\tfilename is the name of the file to be viewed");
		puts("\tOptional parameters:");
		puts("\t\tsx xe is the range of x to view");
		puts("\t\tsy ye is the range of y to view");
		exit(1);
	}
	if( (argc != 6) && (argc != 2))
	{
		puts("Incorrect # of arguments.");
		exit(1);
	}
	if ( (frd=fopen(argv[1],"r")) == NULL )
	{
		printf("Can't read file %s\n",argv[1]);
		exit(1);
	}

	gr_init(&gr);
	Sxsize = GR_WIDTH;
	Sysize = GR_HEIGHT;
	if( argc==6 ) {
		sx = atof(argv[2]);
		xe = atof(argv[3]);
		sy = atof(argv[4]);
		ye = atof(argv[5]);
	}
	else
	{
		sx = -ASPECT_RATIO;
		xe = ASPECT_RATIO;
		sy = -1.0;
		ye = 1.0;
	}
	xInc = (xe-sx)/20.0;
	yInc = (ye-sy)/20.0;
	W_Sxrat = Sxsize/(xe-sx);
	W_Syrat = Sysize/(ye-sy);

	ch = 0;
	// turn off input buffering
	system("/bin/stty raw");
	// Move & re-draw the view based on user input
	while( ch != 'Q' )
	{
		draw(&gr, frd);
		ch = toupper(getchar());
		switch(ch)
		{
		case 'Q': break;
		case 'H':
			sx -= xInc;
			xe -= xInc;
			break;
		case 'L':
			sx += xInc;
			xe += xInc;
			break;
		case 'J':
			sy -= yInc;
			ye -= yInc;
			break;
		case 'K':
			sy += yInc;
			ye += yInc;
			break;
		}
		rewind(frd);
	}
	// restore input buffering
	system("/bin/stty cooked");
	fclose(frd);
	gr_close(&gr);
}
