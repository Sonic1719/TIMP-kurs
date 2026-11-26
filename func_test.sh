#!/bin/bash
echo "user:P@ssW0rd" > test_users.conf
rm -f test_server.log valgrind_report.txt

echo "Тест 0: Запуск сервера под Valgrind"
valgrind --leak-check=full --log-file=valgrind_report.txt ./server -c test_users.conf -l test_server.log -p 33333 &
SERVER_PID=$!
sleep 3

echo "Тест 1: Правильный клиент (SHA1, соль сервера, float)"
./client_float -H SHA1 -S s < test-float-double.txt

echo "Тест 2: Неверный логин"
echo -n "unknown_user" | nc -w 2 127.0.0.1 33333
echo ""

echo "Тест 3: Неверный пароль"
{ echo -n "user"; sleep 1; echo -n "0000000000000000000000000000000000000000"; } | nc -w 2 127.0.0.1 33333
echo ""

echo "Тест 4: Неверная схема аутентификации (соль клиента и MD5)"
./client_float -H SHA1 -S c < test-float-double.txt
./client_float -H MD5 -S s < test-float-double.txt

echo "Тест 5: Несовпадение типов данных (double и int32_t вместо float)"
./client_double -H SHA1 -S s < test-float-double.txt
./client_int32_t -H SHA1 -S s < test-float-double.txt

echo "Тест 6: Массовое подключение клиентов и восстановление после ошибок"
for i in {1..10}; do
    ./client_float -H SHA1 -S s < test-float-double.txt > /dev/null 2>&1 &
    echo -n "bad$i" | nc -w 1 127.0.0.1 33333 > /dev/null 2>&1 &
done
wait
./client_float -H SHA1 -S s < test-float-double.txt

echo "Завершение: Остановка сервера и вывод отчетов"
kill -INT $SERVER_PID 2>/dev/null
wait $SERVER_PID 2>/dev/null

echo "Журнал сервера (test_server.log):"
cat test_server.log

echo "Отчет Valgrind (утечки памяти):"
grep -A 6 "LEAK SUMMARY" valgrind_report.txt
