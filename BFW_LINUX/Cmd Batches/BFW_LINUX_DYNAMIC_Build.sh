#!/bin/bash

if [ -z "$SolutionDir" ]; then
	source "../../Solution Items/Cmd Batches/BFW_LINUX_Path.sh"
fi

pushd "$SolutionDir"

source "./BFW/Cmd Batches/BFW_LINUX_DYNAMIC_Build.sh"

Compiler=g++
Linker=g++
Files="BFW_LINUX_EntryPoint BFW_LINUX_RunTime_Application BFW_LINUX_RunTime_MainMenu"
Headers="BFW_LINUX BFW_LINUX_Dependencies BFW_LINUX_Macros BFW_LINUX_Resources BFW_LINUX_RunTime"
CompileFlags="-Wall -Wno-unused-variable -std=c++20 -I./BFW/Headers/ -DBFW_LINUX_PLATFORM -DBFW_LITTLE_ENDIAN -DBFW_LINK_DYNAMIC"
LinkFlags="-rdynamic -L./Binaries/BFW_DYNAMIC/Linux/$Configuration/$Platform/ -lBFW_DYNAMIC -lX11 -lXrandr -lGL"

if [ "$Configuration" == "Debug" ]; then
	CompileFlags="$CompileFlags -g -O0 -DBFW_DEBUG"
	LinkFlags="$LinkFlags -g"
fi

if [ "$Configuration" == "Release" ]; then
	CompileFlags="$CompileFlags -O2"
	LinkFlags="$LinkFlags"
fi

if [ "$Platform" == "x64" ]; then
	CompileFlags="$CompileFlags -DBFW_X64"
	LinkFlags="$LinkFlags"
fi

if [ "$Platform" == "x86" ]; then
	CompileFlags="$CompileFlags -m32 -DBFW_X86"
	LinkFlags="$LinkFlags -m32"
fi

mkdir -p "./Binaries/BFW_LINUX_DYNAMIC/$Configuration/$Platform/"
mkdir -p "./Objects/BFW_LINUX_DYNAMIC/$Configuration/$Platform/"
mkdir -p "./BFW_LINUX/Headers/BFW_LINUX.hpp.gch/"

Compile=""

for Header in $Headers; do
	if [ "./BFW_LINUX/Headers/BFW_LINUX.hpp.gch/BFW_LINUX_DYNAMIC_$Configuration$Platform.hpp.gch" -ot "./BFW_LINUX/Headers/$Header.hpp" ]; then
		Compile="true"
	fi
done

if [ "$Compile" == "true" ]; then
	$Compiler $CompileFlags -c -x c++-header "./BFW_LINUX/Headers/BFW_LINUX.hpp" -o "./BFW_LINUX/Headers/BFW_LINUX.hpp.gch/BFW_LINUX_DYNAMIC_$Configuration$Platform.hpp.gch"
fi

unset Compile

for File in $Files; do
	Compile=""

	if [ -f "./Objects/BFW_LINUX_DYNAMIC/$Configuration/$Platform/$File.o" ]; then
		if [ "./Objects/BFW_LINUX_DYNAMIC/$Configuration/$Platform/$File.o" -ot "./BFW_LINUX/Sources/$File.cpp" ]; then
			Compile="true"
		fi

		for Header in $Headers; do
			if [ "./Objects/BFW_LINUX_DYNAMIC/$Configuration/$Platform/$File.o" -ot "./BFW_LINUX/Headers/$Header.hpp" ]; then
				Compile="true"
			fi
		done
	else
		Compile="true"
	fi

	if [ "$Compile" == "true" ]; then
		$Compiler $CompileFlags -c "./BFW_LINUX/Sources/$File.cpp" -o "./Objects/BFW_LINUX_DYNAMIC/$Configuration/$Platform/$File.o" & Jobs+=($!)
	fi

	unset Compile

	if [ "${#Jobs[@]}" -ge 8 ]; then
		for Pid in "${Jobs[@]}"; do
			wait "$Pid"
		done

		Jobs=()
	fi
done

for Pid in "${Jobs[@]}"; do
	wait "$Pid"
done

for File in $Files; do
	AllObj+=" ./Objects/BFW_LINUX_DYNAMIC/$Configuration/$Platform/$File.o"
done

Link=""

if [ -f "./Binaries/BFW_LINUX_DYNAMIC/$Configuration/$Platform/BFW_LINUX_DYNAMIC" ]; then
	for Obj in $AllObj; do
		if [ -f "$Obj" ]; then
			if [ "./Binaries/BFW_LINUX_DYNAMIC/$Configuration/$Platform/BFW_LINUX_DYNAMIC" -ot "$Obj" ]; then
				Link="true"
			fi
		fi
	done

	if [ -f "./Binaries/BFW_DYNAMIC/Linux/$Configuration/$Platform/libBFW_DYNAMIC.so" ]; then
		if [ "./Binaries/BFW_LINUX_DYNAMIC/$Configuration/$Platform/BFW_LINUX_DYNAMIC" -ot "./Binaries/BFW_DYNAMIC/Linux/$Configuration/$Platform/libBFW_DYNAMIC.so" ]; then
			Link="true"
		fi
	fi
else
	Link="true"
fi

if [ "$Link" == "true" ]; then
	$Linker $AllObj $LinkFlags -o "./Binaries/BFW_LINUX_DYNAMIC/$Configuration/$Platform/BFW_LINUX_DYNAMIC"
fi

unset Link

if [ -d "./BFW_LINUX/Files" ]; then
	cp -r "./BFW_LINUX/Files/." "./Binaries/BFW_LINUX_DYNAMIC/$Configuration/$Platform/"
fi

if [ -f "./Binaries/BFW_DYNAMIC/Linux/$Configuration/$Platform/libBFW_DYNAMIC.so" ]; then
	cp "./Binaries/BFW_DYNAMIC/Linux/$Configuration/$Platform/libBFW_DYNAMIC.so" "./Binaries/BFW_LINUX_DYNAMIC/$Configuration/$Platform/"
fi

unset Jobs
unset AllObj
unset Compiler
unset Linker
unset Files
unset CompileFlags
unset LinkFlags

popd
