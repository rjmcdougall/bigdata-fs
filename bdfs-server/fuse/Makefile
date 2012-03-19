INCLUDES=-I . -I ../bora/public -I ../include -I ../trpc

TARGETS= bdfs_fuse

all : $(TARGETS)

clean :
	/bin/rm -f *.o $(TARGETS) 

.c.o:
	cc -c -g $(INCLUDES) $<

.cpp.o:
	g++ -c -g -D_FILE_OFFSET_BITS=64 $(INCLUDES) $<

BDFS_FUSE_OBJ=bdfs_fuse.o ../src/Bdfs.pb.o

bdfs_fuse : $(BDFS_FUSE_OBJ)
	g++ -g -o bdfs_fuse $(BDFS_FUSE_OBJ) -lprotobuf -L ../trpc -l trpc -lfuse

