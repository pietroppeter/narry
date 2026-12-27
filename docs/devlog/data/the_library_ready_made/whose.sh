#!/usr/bin/env bash
# Whose variable the library reads on Windows, with a program and a library of a few lines that both have a variable called `count`. Needs MinGW's gcc
# (on Ubuntu: gcc-mingw-w64-x86-64-posix); nothing is run, the finished program is only read.
#   bash whose.sh > whose.txt
set -eu
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT; cd "$work"
m=x86_64-w64-mingw32
echo 'int count = 1;' > theirs.c                                                            # the variable, in a file of its own, as in Nim
echo 'extern int count; int library_reads(void) { return count; }' > library.c
echo 'extern int count; int library_reads(void); int main(void) { return count + library_reads(); }' > program.c
for model in "" -mcmodel=small; do
  $m-gcc -O2 $model -c library.c -o library.o; $m-gcc -O2 $model -c theirs.c -o inside.o
  $m-ld -r -o whole.o library.o inside.o
  $m-objcopy --wildcard --keep-global-symbol='library_*' whole.o
  $m-gcc -O2 -c program.c -o main.o; $m-gcc -O2 -c theirs.c -o own.o
  $m-gcc -o p.exe main.o own.o whole.o
  echo "== the library built with: ${model:-no option}"
  echo "pieces called .refptr.count in the library: $($m-nm library.o | grep -c 'refptr.count' || true), in the program: $($m-nm main.o | grep -c 'refptr.count' || true)"
  $m-nm p.exe | grep -E ' (count|\.refptr\.count)$' | sort
  $m-objdump -d p.exe --disassemble=library_reads | grep -A3 '<library_reads>:' | sed 's/\t/ /g'
done
