namespace Motion;

public interface IScalable
{
    void Scale(double factor);
    double ScaleFactor { get; }
}
