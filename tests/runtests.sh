#!/bin/bash
# Run every test*M.cpp against ./pager
for f in test*.*.cpp; do
    base=${f%.cpp}; m=${base##*.}; name=${base%.*}
    g++ -g -Wall -fno-builtin -std=c++20 -o "$name" "$f" libvm_app.o || { echo "COMPILE FAIL $f"; continue; }
    pkill -x pager 2>/dev/null
    while pgrep -x pager > /dev/null; do sleep 0.1; done
    ./pager -m "$m" > "$name.pager.out" 2>&1 &
    for i in $(seq 1 50); do grep -q "Pager started" "$name.pager.out" && break; sleep 0.1; done
    timeout 60 ./"$name" > "$name.app.out" 2>&1
    code=$?
    sleep 0.3
    pkill -x pager 2>/dev/null
    wait 2>/dev/null
    echo "$name (m=$m) exit=$code"
done