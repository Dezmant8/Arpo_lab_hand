#!/bin/sh
set -eu

# The Wizard writes object files alongside the sources. The checkout is mounted read-only.
mkdir -p /tmp/lab3/Eco.Lab1/AssemblyFiles
cd /lab/lab3/Eco.Lab1
cp -R HeaderFiles SharedFiles SourceFiles UnitTestFiles /tmp/lab3/Eco.Lab1/
cp -R AssemblyFiles/Linux /tmp/lab3/Eco.Lab1/AssemblyFiles/
cd /tmp/lab3/Eco.Lab1/AssemblyFiles/Linux/gcc_v132
export ECO_FRAMEWORK=/sdk ECO_EDUCATION=/education
build() {
    make -s TARGET=0 ARCH=aarch64 ARCH_TARGET=arm64-v8a OUT_DIR=/out "$@"
}

build
for lib in /sdk/*/BuildFiles/Linux/arm64-v8a/DynamicRelease/*.so; do
    cp "$lib" /out/
done
case "$1" in
    test)
        build -f MakefileExe OUT_NAME=UnitTest
        cd /out && LD_LIBRARY_PATH=. ./UnitTest
        ;;
    demo|benchmark)
        cp -R /lab/client /tmp/client
        cp /lab/lab3/Demo.c /tmp/lab3/
        sources="/tmp/client/ClientRuntime.c /tmp/client/ParallelExecutor.c"
        if [ "$1" = demo ]; then
            sources="$sources /tmp/lab3/Demo.c ../../../UnitTestFiles/SourceFiles/CEcoLab1Sink.c"
            name=Demo
        else
            sources="$sources /tmp/client/Benchmark.c"
            name=Benchmark
        fi
        build -f MakefileExe OUT_NAME="$name" SRC_C="$sources" \
            'LANG_STD_FLAGS=-std=c89 -I/tmp/client -DARPO_LAB=3 -D_POSIX_C_SOURCE=200809L -pthread' \
            'LDFLAGS=-pthread'
        cd /out
        if [ "$1" = demo ]; then
            LD_LIBRARY_PATH=. ./Demo
        else
            LD_LIBRARY_PATH=. ./Benchmark > benchmark.log
            awk -F, 'BEGIN {print "lab,n,pattern,method,repeat,seconds,exact"} /^BENCH,/ {print substr($0,7)}' benchmark.log > benchmark.csv
        fi
        ;;
    *) exit 2 ;;
esac
