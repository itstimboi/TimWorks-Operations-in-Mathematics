#include <TWOM/TWOM.h>
#include <math.h>

TWOM_Vector4 TWOM_Vector4Make(float x, float y, float z, float w)
{
    TWOM_Vector4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

TWOM_Vector4 TWOM_Vector4Zero(void)
{
    return TWOM_Vector4Make(0.0f, 0.0f, 0.0f, 0.0f);
}

TWOM_Vector4 TWOM_Vector4One(void)
{
    return TWOM_Vector4Make(1.0f, 1.0f, 1.0f, 1.0f);
}

TWOM_Vector4 TWOM_Vector4Add(TWOM_Vector4 a, TWOM_Vector4 b)
{
    return TWOM_Vector4Make(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
}

TWOM_Vector4 TWOM_Vector4Sub(TWOM_Vector4 a, TWOM_Vector4 b)
{
    return TWOM_Vector4Make(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w);
}

TWOM_Vector4 TWOM_Vector4Mul(TWOM_Vector4 a, TWOM_Vector4 b)
{
    return TWOM_Vector4Make(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w);
}

TWOM_Vector4 TWOM_Vector4Div(TWOM_Vector4 a, TWOM_Vector4 b)
{
    if (b.x == 0.0f || b.y == 0.0f || b.z == 0.0f)
        return TWOM_Vector4Zero();

    return TWOM_Vector4Make(a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w);
}

TWOM_Vector4 TWOM_Vector4Scale(TWOM_Vector4 v, float scalar)
{
    return TWOM_Vector4Make(v.x * scalar, v.y * scalar, v.z * scalar, v.w * scalar);
}

TWOM_Vector4 TWOM_Vector4Negate(TWOM_Vector4 v)
{
    return TWOM_Vector4Make(-v.x, -v.y, -v.z, -v.w);
}

float TWOM_Vector4LengthSqr(TWOM_Vector4 v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w;
}

float TWOM_Vector4Dot(TWOM_Vector4 a, TWOM_Vector4 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

float TWOM_Vector4Length(TWOM_Vector4 a)
{
    return TWOM_Sqrtf(TWOM_Vector4LengthSqr(a));
}

float TWOM_Vector4DistanceSqr(TWOM_Vector4 a, TWOM_Vector4 b)
{
    return TWOM_Vector4LengthSqr(TWOM_Vector4Sub(a, b));
}

float TWOM_Vector4Distance(TWOM_Vector4 a, TWOM_Vector4 b)
{
    return TWOM_Sqrtf(TWOM_Vector4DistanceSqr(a, b));
}

TWOM_Vector4 TWOM_Vector4Normalize(TWOM_Vector4 a)
{
    float length;

    length = TWOM_Vector4Length(a);

    if (length == 0.0f)
        return TWOM_Vector4Zero();

    return TWOM_Vector4Scale(a, 1.0f / length);
}

TWOM_Vector4 TWOM_Vector4Lerp(TWOM_Vector4 a, TWOM_Vector4 b, float t)
{
    return TWOM_Vector4Make(
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t,
        a.w + (b.w - a.w) * t
    );
}

TWOM_Vector4 TWOM_Vector4Cross(TWOM_Vector4 a, TWOM_Vector4 b)
{
    return TWOM_Vector4Make(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x,
        a.w * b.w
    );
}

TWOM_Vector4 TWOM_Vector4Reflect(TWOM_Vector4 v, TWOM_Vector4 normal)
{
    TWOM_Vector4 n;
    float dot;

    n = TWOM_Vector4Normalize(normal);
    dot = TWOM_Vector4Dot(v, n);

    return TWOM_Vector4Sub(v, TWOM_Vector4Scale(n, 2.0f * dot));
}

TWOM_Vector4 TWOM_Vector4Project(TWOM_Vector4 v, TWOM_Vector4 onto)
{
    float denominator;

    denominator = TWOM_Vector4LengthSqr(onto);

    if (denominator == 0.0f)
        return TWOM_Vector4Zero();

    return TWOM_Vector4Scale(
        onto,
        TWOM_Vector4Dot(v, onto) / denominator
    );
}

TWOM_Vector4 TWOM_Vector4RotateTowards(
    TWOM_Vector4 current,
    TWOM_Vector4 target,
    float maxRadiansDelta
)
{
    TWOM_Vector4 result;
    /* TWOM_Vector4 direction; */
    float currentLength;
    float targetLength;
    float angle;
    float t;

    currentLength = TWOM_Vector4Length(current);
    targetLength = TWOM_Vector4Length(target);

    if (currentLength == 0.0f || targetLength == 0.0f)
        return target;

    current = TWOM_Vector4Normalize(current);
    target = TWOM_Vector4Normalize(target);

    angle = TWOM_Vector4Angle(current, target);

    if (angle == 0.0f)
        return target;

    if (maxRadiansDelta < 0.0f)
        maxRadiansDelta = 0.0f;

    if (maxRadiansDelta >= angle)
        return TWOM_Vector4Scale(target, targetLength);

    t = maxRadiansDelta / angle;

    result = TWOM_Vector4Lerp(current, target, t);

    result = TWOM_Vector4Normalize(result);

    return TWOM_Vector4Scale(result, currentLength);
}

TWOM_Vector4 TWOM_Vector4ClampMagnitude(TWOM_Vector4 v, float maxLength)
{
    float length;

    if (maxLength < 0.0f)
        maxLength = 0.0f;

    length = TWOM_Vector4Length(v);

    if (length <= maxLength || length == 0.0f)
        return v;

    return TWOM_Vector4Scale(v, maxLength / length);
}


int TWOM_Vector4Equal(TWOM_Vector4 a, TWOM_Vector4 b)
{
    return a.x == b.x &&
           a.y == b.y &&
           a.z == b.z &&
           a.w == b.w;
}


float TWOM_Vector4Angle(TWOM_Vector4 a, TWOM_Vector4 b)
{
    float denominator;
    float cosine;

    denominator = TWOM_Vector4Length(a) * TWOM_Vector4Length(b);

    if (denominator == 0.0f)
        return 0.0f;

    cosine = TWOM_Vector4Dot(a, b) / denominator;

    if (cosine > 1.0f)
        cosine = 1.0f;

    if (cosine < -1.0f)
        cosine = -1.0f;

    return (float)acos((double)cosine);
}