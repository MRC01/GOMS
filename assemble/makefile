# FILE: makefile
#
# BUILDS THE 'assemble' PROGRAM

# FOR UNIX, USE:
include ../etc.mk

# DEPENDENCIES

ALL: assemble

assemble: assemble.o
	$(LD) assemble.o

assemble.obj: assemble.c
	$(CC) assemble.c
