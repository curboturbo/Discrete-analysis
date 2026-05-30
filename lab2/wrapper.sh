g++ benchmark.cpp avl.cpp -o my_program

if [ $? -eq 0 ]; then
    echo "Компиляция завершена успешно."
    echo "Лог 10_000" 
    ./my_program < test/add_delet_10_000.txt
    echo "Лог 100_000"
    ./my_program < test/add_delet_100_000.txt
    echo "Лог 1_000_000" 
    ./my_program < test/add_delet_1_000_000.txt

    echo "Отслеживание утечек и производительность (Valgrind, Callgrind)"
    ehco "Vallgrind"
    g++ -g main.cpp avl.cpp -o main
    valgrind --leak-check=full ./main < test/add_delet_10_000.txt
    echo "Запись отчета по производительности в speed_result.txt"

    valgrind --tool=callgrind --callgrind-out-file=callgrind.out ./main < test/add_delet_10_000.txt

    callgrind_annotate callgrind.out > speed_result.txt

else
    echo "Ошибка при компиляции!"
fi
