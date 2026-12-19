namespace Motion;

public interface IInterpolator
{
    double Evaluate(double t);
    string Name { get; }
}
