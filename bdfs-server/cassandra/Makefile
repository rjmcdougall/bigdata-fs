INCLUDES=-I ../thrift/src -I ../thrift/gen-cpp -I ../include

OBJS = cassandra_constants.o Cassandra.o BdfsDBImpl.o cassandra_types.o

default: bdfsdb app2

clean :
	/bin/rm -f *.o app2 bdfsdb

App2.o : App2.cpp
	g++ -g -c $(INCLUDES) App2.cpp

cassandra_constants.o : cassandra_constants.cpp
	g++ -g -c $(INCLUDES) cassandra_constants.cpp

Cassandra.o : Cassandra.cpp
	g++ -g -c $(INCLUDES) Cassandra.cpp

BdfsDBImpl.o : BdfsDBImpl.cpp BdfsDBImpl.h
	g++ -g -c $(INCLUDES) BdfsDBImpl.cpp

cassandra_types.o : cassandra_types.cpp
	g++ -g -c $(INCLUDES) cassandra_types.cpp

bdfsdb: $(OBJS)
	ld -r -o bdfsdb $(OBJS) ../thrift/libthrift.a

app2 : App2.o bdfsdb
	g++ -g -o app2 App2.o bdfsdb
