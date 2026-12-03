#!/bin/bash
set -e
cd "$(dirname "$0")"

cmake -S GUI -B build-gui \
  -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"

cmake --build build-gui

./build-gui/OOP_Retail_GUI.app/Contents/MacOS/OOP_Retail_GUI
