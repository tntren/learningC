output/file: file.c
	gcc file.c -o output/file -Wall $(shell pkg-config --cflags --libs sdl3)

run: output/file
	./output/file