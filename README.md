# Результаты

``` sh
[st@nixos:~/c/itmo/parallel/practice1/impl/build]$ PARLAY_NUM_THREADS=4 ./quicksort
Run 1: sequential 10970.7 ms, parallel 2965.48 ms
Run 2: sequential 11046.2 ms, parallel 3142.9 ms
Run 3: sequential 11038.5 ms, parallel 3024.79 ms
Run 4: sequential 10966.1 ms, parallel 3020.14 ms
Run 5: sequential 10992.3 ms, parallel 2908.92 ms
Average: sequential 11002.8 ms, parallel 3012.44 ms

[st@nixos:~/c/itmo/parallel/practice1/impl/build]$ python
Python 3.14.7 (main, Aug  5 2026, 10:29:49) [GCC 15.3.0] on linux
Type "help", "copyright", "credits" or "license" for more information.
>>> 11002.8 / 3012.44
3.652454488720107
>>> 

[st@nixos:~/c/itmo/parallel/practice1/impl/build]$
``` 

# Сборка:

``` sh
mkdir build
cd build/
cmake .. -D CMAKE_BUILD_TYPE=Release
cmake --build .
```

# Тесты

``` sh
ctest --test-dir . -V
```

``` sh
PARLAY_NUM_THREADS=4 ./quicksort
```

