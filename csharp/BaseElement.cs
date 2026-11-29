using static System.Math;

namespace Motion;

public abstract class BaseElement
{
    protected const string DefaultName = "unnamed";
    private const double MinOpacity = 0.0;
    private const double MaxOpacity = 100.0;

    private static int _lastId;

    public int Id { get; private set; }
    public string Name { get; }
    public CanvasPoint Position { get; private set; }
    public double Opacity { get; private set; } = MaxOpacity;

    public static int CreatedCount
    {
        get { return _lastId; }
    }

    public static int NextId()
    {
        return ++_lastId;
    }

    protected BaseElement(string name, double x = 0.0, double y = 0.0)
    {
        Id = NextId();
        Name = string.IsNullOrWhiteSpace(name) ? DefaultName : name;
        Position = new CanvasPoint(x, y);
    }

    protected BaseElement(BaseElement other)
    {
        Id = NextId();
        Name = other.Name;
        Position = other.Position;
        Opacity = other.Opacity;
    }

    public abstract bool IsReady { get; }
    public abstract BaseElement Clone();

    protected string FormatHeader()
    {
        return $"[#{Id}] {Name} (x={Position.X}, y={Position.Y}, прозрачность={Opacity}%)";
    }

    public virtual string Describe()
    {
        return $"Элемент {FormatHeader()}";
    }

    public void MoveBy(double dx, double dy)
    {
        Position = new CanvasPoint(Position.X + dx, Position.Y + dy);
    }

    public bool SetOpacity(double opacity)
    {
        double clamped = Clamp(opacity, MinOpacity, MaxOpacity);
        if (clamped != opacity)
        {
            Console.WriteLine(
                $"  [BaseElement] ОШИБКА: прозрачность {opacity} вне диапазона {MinOpacity}..{MaxOpacity}, отклонено ({Name})");
            return false;
        }

        Opacity = opacity;
        return true;
    }

    public void ReportTo(Project project)
    {
        project.InspectElement(this);
    }

    public override string ToString()
    {
        return Describe();
    }
}
