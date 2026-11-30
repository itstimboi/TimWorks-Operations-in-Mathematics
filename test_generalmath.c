#include <TWOM/TWOM.h>
#include <stdio.h>

int main(void)
{
    int i;
    float t;

    printf("Mod: %f\n", TWOM_Modd(10.0, 3.0));

    printf("Min: %d\n", TWOM_Mini(10, 5));

    printf("Max: %d\n", TWOM_Maxi(10, 5));

    printf("Clamp: %d\n", TWOM_Clampi(150, 0, 100));

    printf("Lerp: %f\n", TWOM_Lerpf(0.0f, 10.0f, 0.5f));

    for (i = 0; i <= 10; ++i)
    {
        t = (float)i / 10.0f;

        printf("Lerp: %f\n", TWOM_Lerpf(0.0f, 10.0f, t));
    }

    printf("Sign: %d\n", TWOM_Signi(-50));

    return 0;
}