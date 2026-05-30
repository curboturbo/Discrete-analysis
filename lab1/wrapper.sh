#!/bin/bash

g++ benchmark.cpp -o my_program

if [ $? -eq 0 ]; then
    echo "Компиляция завершена успешно. Лог 100"
    ./my_program < progressive_test/100.txt
    echo "Лог 1000" 
    ./my_program < progressive_test/1000.txt
    echo "Лог 10_000" 
    ./my_program < progressive_test/10000.txt
    echo "Лог 100_000"
    ./my_program < progressive_test/1000000.txt
    echo "Лог 500_000"
    ./my_program < progressive_test/5000000.txt
else
    echo "Ошибка при компиляции!"
fi