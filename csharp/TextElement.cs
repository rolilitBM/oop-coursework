namespace Motion;

public sealed class TextElement : BaseElement
{
    public string Text { get; set; }
    public string Font { get; }
    public int FontSize { get; }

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
    }

    public override string Describe()
    {
        return $"Текст {FormatHeader()} \"{Text}\" ({Font}, {FontSize}pt)";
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
