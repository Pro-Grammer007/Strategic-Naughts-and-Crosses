# Makefile for UltimateTTT
# Windows (MinGW-w64):  mingw32-make        |  mingw32-make run  |  mingw32-make clean

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
CPPFLAGS += -Isrc
LDLIBS   :=                      # later for networking: -lws2_32

BUILD  := build-make
TARGET := game.exe

SRC := $(wildcard src/*.cpp)
OBJ := $(patsubst src/%.cpp,$(BUILD)/%.o,$(SRC))
DEP := $(OBJ:.o=.d)

# --- Shell differences: plain cmd.exe vs. an sh-style shell (MSYS2, Git Bash) ---
RUN := ./$(TARGET)
ifeq ($(OS),Windows_NT)
  ifeq (,$(findstring sh,$(notdir $(SHELL))))
    RUN   := $(TARGET)
    RMDIR := if exist $(BUILD) rmdir /s /q $(BUILD)
    RMEXE := if exist $(TARGET) del /q $(TARGET)
  endif
endif
RMDIR ?= rm -rf $(BUILD)
RMEXE ?= rm -f $(TARGET)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDLIBS)

# -MMD -MP writes .d files so editing a header rebuilds the files that include it
$(BUILD)/%.o: src/%.cpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD):
	mkdir $(BUILD)

run: $(TARGET)
	$(RUN)

clean:
	-$(RMDIR)
	-$(RMEXE)

-include $(DEP)
