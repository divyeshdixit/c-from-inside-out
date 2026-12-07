# Build a sanitizer-instrumented debug binary (GCC or Clang)
gcc -std=c17 -Wall -Wextra -Werror -g -fsanitize=address,undefined \
    main.c menu.c storage.c -o canteen_debug
