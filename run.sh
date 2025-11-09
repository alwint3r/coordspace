#!/bin/bash

set -e

if [ ! -f "build/coordspace_example" ]; then
	echo "Build the project first by running ./build.sh"
	exit 1
fi

./build/coordspace_example "$@"
