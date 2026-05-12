# Nome dell'eseguibile
TARGET = main

# Compilatore e flag
CXX = g++
CXXFLAGS = -Wall -O2 -std=c++20

# Configurazioni SWI-Prolog (rilevate automaticamente)
SWI_INCLUDE = /usr/lib/swi-prolog/include
SWI_LIB_DIR = /usr/lib/swi-prolog/lib/x86_64-linux
LDFLAGS = -L$(SWI_LIB_DIR) -lswipl -Wl,-rpath,$(SWI_LIB_DIR)

# Sorgenti
SRCS = main.cpp \
       Agent/Agent.cpp \
       Agent/Fact/Fact.cpp \
       Agent/PrologUtils/PrologUtils.cpp \
       Agent/Action/Action.cpp

# Genera i nomi dei file oggetto (.o)
OBJS = $(SRCS:.cpp=.o)

# Regola principale
all: $(TARGET)

# Link dell'eseguibile
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Compilazione dei file oggetto
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -I$(SWI_INCLUDE) -c $< -o $@

# Pulizia dei file generati
clean:
	rm -f $(OBJS) $(TARGET)

# Per eseguire il programma
run: all
	./$(TARGET)

.PHONY: all clean run
