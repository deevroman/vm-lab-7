Стандартный аллокатор
```
g++ test.cpp pool.hpp && ./a.out
Time used: 19257590 usec
Memory used: 5042307072 bytes
Overhead: 49.2%
```

Общий по мьютексом:
```
g++ test_pool_mutex.cpp pool.hpp && ./a.out
Time used: 17586656 usec
Memory used: 2562740224 bytes
Overhead:  0.1%
```

Общий через atomic переменную:
```
g++ test_pool_lockfree.cpp pool.hpp && ./a.out
Time used: 129734930 usec
Memory used: 2562543616 bytes
Overhead:  0.1%
```

Локальный для каждого потока:
```
g++ -DCLEAN_POOLS test_local_pools.cpp pool.hpp && ./a.out
Time used: 1085751 usec
Memory used: 1452539904 bytes
Overhead: -76.2%
```

Отрицательный оверхед из-за того, что потоки успевают освободить память из под пулов.

Если собрать без очистки памяти, то получим ожижаемо околонулевой оверхед:

```
g++ test_local_pools.cpp pool.hpp && ./a.out
Time used: 1241762 usec
Memory used: 2593419264 bytes
Overhead:  1.3%
```

Сымитировать переполнение можно флагом -DBAD_pool, который выделяет пулл в 1.5 раза меньше запрошенного объёма

```
g++ -DBAD_POOL test_local_pools.cpp pool.hpp && seq 10 | xargs -I{} ./a.out
Pool overflow detected in pool 6
Pool overflow detected in pool 0
Pool overflow detected in pool 5
Pool overflow detected in pool 0
Pool overflow detected in pool 2
Pool overflow detected in pool 3
Pool overflow detected in pool 3
Pool overflow detected in pool 3
Pool overflow detected in pool 0
Pool overflow detected in pool 6
```