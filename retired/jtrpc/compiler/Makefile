all: protoc-gen-trpc-java

compiler/annotations.pb.cc: annotations.proto
	protoc --proto_path=/home/rmc/src/bdc-core1/bdfs-server/jtrpc --proto_path=/home/rmc/src/bdc-core1/bdfs-server/jtrpc/compiler --proto_path=/home/rmc/untars/protobuf-2.3.0/src --cpp_out=./ /home/rmc/src/bdc-core1/bdfs-server/jtrpc/compiler/annotations.proto 

annotations.pb.o: compiler/annotations.pb.cc
	g++ -I/home/rmc/untars/protobuf-2.3.0/src -I/home/rmc/src/bdc-core1/bdfs-server/jtrpc -I/home/rmc/src/bdc-core1/bdfs-server/jtrpc/compiler -c compiler/annotations.pb.cc

protoc-gen-trpc-java.o: protoc-gen-trpc-java.cc
	g++ -I/home/rmc/untars/protobuf-2.3.0/src -I/home/rmc/src/bdc-core1/bdfs-server/jtrpc/compiler/compiler -c  protoc-gen-trpc-java.cc

protoc-gen-trpc-java: protoc-gen-trpc-java.o annotations.pb.o
	g++ -I/home/rmc/untars/protobuf-2.3.0/src -o protoc-gen-trpc-java protoc-gen-trpc-java.o annotations.pb.o  -lprotobuf -lpthread /usr/lib/libprotoc.so.6

clean:
	rm -rf compiler/annotations.pb.* protoc-gen-trpc-java protoc-gen-trpc-java.o
