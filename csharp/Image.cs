namespace Motion;

public class Image : BaseElement
{
    public SourceFile Source { get; set; }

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

    public override string Describe()
    {
        string sourceText = Source is not null ? Source.Path : "<нет>";
        return $"{base.Describe()}, тип=Изображение, источник={sourceText}";
    }

    public override BaseElement Clone()
    {
        return new Image(this);
    }
}
