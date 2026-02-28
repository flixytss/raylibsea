# Generated Makefile, Just a template. You can modify me

Var0 = clang++

.DEFAULT_GOAL := Link
run:
	
src/main.cpp.out: src/main.cpp
	@echo -e "[\e[1;32m Compiling file src/main.cpp 0.0%... \e[0m]"
	@ccache ${Var0} -c src/main.cpp -o build/main.cpp.out --std=gnu++23 -I include
src/lib/gui.cpp.out: src/lib/gui.cpp
	@echo -e "[\e[1;32m Compiling file src/lib/gui.cpp 33.3%... \e[0m]"
	@ccache ${Var0} -c src/lib/gui.cpp -o build/gui.cpp.out --std=gnu++23 -I include
src/lib/general.cpp.out: src/lib/general.cpp
	@echo -e "[\e[1;32m Compiling file src/lib/general.cpp 66.7%... \e[0m]"
	@ccache ${Var0} -c src/lib/general.cpp -o build/general.cpp.out --std=gnu++23 -I include
Link: src/main.cpp.out src/lib/gui.cpp.out src/lib/general.cpp.out
	@echo -e "[\e[1;32m Linking 100%... \e[0m]"

	@clang++ build/main.cpp.out build/gui.cpp.out build/general.cpp.out -o build/debug-lib -lraylib
all:	run	src/main.cpp.out	src/lib/gui.cpp.out	src/lib/general.cpp.out	Link
install:
	sudo mv build/debug-lib /usr/bin