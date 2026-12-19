using System.Globalization;
using System.Text;
using Motion;

Console.OutputEncoding = Encoding.UTF8;
CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

static void ApplyZoom(IScalable target, double factor)
{
    target.Scale(factor);
    Console.WriteLine($"  [ApplyZoom] новый масштаб = {target.ScaleFactor:F2}");
}

static void TryScaleElement(BaseElement element, double factor)
{
    if (element is IScalable scalable)
    {
        scalable.Scale(factor);
        Console.WriteLine($"  [is] '{element.Name}' масштабирован, масштаб = {scalable.ScaleFactor:F2}");
    }
    else
    {
        Console.WriteLine($"  [is] '{element.Name}' не реализует IScalable — масштабирование недоступно");
    }
}

static void PrintProgressSamples(Project project)
{
    Console.Write($"  [{project.InterpolatorName}] ");
    double[] samples = { 0.0, 0.25, 0.5, 0.75, 1.0 };
    foreach (double t in samples)
    {
        Console.Write($"t={t:F2} -> {project.EvaluateProgress(t):F2}  ");
    }
    Console.WriteLine();
}

Console.WriteLine("=== 1. Интерфейс IScalable и множественное наследование ===");
var logoFile = new SourceFile("assets/promo/logo.png");
var logo = new Image("logo_main", logoFile, 100, 50);
var title = new TextElement("title_sale", "SALE 50%", "Roboto", 48, 300, 200);
ApplyZoom(logo, 1.5);
ApplyZoom(title, 2.0);
Console.WriteLine($"  {logo.Describe()}");
Console.WriteLine($"  {title.Describe()}");

Console.WriteLine("\n=== 2. Раннее (new GetKind) и позднее (override Describe) связывание ===");
BaseElement[] scene =
{
    new Image("banner", logoFile, 0, 0),
    new TextElement("subtitle", "Акция", "Inter", 32, 0, 80),
    new GuideLine("center_h", true, 540)
};

foreach (BaseElement elem in scene)
{
    Console.WriteLine($"  GetKind() (раннее):   {elem.GetKind()}");
    Console.WriteLine($"  Describe() (позднее): {elem.Describe()}");
}

var directGuide = new GuideLine("margin_v", false, 120);
Console.WriteLine($"  directGuide.GetKind() = {directGuide.GetKind()}");

Console.WriteLine("\n=== 3. Проверка типа во время выполнения (is и as) ===");
foreach (BaseElement elem in scene)
{
    TryScaleElement(elem, 1.25);
}

var maybeScalable = scene[2] as IScalable;
Console.WriteLine($"  as IScalable для '{scene[2].Name}': {(maybeScalable is null ? "null" : "OK")}");

Console.WriteLine("\n=== 4. Стандартный интерфейс IComparable<BaseElement> (сортировка по имени) ===");
Array.Sort(scene);
foreach (BaseElement elem in scene)
{
    Console.WriteLine($"  {elem.Name}");
}

Console.WriteLine("\n=== 5. Динамическое конфигурирование поведения (IInterpolator) ===");
var project = new Project("promo", 1920, 1080, 30, 4, new LinearInterpolator());
PrintProgressSamples(project);
project.SetInterpolator(new EaseInOutInterpolator());
PrintProgressSamples(project);

Console.WriteLine("\n=== 6. Исключения (try / catch / finally) ===");
var posterFile = new SourceFile("assets/promo/poster.png");
project.AddElement(new Image("poster", posterFile, 20, 20));
project.AddElement(new TextElement("headline", "Старт", "Inter", 40, 20, 120));

try
{
    project.SetElementOpacity("poster", 75.0);
    project.Export();
}
catch (ProjectNotReadyException error)
{
    Console.WriteLine($"  [catch ProjectNotReadyException] {error.Message}");
}
finally
{
    Console.WriteLine("  [finally] попытка экспорта завершена");
}

try
{
    project.SetElementOpacity("poster", 150.0);
}
catch (InvalidOpacityException error)
{
    Console.WriteLine($"  [catch InvalidOpacityException] {error.Message}");
}

try
{
    ApplyZoom(logo, -0.5);
}
catch (InvalidScaleException error)
{
    Console.WriteLine($"  [catch InvalidScaleException] {error.Message}");
}

posterFile.MarkMissing();
try
{
    project.Export();
}
catch (ProjectNotReadyException error)
{
    Console.WriteLine($"  [catch ProjectNotReadyException] {error.Message}");
}
finally
{
    Console.WriteLine("  [finally] попытка экспорта завершена");
}
