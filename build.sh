set -e

# install vcpkg dependencies
vcpkg install

mkdir build && cd build
cmake --trace-expand .. -DCMAKE_TOOLCHAIN=$HOME/programming/cpp_programming/vcpkg/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-linux
cmake --build .
cd ..