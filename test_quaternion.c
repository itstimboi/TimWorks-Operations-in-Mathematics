#include <TWOM/TWOM.h>
#include <stdio.h>

int main(void)
{
    TWOM_Quaternion a;
    TWOM_Quaternion b;
    TWOM_Quaternion result;

    a = TWOM_Quaternion_Identity();

    b = TWOM_QuaternionMake(
        0.0f, 0.0f, 0.70710678f, 0.70710678f
    );

    result = TWOM_QuaternionMul(a, b);

    printf("X: %f\n", result.x);
    printf("Y: %f\n", result.y);
    printf("Z: %f\n", result.z);
    printf("W: %f\n", result.w);

    return 0;
}