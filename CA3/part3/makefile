SYSTEMC_HOME ?= $(HOME)/systemc-3.0.1-install

CXX = g++
CXXFLAGS = -I$(SYSTEMC_HOME)/include
LDFLAGS = -L$(SYSTEMC_HOME)/lib -lsystemc
SOURCES = APMUL_BFM_TB.cpp
TARGET = test_systemc

all: $(TARGET)

$(TARGET): $(SOURCES)
  $(CXX) $(SOURCES) $(CXXFLAGS) $(LDFLAGS) -o $(TARGET)

clean:
  rm -f $(TARGET)