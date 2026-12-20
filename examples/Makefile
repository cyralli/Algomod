CC = gcc
TARGETOS = Windows
RAYLIB_PATH ?= C:/raylib # use ?= so that the user can simply pass it instead if he wants to

ifneq ($(OS), Windows_NT)
ifdef WINEPREFIX
	CC = wine gcc
else
	TARGETOS = Linux
endif
endif

all:
ifeq ($(TARGETOS),Windows)
		$(CC) varprinter.c -o varprinter.exe

		# This assumes you used the pre-compiled binaries from raylib github release and put it over C:/raylib
		# (https://github.com/raysan5/raylib/releases/download/6.2/raylib-6.2_win64_mingw-w64.zip)
		# C:/raylib should have the folders include and lib inside it.
		$(CC) objectrender.c -o objectrender.exe -static -I$(RAYLIB_PATH)/include -L$(RAYLIB_PATH)/lib -lraylib -lopengl32 -lgdi32 -lwinmm 
else
		# You gotta have raylib installed (take a look inside /usr/include and /usr/lib)
		$(CC) varprinter.c -o varprinter
		$(CC) objectrender.c -o objectrender -lraylib -lGL -lm
endif
