# Verzeichnisse
INCLUDE_DIR = include
SRC_DIR = src
BUILD_DIR = build

# Sucht alle .cpp Dateien im src-Verzeichnis
SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
# Erzeugt entsprechende .o-Dateien im build-Verzeichnis
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

# Ziel-Binärdatei
TARGET = $(BUILD_DIR)/main

# Standard-Compiler und Flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -I$(INCLUDE_DIR)

# Default-Target
all: $(TARGET)

# Linken der Objekte zur ausführbaren Datei
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

# Kompilieren der einzelnen .cpp zu .o im build-Verzeichnis
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Bereinigen
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
