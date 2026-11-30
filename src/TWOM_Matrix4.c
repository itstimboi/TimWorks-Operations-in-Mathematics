#include <TWOM/TWOM_Matrix4.h>
#include <math.h>

/* Construction */

TWOM_Matrix4 TWOM_Matrix4Zero(void)
{
    TWOM_Matrix4 m;
    int i;

    for (i = 0; i < 16; ++i)
        m.m[i] = 0.0f;

    return m;
}

TWOM_Matrix4 TWOM_Matrix4Identity(void)
{
    TWOM_Matrix4 m;

    m = TWOM_Matrix4Zero();

    m.m[0] = 1.0f;
    m.m[5] = 1.0f;
    m.m[10] = 1.0f;
    m.m[15] = 1.0f;

    return m;
}

TWOM_Matrix4 TWOM_Matrix4Make(const float values[16])
{
    TWOM_Matrix4 m;
    int i;

    if (values == NULL)
        return TWOM_Matrix4Zero();

    for (i = 0; i < 16; ++i)
        m.m[i] = values[i];

    return m;
}

/* Transform matrices */

TWOM_Matrix4 TWOM_Matrix4Translation(float x, float y, float z)
{
    TWOM_Matrix4 m;

    m = TWOM_Matrix4Identity();

    m.m[3] = x;
    m.m[7] = y;
    m.m[11] = z;

    return m;
}

TWOM_Matrix4 TWOM_Matrix4Scale(float x, float y, float z)
{
    TWOM_Matrix4 m;

    m = TWOM_Matrix4Identity();

    m.m[0] = x;
    m.m[5] = y;
    m.m[10] = z;

    return m;
}

TWOM_Matrix4 TWOM_Matrix4RotationX(float radians)
{
    TWOM_Matrix4 m;
    float c;
    float s;

    c = (float)cos((double)radians);
    s = (float)sin((double)radians);

    m = TWOM_Matrix4Identity();

    m.m[5] = c;
    m.m[6] = -s;
    m.m[9] = s;
    m.m[10] = c;

    return m;
}

TWOM_Matrix4 TWOM_Matrix4RotationY(float radians)
{
    TWOM_Matrix4 m;
    float c;
    float s;

    c = (float)cos((double)radians);
    s = (float)sin((double)radians);

    m = TWOM_Matrix4Identity();

    m.m[0] = c;
    m.m[2] = s;
    m.m[8] = -s;
    m.m[10] = c;

    return m;
}

TWOM_Matrix4 TWOM_Matrix4RotationZ(float radians)
{
    TWOM_Matrix4 m;
    float c;
    float s;

    c = (float)cos((double)radians);
    s = (float)sin((double)radians);

    m = TWOM_Matrix4Identity();

    m.m[0] = c;
    m.m[1] = -s;
    m.m[4] = s;
    m.m[5] = c;

    return m;
}

/*
    Euler composition:
    Z * Y * X

    The X rotation is applied first, followed by Y,
    then Z, when transforming a column vector.
*/

TWOM_Matrix4 TWOM_Matrix4RotationEuler(
    float xRadians,
    float yRadians,
    float zRadians)
{
    TWOM_Matrix4 x;
    TWOM_Matrix4 y;
    TWOM_Matrix4 z;

    x = TWOM_Matrix4RotationX(xRadians);
    y = TWOM_Matrix4RotationY(yRadians);
    z = TWOM_Matrix4RotationZ(zRadians);

    return TWOM_Matrix4Mul(
        z,
        TWOM_Matrix4Mul(y, x)
    );
}

/* Projection */

