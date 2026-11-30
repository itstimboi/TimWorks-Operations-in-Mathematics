@echo off
cls

if not exist build mkdir build
if not exist lib mkdir lib

gcc -std=c89 -O3 -Wall -Wextra -pedantic -Werror -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition -Wstrict-aliasing -D_FORTIFY_SOURCE=2 -Isrc -Iinclude -c src/TWOM_Vector.c -o build/TWOM_Vector.o
if errorlevel 1 exit /b 1

gcc -std=c89 -O3 -Wall -Wextra -pedantic -Werror -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition -Wstrict-aliasing -D_FORTIFY_SOURCE=2 -Isrc -Iinclude -c src/TWOM_Vector2.c -o build/TWOM_Vector2.o
if errorlevel 1 exit /b 1

gcc -std=c89 -O3 -Wall -Wextra -pedantic -Werror -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition -Wstrict-aliasing -D_FORTIFY_SOURCE=2 -Isrc -Iinclude -c src/TWOM_Vector3.c -o build/TWOM_Vector3.o
if errorlevel 1 exit /b 1

gcc -std=c89 -O3 -Wall -Wextra -pedantic -Werror -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition -Wstrict-aliasing -D_FORTIFY_SOURCE=2 -Isrc -Iinclude -c src/TWOM_Vector4.c -o build/TWOM_Vector4.o
if errorlevel 1 exit /b 1

gcc -std=c89 -O3 -Wall -Wextra -pedantic -Werror -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition -Wstrict-aliasing -D_FORTIFY_SOURCE=2 -Isrc -Iinclude -c src/TWOM_Quaternion.c -o build/TWOM_Quaternion.o
if errorlevel 1 exit /b 1

gcc -std=c89 -O3 -Wall -Wextra -pedantic -Werror -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition -Wstrict-aliasing -D_FORTIFY_SOURCE=2 -Isrc -Iinclude -c src/TWOM_GeneralMath.c -o build/TWOM_GeneralMath.o
if errorlevel 1 exit /b 1

gcc -std=c89 -O3 -Wall -Wextra -pedantic -Werror -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition -Wstrict-aliasing -D_FORTIFY_SOURCE=2 -Isrc -Iinclude -c src/TWOM_Matrix3.c -o build/TWOM_Matrix3.o
if errorlevel 1 exit /b 1

gcc -std=c89 -O3 -Wall -Wextra -pedantic -Werror -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition -Wstrict-aliasing -D_FORTIFY_SOURCE=2 -Isrc -Iinclude -c src/TWOM_Matrix4.c -o build/TWOM_Matrix4.o
if errorlevel 1 exit /b 1

ar rcs lib\libTWOM.a build\TWOM_Vector.o build\TWOM_Vector2.o build\TWOM_Vector3.o build\TWOM_Vector3.o build\TWOM_Quaternion.o build\TWOM_GeneralMath.o build\TWOM_Matrix3.o build\TWOM_Matrix4.o

if errorlevel 1 exit /b 1

ar t lib\libTWOM.a

pause