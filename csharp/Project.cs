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

    public string Name { get; }
    public int Width { get; }
    public int Height { get; }
    public int Fps { get; }
    public int DurationSec { get; }

    public int FrameCount
    {
        get { return Fps * DurationSec; }
    }

    public Project(string name, int width, int height, int fps, int durationSec)
    {
        Name = string.IsNullOrWhiteSpace(name) ? DefaultName : name;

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

    public void AddElement(BaseElement element)
    {
        _elements.Add(element);
    }

    public void InspectElement(BaseElement element)
    {
        Console.WriteLine($"  [Project:{Name}] проверка элемента -> {element.Describe()} | готов={(element.IsReady ? "да" : "нет")}");
    }

    public bool Export()
    {
        foreach (BaseElement element in _elements)
        {
            if (!element.IsReady)
            {
                Console.WriteLine($"  [Project] ЭКСПОРТ ОТКЛОНЕН: элемент '{element.Name}' не готов к экспорту");
                return false;
            }
        }

        Console.WriteLine($"  [Project] экспортировано кадров: {FrameCount} ({Width}x{Height}, {Fps} кадров/с)");
        return true;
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
