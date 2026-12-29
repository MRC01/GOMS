I got bored and decided to get this nearly 40 year old code working on my Ubuntu Linux system.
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
