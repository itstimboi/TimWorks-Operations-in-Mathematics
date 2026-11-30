cls

gcc -std=c89 -O3 -Wall -Wextra -pedantic -Werror -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition -Wstrict-aliasing -D_FORTIFY_SOURCE=2 -Iinclude -Llib test_vector.c -o TWOM_VectorTest.exe -lTWOM

"TWOM_VectorTest.exe"