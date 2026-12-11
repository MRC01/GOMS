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
using Turbo C.

37 years later, I got bored and decided to get this old code working on my Ubuntu Linux system.
I used SDL 2 for the graphics, since it is simple to use.

The code works, but consider it "as-is" - inefficient and buggy.
Even though that old PC was maxxed out at 640 kB RAM,
complex pictures took 100+ kB to store, so it couldn't hold entire pictures in RAM.
Thus it processes data on-the-fly as it reads it from disk.
