#!/usr/bin/env bash

set -e

find -name CMakeCache.txt -o -name cmake_install.cmake -o -name Makefile -o -name CMakeFiles -o -name CTestTestfile.cmake | xargs rm -rf
find -type d -name build | xargs rm -rf

./build.sh