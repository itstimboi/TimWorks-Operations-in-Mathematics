#include <TWOM/TWOM_GeneralMath.h>

#include <math.h>
#include <limits.h>

/* ---------------------------------------------------------
   Min / Max
   --------------------------------------------------------- */

int TWOM_Mini(int a, int b)
{
    return (a < b) ? a : b;
}

float TWOM_Minf(float a, float b)
{
    return (a < b) ? a : b;
}

double TWOM_Mind(double a, double b)
{
    return (a < b) ? a : b;
}

int TWOM_Maxi(int a, int b)
{
    return (a > b) ? a : b;
}

float TWOM_Maxf(float a, float b)
{
    return (a > b) ? a : b;
}

double TWOM_Maxd(double a, double b)
{
    return (a > b) ? a : b;
}

/* ---------------------------------------------------------
   Absolute value
   --------------------------------------------------------- */

int TWOM_Absi(int a)
{
    /*
       INT_MIN cannot be represented as a positive int.
       Return INT_MIN unchanged in that special case.
    */
    if (a == INT_MIN)
        return INT_MIN;

    return (a < 0) ? -a : a;
}

float TWOM_Absf(float a)
{
    return (a < 0.0f) ? -a : a;
}

double TWOM_Absd(double a)
{
    return (a < 0.0) ? -a : a;
}

/* ---------------------------------------------------------
   Clamp
   --------------------------------------------------------- */

int TWOM_Clampi(int value, int min, int max)
{
    int temp;

    if (min > max)
    {
        temp = min;
        min = max;
        max = temp;
    }

    if (value < min)
        return min;

    if (value > max)
        return max;

    return value;
}

float TWOM_Clampf(float value, float min, float max)
{
    float temp;

    if (min > max)
    {
        temp = min;
        min = max;
        max = temp;
    }

    if (value < min)
        return min;

    if (value > max)
        return max;

    return value;
}

double TWOM_Clampd(double value, double min, double max)
{
    double temp;

    if (min > max)
    {
        temp = min;
        min = max;
        max = temp;
    }

    if (value < min)
        return min;

    if (value > max)
        return max;

    return value;
}

/* ---------------------------------------------------------
   Interpolation
   --------------------------------------------------------- */

float TWOM_Lerpf(float a, float b, float t)
{
    return a + (b - a) * t;
}

double TWOM_Lerpd(double a, double b, double t)
{
    return a + (b - a) * t;
}

/* ---------------------------------------------------------
   Inverse interpolation
   --------------------------------------------------------- */

float TWOM_InvLerpf(float a, float b, float value)
{
    if (a == b)
        return 0.0f;

    return (value - a) / (b - a);
}

double TWOM_InvLerpd(double a, double b, double value)
{
    if (a == b)
        return 0.0;

    return (value - a) / (b - a);
}

/* ---------------------------------------------------------
   Remapping
   --------------------------------------------------------- */

float TWOM_Remapf(
    float value,
    float inMin,
    float inMax,
    float outMin,
    float outMax)
{
    float t;

    if (inMin == inMax)
        return outMin;

    t = (value - inMin) / (inMax - inMin);

    return outMin + (outMax - outMin) * t;
}

double TWOM_Remapd(
    double value,
    double inMin,
    double inMax,
    double outMin,
    double outMax)
{
    double t;

    if (inMin == inMax)
        return outMin;

    t = (value - inMin) / (inMax - inMin);

    return outMin + (outMax - outMin) * t;
}

/* ---------------------------------------------------------
   Rounding
   --------------------------------------------------------- */

float TWOM_Roundf(float value)
{
    if (value >= 0.0f)
        return (float)floor((double)value + 0.5);

    return (float)ceil((double)value - 0.5);
}

double TWOM_Roundd(double value)
{
    if (value >= 0.0)
        return floor(value + 0.5);

    return ceil(value - 0.5);
}

int TWOM_Roundi(float value)
{
    double rounded;

    rounded = TWOM_Roundd((double)value);

    if (rounded >= (double)INT_MAX)
        return INT_MAX;

    if (rounded <= (double)INT_MIN)
        return INT_MIN;

    return (int)rounded;
}

/* ---------------------------------------------------------
   Sign
   --------------------------------------------------------- */

int TWOM_Signi(int value)
{
    if (value > 0)
        return 1;

    if (value < 0)
        return -1;

    return 0;
}

int TWOM_Signf(float value)
{
    if (value > 0.0f)
        return 1;

    if (value < 0.0f)
        return -1;

    return 0;
}

int TWOM_Signd(double value)
{
    if (value > 0.0)
        return 1;

    if (value < 0.0)
        return -1;

    return 0;
}

/* ---------------------------------------------------------
   Modulo
   --------------------------------------------------------- */

int TWOM_Modi(int a, int b)
{
    if (b == 0)
        return 0;

    if (a == INT_MIN && b == -1)
        return 0;

    return a % b;
}

float TWOM_Modf(float a, float b)
{
    if (b == 0.0f)
        return 0.0f;

    return (float)fmod((double)a, (double)b);
}

double TWOM_Modd(double a, double b)
{
    if (b == 0.0)
        return 0.0;

    return fmod(a, b);
}

/* ---------------------------------------------------------
   Degree / Radian conversion
   --------------------------------------------------------- */

float TWOM_DegToRadf(float degrees)
{
    return degrees * (3.14159265358979323846f / 180.0f);
}

double TWOM_DegToRadd(double degrees)
{
    return degrees * (3.14159265358979323846 / 180.0);
}

float TWOM_RadToDegf(float radians)
{
    return radians * (180.0f / 3.14159265358979323846f);
}

double TWOM_RadToDegd(double radians)
{
    return radians * (180.0 / 3.14159265358979323846);
}

/* ---------------------------------------------------------
   Square root
   --------------------------------------------------------- */

int TWOM_Sqrti(int value)
{
    if (value <= 0)
        return 0;

    return (int)sqrt((double)value);
}

float TWOM_Sqrtf(float value)
{
    return (float)sqrt((double)value);
}

double TWOM_Sqrtd(double value)
{
    return sqrt(value);
}

/* ---------------------------------------------------------
   Power
   --------------------------------------------------------- */

float TWOM_Powf(float base, float exponent)
{
    return (float)pow((double)base, (double)exponent);
}

double TWOM_Powd(double base, double exponent)
{
    return pow(base, exponent);
}

/* ---------------------------------------------------------
   Approach
   --------------------------------------------------------- */

float TWOM_Approachf(float current, float target, float amount)
{
    if (amount < 0.0f)
        amount = 0.0f;

    if (current < target)
    {
        current += amount;

        if (current > target)
            current = target;
    }
    else if (current > target)
    {
        current -= amount;

        if (current < target)
            current = target;
    }

    return current;
}

double TWOM_Approachd(double current, double target, double amount)
{
    if (amount < 0.0)
        amount = 0.0;

    if (current < target)
    {
        current += amount;

        if (current > target)
            current = target;
    }
    else if (current > target)
    {
        current -= amount;

        if (current < target)
            current = target;
    }

    return current;
}