#include <TWOM/TWOM_Vector3.h>
#include <math.h>

/* Construction */

TWOM_Vector3 TWOM_Vector3Make(float x, float y, float z)
{
    TWOM_Vector3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

TWOM_Vector3 TWOM_Vector3Zero(void)
{
    return TWOM_Vector3Make(0.0f, 0.0f, 0.0f);
}

TWOM_Vector3 TWOM_Vector3One(void)
{
    return TWOM_Vector3Make(1.0f, 1.0f, 1.0f);
}

/* Arithmetic */

TWOM_Vector3 TWOM_Vector3Add(TWOM_Vector3 a, TWOM_Vector3 b)
{
    return TWOM_Vector3Make(a.x + b.x, a.y + b.y, a.z + b.z);
}

TWOM_Vector3 TWOM_Vector3Sub(TWOM_Vector3 a, TWOM_Vector3 b)
{
    return TWOM_Vector3Make(a.x - b.x, a.y - b.y, a.z - b.z);
}

TWOM_Vector3 TWOM_Vector3Mul(TWOM_Vector3 a, TWOM_Vector3 b)
{
    return TWOM_Vector3Make(a.x * b.x, a.y * b.y, a.z * b.z);
}

TWOM_Vector3 TWOM_Vector3Div(TWOM_Vector3 a, TWOM_Vector3 b)
{
    if (b.x == 0.0f || b.y == 0.0f || b.z == 0.0f)
        return TWOM_Vector3Zero();

    return TWOM_Vector3Make(a.x / b.x, a.y / b.y, a.z / b.z);
}

TWOM_Vector3 TWOM_Vector3Scale(TWOM_Vector3 v, float scalar)
{
    return TWOM_Vector3Make(v.x * scalar, v.y * scalar, v.z * scalar);
}

TWOM_Vector3 TWOM_Vector3Negate(TWOM_Vector3 v)
{
    return TWOM_Vector3Make(-v.x, -v.y, -v.z);
}

/* Magnitude */

float TWOM_Vector3LengthSqr(TWOM_Vector3 v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

float TWOM_Vector3Length(TWOM_Vector3 v)
{
    return (float)sqrt((double)TWOM_Vector3LengthSqr(v));
}

TWOM_Vector3 TWOM_Vector3Normalize(TWOM_Vector3 v)
{
    float length;

    length = TWOM_Vector3Length(v);

    if (length == 0.0f)
        return TWOM_Vector3Zero();

    return TWOM_Vector3Scale(v, 1.0f / length);
}

/* Geometry */

float TWOM_Vector3Dot(TWOM_Vector3 a, TWOM_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

TWOM_Vector3 TWOM_Vector3Cross(TWOM_Vector3 a, TWOM_Vector3 b)
{
    return TWOM_Vector3Make(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

float TWOM_Vector3DistanceSqr(TWOM_Vector3 a, TWOM_Vector3 b)
{
    return TWOM_Vector3LengthSqr(TWOM_Vector3Sub(a, b));
}

float TWOM_Vector3Distance(TWOM_Vector3 a, TWOM_Vector3 b)
{
    return (float)sqrt((double)TWOM_Vector3DistanceSqr(a, b));
}

TWOM_Vector3 TWOM_Vector3Reflect(TWOM_Vector3 v, TWOM_Vector3 normal)
{
    TWOM_Vector3 n;
    float dot;

    n = TWOM_Vector3Normalize(normal);
    dot = TWOM_Vector3Dot(v, n);

    return TWOM_Vector3Sub(v, TWOM_Vector3Scale(n, 2.0f * dot));
}

TWOM_Vector3 TWOM_Vector3Project(TWOM_Vector3 v, TWOM_Vector3 onto)
{
    float denominator;

    denominator = TWOM_Vector3LengthSqr(onto);

    if (denominator == 0.0f)
        return TWOM_Vector3Zero();

    return TWOM_Vector3Scale(
        onto,
        TWOM_Vector3Dot(v, onto) / denominator
    );
}

/* Interpolation */

TWOM_Vector3 TWOM_Vector3Lerp(TWOM_Vector3 a, TWOM_Vector3 b, float t)
{
    return TWOM_Vector3Make(
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t
    );
}

TWOM_Vector3 TWOM_Vector3MoveTowards(
    TWOM_Vector3 current,
    TWOM_Vector3 target,
    float maxDistance)
{
    TWOM_Vector3 delta;
    float distance;

    delta = TWOM_Vector3Sub(target, current);
    distance = TWOM_Vector3Length(delta);

    if (distance == 0.0f || distance <= maxDistance)
        return target;

    if (maxDistance < 0.0f)
        maxDistance = 0.0f;

    return TWOM_Vector3Add(
        current,
        TWOM_Vector3Scale(delta, maxDistance / distance)
    );
}

/* Utility */

TWOM_Vector3 TWOM_Vector3ClampMagnitude(TWOM_Vector3 v, float maxLength)
{
    float length;

    if (maxLength < 0.0f)
        maxLength = 0.0f;

    length = TWOM_Vector3Length(v);

    if (length <= maxLength || length == 0.0f)
        return v;

    return TWOM_Vector3Scale(v, maxLength / length);
}

int TWOM_Vector3Equal(TWOM_Vector3 a, TWOM_Vector3 b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

float TWOM_Vector3Angle(TWOM_Vector3 a, TWOM_Vector3 b)
{
    float denominator;
    float cosine;

    denominator = TWOM_Vector3Length(a) * TWOM_Vector3Length(b);

    if (denominator == 0.0f)
        return 0.0f;

    cosine = TWOM_Vector3Dot(a, b) / denominator;

    if (cosine > 1.0f)
        cosine = 1.0f;

    if (cosine < -1.0f)
        cosine = -1.0f;

    return (float)acos((double)cosine);
}