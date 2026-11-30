cls

gcc -std=c89 -O3 -Wall -Wextra -pedantic -Werror -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition -Wstrict-aliasing -D_FORTIFY_SOURCE=2 -Iinclude -Llib test_generalmath.c -o TWOM_GeneralMath.exe -lTWOM

"TWOM_GeneralMath.exe"