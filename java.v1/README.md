This is the Java version of GOMS.
I wrote it to have fun modernizing the code,
make it cross-platform,
and suitable for further development.

As of Dec 2026 the only functions implemented are view_dyn and remhid.
But these were the hardest and required all the common code.
In this "v1" port, each function is a separate executable (JAR file).
The Java code is multi-threaded and performance optimized.
It runs best with parallel garbage collection,
which is applied by the run.sh script.

I don't yet have a makefile. Here's how to build it.

TARGET is the function you want to build. From the main directory java.v1,

compile it: javac goms/*.java goms/TARGET/*.java

jar it: jar -cfe TARGET.jar goms.TARGET.TARGET goms/*.class goms/TARGET/*.class

run it: run.sh TARGET PARAMETERS

PARAMETERS are specific to the function you are running.
