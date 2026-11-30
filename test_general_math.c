#include <TWOM/TWOM.h>
#include <stdio.h>

int main(void)
{
    printf("Min: %d\n", TWOM_Mini(10, 5));
    printf("Max: %d\n", TWOM_Maxi(10, 5));

    printf("Abs: %d\n", TWOM_Absi(-20));

    printf("Clamp: %d\n", TWOM_Clampi(15, 0, 10));

    printf("Lerp: %f\n", TWOM_Lerpf(0.0f, 10.0f, 0.5f));

    printf("Inverse Lerp: %f\n",
           TWOM_InvLerpf(0.0f, 10.0f, 5.0f));

    printf("Remap: %f\n",
           TWOM_Remapf(5.0f, 0.0f, 10.0f, 0.0f, 100.0f));

    printf("Round: %d\n", TWOM_Roundi(3.7f));

    printf("Sign: %d\n", TWOM_Signi(-50));

    printf("Modulo: %f\n", TWOM_Modd(10.0, 3.0));

    printf("Degrees to radians: %f\n",
           TWOM_DegToRadf(180.0f));

    printf("Square root: %f\n", TWOM_Sqrtf(25.0f));

    printf("Power: %f\n", TWOM_Powf(2.0f, 3.0f));

    printf("Approach: %f\n",
           TWOM_Approachf(0.0f, 10.0f, 3.0f));

    return 0;
}