# Turns a file into a list of bytes that a C++ source includes inside an array initializer.
#   cmake -DINPUT=<file> -DOUTPUT=<file.inc> -P tools/embed_file.cmake
# Used for the page of `fg view`, so that the tool carries it and needs no file beside it.
cmake_minimum_required(VERSION 3.24)

file(READ "${INPUT}" hex HEX)
# Sixteen bytes to a line, each as 0x..
string(REGEX REPLACE "(................................)" "\\1\n" hex "${hex}")
string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," bytes "${hex}")
file(WRITE "${OUTPUT}" "${bytes}\n")
