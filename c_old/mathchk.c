#include <stdio.h>
#include <stdlib.h>

double	x, y, z;
long	its, a;

void main (int argc, char *argv[]) {
	if (argc == 1 || (its = atol(argv[1])) == 0)
		its = 40000;
	printf("Starting %ld iterations . . . ", its);
	x = 3.141592653589793;
	y = 2.718281828459045;
	for (a = 1; a <= its; a++)
		z = x * y;
	puts("Done!");
}
