# ============================================
# Makefile - Zombie Process Practice (Parts 1–5)
# ============================================

# 📁 Paths
SRC_DIR := src
BIN_DIR := bin
TEST_DIR := tests

# 📦 Programs
CREATOR := $(BIN_DIR)/zombie_creator
DETECTOR := $(BIN_DIR)/zombie_detector
REAPER := $(BIN_DIR)/zombie_reaper
DAEMON := $(BIN_DIR)/process_daemon

# 🧩 Library
LIB_OBJ := $(SRC_DIR)/zombie.o
LIB := libzombie.a
LIB_HDR := $(SRC_DIR)/zombie.h

# ⚙️ Compiler Settings
CC := gcc
CFLAGS := -Wall -Wextra -O2
AR := ar rcs

# ==========================
# 🧠 Default Target
# ==========================
all: dirs $(CREATOR) $(DETECTOR) $(REAPER) $(DAEMON) $(LIB)
	@echo "✅ Build complete!"
	@echo "Binaries in $(BIN_DIR)"
	@echo "Static library: $(LIB)"

# ==========================
# 📁 Create bin directory
# ==========================
dirs:
	@mkdir -p $(BIN_DIR)

# ==========================
# 🧩 Programs
# ==========================
$(CREATOR): $(SRC_DIR)/zombie_creator.c
	$(CC) $(CFLAGS) $< -o $@

$(DETECTOR): $(SRC_DIR)/zombie_detector.c
	$(CC) $(CFLAGS) $< -o $@

$(REAPER): $(SRC_DIR)/zombie_reaper.c
	$(CC) $(CFLAGS) $< -o $@

$(DAEMON): $(SRC_DIR)/process_daemon.c
	$(CC) $(CFLAGS) $< -o $@

# ==========================
# 📚 Static Library
# ==========================
$(LIB): $(LIB_OBJ)
	$(AR) $@ $^

$(LIB_OBJ): $(SRC_DIR)/zombie.c $(LIB_HDR)
	$(CC) $(CFLAGS) -c $< -o $@

# ==========================
# 🧪 Tests
# ==========================
test-creator:
	bash $(TEST_DIR)/test_creator.sh

test-reaper:
	bash $(TEST_DIR)/test_reaper.sh

test-daemon:
	bash $(TEST_DIR)/test_daemon.sh

test-lib:
	bash $(TEST_DIR)/test_lib.sh

test-all: test-creator test-reaper test-daemon test-lib

# ==========================
# 🧹 Cleanup
# ==========================
clean:
	rm -rf $(BIN_DIR) $(LIB_OBJ) $(LIB) test_lib
	@echo "🧹 Cleaned up build artifacts."

.PHONY: all clean test-all test-creator test-reaper test-daemon test-lib
