g++ benchmark.cpp -o my_program

if [ $? -eq 0 ]; then
    echo "Компиляция завершена успешно."
    ./my_program < test/100.txt
    ./my_program < test/100_000.txt
    ./my_program < test/1_000_000.txt
    ./my_program < test/1_000_000_sim.txt
else
    echo "Ошибка при компиляции!"
fi
