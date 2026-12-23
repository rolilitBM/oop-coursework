using System.Numerics;

namespace Motion;

public static class MathUtils
{
    public static double Lerp<T>(T from, T to, double t) where T : INumber<T>
    {
        double a = double.CreateChecked(from);
        double b = double.CreateChecked(to);
        return a + (b - a) * t;
    }
}
