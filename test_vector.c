
#include <stdio.h>
#include "TWOM/TWOM.h"

int main(void)
{
    TWOM_Vector numbers;
    int value;
    int* ptr;
    size_t i;

    TWOM_VectorInit(&numbers, sizeof(int));

    /* Push */
    value = 10;
    TWOM_VectorPushBack(&numbers, &value);

    value = 20;
    TWOM_VectorPushBack(&numbers, &value);

    value = 30;
    TWOM_VectorPushBack(&numbers, &value);

    value = 40;
    TWOM_VectorPushBack(&numbers, &value);

    /* Insert */
    value = 15;
    TWOM_VectorInsert(&numbers, 1, &value);

    /* Now: 10, 15, 20, 30, 40 */

    /* Access */
    ptr = (int*)TWOM_VectorAt(&numbers, 2);

    if (ptr != NULL)
        printf("Index 2: %d\n", *ptr);

    /* Front */
    ptr = (int*)TWOM_VectorFront(&numbers);

    if (ptr != NULL)
        printf("Front: %d\n", *ptr);

    /* Back */
    ptr = (int*)TWOM_VectorBack(&numbers);

    if (ptr != NULL)
        printf("Back: %d\n", *ptr);

    /* Erase */
    TWOM_VectorErase(&numbers, 1);

    /* Now: 10, 20, 30, 40 */

    /* Iterate */
    for (i = 0; i < TWOM_VectorSize(&numbers); i++)
    {
        ptr = (int*)TWOM_VectorAt(&numbers, i);

        if (ptr != NULL)
            printf("%d\n", *ptr);
    }

    /* Shrink */
    TWOM_VectorShrinkToFit(&numbers);

    printf("Size: %lu\n", (unsigned long)TWOM_VectorSize(&numbers));
    printf("Capacity: %lu\n", (unsigned long)TWOM_VectorCapacity(&numbers));

    /* Swap */
    {
        TWOM_Vector other;

        TWOM_VectorInit(&other, sizeof(int));

        value = 999;
        TWOM_VectorPushBack(&other, &value);

        TWOM_VectorSwap(&numbers, &other);

        /* numbers now contains 999 */
        ptr = (int*)TWOM_VectorFront(&numbers);

        if (ptr != NULL)
            printf("After swap: %d\n", *ptr);

        TWOM_VectorFree(&other);
    }

    TWOM_VectorFree(&numbers);

    return 0;
}
