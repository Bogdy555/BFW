#!/bin/bash

if [ -z "$SolutionDir" ]; then
	source "../../Solution Items/Cmd Batches/BFW_LINUX_Path.sh"
fi

pushd "$SolutionDir"

Compiler=g++
Linker=g++
Files="BFW_Assets BFW_Assets_Images BFW_Assets_ScriptLib BFW_Assets_ShaderProgram BFW_Assets_Sounds BFW_Assets_TextureAtlas BFW_Assets_WaveFront BFW_Assets_Web BFW_Cryptography BFW_Debug BFW_ECS BFW_EntryPoint BFW_Graphics BFW_GUI BFW_GUID BFW_Input BFW_Log BFW_Math BFW_Math_Matrix BFW_Math_Quaternion BFW_Math_Random BFW_Math_Vector BFW_MultiProcessing BFW_Rasterizer BFW_Renderer BFW_RunTime BFW_String BFW_Time"
Headers="BFW BFW_Animation BFW_Assets BFW_Cryptography BFW_Debug BFW_Dependencies BFW_ECS BFW_Graphics BFW_GUI BFW_GUID BFW_Heap BFW_Input BFW_Log BFW_Macros BFW_Math BFW_MultiProcessing BFW_Rasterizer BFW_Rasterizer_Storage BFW_Renderer BFW_Resources BFW_RunTime BFW_SmartPointers BFW_String BFW_Templates BFW_Time BFW_Trie BFW_Vector BFW_WinTargetVer"
CompileFlags="-Wall -Wno-unused-variable -std=c++20 -fPIC -DBFW_LINUX_PLATFORM -DBFW_LITTLE_ENDIAN -DBFW_BUILD_DYNAMIC"
LinkFlags="-shared"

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

mkdir -p "./Binaries/BFW_DYNAMIC/Linux/$Configuration/$Platform/"
mkdir -p "./Objects/BFW_DYNAMIC/Linux/$Configuration/$Platform/"
mkdir -p "./BFW/Headers/BFW.hpp.gch/"

Compile=""

for Header in $Headers; do
	if [ "./BFW/Headers/BFW.hpp.gch/BFW_DYNAMIC_$Configuration$Platform.hpp.gch" -ot "./BFW/Headers/$Header.hpp" ]; then
		Compile="true"
	fi
done

if [ "$Compile" == "true" ]; then
	$Compiler $CompileFlags -c -x c++-header "./BFW/Headers/BFW.hpp" -o "./BFW/Headers/BFW.hpp.gch/BFW_DYNAMIC_$Configuration$Platform.hpp.gch"
fi

unset Compile

for File in $Files; do
	Compile=""

	if [ -f "./Objects/BFW_DYNAMIC/Linux/$Configuration/$Platform/$File.o" ]; then
		if [ "./Objects/BFW_DYNAMIC/Linux/$Configuration/$Platform/$File.o" -ot "./BFW/Sources/$File.cpp" ]; then
			Compile="true"
		fi

		for Header in $Headers; do
			if [ "./Objects/BFW_DYNAMIC/Linux/$Configuration/$Platform/$File.o" -ot "./BFW/Headers/$Header.hpp" ]; then
				Compile="true"
			fi
		done
	else
		Compile="true"
	fi

	if [ "$Compile" == "true" ]; then
		$Compiler $CompileFlags -c "./BFW/Sources/$File.cpp" -o "./Objects/BFW_DYNAMIC/Linux/$Configuration/$Platform/$File.o" & Jobs+=($!)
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
	AllObj+=" ./Objects/BFW_DYNAMIC/Linux/$Configuration/$Platform/$File.o"
done

Link=""

if [ -f "./Binaries/BFW_DYNAMIC/Linux/$Configuration/$Platform/libBFW_DYNAMIC.so" ]; then
	for Obj in $AllObj; do
		if [ -f "$Obj" ]; then
			if [ "./Binaries/BFW_DYNAMIC/Linux/$Configuration/$Platform/libBFW_DYNAMIC.so" -ot "$Obj" ]; then
				Link="true"
			fi
		fi
	done
else
	Link="true"
fi

if [ "$Link" == "true" ]; then
	$Linker $AllObj $LinkFlags -o "./Binaries/BFW_DYNAMIC/Linux/$Configuration/$Platform/libBFW_DYNAMIC.so"
fi

unset Link

if [ -f "./Binaries/BFW_LINUX_DYNAMIC/$Configuration/$Platform/libBFW_DYNAMIC.so" ]; then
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
