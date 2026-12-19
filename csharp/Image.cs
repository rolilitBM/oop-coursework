namespace Motion;

public class Image : BaseElement, IScalable
{
    public SourceFile? Source { get; set; }
    public double ScaleFactor { get; private set; } = 1.0;

    public override bool IsReady
    {
        get { return Source is not null && Source.IsAvailable; }
    }

    public Image()
        : this(DefaultName, null, 0.0, 0.0)
    {
    }

    public Image(string name, SourceFile? source, double x = 0.0, double y = 0.0)
        : base(name, x, y)
    {
        Source = source;
    }

    public Image(Image other)
        : base(other)
    {
        Source = other.Source is not null ? new SourceFile(other.Source) : null;
        ScaleFactor = other.ScaleFactor;
    }

    public Image ShallowCopy()
    {
        return (Image)MemberwiseClone();
    }

    public Image DeepCopy()
    {
        return new Image(this);
    }

    public void RenameSource(string newPath)
    {
        if (Source is not null)
        {
            Source.UpdatePath(newPath);
        }
    }

    public void Scale(double factor)
    {
        if (factor <= 0.0)
        {
            throw new InvalidScaleException(factor);
        }

        ScaleFactor *= factor;
    }

    public new string GetKind()
    {
        return "изображение";
    }

    public override string Describe()
    {
        string sourceText = Source is not null ? Source.Path : "<нет>";
        return $"{base.Describe()}, тип=Изображение, масштаб={ScaleFactor:F2}, источник={sourceText}";
    }

    public override BaseElement Clone()
    {
        return new Image(this);
    }
}
