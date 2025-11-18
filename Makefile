# Docs++ Makefile
# Pure C implementation with POSIX compliance

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -I./common
LDFLAGS = -lpthread

# Windows-specific
ifeq ($(OS),Windows_NT)
    LDFLAGS += -lws2_32
    EXT = .exe
    RM = del /Q
    MKDIR = if not exist
else
    EXT =
    RM = rm -f
    MKDIR = mkdir -p
endif

# Source files
COMMON_SRCS = common/common.c common/protocol.c
COMMON_OBJS = $(COMMON_SRCS:.c=.o)

NS_SRCS = nameserver/nameserver.c
SS_SRCS = storageserver/storageserver.c
CLIENT_SRCS = client/client.c

# Targets
TARGETS = nameserver$(EXT) storageserver$(EXT) client$(EXT)

all: $(TARGETS)

# Name Server
nameserver$(EXT): $(COMMON_OBJS) $(NS_SRCS:.c=.o)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Storage Server
storageserver$(EXT): $(COMMON_OBJS) $(SS_SRCS:.c=.o)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Client
client$(EXT): $(COMMON_OBJS) $(CLIENT_SRCS:.c=.o)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compile object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean
clean:
ifeq ($(OS),Windows_NT)
	@if exist common\*.o del /Q common\*.o
	@if exist nameserver\*.o del /Q nameserver\*.o
	@if exist storageserver\*.o del /Q storageserver\*.o
	@if exist client\*.o del /Q client\*.o
	@if exist nameserver.exe del /Q nameserver.exe
	@if exist storageserver.exe del /Q storageserver.exe
	@if exist client.exe del /Q client.exe
else
	$(RM) common/*.o nameserver/*.o storageserver/*.o client/*.o
	$(RM) $(TARGETS)
endif

# Setup data directory
setup:
ifeq ($(OS),Windows_NT)
	@if not exist data mkdir data
else
	$(MKDIR) data
endif

# Run examples
run-nm:
	./nameserver$(EXT) 127.0.0.1 8000

run-ss1:
	./storageserver$(EXT) 127.0.0.1 8000 9001 9002

run-ss2:
	./storageserver$(EXT) 127.0.0.1 8000 9003 9004

run-client-alice:
	./client$(EXT) 127.0.0.1 8000 alice

run-client-bob:
	./client$(EXT) 127.0.0.1 8000 bob

.PHONY: all clean setup run-nm run-ss1 run-ss2 run-client-alice run-client-bob