TWOM_Matrix4 TWOM_Matrix4Perspective(
    float fovRadians,
    float aspect,
    float nearPlane,
    float farPlane)
{
    TWOM_Matrix4 m;
    float tanHalf;

    m = TWOM_Matrix4Zero();

    if (aspect == 0.0f ||
        nearPlane <= 0.0f ||
        farPlane <= nearPlane ||
        fovRadians <= 0.0f ||
        fovRadians >= 3.14159265358979323846f)
    {
        return m;
    }

    tanHalf = (float)tan((double)(fovRadians * 0.5f));

    if (tanHalf == 0.0f)
        return m;

    m.m[0] = 1.0f / (aspect * tanHalf);
    m.m[5] = 1.0f / tanHalf;

    m.m[10] = -(farPlane + nearPlane) /
               (farPlane - nearPlane);

    m.m[11] = -(2.0f * farPlane * nearPlane) /
               (farPlane - nearPlane);

    m.m[14] = -1.0f;

    return m;
}

TWOM_Matrix4 TWOM_Matrix4Orthographic(
    float left,
    float right,
    float bottom,
    float top,
    float nearPlane,
    float farPlane)
{
    TWOM_Matrix4 m;

    m = TWOM_Matrix4Zero();

    if (left == right ||
        bottom == top ||
        nearPlane == farPlane)
    {
        return m;
    }

    m.m[0] = 2.0f / (right - left);
    m.m[5] = 2.0f / (top - bottom);
    m.m[10] = -2.0f / (farPlane - nearPlane);

    m.m[3] = -(right + left) / (right - left);
    m.m[7] = -(top + bottom) / (top - bottom);
    m.m[11] = -(farPlane + nearPlane) /
              (farPlane - nearPlane);

    m.m[15] = 1.0f;

    return m;
}

/* Arithmetic */

TWOM_Matrix4 TWOM_Matrix4Add(TWOM_Matrix4 a, TWOM_Matrix4 b)
{
    TWOM_Matrix4 m;
    int i;

    for (i = 0; i < 16; ++i)
        m.m[i] = a.m[i] + b.m[i];

    return m;
}

TWOM_Matrix4 TWOM_Matrix4Sub(TWOM_Matrix4 a, TWOM_Matrix4 b)
{
    TWOM_Matrix4 m;
    int i;

    for (i = 0; i < 16; ++i)
        m.m[i] = a.m[i] - b.m[i];

    return m;
}

TWOM_Matrix4 TWOM_Matrix4Mul(TWOM_Matrix4 a, TWOM_Matrix4 b)
{
    TWOM_Matrix4 m;
    int row;
    int col;
    int k;

    m = TWOM_Matrix4Zero();

    for (row = 0; row < 4; ++row)
    {
        for (col = 0; col < 4; ++col)
        {
            for (k = 0; k < 4; ++k)
            {
                m.m[row * 4 + col] +=
                    a.m[row * 4 + k] * b.m[k * 4 + col];
            }
        }
    }

    return m;
}

TWOM_Matrix4 TWOM_Matrix4ScaleScalar(TWOM_Matrix4 m, float scalar)
{
    int i;

    for (i = 0; i < 16; ++i)
        m.m[i] *= scalar;

    return m;
}

/* Operations */

TWOM_Matrix4 TWOM_Matrix4Transpose(TWOM_Matrix4 m)
{
    TWOM_Matrix4 result;
    int row;
    int col;

    for (row = 0; row < 4; ++row)
    {
        for (col = 0; col < 4; ++col)
        {
            result.m[row * 4 + col] = m.m[col * 4 + row];
        }
    }

    return result;
}

/*
    Determinant using elimination.

    This uses a temporary matrix and partial pivoting.
*/

float TWOM_Matrix4Determinant(TWOM_Matrix4 m)
{
    float a[4][4];
    float determinant;
    float pivot;
    float factor;
    int row;
    int col;
    int k;
    int pivotRow;
    int swaps;

    for (row = 0; row < 4; ++row)
    {
        for (col = 0; col < 4; ++col)
            a[row][col] = m.m[row * 4 + col];
    }

    determinant = 1.0f;
    swaps = 0;

    for (k = 0; k < 4; ++k)
    {
        pivotRow = k;

        for (row = k + 1; row < 4; ++row)
        {
            if (fabs((double)a[row][k]) >
                fabs((double)a[pivotRow][k]))
            {
                pivotRow = row;
            }
        }

        if (a[pivotRow][k] == 0.0f)
            return 0.0f;

        if (pivotRow != k)
        {
            for (col = 0; col < 4; ++col)
            {
                factor = a[k][col];
                a[k][col] = a[pivotRow][col];
                a[pivotRow][col] = factor;
            }

            swaps++;
        }

        pivot = a[k][k];
        determinant *= pivot;

        for (row = k + 1; row < 4; ++row)
        {
            factor = a[row][k] / pivot;

            for (col = k + 1; col < 4; ++col)
                a[row][col] -= factor * a[k][col];
        }
    }

    if (swaps % 2 != 0)
        determinant = -determinant;

    return determinant;
}

