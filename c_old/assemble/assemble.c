/* ASSEMBLE.C */

#include <stdio.h>
#include <stdlib.h>

void main(int argc, char *argv[]) {

  char s[161];
  register char c;

  if (argc==1)
  {
    puts("ASSEMBLE {picture list} filename");
    puts("filename is the name of the file that will contain the polygons");
    puts("{picture list} is a list of picture filenames, separated by spaces");
    exit(1);
  }
  if (argc<4)
  {
    fputs("Not enough arguments.\n",stderr);
    exit(1);
  }

  sprintf(s,"cat %s %s > %s",argv[1],argv[2],argv[argc-1]);
  system(s);
  for (c=3; c<argc-1; c++)
  {
    sprintf(s,"cat %s %s > %s",argv[argc-1],argv[c],argv[argc-1]);
    system(s);
  }
}