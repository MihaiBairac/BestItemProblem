#!/bin/bash

# platform: Win
# $1 - architecture/toolchain: x86, x64
# $2 - build config: Debug, Release


if [ "$1" != "32bit" ] && [ "$1" != "64bit" ]
then
    echo "Please specify build type: x86 or x64"
    echo "Example: ./build.sh 32bit Debug"
    exit 1
fi

if [ "$2" != "Debug" ] && [ "$2" != "Release" ]
then
    echo "Please specify build type: Debug or Release"
    echo "Example: ./build.sh 64bit Release"
    exit 1
fi

export BUILD_DIR="build_Win_$1_$2"
export ARCH=$1
export BUILD_CONFIG=$2

export IDE="Visual Studio 17 2022"
if [ "$1" == "32bit" ]
then
	export VS_ARCH="Win32"
elif [ "$1" == "64bit" ]
then
	export VS_ARCH="x64"
fi

echo "Build dir: " $BUILD_DIR
echo "IDE: " $IDE
echo "Arch: " $ARCH
echo "VS Arch: " $VS_ARCH
echo "Build config: " $BUILD_CONFIG

cmake -DCMAKE_BUILD_TYPE=$BUILD_CONFIG -G "$IDE" -A $VS_ARCH -S . -B $BUILD_DIR

#if [ "$5" == "-b" ] || [ "$6" == "-b" ]
#then
#	cmake --build $BUILD_DIR --parallel 4
#fi
