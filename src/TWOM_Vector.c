
#include "TWOM/TWOM.h"

#include <stdlib.h>
#include <string.h>

/* ============================================================
   Initialization
   ============================================================ */

int TWOM_VectorInit(TWOM_Vector* vector, size_t element_size)
{
    if (vector == NULL || element_size == 0)
        return 0;

    vector->data = NULL;
    vector->size = 0;
    vector->capacity = 0;
    vector->element_size = element_size;

    return 1;
}

/* ============================================================
   Reserve
   ============================================================ */

int TWOM_VectorReserve(TWOM_Vector* vector, size_t capacity)
{
    void* new_data;

    if (vector == NULL || vector->element_size == 0)
        return 0;

    if (capacity <= vector->capacity)
        return 1;

    if (capacity > (size_t)-1 / vector->element_size)
        return 0;

    new_data = realloc(
        vector->data,
        capacity * vector->element_size
    );

    if (new_data == NULL)
        return 0;

    vector->data = new_data;
    vector->capacity = capacity;

    return 1;
}

/* ============================================================
   Push Back
   ============================================================ */

int TWOM_VectorPushBack(TWOM_Vector* vector, const void* element)
{
    size_t new_capacity;

    if (vector == NULL || element == NULL)
        return 0;

    if (vector->element_size == 0)
        return 0;

    if (vector->size >= (size_t)-1 / vector->element_size)
        return 0;

    if (vector->size == vector->capacity)
    {
        if (vector->capacity == 0)
        {
            new_capacity = 4;
        }
        else
        {
            if (vector->capacity > (size_t)-1 / 2)
                return 0;

            new_capacity = vector->capacity * 2;
        }

        if (!TWOM_VectorReserve(vector, new_capacity))
            return 0;
    }

    memcpy(
        (char*)vector->data + vector->size * vector->element_size,
        element,
        vector->element_size
    );

    vector->size++;

    return 1;
}

/* ============================================================
   Pop Back
   ============================================================ */

int TWOM_VectorPopBack(TWOM_Vector* vector, void* output)
{
    if (vector == NULL || vector->size == 0)
        return 0;

    vector->size--;

    if (output != NULL)
    {
        memcpy(
            output,
            (char*)vector->data + vector->size * vector->element_size,
            vector->element_size
        );
    }

    return 1;
}

/* ============================================================
   Insert
   ============================================================ */

int TWOM_VectorInsert(
    TWOM_Vector* vector,
    size_t index,
    const void* element)
{
    size_t new_capacity;

    if (vector == NULL || element == NULL)
        return 0;

    if (vector->element_size == 0)
        return 0;

    if (index > vector->size)
        return 0;

    if (vector->size >= (size_t)-1 / vector->element_size)
        return 0;

    if (vector->size == vector->capacity)
    {
        if (vector->capacity == 0)
        {
            new_capacity = 4;
        }
        else
        {
            if (vector->capacity > (size_t)-1 / 2)
                return 0;

            new_capacity = vector->capacity * 2;
        }

        if (!TWOM_VectorReserve(vector, new_capacity))
            return 0;
    }

    /* Shift elements to make room */
    if (index < vector->size)
    {
        memmove(
            (char*)vector->data + (index + 1) * vector->element_size,
            (char*)vector->data + index * vector->element_size,
            (vector->size - index) * vector->element_size
        );
    }

    memcpy(
        (char*)vector->data + index * vector->element_size,
        element,
        vector->element_size
    );

    vector->size++;

    return 1;
}

/* ============================================================
   Erase
   ============================================================ */

int TWOM_VectorErase(
    TWOM_Vector* vector,
    size_t index)
{
    if (vector == NULL)
        return 0;

    if (index >= vector->size)
        return 0;

    if (index < vector->size - 1)
    {
        memmove(
            (char*)vector->data + index * vector->element_size,
            (char*)vector->data + (index + 1) * vector->element_size,
            (vector->size - index - 1) * vector->element_size
        );
    }

    vector->size--;

    return 1;
}

/* ============================================================
   Get
   ============================================================ */

int TWOM_VectorGet(
    const TWOM_Vector* vector,
    size_t index,
    void* output)
{
    if (vector == NULL || output == NULL)
        return 0;

    if (index >= vector->size)
        return 0;

    memcpy(
        output,
        (const char*)vector->data + index * vector->element_size,
        vector->element_size
    );

    return 1;
}

/* ============================================================
   Set
   ============================================================ */

int TWOM_VectorSet(
    TWOM_Vector* vector,
    size_t index,
    const void* element)
{
    if (vector == NULL || element == NULL)
        return 0;

    if (index >= vector->size)
        return 0;

    memcpy(
        (char*)vector->data + index * vector->element_size,
        element,
        vector->element_size
    );

    return 1;
}