/*
    Matrix inverse using Gauss-Jordan elimination
    with partial pivoting.
*/

int TWOM_Matrix4Inverse(TWOM_Matrix4 m, TWOM_Matrix4* out)
{
    float a[4][8];
    float pivot;
    float factor;
    float temp;
    int row;
    int col;
    int k;
    int pivotRow;

    if (out == NULL)
        return 0;

    /* Build augmented matrix [M | I]. */

    for (row = 0; row < 4; ++row)
    {
        for (col = 0; col < 4; ++col)
            a[row][col] = m.m[row * 4 + col];

        for (col = 0; col < 4; ++col)
        {
            a[row][col + 4] = (row == col) ? 1.0f : 0.0f;
        }
    }

    /* Reduce to [I | M^-1]. */

    for (k = 0; k < 4; ++k)
    {
        pivotRow = k;

        for (row = k + 1; row < 4; ++row)
        {
            if (fabs((double)a[row][k]) >
                fabs((double)a[pivotRow][k]))
            {
                pivotRow = row;
            }
        }

        if (a[pivotRow][k] == 0.0f)
            return 0;

        if (pivotRow != k)
        {
            for (col = 0; col < 8; ++col)
            {
                temp = a[k][col];
                a[k][col] = a[pivotRow][col];
                a[pivotRow][col] = temp;
            }
        }

        pivot = a[k][k];

        for (col = 0; col < 8; ++col)
            a[k][col] /= pivot;

        for (row = 0; row < 4; ++row)
        {
            if (row == k)
                continue;

            factor = a[row][k];

            for (col = 0; col < 8; ++col)
                a[row][col] -= factor * a[k][col];
        }
    }

    for (row = 0; row < 4; ++row)
    {
        for (col = 0; col < 4; ++col)
            out->m[row * 4 + col] = a[row][col + 4];
    }

    return 1;
}

/* Transformation */

TWOM_Vector3 TWOM_Matrix4TransformPoint(
    TWOM_Matrix4 m,
    TWOM_Vector3 point)
{
    float x;
    float y;
    float z;
    float w;

    x = m.m[0] * point.x + m.m[1] * point.y +
        m.m[2] * point.z + m.m[3];

    y = m.m[4] * point.x + m.m[5] * point.y +
        m.m[6] * point.z + m.m[7];

    z = m.m[8] * point.x + m.m[9] * point.y +
        m.m[10] * point.z + m.m[11];

    w = m.m[12] * point.x + m.m[13] * point.y +
        m.m[14] * point.z + m.m[15];

    if (w != 0.0f)
    {
        x /= w;
        y /= w;
        z /= w;
    }

    return TWOM_Vector3Make(x, y, z);
}

TWOM_Vector3 TWOM_Matrix4TransformVector(
    TWOM_Matrix4 m,
    TWOM_Vector3 vector)
{
    return TWOM_Vector3Make(
        m.m[0] * vector.x + m.m[1] * vector.y + m.m[2] * vector.z,
        m.m[4] * vector.x + m.m[5] * vector.y + m.m[6] * vector.z,
        m.m[8] * vector.x + m.m[9] * vector.y + m.m[10] * vector.z
    );
}

/* Utility */

int TWOM_Matrix4Equal(TWOM_Matrix4 a, TWOM_Matrix4 b)
{
    int i;

    for (i = 0; i < 16; ++i)
    {
        if (a.m[i] != b.m[i])
            return 0;
    }

    return 1;
}