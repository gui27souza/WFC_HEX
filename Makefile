# WFC_HEX - run `make help` to see what's available

# --- Run parameters (override with var=value) ---
radius   ?= 40
step     ?= 100
menu     ?= true
render   ?= true
renderer ?= 2d
args     ?=

# --- Paths ---
SRC_DIR      := WFC_Core/src
EXTERNAL_DIR := WFC_Core/external
BIN_DIR      := bin
OBJ_DIR      := obj
TARGET       := $(BIN_DIR)/wfc
MAP_FILE     := $(BIN_DIR)/output/wfc_output

# --- Toolchain ---
CXX      := g++
CC       := gcc
CXXFLAGS := -std=c++17 -O0 -g -Wall
CPPFLAGS := -MMD -MP -IWFC_Core -IWFC_Core/src -I$(EXTERNAL_DIR) \
            -I$(EXTERNAL_DIR)/imgui -I$(EXTERNAL_DIR)/glad

ifeq ($(shell uname -s),Darwin)
    LIBS := -L/opt/homebrew/opt/glfw/lib -lglfw -framework OpenGL \
            -framework Cocoa -framework IOKit -framework CoreVideo
else
    LIBS := -lglfw -lGL -ldl -lpthread -lX11 -lXrandr -lXi
endif

# --- Sources ---
SRCS := $(shell find $(SRC_DIR) -name '*.cpp') \
        $(wildcard $(EXTERNAL_DIR)/imgui/*.cpp) \
        $(EXTERNAL_DIR)/glad/glad.c
OBJS := $(SRCS:%=$(OBJ_DIR)/%.o)

# --- Run flags ---
RUN_FLAGS := --map-radius $(radius) --opengl-step-counter $(step) --renderer $(renderer)
ifeq ($(menu),true)
    RUN_FLAGS += --open-menu
endif
ifeq ($(render),true)
    RUN_FLAGS += --opengl-render
endif

# --- Targets ---
.PHONY: all run images clean help

all: $(TARGET) ## Build the application (default)

run: $(TARGET) ## Build and generate a map
	@mkdir -p $(dir $(MAP_FILE))
	./$(TARGET) $(RUN_FLAGS) $(args) > $(MAP_FILE)

images: ## Render the last generated map to img/ (needs Python deps)
	python3 scripts/visualize_hexmap.py
	python3 scripts/visualize_isometric_hexmap.py

clean: ## Remove build files and the last generated map
	rm -rf $(BIN_DIR) $(OBJ_DIR)

help: ## Show this message
	@echo "Usage: make [target] [var=value]"
	@echo ""
	@echo "Targets:"
	@awk -F ':.*## ' '/^[a-z]+:.*## / {printf "  %-8s %s\n", $$1, $$2}' $(MAKEFILE_LIST)
	@echo ""
	@echo "Variables for run:"
	@echo "  radius    Map radius (default: 40)"
	@echo "  step      Generation steps per rendered frame (default: 100)"
	@echo "  menu      Open the config menu first: true/false (default: true)"
	@echo "  render    Watch the generation live: true/false (default: true)"
	@echo "  renderer  Which renderer to use: 2d/3d (default: 2d)"
	@echo "  args      Extra flags, e.g. args=\"--wfc-seed 123\""

# --- Build rules ---
$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $^ -o $@ $(LIBS)

$(OBJ_DIR)/%.cpp.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

$(OBJ_DIR)/%.c.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) -c $< -o $@

-include $(OBJS:.o=.d)
