CC       := gcc
CXX      := g++
CFLAGS   := -Wall -Wextra -Wpedantic -std=c11 -Iinclude
CXXFLAGS := -Wall -Wextra -Wpedantic -std=c++17 -Iinclude
GTEST_LIBS := -lgtest -lgtest_main -lpthread

BUILD := build
APP   := $(BUILD)/tracker
TESTS := $(BUILD)/run_tests

LIB_SRC  := src/equipment.c src/validation.c src/storage.c src/report.c
APP_SRC  := $(LIB_SRC) src/ui.c src/main.c
TEST_SRC := $(wildcard tests/*.cpp)

APP_OBJ  := $(APP_SRC:src/%.c=$(BUILD)/%.o)
LIB_OBJ  := $(LIB_SRC:src/%.c=$(BUILD)/%.o)
TEST_OBJ := $(TEST_SRC:tests/%.cpp=$(BUILD)/tests_%.o)

.PHONY: all run test clean

all: $(APP)

$(APP): $(APP_OBJ)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/tests_%.o: tests/%.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(TESTS): $(TEST_OBJ) $(LIB_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(GTEST_LIBS)

$(BUILD):
	mkdir -p $(BUILD)

run: $(APP)
	./$(APP)

test: $(TESTS)
	./$(TESTS)

clean:
	rm -rf $(BUILD)

-include $(BUILD)/*.d
