set -e

mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN=$HOME/programming/cpp_programming/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build .
db ..