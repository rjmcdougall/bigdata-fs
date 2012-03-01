INCLUDES=-I . -I ../bora/public -I ../include -I ../trpc

BDFSDB=../cassandra/bdfsdb

all : dumpobj dumpobj-raw bdfs_server_test bdfs_cli bdfs_server

clean :
	/bin/rm -f *.o dumpobj dumpobj-raw bdfs_server_test bdfs_cli

bdfs_object.o : bdfs_object.c
	cc -c -g $(INCLUDES) bdfs_object.c

bitmap.o : bitmap.c
	cc -c -g $(INCLUDES) bitmap.c

dumpobj.o : dumpobj.c
	cc -c -g $(INCLUDES) dumpobj.c

stubs.o : stubs.c
	cc -c -g $(INCLUDES) stubs.c

stubs2.o : stubs2.c
	cc -c -g $(INCLUDES) stubs2.c

bdfs_nonesx.o : bdfs_nonesx.c
	cc -c -g -DNON_ESX_TEST $(INCLUDES) bdfs_nonesx.c

dumpobj : bdfs_object.o bitmap.o dumpobj.o stubs.o
	cc -o dumpobj bdfs_object.o bitmap.o dumpobj.o stubs.o

dumpobj-raw : bdfs_object.o bitmap.o dumpobj.o stubs2.o
	cc -o dumpobj-raw bdfs_object.o bitmap.o dumpobj.o stubs2.o

bdfsServer.o : bdfsServer.cpp
	g++ -c -g -DNON_ESX_TEST $(INCLUDES) bdfsServer.cpp

bdfsServerTest.o : bdfsServerTest.cpp
	g++ -c -g -DNON_ESX_TEST $(INCLUDES) bdfsServerTest.cpp

bdfs_server_test : bdfsServerTest.o bdfsServer.o bdfs_nonesx.o stubs.o bdfs_object.o bitmap.o $(BDFSDB)
	g++ -g -DNON_ESX_TEST -o bdfs_server_test -I /work/esx50/bora/public bdfsServerTest.o bdfsServer.o bdfs_nonesx.o stubs.o bdfs_object.o bitmap.o $(BDFSDB)

bdfsServerCLI.o : bdfsServerCLI.cpp
	g++ -c -g -DNON_ESX_TEST $(INCLUDES) bdfsServerCLI.cpp

bdfs_cli : bdfsServerCLI.o bdfsServer.o bdfs_nonesx.o stubs.o bdfs_object.o bitmap.o $(BDFSDB)
	g++ -g -DNON_ESX_TEST -o bdfs_cli -I /work/esx50/bora/public bdfsServerCLI.o bdfsServer.o bdfs_nonesx.o stubs.o bdfs_object.o bitmap.o $(BDFSDB)

bdfsRpcServer.o : bdfsRpcServer.cpp
	g++ -c -g -DNON_ESX_TEST $(INCLUDES) bdfsRpcServer.cpp

proto/Bdfs.pb.o : proto/Bdfs.pb.cc
	g++ -c -g $(INCLUDES) proto/Bdfs.pb.cc

proto/Bdfs.pb.cc proto/Bdfs.pb.h: proto/Bdfs.proto
	@echo + generating protocol buffers
	protoc --cpp_out=. $^

bdfs_server : bdfsRpcServer.o bdfsServer.o bdfs_nonesx.o stubs.o bdfs_object.o bitmap.o Bdfs.pb.o $(BDFSDB)
	g++ -g -DNON_ESX_TEST -o bdfs_server -I /work/esx50/bora/public bdfsRpcServer.o bdfsServer.o bdfs_nonesx.o stubs.o bdfs_object.o bitmap.o Bdfs.pb.o $(BDFSDB) -lprotobuf

