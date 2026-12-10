CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g
TARGET    := main
BUILD_DIR := build

# Finds sources and headers in every subfolder, so files can be moved freely
# (websocket/ holds the Node.js client, third_party/ holds Boost)
SRCS     := $(shell find * -name '*.cpp' -not -path 'websocket/*' -not -path 'third_party/*' -not -path 'tests/*')
INC_DIRS := . $(sort $(patsubst %/,%,$(dir $(shell find * -name '*.hpp' -not -path 'websocket/*' -not -path 'third_party/*'))))
CPPFLAGS := $(addprefix -I,$(sort $(INC_DIRS))) -MMD -MP

# Boost (Beast + JSON) for the WebSocket server, installed by scripts/install_boost.sh
BOOST_DIR := third_party/boost
CPPFLAGS  += -isystem $(BOOST_DIR)/include
LDLIBS    := $(BOOST_DIR)/lib/libboost_json.a $(BOOST_DIR)/lib/libboost_container.a -pthread

ifeq ($(wildcard $(BOOST_DIR)/include/boost/beast.hpp),)
ifneq ($(MAKECMDGOALS),clean)
$(error Boost not found in $(BOOST_DIR). Run ./scripts/install_boost.sh once)
endif
endif

OBJS := $(SRCS:%.cpp=$(BUILD_DIR)/%.o)

# Tests use all the project's objects except main.o, because gtest has its own main()
TEST_TARGET := $(BUILD_DIR)/run_tests
TEST_SRCS   := $(wildcard tests/*.cpp)
TEST_OBJS   := $(TEST_SRCS:%.cpp=$(BUILD_DIR)/%.o)
TEST_LIBS   := -lgtest_main -lgtest $(LDLIBS)

DEPS := $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ $(LDLIBS) -o $@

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
