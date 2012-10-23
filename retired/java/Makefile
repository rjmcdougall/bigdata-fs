

TARGETS= BdfsProto/Bdfs.java

all : $(TARGETS)

clean :
	/bin/rm -f *.class $(TARGETS) 

BdfsProto/Bdfs.java: ../src/proto/Bdfs.proto
	@echo + generating protocol buffers
	protoc --java_out=. -I ../src/proto $^