/* ============================================================
   At
   ============================================================ */

void* TWOM_VectorAt(TWOM_Vector* vector, size_t index)
{
    if (vector == NULL)
        return NULL;

    if (index >= vector->size)
        return NULL;

    return (char*)vector->data + index * vector->element_size;
}

const void* TWOM_VectorAtConst(
    const TWOM_Vector* vector,
    size_t index)
{
    if (vector == NULL)
        return NULL;

    if (index >= vector->size)
        return NULL;

    return (const char*)vector->data + index * vector->element_size;
}

/* ============================================================
   Front
   ============================================================ */

void* TWOM_VectorFront(TWOM_Vector* vector)
{
    if (vector == NULL || vector->size == 0)
        return NULL;

    return vector->data;
}

const void* TWOM_VectorFrontConst(const TWOM_Vector* vector)
{
    if (vector == NULL || vector->size == 0)
        return NULL;

    return vector->data;
}

/* ============================================================
   Back
   ============================================================ */

void* TWOM_VectorBack(TWOM_Vector* vector)
{
    if (vector == NULL || vector->size == 0)
        return NULL;

    return (char*)vector->data +
        (vector->size - 1) * vector->element_size;
}

const void* TWOM_VectorBackConst(const TWOM_Vector* vector)
{
    if (vector == NULL || vector->size == 0)
        return NULL;

    return (const char*)vector->data +
        (vector->size - 1) * vector->element_size;
}

/* ============================================================
   Data
   ============================================================ */

void* TWOM_VectorData(TWOM_Vector* vector)
{
    if (vector == NULL)
        return NULL;

    return vector->data;
}

const void* TWOM_VectorDataConst(const TWOM_Vector* vector)
{
    if (vector == NULL)
        return NULL;

    return vector->data;
}

/* ============================================================
   Resize
   ============================================================ */

int TWOM_VectorResize(TWOM_Vector* vector, size_t new_size)
{
    size_t old_size;
    size_t new_capacity;

    if (vector == NULL || vector->element_size == 0)
        return 0;

    if (new_size > (size_t)-1 / vector->element_size)
        return 0;

    old_size = vector->size;

    if (new_size > vector->capacity)
    {
        new_capacity = vector->capacity == 0
            ? 4
            : vector->capacity;

        while (new_capacity < new_size)
        {
            if (new_capacity > (size_t)-1 / 2)
            {
                new_capacity = new_size;
                break;
            }

            new_capacity *= 2;
        }

        if (!TWOM_VectorReserve(vector, new_capacity))
            return 0;
    }

    if (new_size > old_size)
    {
        memset(
            (char*)vector->data + old_size * vector->element_size,
            0,
            (new_size - old_size) * vector->element_size
        );
    }

    vector->size = new_size;

    return 1;
}

/* ============================================================
   Shrink To Fit
   ============================================================ */

int TWOM_VectorShrinkToFit(TWOM_Vector* vector)
{
    void* new_data;

    if (vector == NULL || vector->element_size == 0)
        return 0;

    if (vector->size == vector->capacity)
        return 1;

    if (vector->size == 0)
    {
        free(vector->data);

        vector->data = NULL;
        vector->capacity = 0;

        return 1;
    }

    new_data = realloc(
        vector->data,
        vector->size * vector->element_size
    );

    if (new_data == NULL)
        return 0;

    vector->data = new_data;
    vector->capacity = vector->size;

    return 1;
}

/* ============================================================
   Size
   ============================================================ */

size_t TWOM_VectorSize(const TWOM_Vector* vector)
{
    if (vector == NULL)
        return 0;

    return vector->size;
}

/* ============================================================
   Capacity
   ============================================================ */

size_t TWOM_VectorCapacity(const TWOM_Vector* vector)
{
    if (vector == NULL)
        return 0;

    return vector->capacity;
}

/* ============================================================
   Empty
   ============================================================ */

int TWOM_VectorEmpty(const TWOM_Vector* vector)
{
    if (vector == NULL)
        return 1;

    return vector->size == 0;
}

/* ============================================================
   Clear
   ============================================================ */

void TWOM_VectorClear(TWOM_Vector* vector)
{
    if (vector == NULL)
        return;

    vector->size = 0;
}

/* ============================================================
   Swap
   ============================================================ */

void TWOM_VectorSwap(TWOM_Vector* a, TWOM_Vector* b)
{
    TWOM_Vector temp;

    if (a == NULL || b == NULL || a == b)
        return;

    temp = *a;
    *a = *b;
    *b = temp;
}

/* ============================================================
   Free
   ============================================================ */

void TWOM_VectorFree(TWOM_Vector* vector)
{
    if (vector == NULL)
        return;

    free(vector->data);

    vector->data = NULL;
    vector->size = 0;
    vector->capacity = 0;
    vector->element_size = 0;
}
