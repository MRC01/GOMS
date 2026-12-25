/* FOR EPSON FX85, PRINTS A HALF-PAGE SCREEN DUMP OF THE CURRENTLY */
/* DISPLAYED GRAPHICS SCREEN */

#include <stdio.h>
#include <graphics.h>

extern int	Sysize, Sxsize;

void GrafDump()
{
  int			x,y;
  register char		currentdot,pin;
  static const char	two[8] = {1, 2, 4, 8, 16, 32, 64, 128};

  fprintf(stdprn,"\x1b@\x1b\x41\x08");

  for (y=0; y<=Sysize; y+=8)
  {
    fputs("\x0a\x1b*\x06\xd0\x02",stdprn);
    for (x= 0; x<=Sxsize; x++)
    {
      pin = 0;
      for (currentdot=0; currentdot<8; currentdot++)
	if (getpixel (x,y+currentdot)) pin += two[7-currentdot];
      fprintf(stdprn,"%c",((pin == 13 || pin == 26) ? 9 : pin) );
    }
  }
  fprintf (stdprn,"\x0a\x1b@");
}