# FILE: etc.mk
#
# GLOBAL G.O.M.S. MAKE MACROS

# FOR UNIX, USE THE FOLLOWING:
SHELL = /bin/bash
CC = cc -O3 -c
LD = cc -o $@

ALL:

ALWAYS:

clean: ALWAYS
	rm -f *.o
