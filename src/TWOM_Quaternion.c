
#include <TWOM/TWOM.h>
#include <math.h>

#define TWOM_QUATERNION_EPSILON 0.000001f

TWOM_Quaternion TWOM_Quaternion_Identity(void)
{
    return TWOM_QuaternionMake(0.0f, 0.0f, 0.0f, 1.0f);
}

TWOM_Quaternion TWOM_QuaternionMake(float x, float y, float z, float w)
{
    TWOM_Quaternion q;

    q.x = x;
    q.y = y;
    q.z = z;
    q.w = w;

    return q;
}

TWOM_Quaternion TWOM_QuaternionZero(void)
{
    return TWOM_QuaternionMake(0.0f, 0.0f, 0.0f, 0.0f);
}

TWOM_Quaternion TWOM_QuaternionOne(void)
{
    return TWOM_QuaternionMake(1.0f, 1.0f, 1.0f, 1.0f);
}

TWOM_Quaternion TWOM_QuaternionAdd(
    TWOM_Quaternion a,
    TWOM_Quaternion b)
{
    return TWOM_QuaternionMake(
        a.x + b.x,
        a.y + b.y,
        a.z + b.z,
        a.w + b.w
    );
}

TWOM_Quaternion TWOM_QuaternionSub(
    TWOM_Quaternion a,
    TWOM_Quaternion b)
{
    return TWOM_QuaternionMake(
        a.x - b.x,
        a.y - b.y,
        a.z - b.z,
        a.w - b.w
    );
}

/* Hamilton product */
TWOM_Quaternion TWOM_QuaternionMul(
    TWOM_Quaternion a,
    TWOM_Quaternion b)
{
    TWOM_Quaternion q;

    q.x = a.w * b.x + a.x * b.w
        + a.y * b.z - a.z * b.y;

    q.y = a.w * b.y - a.x * b.z
        + a.y * b.w + a.z * b.x;

    q.z = a.w * b.z + a.x * b.y
        - a.y * b.x + a.z * b.w;

    q.w = a.w * b.w - a.x * b.x
        - a.y * b.y - a.z * b.z;

    return q;
}

TWOM_Quaternion TWOM_QuaternionScale(
    TWOM_Quaternion q,
    float s)
{
    return TWOM_QuaternionMake(
        q.x * s,
        q.y * s,
        q.z * s,
        q.w * s
    );
}

float TWOM_QuaternionLength(TWOM_Quaternion q)
{
    return (float)sqrt(
        (double)(
            q.x * q.x +
            q.y * q.y +
            q.z * q.z +
            q.w * q.w
        )
    );
}

TWOM_Quaternion TWOM_QuaternionNormalize(TWOM_Quaternion q)
{
    float length;

    length = TWOM_QuaternionLength(q);

    if (length <= TWOM_QUATERNION_EPSILON)
        return TWOM_Quaternion_Identity();

    return TWOM_QuaternionScale(q, 1.0f / length);
}

TWOM_Quaternion TWOM_QuaternionConjugate(TWOM_Quaternion q)
{
    return TWOM_QuaternionMake(
        -q.x,
        -q.y,
        -q.z,
        q.w
    );
}

TWOM_Quaternion TWOM_QuaternionInverse(TWOM_Quaternion q)
{
    float lengthSquared;

    lengthSquared =
        q.x * q.x +
        q.y * q.y +
        q.z * q.z +
        q.w * q.w;

    if (lengthSquared <= TWOM_QUATERNION_EPSILON)
        return TWOM_Quaternion_Identity();

    return TWOM_QuaternionScale(
        TWOM_QuaternionConjugate(q),
        1.0f / lengthSquared
    );
}

/*
    Rotate a Vector3 using a quaternion.

    The quaternion is normalized before rotation,
    so this function also handles non-unit quaternions.
*/
TWOM_Vector3 TWOM_QuaternionRotateVector3(
    TWOM_Quaternion q,
    TWOM_Vector3 v)
{
    TWOM_Quaternion vectorQuaternion;
    TWOM_Quaternion result;
    TWOM_Quaternion conjugate;

    q = TWOM_QuaternionNormalize(q);

    vectorQuaternion = TWOM_QuaternionMake(
        v.x,
        v.y,
        v.z,
        0.0f
    );

    conjugate = TWOM_QuaternionConjugate(q);

    result = TWOM_QuaternionMul(
        TWOM_QuaternionMul(q, vectorQuaternion),
        conjugate
    );

    v.x = result.x;
    v.y = result.y;
    v.z = result.z;

    return v;
}

/*
    Normalized linear interpolation (NLERP).

    This interpolates component-wise and normalizes
    the resulting quaternion.
*/
TWOM_Quaternion TWOM_QuaternionLerp(
    TWOM_Quaternion a,
    TWOM_Quaternion b,
    float t)
{
    TWOM_Quaternion result;

    result = TWOM_QuaternionMake(
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t,
        a.w + (b.w - a.w) * t
    );

    return TWOM_QuaternionNormalize(result);
}

/*
    Spherical linear interpolation (SLERP).

    Uses the shortest rotational path.
*/
TWOM_Quaternion TWOM_QuaternionSlerp(
    TWOM_Quaternion a,
    TWOM_Quaternion b,
    float t)
{
    float dot;
    float theta;
    float sinTheta;
    float weightA;
    float weightB;
    TWOM_Quaternion result;

    a = TWOM_QuaternionNormalize(a);
    b = TWOM_QuaternionNormalize(b);

    dot = a.x * b.x +
          a.y * b.y +
          a.z * b.z +
          a.w * b.w;

    /* Use the shortest path. */
    if (dot < 0.0f)
    {
        b = TWOM_QuaternionScale(b, -1.0f);
        dot = -dot;
    }

    /* Clamp dot to prevent numerical errors. */
    if (dot > 1.0f)
        dot = 1.0f;

    /*
        When the quaternions are nearly identical,
        NLERP avoids instability and unnecessary trig.
    */
    if (dot > 0.9995f)
        return TWOM_QuaternionLerp(a, b, t);

    theta = (float)acos((double)dot);
    sinTheta = (float)sin((double)theta);

    if (fabs((double)sinTheta) <= TWOM_QUATERNION_EPSILON)
        return TWOM_QuaternionLerp(a, b, t);

    weightA = (float)sin((double)((1.0f - t) * theta))
        / sinTheta;

    weightB = (float)sin((double)(t * theta))
        / sinTheta;

    result = TWOM_QuaternionMake(
        a.x * weightA + b.x * weightB,
        a.y * weightA + b.y * weightB,
        a.z * weightA + b.z * weightB,
        a.w * weightA + b.w * weightB
    );

    return TWOM_QuaternionNormalize(result);
}
