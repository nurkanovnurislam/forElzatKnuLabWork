#!/bin/sh
mkdir -p a/b a/c a/e
echo catts > a/b/cat.txt
touch a/c/dog.txt
ln -s c a/d
ln a/b/cat.txt a/e/f.txt
head -c 500 /dev/urandom > a/g.bin
head -c 35 /dev/zero > a/h.bin
