#!/bin/sh


musl-gcc -march=x86-64 -Wall -Wextra -pedantic -Werror -O3 -static -s -o choke_release_static_x86_64 choke.c
