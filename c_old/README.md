GOMS: Graphics Object Modeling System

In 1988-1989 I took 3-D computer graphics at UC Davis.

In this class we derived the math for doing 3-D graphics:
transformations, perspective, hidden surface removal, etc.
Then we implemented the math using matrices,
assuming every shape was a 2-D (flat) polygon defined in 3-D space.

We built a simple system to model, transform and view objects.

The class projects involved creating models of everyday objects:
balls, cups, etc. modeling and displaying them.
The final project was to model and display the hall outside the classroom.

Back then I wrote the code on my Leading Edge Model D,
a 4.77 MHz IBM XT clone with Hercules 720x348 graphics,
using DOS and Turbo C.
During this class I got an 8087 math co-processor, which made this code run about twice as fast
(Intel CPUs now have this built-in, since the 80486).
I also wrote code to print to my Epson FX-85 dot matrix printer,
whatever was displayed on the screen.
This worked by directly addressing the print head's vertical row of pins to match the screen pixels.

37 years later, I got bored and decided to get this old code working on my Ubuntu Linux system.
I used SDL 2 for the display graphics, since it is simple to use.

The code works, but consider it "as-is" - inefficient and buggy,
slapped together quickly and under stress to meet deadlines.
Even though that old PC was maxxed out at 640 kB RAM,
complex pictures took 100+ kB to store, so it couldn't hold entire pictures in RAM.
Thus it processes data from disk files, reading on-the-fly, processing a single polygon at a time.
One exception is hidden surface removal, which requires comparing polygons to each other to compute intersections.
Here, GOMS uses edge and point lists and stacks.
These are implemented directly with pointers, since C++ and STL didn't exist back then.

Note that since each polygon is processed independently, this code would benefit from multi-threading.
Back then, multi-threading did not exist.
Multi-processing did exist (using fork()/exec()) but multi-processor computers were quite rare
(even the servers at UCD were single-CPU PDP-11s).
