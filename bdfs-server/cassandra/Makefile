INCLUDES=-I ../thrift/src -I ../thrift/gen-cpp -I ../include

#GFLAGS = -g
GFLAGS = -O2

OBJS = cassandra_constants.o Cassandra.o BdfsDBImpl.o cassandra_types.o

default: bdfsdb app2

clean :
	/bin/rm -f *.o app2 bdfsdb

App2.o : App2.cpp
	g++ $(GFLAGS) -c $(INCLUDES) App2.cpp

cassandra_constants.o : cassandra_constants.cpp
	g++ $(GFLAGS) -c $(INCLUDES) cassandra_constants.cpp

Cassandra.o : Cassandra.cpp
	g++ $(GFLAGS) -c $(INCLUDES) Cassandra.cpp

BdfsDBImpl.o : BdfsDBImpl.cpp BdfsDBImpl.h
	g++ $(GFLAGS) -c $(INCLUDES) BdfsDBImpl.cpp

cassandra_types.o : cassandra_types.cpp
	g++ $(GFLAGS) -c $(INCLUDES) cassandra_types.cpp

bdfsdb: $(OBJS)
	ld -r -o bdfsdb $(OBJS) ../thrift/libthrift.a

app2 : App2.o bdfsdb
	g++ $(GFLAGS) -o app2 App2.o bdfsdb
