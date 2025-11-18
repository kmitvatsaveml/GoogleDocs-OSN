@echo off
REM Build script for Docs++ (Windows)

echo === Building Docs++ ===
echo.

REM Create data directory
if not exist data mkdir data

REM Compile common
echo [1/4] Compiling common utilities...
gcc -Wall -Wextra -std=c11 -g -c common/common.c -o common/common.o
gcc -Wall -Wextra -std=c11 -g -c common/protocol.c -o common/protocol.o

REM Compile Name Server
echo [2/4] Compiling Name Server...
gcc -Wall -Wextra -std=c11 -g -c nameserver/nameserver.c -o nameserver/nameserver.o -I./common
gcc -o nameserver.exe nameserver/nameserver.o common/common.o common/protocol.o -lws2_32

REM Compile Storage Server
echo [3/4] Compiling Storage Server...
gcc -Wall -Wextra -std=c11 -g -c storageserver/storageserver.c -o storageserver/storageserver.o -I./common
gcc -o storageserver.exe storageserver/storageserver.o common/common.o common/protocol.o -lws2_32

REM Compile Client
echo [4/4] Compiling Client...
gcc -Wall -Wextra -std=c11 -g -c client/client.c -o client/client.o -I./common
gcc -o client.exe client/client.o common/common.o common/protocol.o -lws2_32

echo.
echo === Build Complete! ===
echo.
echo Executables created:
echo   - nameserver.exe
echo   - storageserver.exe
echo   - client.exe
echo.
echo Usage:
echo   1. Start Name Server:     nameserver.exe 127.0.0.1 8000
echo   2. Start Storage Server:  storageserver.exe 127.0.0.1 8000 9001 9002
echo   3. Start Client:          client.exe 127.0.0.1 8000 alice
echo.
