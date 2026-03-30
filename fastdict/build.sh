#!/bin/bash

TEMP_DIR=$(mktemp -d -p . -t tempdir)

cmake -S . -B $TEMP_DIR
cd "$TEMP_DIR"
make -j 4

cd ..
SO_FILE=$(find "$TEMP_DIR" -name '*.so')
#echo "$SO_FILE"
#ls -la
mv "$SO_FILE" fastdict.so

rm -rf "$TEMP_DIR"