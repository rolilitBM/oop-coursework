namespace Motion;

public readonly struct Duration : IEquatable<Duration>, IComparable<Duration>
{
    internal long Milliseconds { get; }

    public Duration(long seconds, int milliseconds = 0)
    {
        Milliseconds = seconds * 1000 + milliseconds;
    }

    private Duration(long totalMilliseconds)
    {
        Milliseconds = totalMilliseconds;
    }

    public static Duration operator +(Duration left, Duration right)
    {
        return new Duration(left.Milliseconds + right.Milliseconds);
    }

    public static Duration operator *(Duration d, int factor)
    {
        return new Duration(d.Milliseconds * factor);
    }

    public static Duration operator *(int factor, Duration d)
    {
        return new Duration(d.Milliseconds * factor);
    }

    public static bool operator ==(Duration left, Duration right)
    {
        return left.Milliseconds == right.Milliseconds;
    }

    public static bool operator !=(Duration left, Duration right)
    {
        return !(left == right);
    }

    public static bool operator <(Duration left, Duration right)
    {
        return left.Milliseconds < right.Milliseconds;
    }

    public static bool operator >(Duration left, Duration right)
    {
        return left.Milliseconds > right.Milliseconds;
    }

    public bool Equals(Duration other)
    {
        return this == other;
    }

    public override bool Equals(object? obj)
    {
        if (obj is Duration other)
        {
            return Equals(other);
        }

        return false;
    }

    public override int GetHashCode()
    {
        return Milliseconds.GetHashCode();
    }

    public int CompareTo(Duration other)
    {
        return Milliseconds.CompareTo(other.Milliseconds);
    }

    public override string ToString()
    {
        long absMs = Milliseconds < 0 ? -Milliseconds : Milliseconds;
        string sign = Milliseconds < 0 ? "-" : string.Empty;
        return $"{sign}{absMs / 1000}.{absMs % 1000:D3} с";
    }
}
