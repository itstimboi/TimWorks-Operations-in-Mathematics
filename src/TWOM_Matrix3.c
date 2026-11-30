#include <TWOM/TWOM_Matrix3.h>
#include <math.h>

/* Construction */

TWOM_Matrix3 TWOM_Matrix3Zero(void)
{
    TWOM_Matrix3 m;
    int i;

    for (i = 0; i < 9; ++i)
        m.m[i] = 0.0f;

    return m;
}

TWOM_Matrix3 TWOM_Matrix3Identity(void)
{
    TWOM_Matrix3 m;

    m = TWOM_Matrix3Zero();

    m.m[0] = 1.0f;
    m.m[4] = 1.0f;
    m.m[8] = 1.0f;

    return m;
}

TWOM_Matrix3 TWOM_Matrix3Make(const float values[9])
{
    TWOM_Matrix3 m;
    int i;

    if (values == NULL)
        return TWOM_Matrix3Zero();

    for (i = 0; i < 9; ++i)
        m.m[i] = values[i];

    return m;
}

/* Transform matrices */

TWOM_Matrix3 TWOM_Matrix3Translation(float x, float y)
{
    TWOM_Matrix3 m;

    m = TWOM_Matrix3Identity();

    m.m[2] = x;
    m.m[5] = y;

    return m;
}

TWOM_Matrix3 TWOM_Matrix3Scale(float x, float y)
{
    TWOM_Matrix3 m;

    m = TWOM_Matrix3Identity();

    m.m[0] = x;
    m.m[4] = y;

    return m;
}

TWOM_Matrix3 TWOM_Matrix3Rotation(float radians)
{
    TWOM_Matrix3 m;
    float c;
    float s;

    c = (float)cos((double)radians);
    s = (float)sin((double)radians);

    m = TWOM_Matrix3Identity();

    m.m[0] = c;
    m.m[1] = -s;

    m.m[3] = s;
    m.m[4] = c;

    return m;
}

/* Arithmetic */

TWOM_Matrix3 TWOM_Matrix3Add(TWOM_Matrix3 a, TWOM_Matrix3 b)
{
    TWOM_Matrix3 m;
    int i;

    for (i = 0; i < 9; ++i)
        m.m[i] = a.m[i] + b.m[i];

    return m;
}

TWOM_Matrix3 TWOM_Matrix3Sub(TWOM_Matrix3 a, TWOM_Matrix3 b)
{
    TWOM_Matrix3 m;
    int i;

    for (i = 0; i < 9; ++i)
        m.m[i] = a.m[i] - b.m[i];

    return m;
}

TWOM_Matrix3 TWOM_Matrix3Mul(TWOM_Matrix3 a, TWOM_Matrix3 b)
{
    TWOM_Matrix3 m;
    int row;
    int col;
    int k;

    m = TWOM_Matrix3Zero();

    for (row = 0; row < 3; ++row)
    {
        for (col = 0; col < 3; ++col)
        {
            for (k = 0; k < 3; ++k)
            {
                m.m[row * 3 + col] +=
                    a.m[row * 3 + k] * b.m[k * 3 + col];
            }
        }
    }

    return m;
}

TWOM_Matrix3 TWOM_Matrix3ScaleScalar(TWOM_Matrix3 m, float scalar)
{
    int i;

    for (i = 0; i < 9; ++i)
        m.m[i] *= scalar;

    return m;
}

/* Operations */

TWOM_Matrix3 TWOM_Matrix3Transpose(TWOM_Matrix3 m)
{
    TWOM_Matrix3 result;
    int row;
    int col;

    for (row = 0; row < 3; ++row)
    {
        for (col = 0; col < 3; ++col)
        {
            result.m[row * 3 + col] = m.m[col * 3 + row];
        }
    }

    return result;
}

float TWOM_Matrix3Determinant(TWOM_Matrix3 m)
{
    return
        m.m[0] * (m.m[4] * m.m[8] - m.m[5] * m.m[7]) -
        m.m[1] * (m.m[3] * m.m[8] - m.m[5] * m.m[6]) +
        m.m[2] * (m.m[3] * m.m[7] - m.m[4] * m.m[6]);
}

int TWOM_Matrix3Inverse(TWOM_Matrix3 m, TWOM_Matrix3* out)
{
    float determinant;
    float inv;

    if (out == NULL)
        return 0;

    determinant = TWOM_Matrix3Determinant(m);

    if (determinant == 0.0f)
        return 0;

    inv = 1.0f / determinant;

    out->m[0] = (m.m[4] * m.m[8] - m.m[5] * m.m[7]) * inv;
    out->m[1] = (m.m[2] * m.m[7] - m.m[1] * m.m[8]) * inv;
    out->m[2] = (m.m[1] * m.m[5] - m.m[2] * m.m[4]) * inv;

    out->m[3] = (m.m[5] * m.m[6] - m.m[3] * m.m[8]) * inv;
    out->m[4] = (m.m[0] * m.m[8] - m.m[2] * m.m[6]) * inv;
    out->m[5] = (m.m[2] * m.m[3] - m.m[0] * m.m[5]) * inv;

    out->m[6] = (m.m[3] * m.m[7] - m.m[4] * m.m[6]) * inv;
    out->m[7] = (m.m[1] * m.m[6] - m.m[0] * m.m[7]) * inv;
    out->m[8] = (m.m[0] * m.m[4] - m.m[1] * m.m[3]) * inv;

    return 1;
}

/* Transformation */

TWOM_Vector2 TWOM_Matrix3TransformPoint(
    TWOM_Matrix3 m,
    TWOM_Vector2 point)
{
    float x;
    float y;
    float w;

    x = m.m[0] * point.x + m.m[1] * point.y + m.m[2];
    y = m.m[3] * point.x + m.m[4] * point.y + m.m[5];
    w = m.m[6] * point.x + m.m[7] * point.y + m.m[8];

    if (w != 0.0f)
    {
        x /= w;
        y /= w;
    }

    return TWOM_Vector2Make(x, y);
}

TWOM_Vector2 TWOM_Matrix3TransformVector(
    TWOM_Matrix3 m,
    TWOM_Vector2 vector)
{
    return TWOM_Vector2Make(
        m.m[0] * vector.x + m.m[1] * vector.y,
        m.m[3] * vector.x + m.m[4] * vector.y
    );
}

/* Utility */

int TWOM_Matrix3Equal(TWOM_Matrix3 a, TWOM_Matrix3 b)
{
    int i;

    for (i = 0; i < 9; ++i)
    {
        if (a.m[i] != b.m[i])
            return 0;
    }

    return 1;
}