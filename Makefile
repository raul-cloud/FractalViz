CC = g++

CXXFLAGS = -std=c++23 -g -Wall -Wextra
LFLAGS = -lSDL3

INCLUDE_DIR = ./include/
BIN_DIR = ./bin/
OBJ_DIR = ./obj/
SRC_DIR = ./src/

MAIN = main 
TARGET = teste
SRC  = $(wildcard $(SRC_DIR)*.cpp)
OBJ = $(patsubst $(SRC_DIR)%.cpp, $(OBJ_DIR)%.o, $(SRC))

$(OBJ_DIR)%.o: $(SRC_DIR)%.cpp
	$(CC) $(CXXFLAGS) -c $< -o $@ -I$(INCLUDE_DIR) 

all: $(OBJ)
	$(CC) $(CXXFLAGS) -o $(BIN_DIR)$(TARGET) $(OBJ) $(LFLAGS)

clean:
	rm -rf $(OBJ_DIR)* $(BIN_DIR)*

run:
	@$(BIN_DIR)$(TARGET)
