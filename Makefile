main: libballoc.so
	 gcc -o ./build/main ./examples/main.c -L./build -l:libballoc.so -I.

libballoc.so: build
	gcc -shared -fPIC -o ./build/libballoc.so ./balloc.c -ldl

build:
	mkdir -p ./build/
