CC = cc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic
CPPFLAGS = -Iinclude
AR = ar
ARFLAGS = rcs
BUILD_DIR = build

.PHONY: all test clean

all: $(BUILD_DIR)/libcbrik.a

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/vector.o: src/vector.c include/cbrik/vector.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@


$(BUILD_DIR)/test_vector: tests/test_vector.c $(BUILD_DIR)/libcbrik.a include/cbrik/vector.h
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -L$(BUILD_DIR) -lcbrik -o $@

$(BUILD_DIR)/test_list: tests/test_list.c $(BUILD_DIR)/libcbrik.a include/cbrik/list.h
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -L$(BUILD_DIR) -lcbrik -o $@

test: $(BUILD_DIR)/test_vector $(BUILD_DIR)/test_list
	./$(BUILD_DIR)/test_vector
	./$(BUILD_DIR)/test_list

clean:
	rm -rf $(BUILD_DIR)

$(BUILD_DIR)/list.o: src/list.c include/cbrik/list.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR)/libcbrik.a: $(BUILD_DIR)/vector.o $(BUILD_DIR)/list.o
	$(AR) $(ARFLAGS) $@ $^

