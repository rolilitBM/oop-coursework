using System.Text;
using ElementList = System.Collections.Generic.List<Motion.BaseElement>;

namespace Motion;

public class Project
{
    private const string DefaultName = "untitled";
    private const int DefaultWidth = 1920;
    private const int DefaultHeight = 1080;
    private const int DefaultFps = 30;
    private const int DefaultDurationSec = 4;

    private readonly ElementList _elements = new();
    private IInterpolator _interpolator;

    public string Name { get; }
    public int Width { get; }
    public int Height { get; }
    public int Fps { get; }
    public int DurationSec { get; }

    public int FrameCount
    {
        get { return Fps * DurationSec; }
    }

    public string InterpolatorName
    {
        get { return _interpolator.Name; }
    }

    public Project(string name, int width, int height, int fps, int durationSec, IInterpolator? interpolator = null)
    {
        Name = string.IsNullOrWhiteSpace(name) ? DefaultName : name;
        _interpolator = interpolator ?? new LinearInterpolator();

        if (width <= 0 || height <= 0 || fps <= 0 || durationSec <= 0)
        {
            Width = DefaultWidth;
            Height = DefaultHeight;
            Fps = DefaultFps;
            DurationSec = DefaultDurationSec;
        }
        else
        {
            Width = width;
            Height = height;
            Fps = fps;
            DurationSec = durationSec;
        }
    }

    public void SetInterpolator(IInterpolator interpolator)
    {
        _interpolator = interpolator;
        Console.WriteLine($"  [Project] интерполятор изменён на: {_interpolator.Name}");
    }

    public double EvaluateProgress(double t)
    {
        return _interpolator.Evaluate(t);
    }

    public void AddElement(BaseElement element)
    {
        _elements.Add(element);
    }

    public BaseElement? FindElement(string name)
    {
        return _elements.Find(e => e.Name == name);
    }

    public BaseElement? FindElement(int id)
    {
        return _elements.Find(e => e.Id == id);
    }

    public void SortElementsByName()
    {
        _elements.Sort();
    }

    public void SetElementOpacity(string name, double opacity)
    {
        BaseElement? target = _elements.Find(e => e.Name == name);
        if (target is null)
        {
            Console.WriteLine($"  [Project] элемент не найден: {name}");
            return;
        }

        target.SetOpacity(opacity);
    }

    public void InspectElement(BaseElement element)
    {
        Console.WriteLine($"  [Project:{Name}] проверка элемента -> {element.Describe()} | готов={(element.IsReady ? "да" : "нет")}");
    }

    public void Export()
    {
        foreach (BaseElement element in _elements)
        {
            if (!element.IsReady)
            {
                throw new ProjectNotReadyException(element.Name);
            }
        }

        Console.WriteLine($"  [Project] экспортировано кадров: {FrameCount} ({Width}x{Height}, {Fps} кадров/с, интерполятор: {_interpolator.Name})");
    }

    public override string ToString()
    {
        var sb = new StringBuilder();
        sb.Append($"  [Project] {Name} {Width}x{Height}, {Fps} кадров/с, {DurationSec} с, элементов: {_elements.Count}");
        foreach (BaseElement element in _elements)
        {
            sb.AppendLine();
            sb.Append("    ");
            sb.Append(element.Describe());
        }

        return sb.ToString();
    }
}
