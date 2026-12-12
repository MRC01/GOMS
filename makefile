# FILE: makefile
#
# GENERATES THE GOMS SYSTEM

all: modules targets binaries

include etc.mk

# UPDATE LINK MODULES, THEN EXECUTABLE PROGRAMS

modules: matrxfns.o ptstack.o ptlist.o polylist.o edgelist.o graphics.o targets

matrxfns.o: matrxfns.c external.h
	$(CC) matrxfns.c

ptstack.o: ptstack.c external.h ptstack.h
	$(CC) ptstack.c

ptlist.o: ptlist.c external.h ptlist.h
	$(CC) ptlist.c

polylist.o: polylist.c polylist.h ptlist.h external.h
	$(CC) polylist.c

edgelist.o: edgelist.c edgelist.h
	$(CC) edgelist.c

graphics.o: graphics.c graphics.h
	$(CC) graphics.c

binaries:
	mkdir -p bin
	cp assemble/assemble bin
	cp cama_tfm/cama_tfm bin
	cp clip/clip bin
	cp create/create bin
	cp polygon/polygon bin
	cp purge/purge bin
	cp remhid/remhid bin
	cp sweep/sweep bin
	cp tranform/tranform bin
	cp vol_rev/vol_rev bin
	cp view_dyn/view_dyn bin
	cp view_tfm/view_tfm bin
	cp view/view bin

clean::
	cd assemble ; make clean
	cd cama_tfm ; make clean
	cd clip ; make clean
	cd create ; make clean
	cd polygon ; make clean
	cd purge ; make clean
	cd remhid ; make clean
	cd sweep ; make clean
	cd tranform ; make clean
	cd vol_rev ; make clean
	cd view_dyn ; make clean
	cd view_tfm ; make clean
	cd view ; make clean

# BUILD ALL TARGETS
targets: targ1 targ2 targ3 targ4 targ5 targ6 targ7 targ8 targ9 targ10 targ11 targ12 targ13

# LINK MODULES

targ1:
	cd assemble ; make

targ2:
	cd cama_tfm ; make

targ3:
	cd clip ; make

targ4:
	cd create ; make

targ5:
	cd polygon ; make

targ6:
	cd purge ; make

targ7:
	cd remhid ; make

targ8:
	cd sweep ; make

targ9:
	cd tranform ; make

targ10:
	cd vol_rev ; make

targ11:
	cd view_tfm ; make

targ12:
	cd view ; make

targ13:
	cd view_dyn ; make
