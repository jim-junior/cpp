#!/usr/bin/env bash

if [[ "$#" -lt 1 ]]; then
    echo "Error: No file to compile provided" >&2
    echo "Usage: $0 [FILE PATH]" 
    exit 1
fi

mkdir -p bin

file_name="$1"
program_name="${file_name##*/}"
program_name="${program_name%%.*}"


g++ "$1" -o "bin/$program_name"

"./bin/$program_name"