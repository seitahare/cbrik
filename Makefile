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

$(BUILD_DIR)/list.o: src/list.c include/cbrik/list.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR)/stack.o: src/stack.c include/cbrik/stack.h include/cbrik/vector.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR)/queue.o: src/queue.c include/cbrik/queue.h include/cbrik/list.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR)/bst.o: src/bst.c include/cbrik/bst.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR)/avl.o: src/avl.c include/cbrik/avl.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR)/hash_table.o: src/hash_table.c include/cbrik/hash_table.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR)/test_vector: tests/test_vector.c $(BUILD_DIR)/libcbrik.a include/cbrik/vector.h
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -L$(BUILD_DIR) -lcbrik -o $@

$(BUILD_DIR)/test_list: tests/test_list.c $(BUILD_DIR)/libcbrik.a include/cbrik/list.h
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -L$(BUILD_DIR) -lcbrik -o $@

$(BUILD_DIR)/test_stack: tests/test_stack.c $(BUILD_DIR)/libcbrik.a include/cbrik/stack.h
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -L$(BUILD_DIR) -lcbrik -o $@

$(BUILD_DIR)/test_queue: tests/test_queue.c $(BUILD_DIR)/libcbrik.a include/cbrik/queue.h
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -L$(BUILD_DIR) -lcbrik -o $@

$(BUILD_DIR)/test_bst: tests/test_bst.c $(BUILD_DIR)/libcbrik.a include/cbrik/bst.h
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -L$(BUILD_DIR) -lcbrik -o $@

$(BUILD_DIR)/test_avl: tests/test_avl.c $(BUILD_DIR)/libcbrik.a include/cbrik/avl.h
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -L$(BUILD_DIR) -lcbrik -o $@

$(BUILD_DIR)/test_avl_balance: tests/test_avl_balance.c src/avl.c include/cbrik/avl.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -o $@

$(BUILD_DIR)/test_hash_table: tests/test_hash_table.c $(BUILD_DIR)/libcbrik.a include/cbrik/hash_table.h
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -L$(BUILD_DIR) -lcbrik -o $@

test: $(BUILD_DIR)/test_vector $(BUILD_DIR)/test_list $(BUILD_DIR)/test_stack $(BUILD_DIR)/test_queue $(BUILD_DIR)/test_bst $(BUILD_DIR)/test_avl $(BUILD_DIR)/test_avl_balance $(BUILD_DIR)/test_hash_table
	./$(BUILD_DIR)/test_vector
	./$(BUILD_DIR)/test_list
	./$(BUILD_DIR)/test_stack
	./$(BUILD_DIR)/test_queue
	./$(BUILD_DIR)/test_bst
	./$(BUILD_DIR)/test_avl
	./$(BUILD_DIR)/test_avl_balance
	./$(BUILD_DIR)/test_hash_table


clean:
	rm -rf $(BUILD_DIR)


$(BUILD_DIR)/libcbrik.a: $(BUILD_DIR)/vector.o $(BUILD_DIR)/list.o $(BUILD_DIR)/stack.o $(BUILD_DIR)/queue.o $(BUILD_DIR)/bst.o $(BUILD_DIR)/avl.o $(BUILD_DIR)/hash_table.o
	$(AR) $(ARFLAGS) $@ $^

