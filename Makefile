.PHONY: all build bench debug clean init docker-build shell test local-init local-build local-bench local-test

UID := $(shell id -u)
GID := $(shell id -g)
DOCKER_IMAGE := tp_sso_env
CONTAINER_NAME := tp_sso_dev

docker-build:
	docker build --build-arg UID=$(UID) --build-arg GID=$(GID) -t $(DOCKER_IMAGE) .

DOCKER_RUN := docker run --rm -v "$(PWD)":/workspace $(DOCKER_IMAGE)

init: docker-build
	$(DOCKER_RUN) bash -c "CC=clang CXX=clang++ conan profile detect --force || true && CC=clang CXX=clang++ conan install . --output-folder=build --build=missing -s compiler=clang -s compiler.libcxx=libc++ -s compiler.cppstd=20"

build:
	$(DOCKER_RUN) bash -c "cd build && CC=clang CXX=clang++ cmake .. -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_CXX_FLAGS='-stdlib=libc++' -DCMAKE_BUILD_TYPE=Release && cmake --build ."

bench: build
	$(DOCKER_RUN) bash -c "./build/bench_string"

debug:
	$(DOCKER_RUN) bash -c "cd build && CC=clang CXX=clang++ cmake .. -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_CXX_FLAGS='-stdlib=libc++' -DCMAKE_BUILD_TYPE=Debug && cmake --build . && echo 'Run: docker run --rm -it -v $$(PWD):/workspace tp_sso_env gdb ./build/test_tp_string'"

test: build
	$(DOCKER_RUN) bash -c "./build/test_tp_string"

shell:
	$(DOCKER_RUN) bash

local-init:
	CC=clang CXX=clang++ conan profile detect --force || true
	CC=clang CXX=clang++ conan install . --output-folder=build --build=missing -s compiler=clang -s compiler.libcxx=libc++ -s compiler.cppstd=20

local-build:
	cd build && CC=clang CXX=clang++ cmake .. -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_CXX_FLAGS='-stdlib=libc++' -DCMAKE_BUILD_TYPE=Release && cmake --build .

local-bench: local-build
	./build/bench_string

local-test: local-build
	./build/test_tp_string

clean:
	rm -rf build
