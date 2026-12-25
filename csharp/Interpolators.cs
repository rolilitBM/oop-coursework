using static System.Math;

namespace Motion;

public sealed class LinearInterpolator : IInterpolator
{
    public string Name
    {
        get { return "Linear"; }
    }

    public double Evaluate(double t)
    {
        return Clamp(t, 0.0, 1.0);
    }
}

public sealed class EaseInOutInterpolator : IInterpolator
{
    public string Name
    {
        get { return "EaseInOut"; }
    }

    public double Evaluate(double t)
    {
        double u = Clamp(t, 0.0, 1.0);
        if (u < 0.5)
        {
            return 2.0 * u * u;
        }

        double v = -2.0 * u + 2.0;
        return 1.0 - (v * v) / 2.0;
    }
}
