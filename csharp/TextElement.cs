namespace Motion;

public sealed class TextElement : BaseElement, IScalable
{
    public string Text { get; set; }
    public string Font { get; }
    public int FontSize { get; }
    public double ScaleFactor { get; private set; } = 1.0;

    public override bool IsReady
    {
        get { return !string.IsNullOrEmpty(Text) && FontSize > 0; }
    }

    public TextElement()
        : this(DefaultName, string.Empty, "Arial", 24, 0.0, 0.0)
    {
    }

    public TextElement(string name, string text, string font, int fontSize, double x = 0.0, double y = 0.0)
        : base(name, x, y)
    {
        Text = text;
        Font = font;
        FontSize = fontSize;
    }

    public TextElement(TextElement other)
        : base(other)
    {
        Text = other.Text;
        Font = other.Font;
        FontSize = other.FontSize;
        ScaleFactor = other.ScaleFactor;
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
        return "текстовый элемент";
    }

    public override string Describe()
    {
        return $"Текст {FormatHeader()} \"{Text}\" ({Font}, {FontSize}pt, масштаб={ScaleFactor:F2})";
    }

    public override BaseElement Clone()
    {
        return new TextElement(this);
    }

    public override bool Equals(object? obj)
    {
        if (ReferenceEquals(this, obj))
        {
            return true;
        }

        if (obj is TextElement other)
        {
            return Text == other.Text && Font == other.Font && FontSize == other.FontSize;
        }

        return false;
    }

    public override int GetHashCode()
    {
        return HashCode.Combine(Text, Font, FontSize);
    }
}
