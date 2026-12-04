#!/bin/bash

if [ -z "$SolutionDir" ]; then
	SolutionDir=/mnt/c/Users/$(cmd.exe /c echo %USERNAME% | tr -d '\r\n')/source/repos/BFW/
fi
