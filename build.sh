#!/bin/bash

set -euo pipefail

BUILD_DIR=${COORDSPACE_BUILD_DIR:-build}

if [ ! -d "${BUILD_DIR}" ]; then
	cmake -S . -B "${BUILD_DIR}" -GNinja -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
else
	cmake -S . -B "${BUILD_DIR}" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
fi

if [ -f "${BUILD_DIR}/compile_commands.json" ]; then
	ln -sf "${BUILD_DIR}/compile_commands.json" compile_commands.json
fi

cmake --build "${BUILD_DIR}"
