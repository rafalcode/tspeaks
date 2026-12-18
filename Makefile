CC=gcc
CPP=g++
CFLAGS0=-g -Wall
CFLAGS=-g -Wall -std=c99
DBGCFLAGS=-g -Wall -DDBG
SPECLIBS=
BZLIBS=-lbz2

EXECUTABLES=gtlint gtlinta gtat gtat2 gtat0

gtlint: gtlint.c
	${CC} ${CFLAGS0} -o $@ $^
gtlinta: gtlinta.c
	${CC} ${CFLAGS0} -o $@ $^
gtat: gtat.c
	${CC} ${CFLAGS0} -o $@ $^
gtat0: gtat0.c
	${CC} ${CFLAGS0} -o $@ $^
gtat2: gtat2.c
	${CC} ${CFLAGS0} -o $@ $^

.PHONY: clean

clean:
	rm -f ${EXECUTABLES}
