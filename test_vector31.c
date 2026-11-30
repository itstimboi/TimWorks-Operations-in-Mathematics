#include <TWOM/TWOM.h>
#include <stdio.h>

int main(void)
{
    TWOM_Vector3f a;
    TWOM_Vector3f b;
    TWOM_Vector3f result;

    a.x = 1.0f;
    a.y = 2.0f;
    a.z = 3.0f;

    b.x = 4.0f;
    b.y = 5.0f;
    b.z = 6.0f;

    result = TWOM_Vector3f_Add(a, b);

    printf("Add: %f, %f, %f\n",
        result.x, result.y, result.z);

    result = TWOM_Vector3f_Cross(a, b);

    printf("Cross: %f, %f, %f\n",
        result.x, result.y, result.z);

    printf("Length of A: %f\n",
        TWOM_Vector3f_Length(a));

    result = TWOM_Vector3f_Normalize(a);

    printf("Normalized A: %f, %f, %f\n",
        result.x, result.y, result.z);

    result = TWOM_Vector3f_Lerp(a, b, 0.5f);

    printf("Lerp: %f, %f, %f\n",
        result.x, result.y, result.z);

    return 0;
}