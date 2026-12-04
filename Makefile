CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g
TARGET    := main
BUILD_DIR := build

# Finds sources and headers in every subfolder, so files can be moved freely
# (websocket/ is a separate program with its own CMake build)
SRCS     := $(shell find * -name '*.cpp' -not -path 'websocket/*')
INC_DIRS := . $(sort $(patsubst %/,%,$(dir $(shell find * -name '*.hpp' -not -path 'websocket/*'))))
CPPFLAGS := $(addprefix -I,$(sort $(INC_DIRS))) -MMD -MP

OBJS := $(SRCS:%.cpp=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# -MMD -MP generates .d files, so changing a .hpp rebuilds the files that use it
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

-include $(DEPS)
