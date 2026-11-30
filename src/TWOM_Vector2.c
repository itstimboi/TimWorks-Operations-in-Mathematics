#include <TWOM/TWOM_Vector2.h>
#include <math.h>

/* Construction */

TWOM_Vector2 TWOM_Vector2Make(float x, float y)
{
    TWOM_Vector2 v;
    v.x = x;
    v.y = y;
    return v;
}

TWOM_Vector2 TWOM_Vector2Zero(void)
{
    return TWOM_Vector2Make(0.0f, 0.0f);
}

TWOM_Vector2 TWOM_Vector2One(void)
{
    return TWOM_Vector2Make(1.0f, 1.0f);
}

/* Arithmetic */

TWOM_Vector2 TWOM_Vector2Add(TWOM_Vector2 a, TWOM_Vector2 b)
{
    return TWOM_Vector2Make(a.x + b.x, a.y + b.y);
}

TWOM_Vector2 TWOM_Vector2Sub(TWOM_Vector2 a, TWOM_Vector2 b)
{
    return TWOM_Vector2Make(a.x - b.x, a.y - b.y);
}

TWOM_Vector2 TWOM_Vector2Mul(TWOM_Vector2 a, TWOM_Vector2 b)
{
    return TWOM_Vector2Make(a.x * b.x, a.y * b.y);
}

TWOM_Vector2 TWOM_Vector2Div(TWOM_Vector2 a, TWOM_Vector2 b)
{
    if (b.x == 0.0f || b.y == 0.0f)
        return TWOM_Vector2Zero();

    return TWOM_Vector2Make(a.x / b.x, a.y / b.y);
}

TWOM_Vector2 TWOM_Vector2Scale(TWOM_Vector2 v, float scalar)
{
    return TWOM_Vector2Make(v.x * scalar, v.y * scalar);
}

TWOM_Vector2 TWOM_Vector2Negate(TWOM_Vector2 v)
{
    return TWOM_Vector2Make(-v.x, -v.y);
}

/* Magnitude */

float TWOM_Vector2LengthSqr(TWOM_Vector2 v)
{
    return v.x * v.x + v.y * v.y;
}

float TWOM_Vector2Length(TWOM_Vector2 v)
{
    return (float)sqrt((double)TWOM_Vector2LengthSqr(v));
}

TWOM_Vector2 TWOM_Vector2Normalize(TWOM_Vector2 v)
{
    float length;

    length = TWOM_Vector2Length(v);

    if (length == 0.0f)
        return TWOM_Vector2Zero();

    return TWOM_Vector2Scale(v, 1.0f / length);
}

/* Geometry */

float TWOM_Vector2Dot(TWOM_Vector2 a, TWOM_Vector2 b)
{
    return a.x * b.x + a.y * b.y;
}

float TWOM_Vector2DistanceSqr(TWOM_Vector2 a, TWOM_Vector2 b)
{
    TWOM_Vector2 delta;

    delta = TWOM_Vector2Sub(a, b);

    return TWOM_Vector2LengthSqr(delta);
}

float TWOM_Vector2Distance(TWOM_Vector2 a, TWOM_Vector2 b)
{
    return (float)sqrt((double)TWOM_Vector2DistanceSqr(a, b));
}

/* Scalar 2D cross product */

float TWOM_Vector2Cross(TWOM_Vector2 a, TWOM_Vector2 b)
{
    return a.x * b.y - a.y * b.x;
}

TWOM_Vector2 TWOM_Vector2Perpendicular(TWOM_Vector2 v)
{
    return TWOM_Vector2Make(-v.y, v.x);
}

TWOM_Vector2 TWOM_Vector2Reflect(TWOM_Vector2 v, TWOM_Vector2 normal)
{
    float dot;
    TWOM_Vector2 n;

    n = TWOM_Vector2Normalize(normal);
    dot = TWOM_Vector2Dot(v, n);

    return TWOM_Vector2Sub(v, TWOM_Vector2Scale(n, 2.0f * dot));
}

TWOM_Vector2 TWOM_Vector2Project(TWOM_Vector2 v, TWOM_Vector2 onto)
{
    float denominator;

    denominator = TWOM_Vector2LengthSqr(onto);

    if (denominator == 0.0f)
        return TWOM_Vector2Zero();

    return TWOM_Vector2Scale(
        onto,
        TWOM_Vector2Dot(v, onto) / denominator
    );
}

/* Interpolation */

TWOM_Vector2 TWOM_Vector2Lerp(TWOM_Vector2 a, TWOM_Vector2 b, float t)
{
    return TWOM_Vector2Make(
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t
    );
}

TWOM_Vector2 TWOM_Vector2MoveTowards(
    TWOM_Vector2 current,
    TWOM_Vector2 target,
    float maxDistance)
{
    TWOM_Vector2 delta;
    float distance;

    delta = TWOM_Vector2Sub(target, current);
    distance = TWOM_Vector2Length(delta);

    if (distance == 0.0f || distance <= maxDistance)
        return target;

    if (maxDistance < 0.0f)
        maxDistance = 0.0f;

    return TWOM_Vector2Add(
        current,
        TWOM_Vector2Scale(delta, maxDistance / distance)
    );
}

/* Utility */

TWOM_Vector2 TWOM_Vector2ClampMagnitude(TWOM_Vector2 v, float maxLength)
{
    float length;

    if (maxLength < 0.0f)
        maxLength = 0.0f;

    length = TWOM_Vector2Length(v);

    if (length <= maxLength || length == 0.0f)
        return v;

    return TWOM_Vector2Scale(v, maxLength / length);
}

int TWOM_Vector2Equal(TWOM_Vector2 a, TWOM_Vector2 b)
{
    return a.x == b.x && a.y == b.y;
}

float TWOM_Vector2Angle(TWOM_Vector2 a, TWOM_Vector2 b)
{
    float denominator;
    float cosine;

    denominator = TWOM_Vector2Length(a) * TWOM_Vector2Length(b);

    if (denominator == 0.0f)
        return 0.0f;

    cosine = TWOM_Vector2Dot(a, b) / denominator;

    if (cosine > 1.0f)
        cosine = 1.0f;

    if (cosine < -1.0f)
        cosine = -1.0f;

    return (float)acos((double)cosine);
}