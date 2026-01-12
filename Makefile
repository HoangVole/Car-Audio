# ==========================================
# 1. COMPILER CONFIGURATION
# ==========================================
CXX      := g++
# -std=c++17: Required for <filesystem>
# -Iinclude: Tells compiler to look for headers in 'include' folder
CXXFLAGS := -std=c++17 -Iinclude -Wall -g
# -lwinmm: Links the Windows Multimedia library (Critical for MCI)
LDFLAGS  := -lwinmm

# ==========================================
# 2. DIRECTORY PATHS
# ==========================================
SRC_DIR  := src
OBJ_DIR  := build
BIN_DIR  := bin

# ==========================================
# 3. FILE AUTOMATION
# ==========================================
# Find all .cpp files in src/ folder
SOURCES  := $(wildcard $(SRC_DIR)/*.cpp)
# Create a list of corresponding .o files in build/ folder
OBJECTS  := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))
# The final executable name
TARGET   := $(BIN_DIR)/MusicApp.exe

# ==========================================
# 4. BUILD RULES
# ==========================================

# Default target (runs when you type 'make')
all: create_dirs $(TARGET)

# Run the application
run: all
	@echo "Running Application..."
	@$(TARGET)

# Linking: Combines all object files into the .exe
$(TARGET): $(OBJECTS)
	@echo "Linking..."
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Build Successful! Run: $(TARGET)"

# Compiling: Turns each .cpp file into a .o file
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo "Compiling: $<"
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create directories if they don't exist (Windows compatible)
create_dirs:
	@if not exist "$(OBJ_DIR)" mkdir "$(OBJ_DIR)"
	@if not exist "$(BIN_DIR)" mkdir "$(BIN_DIR)"

# Clean: Deletes build files (Windows compatible)
clean:
	@echo "Cleaning up..."
	@if exist "$(OBJ_DIR)\*.o" del /Q "$(OBJ_DIR)\*.o"
	@if exist "$(TARGET)" del /Q "$(TARGET)"
	@echo "Done."

.PHONY: all clean create_dirs
