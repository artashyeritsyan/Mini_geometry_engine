CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g
TARGET    := main
BUILD_DIR := build

# Finds sources and headers in every subfolder, so files can be moved freely
# (websocket/ is a separate program with its own CMake build)
SRCS     := $(shell find * -name '*.cpp' -not -path 'websocket/*' -not -path 'tests/*')
INC_DIRS := . $(sort $(patsubst %/,%,$(dir $(shell find * -name '*.hpp' -not -path 'websocket/*'))))
CPPFLAGS := $(addprefix -I,$(sort $(INC_DIRS))) -MMD -MP

OBJS := $(SRCS:%.cpp=$(BUILD_DIR)/%.o)

# Tests use all the project's objects except main.o, because gtest has its own main()
TEST_TARGET := $(BUILD_DIR)/run_tests
TEST_SRCS   := $(wildcard tests/*.cpp)
TEST_OBJS   := $(TEST_SRCS:%.cpp=$(BUILD_DIR)/%.o)
TEST_LIBS   := -lgtest_main -lgtest -pthread

DEPS := $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# -MMD -MP generates .d files, so changing a .hpp rebuilds the files that use it
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJS) $(filter-out $(BUILD_DIR)/main.o,$(OBJS))
	$(CXX) $(CXXFLAGS) $^ $(TEST_LIBS) -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

-include $(DEPS)
