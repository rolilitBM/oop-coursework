namespace Motion;

public sealed class GuideLine : BaseElement
{
    public bool IsHorizontal { get; }

    public override bool IsReady
    {
        get { return true; }
    }

    public GuideLine(string name, bool isHorizontal, double position)
        : base(name, isHorizontal ? 0.0 : position, isHorizontal ? position : 0.0)
    {
        IsHorizontal = isHorizontal;
    }

    public GuideLine(GuideLine other)
        : base(other)
    {
        IsHorizontal = other.IsHorizontal;
    }

    public new string GetKind()
    {
        return "направляющая";
    }

    public override string Describe()
    {
        string orientation = IsHorizontal ? "горизонтальная" : "вертикальная";
        return $"Направляющая {FormatHeader()} [{orientation}]";
    }

    public override BaseElement Clone()
    {
        return new GuideLine(this);
    }
}
