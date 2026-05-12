CPP := g++
CPPFLAGS := -std=c++14 -Wall -g

LIB := -L./
INC := -I./

LDLIBS := -lgsl -lgslcblas -lm

SRCS := $(wildcard BlockSim/*.cpp)
OBJS := $(patsubst %.cpp,%.o,$(SRCS))

STRAT_SRCS := $(wildcard StratSim/*.cpp)
STRAT_OBJS := $(patsubst %.cpp,%.o,$(STRAT_SRCS))

all: strat selfish

strat: $(STRAT_SRCS) $(OBJS)
	$(CPP) $(CPPFLAGS) $(INC) -o $@ $^ $(LDLIBS)

selfish: SelfishSim/main.cpp $(OBJS)
	$(CPP) $(CPPFLAGS) $(INC) -o $@ $^ $(LDLIBS)

%.o: %.cpp
	$(CPP) $(CPPFLAGS) $(INC) -o $@ -c $<

clean:
	rm -rf BlockSim/*.o *.o strat selfish

.PHONY: all clean
