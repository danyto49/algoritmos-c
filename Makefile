CC ?= cc
AR ?= ar
CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic -Werror -O2
CPPFLAGS += -Iinclude
BUILD ?= build
LIB = $(BUILD)/libalgoritmos.a

.PHONY: all test functional adversarial differential demo sanitize clean
all: $(LIB) $(BUILD)/demo

$(BUILD):
	mkdir -p $@
$(BUILD)/algoritmos.o: src/algoritmos.c include/algoritmos.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@
$(LIB): $(BUILD)/algoritmos.o
	$(AR) rcs $@ $^
$(BUILD)/tests: tests/test_algoritmos.c $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIB) $(LDFLAGS) -o $@
$(BUILD)/demo: examples/demo.c $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIB) $(LDFLAGS) -o $@
test: $(BUILD)/tests
	./$(BUILD)/tests all
functional adversarial differential: $(BUILD)/tests
	./$(BUILD)/tests $@
demo: $(BUILD)/demo
	./$(BUILD)/demo
sanitize:
	$(MAKE) BUILD=build-sanitized CFLAGS="-std=c17 -Wall -Wextra -Wpedantic -Werror -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined" LDFLAGS="-fsanitize=address,undefined" test demo
clean:
	rm -rf build build-sanitized
