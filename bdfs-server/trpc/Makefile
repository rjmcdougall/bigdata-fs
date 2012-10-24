# autoconf generated makefile configuration
include make.local

PROTOC		= $(PB_BIN)/protoc
CXX	        = g++
CXXFLAGS        = -g -Wall 
INCLUDE         = -I$(UTIL) -I$(EXTERNAL) -isystem $(PB_INC) -I.
LIBVERSION      = 0.1.0
LDFLAGS         = -lpthread

ifndef DEBUG
CXXFLAGS       += -O2
endif
TARG            = libtrpc.so
#V               = @

.DEFAULT_GOAL := all

all: $(TARG)

PROTO =\
    proto/comm.proto

PROTO_CC = $(PROTO:.proto=.pb.cc)
PROTO_H = $(PROTO:.proto=.pb.h)
PROTO_O = $(PROTO_CC:.cc=.o)

LIB_CC =\
    connection.cpp\
    rpc_channel.cpp\
    rpc_controller.cpp\
    debug.cpp
LIB_O = $(LIB_CC:.cpp=.o)

DEPS =\
        $(LIB_CC) \
        $(PROTO_CC)

%.o:%.cpp
	@echo + cc -c $(CXXFLAGS) $(INCLUDE) -o $@ $<
	$(V)$(CXX) -c $(CXXFLAGS) $(INCLUDE) -o $@ $<

$(PROTO_CC) $(PROTO_H): $(PROTO)
	@echo + generating protocol buffers
	$(V)$(PROTOC) --cpp_out=. $^
	$(V)$(PROTOC) --java_out=proto $^

proto/%.o:proto/%.cc
	@echo + cc -c $(CXXFLAGS) $(INCLUDE) -o $@ $<
	$(V)$(CXX) -c $(CXXFLAGS) $(INCLUDE) -o $@ $<

libtrpc.so: CXXFLAGS += -fPIC 

-include depend
depend: $(DEPS) Makefile
	$(V)gcc $(INCLUDE) $(DYNCXXFLAGS) -MM $(DEPS) > depend

clean:
	$(V)rm -f core core.* *.core *.o proto/*.cc proto/*.h $(TARG) $(TARG).* $(PROTO_O) depend 

distclean: clean
	$(V)rm -f $(PROTO_CC) $(PROTO_H) 

libtrpc.so: $(LIB_O) $(PROTO_O)
	@echo $(V)$(CXX) $(CXXFLAGS) $(LDFLAGS) -fPIC -shared \
        -Wl,-soname,libtrpc.so.${LIBVERSION} \
        -o $@ $^ -L$(PB_LIB) -Wl,-Bstatic -Wl,-Bdynamic
	$(V)if [ ! -e $@.${LIBVERSION} ] ; then ln -s $@ $@.${LIBVERSION} ; fi
	$(V)$(CXX) $(CXXFLAGS) $(LDFLAGS) -fPIC -shared \
        -Wl,-soname,libtrpc.so.${LIBVERSION} \
        -o $@ $^ -L$(PB_LIB) -Wl,-Bstatic -Wl,-Bdynamic
	$(V)if [ ! -e $@.${LIBVERSION} ] ; then ln -s $@ $@.${LIBVERSION} ; fi

