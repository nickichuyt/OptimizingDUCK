# Builds the 32-bit legacy edition for Windows XP, Vista and 7 with MinGW-w64.
#   make            -> build/OptimizingDuckLegacy.exe
#   make CROSS=     -> use a native MinGW toolchain on Windows (MSYS2 mingw32 shell)

CROSS   ?= i686-w64-mingw32-
CXX     := $(CROSS)g++
WINDRES := $(CROSS)windres
OUT     := build/OptimizingDuckLegacy.exe

# Windows XP (5.1) as the API floor; i686 without SSE2 so very old CPUs still work.
CPPFLAGS := -DUNICODE -D_UNICODE -DWINVER=0x0501 -D_WIN32_WINNT=0x0501 -D_WIN32_IE=0x0600
# Single-threaded app: plain static init avoids libstdc++ guards that need Vista APIs.
CXXFLAGS := -std=c++17 -O2 -march=i686 -mtune=generic -fno-threadsafe-statics \
            -Wall -Wextra -Werror -municode
LDFLAGS  := -municode -mwindows -static -static-libgcc -static-libstdc++ -s \
            -Wl,--major-subsystem-version,5,--minor-subsystem-version,1 \
            -Wl,--major-os-version,5,--minor-os-version,1
LDLIBS   := -lcomctl32 -lshell32 -lole32 -ladvapi32

SOURCES := src/main.cpp src/strings.cpp src/system.cpp src/tweaks.cpp src/compat.cpp
OBJECTS := $(SOURCES:src/%.cpp=build/%.o) build/app.res.o

all: $(OUT)

build/%.o: src/%.cpp src/*.h | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/app.res.o: res/app.rc res/app.manifest res/app.ico | build
	$(WINDRES) -I res -O coff $< -o $@

$(OUT): $(OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LDLIBS)

build:
	mkdir -p build

clean:
	rm -rf build

.PHONY: all clean
