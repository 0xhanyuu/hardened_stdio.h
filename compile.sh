#!/usr/bin/env bash

cc="gcc"
cflags="-g -Wall -Werror"

mkdir -p bin
echo "Removing obj files..."
rm -rfv obj/*.o

echo "Creating new obj files..."
$cc -I include/ -c main.c src/* $cflags
mv *.o obj/
echo "Linking..."
$cc obj/*.o -o bin/main
echo "Executable now found in bin/."
