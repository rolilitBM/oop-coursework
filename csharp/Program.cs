using System.Globalization;
using System.Text;
using Motion;

Console.OutputEncoding = Encoding.UTF8;
CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

Console.WriteLine("=== 1. Коллекции .NET: массив, List, LinkedList, SortedDictionary, ReadOnlySpan ===");
Duration[] presets =
{
    new Duration(0, 500),
    new Duration(1, 500),
    new Duration(3, 0)
};
Console.WriteLine($"  Duration[] (пресеты): всего {AnimationUtils.TotalDuration(presets)}, первые 2: {AnimationUtils.TotalDuration(presets.AsSpan(0, 2))}");

var elements = new List<BaseElement>
{
    new Image("logo_main", new SourceFile("assets/promo/logo.png"), 100, 50),
    new TextElement("title_sale", "SALE 50%", "Roboto", 48, 300, 200),
    new GuideLine("center_h", true, 540)
};
Console.WriteLine($"  List<BaseElement>: элементов = {elements.Count}");

var renderQueue = new LinkedList<string>(new[] { "render_bg", "render_logo", "render_title", "render_outro" });
Console.WriteLine($"  LinkedList.Contains('render_logo'): {renderQueue.Contains("render_logo")}");
renderQueue.Remove("render_logo");

var markers = new SortedDictionary<string, Duration>
{
    { "outro", new Duration(3, 500) },
    { "intro", new Duration(0, 500) },
    { "peak",  new Duration(2, 0) }
};
Console.Write("  SortedDictionary (по алфавиту): ");
foreach (var pair in markers)
{
    Console.Write($"{pair.Key}={pair.Value}  ");
}
Console.WriteLine();

Console.WriteLine("\n=== 2. Методы коллекций и LINQ ===");
var keyframes = new List<Keyframe>
{
    new("intro",  new Duration(1, 500), 100.0, true),
    new("banner", new Duration(3, 200), 90.0,  false),
    new("badge",  new Duration(0, 800), 60.0,  false),
    new("outro",  new Duration(2, 0),   100.0, true)
};

Keyframe? shortest = keyframes.MinBy(k => k.Duration);
Keyframe? longest = keyframes.MaxBy(k => k.Duration);
Console.WriteLine($"  MinBy: {shortest?.Name} ({shortest?.Duration})");
Console.WriteLine($"  MaxBy: {longest?.Name} ({longest?.Duration})");

Keyframe? firstPending = keyframes.Find(k => !k.Rendered);
Console.WriteLine($"  Find (первый не готов): {firstPending?.Name}");
Console.WriteLine($"  Any (есть неотрендеренные): {keyframes.Any(k => !k.Rendered)}");

List<Keyframe> archive = keyframes.ToList();
List<Keyframe> pending = keyframes.Where(k => !k.Rendered).ToList();
Console.WriteLine($"  ToList (архив): {archive.Count}, Where.ToList (в очереди): {pending.Count}");

Duration[] durations = keyframes.Select(k => k.Duration).ToArray();
Console.WriteLine($"  Select -> TotalDuration (ReadOnlySpan): {AnimationUtils.TotalDuration(durations)}");

var longNames = keyframes
    .Where(k => k.Duration > new Duration(1, 499))
    .Select(k => k.Name);
Console.WriteLine($"  Where | Select (>= 1.5 с): {string.Join(" ", longNames)}");

keyframes.Sort((a, b) => a.Duration.CompareTo(b.Duration));
Console.Write("  Sort (по длительности): ");
foreach (Keyframe k in keyframes)
{
    Console.Write($"{k.Name}({k.Duration}) ");
}
Console.WriteLine();

keyframes.RemoveAll(k => k.Rendered);
Console.WriteLine($"  RemoveAll (убраны готовые), осталось: {keyframes.Count}");

renderQueue.Remove("render_outro");
Console.WriteLine($"  LinkedList.Remove, осталось задач: {renderQueue.Count}");

Console.WriteLine("\n=== 3. abstract record + switch (аналог std::variant + std::visit) ===");
var actions = new List<AnimationAction>
{
    new FadeAction(0.0, new Duration(0, 800)),
    new MoveAction(120.0, -40.0, new Duration(1, 200)),
    new WaitAction(new Duration(0, 500))
};
foreach (AnimationAction action in actions)
{
    string line = action switch
    {
        FadeAction a => $"Fade -> прозрачность {a.TargetOpacity}% за {a.Duration}",
        MoveAction a => $"Move -> ({a.Dx}, {a.Dy}) за {a.Duration}",
        WaitAction a => $"Wait -> пауза {a.Duration}",
        _ => throw new ArgumentOutOfRangeException(nameof(action))
    };
    Console.WriteLine($"  {line}");
}

Console.WriteLine("\n=== 4. Захват переменной в лямбде C# ===");
var limit = new Duration(1, 0);
Func<Keyframe, bool> isLong = k => k.Duration > limit;
limit = new Duration(2, 0);
Console.WriteLine($"  После limit = 2.0 с лямбда видит новое значение: {archive.Count(isLong)}");

Console.WriteLine("\n=== 5. Func<double, double> в свойстве (EasingRunner) ===");
var runner = new EasingRunner(t => t);
Console.WriteLine($"  Linear(0.50)  = {runner.Run(0.5):F2}");
runner.Curve = t => t * t;
Console.WriteLine($"  EaseIn(0.50)  = {runner.Run(0.5):F2}");
runner.Curve = t => 1.0 - (1.0 - t) * (1.0 - t);
Console.WriteLine($"  EaseOut(0.50) = {runner.Run(0.5):F2}");

Console.WriteLine("\n=== 6. Обобщённый метод PrintAll<T> (вместо обобщённой лямбды) ===");
Console.Write("  durations (Duration[]): ");
AnimationUtils.PrintAll(durations);
Console.Write("  renderQueue (LinkedList): ");
AnimationUtils.PrintAll(renderQueue);
