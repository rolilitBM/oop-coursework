namespace Motion;

public class Keyframe
{
    public string Name { get; }
    public Duration Duration { get; }
    public double Opacity { get; }
    public bool Rendered { get; }

    public Keyframe(string name, Duration duration, double opacity, bool rendered)
    {
        Name = name;
        Duration = duration;
        Opacity = opacity;
        Rendered = rendered;
    }
}

public abstract record AnimationAction;
public record FadeAction(double TargetOpacity, Duration Duration) : AnimationAction;
public record MoveAction(double Dx, double Dy, Duration Duration) : AnimationAction;
public record WaitAction(Duration Duration) : AnimationAction;

public class EasingRunner
{
    public Func<double, double> Curve { get; set; }

    public EasingRunner(Func<double, double> curve)
    {
        Curve = curve;
    }

    public double Run(double t)
    {
        return Curve(t);
    }
}

public static class AnimationUtils
{
    public static Duration TotalDuration(ReadOnlySpan<Duration> items)
    {
        var sum = new Duration(0, 0);
        foreach (Duration d in items)
        {
            sum += d;
        }
        return sum;
    }

    public static void PrintAll<T>(IEnumerable<T> items)
    {
        foreach (T item in items)
        {
            Console.Write($"{item}; ");
        }
        Console.WriteLine();
    }
}
