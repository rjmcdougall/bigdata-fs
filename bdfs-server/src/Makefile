INCLUDES=-I . -I ../bora/public -I ../include -I ../trpc

GFLAGS=-g -DDEBUG
#GFLAGS=-O2

NON_ESX_OBJ=bitmap.o bdfs_object.o stubs.o bdfs_nonesx.o
ESX_OBJ=bdfs_esx.o

BDFSDB=../cassandra/bdfsdb

TARGETS= dumpobj bdfs_server_test bdfs_cli bdfs_server bdfs_client \
	bdfs_cli_esx bdfs_server_esx bdfs_client_esx

all : $(TARGETS)

clean :
	/bin/rm -f *.o $(TARGETS) proto/*.cc proto/*.h

.c.o:
	cc -c $(GFLAGS) $(INCLUDES) $<

.cpp.o:
	g++ -c $(GFLAGS) $(INCLUDES) $<

Bdfs.pb.o : proto/Bdfs.pb.cc
	g++ -c $(GFLAGS) $(INCLUDES) proto/Bdfs.pb.cc

proto/Bdfs.pb.cc proto/Bdfs.pb.h: proto/Bdfs.proto
	@echo + generating protocol buffers
	protoc --cpp_out=. $^
	protoc --java_out=. $^

dumpobj : dumpobj.o $(NON_ESX_OBJ)
	cc -o dumpobj dumpobj.o $(NON_ESX_OBJ) -ldl

#dumpobj-raw : bdfs_object.o bitmap.o dumpobj.o stubs2.o
#	cc -o dumpobj-raw bdfs_object.o bitmap.o dumpobj.o stubs2.o

bdfs_server_test : bdfsServerTest.o bdfsServer.o $(NON_ESX_OBJ) $(BDFSDB)
	g++ $(GFLAGS) -o bdfs_server_test -I /work/esx50/bora/public bdfsServerTest.o bdfsServer.o \
	$(NON_ESX_OBJ) $(BDFSDB) -lpthread -ldl

BDFS_CLI_OBJ=bdfsServerCLI.o bdfsServer.o $(BDFSDB)

bdfs_cli : $(BDFS_CLI_OBJ) $(NON_ESX_OBJ)
	g++ $(GFLAGS) -o bdfs_cli -I /work/esx50/bora/public $(BDFS_CLI_OBJ) $(NON_ESX_OBJ) -lpthread -ldl

bdfs_cli_esx : $(BDFS_CLI_OBJ) $(ESX_OBJ)
	g++ $(GFLAGS) -o bdfs_cli_esx -I /work/esx50/bora/public $(BDFS_CLI_OBJ) $(ESX_OBJ) -lpthread

BDFS_SERVER_OBJ=Bdfs.pb.o bdfsRpcServer.o bdfsServer.o Bdfs_service.o $(BDFSDB)

bdfs_server : $(BDFS_SERVER_OBJ) $(NON_ESX_OBJ)
	g++ $(GFLAGS) -o bdfs_server $(BDFS_SERVER_OBJ) $(NON_ESX_OBJ) -lprotobuf -L ../trpc -ltrpc -lpthread -ldl

bdfs_server_esx : $(BDFS_SERVER_OBJ) $(ESX_OBJ)
	g++ $(GFLAGS) -o bdfs_server_esx $(BDFS_SERVER_OBJ) $(ESX_OBJ) -lprotobuf -L ../trpc -ltrpc -lpthread

BDFS_CLIENT_OBJ=bdfsClient.o Bdfs.pb.o $(BDFSDB)

bdfs_client : $(BDFS_CLIENT_OBJ) $(NON_ESX_OBJ)
	g++ $(GFLAGS) -o bdfs_client $(BDFS_CLIENT_OBJ) $(NON_ESX_OBJ) -l protobuf -L ../trpc -ltrpc -ldl

bdfs_client_esx : $(BDFS_CLIENT_OBJ) $(ESX_OBJ)
	g++ $(GFLAGS) -o bdfs_client_esx $(BDFS_CLIENT_OBJ) $(ESX_OBJ) -l protobuf -L ../trpc -ltrpc
