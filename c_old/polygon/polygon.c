/* THIS IS THE FILE 'POLYGON.C'
 * IT ALLOWS THE USER TO CREATE A SINGLE-POLYGON PICTURE FILE BY GIVING:
 * A FILENAME
 * A LIST OF POINTS IN THE POLYGON (IN WORLD COORDINATES)
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void main(int argc,char *argv[]) {
	FILE	*shape;
	int	FirstPt,pt,CorPerPt;

	if (argc==1) {
		puts("POLYGON filename [-p] {list of points}");
		puts("the optional -p flag will make all the z-coordinates zero");
		puts("filename is the name of the file that will contain the points");
		puts("{list of points} is a list of coordinates, separated by spaces");
		exit(1);
	}
	if (argc<5)
	{
		puts("Not enough arguments.");
		exit(1);
	}
	CorPerPt = (strcmp(argv[2],"-p")==0) ? 2 : 3;
	FirstPt = (strcmp(argv[2],"-p")==0) ? 3 : 2;

	if ( ((argc-FirstPt) % CorPerPt) !=0) {
		printf("# of coordinates must be a multiple of %d\n",CorPerPt);
		exit(1);
	}
	if ( (shape=fopen(argv[1],"w")) == NULL ) {
		printf("Can't create file %s\n",argv[1]);
		exit(1);
	}

	fputs("POLYGON ",shape);
	for (pt=FirstPt; pt<argc; pt++) {
		fprintf(shape,"%s ",argv[pt]);
		fprintf(shape,"%s ",argv[++pt]);
		if (CorPerPt==2)
			fputs("0 ",shape);
		else
			fprintf(shape,"%s ",argv[++pt]);
	}
	fputs("\n",shape);
	fclose(shape);
}

