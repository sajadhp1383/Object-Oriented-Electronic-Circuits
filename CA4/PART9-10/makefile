
SYSTEMC_HOME = /home/sajadhp/systemc-install
INCDIR = -I$(SYSTEMC_HOME)/include
LIBDIR = -L$(SYSTEMC_HOME)/lib-linux64
LIBS = -lsystemc

CXX = g++
CXXFLAGS = -Wall -g $(INCDIR)
LDFLAGS = $(LIBDIR) $(LIBS)

SRCS = $(wildcard *.cpp)
OBJS = $(SRCS:.cpp=.o)

TARGET = systemc_test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	LD_LIBRARY_PATH=$(SYSTEMC_HOME)/lib-linux64:$$LD_LIBRARY_PATH ./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
