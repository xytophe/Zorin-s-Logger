CC = gcc
WINDRES = windres
CFLAGS = -Wall -Wextra -O2 -I./includes
LDFLAGS = -ladvapi32 -mwindows

SRC_DIR = src
INC_DIR = includes
BUILD_DIR = build

TARGET = $(BUILD_DIR)/"Zorin(R) LOGSE.exe"

SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/crypto.c \
          $(SRC_DIR)/logger.c \
          $(SRC_DIR)/keyboard.c \
          $(SRC_DIR)/keyboard_hook.c \
          $(SRC_DIR)/utils.c

OBJECTS = $(BUILD_DIR)/main.o \
          $(BUILD_DIR)/crypto.o \
          $(BUILD_DIR)/logger.o \
          $(BUILD_DIR)/keyboard.o \
          $(BUILD_DIR)/keyboard_hook.o \
          $(BUILD_DIR)/utils.o \
          $(BUILD_DIR)/version.o

HEADERS = $(INC_DIR)/config.h \
          $(INC_DIR)/crypto.h \
          $(INC_DIR)/logger.h \
          $(INC_DIR)/keyboard.h \
          $(INC_DIR)/utils.h

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)

$(BUILD_DIR)/version.o: version.rc
	@$(WINDRES) version.rc -O coff -o $(BUILD_DIR)/version.o

$(TARGET): $(OBJECTS)
	@$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

$(BUILD_DIR)/main.o: $(SRC_DIR)/main.c $(HEADERS)
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/main.c -o $(BUILD_DIR)/main.o

$(BUILD_DIR)/crypto.o: $(SRC_DIR)/crypto.c $(HEADERS)
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/crypto.c -o $(BUILD_DIR)/crypto.o

$(BUILD_DIR)/logger.o: $(SRC_DIR)/logger.c $(HEADERS)
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/logger.c -o $(BUILD_DIR)/logger.o

$(BUILD_DIR)/keyboard.o: $(SRC_DIR)/keyboard.c $(HEADERS)
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/keyboard.c -o $(BUILD_DIR)/keyboard.o

$(BUILD_DIR)/keyboard_hook.o: $(SRC_DIR)/keyboard_hook.c $(HEADERS)
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/keyboard_hook.c -o $(BUILD_DIR)/keyboard_hook.o

$(BUILD_DIR)/utils.o: $(SRC_DIR)/utils.c $(HEADERS)
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/utils.c -o $(BUILD_DIR)/utils.o
