cmake -B build
cmake --build build
ditto -c -k --keepParent build/frogcorder.app dist/frogcorder-mac.zip
