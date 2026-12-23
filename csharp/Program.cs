using System.Globalization;
using System.Text;
using Motion;

Console.OutputEncoding = Encoding.UTF8;
CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

Console.WriteLine("=== 1. Перегрузка методов Project.FindElement (по имени и по ID) ===");
var project = new Project("promo", 1920, 1080, 30, 4, new LinearInterpolator());
var logoFile = new SourceFile("assets/promo/logo.png");
var logo = new Image("logo_main", logoFile, 100, 50);
int logoId = logo.Id;
project.AddElement(logo);
project.AddElement(new TextElement("title_sale", "SALE 50%", "Roboto", 48, 300, 200));
project.AddElement(new GuideLine("center_h", true, 540));

BaseElement? byName = project.FindElement("title_sale");
BaseElement? byId = project.FindElement(logoId);
Console.WriteLine($"  Поиск по имени 'title_sale': {byName}");
Console.WriteLine($"  Поиск по ID {logoId}: {byId}");
Console.WriteLine($"  Поиск несуществующего 'ghost': {project.FindElement("ghost") is null}");

Console.WriteLine("\n=== 2. Операторы и internal-доступ (readonly struct Duration) ===");
var intro = new Duration(1, 500);
var scene = new Duration(2, 250);
Duration total = intro + scene * 2;
total += new Duration(0, 750);
Duration mirrored = 2 * intro;

Console.WriteLine($"  intro    = {intro} (internal Milliseconds={intro.Milliseconds})");
Console.WriteLine($"  scene    = {scene}");
Console.WriteLine($"  2*intro  = {mirrored}");
Console.WriteLine($"  total    = {total}");
Console.WriteLine($"  intro < scene: {intro < scene}");
Console.WriteLine($"  intro == new Duration(1, 500): {intro == new Duration(1, 500)}");
Console.WriteLine($"  intro != scene: {intro != scene}");
Console.WriteLine($"  Equals: {intro.Equals(new Duration(1, 500))}, HashEqual: {intro.GetHashCode() == new Duration(1, 500).GetHashCode()}");

Console.WriteLine("\n=== 3. Обобщённый метод MathUtils.Lerp<T> where T : INumber<T> ===");
Console.WriteLine($"  Lerp<int>(0, 100, 0.25)      = {MathUtils.Lerp(0, 100, 0.25)}");
Console.WriteLine($"  Lerp<double>(1.5, 5.5, 0.50) = {MathUtils.Lerp(1.5, 5.5, 0.50)}");

Console.WriteLine("\n=== 4. Обобщённый класс LayerGroup<T> where T : IScalable ===");
var images = new LayerGroup<Image>("Изображения");
images.Add(new Image("bg", logoFile, 0, 0));
images.Add(new Image("icon", logoFile, 10, 10));
images.ScaleAll(1.5);
Console.WriteLine($"  images[0] (тип Image): {images[0]}");

var texts = new LayerGroup<TextElement>("Тексты");
texts.Add(new TextElement("headline", "Привет", "Inter", 36));
texts.ScaleAll(2.0);
Console.WriteLine($"  texts[0]  (тип TextElement): {texts[0]}");

var allScalable = new LayerGroup<IScalable>("Все масштабируемые");
allScalable.TakeAll(images);
allScalable.TakeAll(texts);
Console.WriteLine($"  allScalable.Count = {allScalable.Count}, images.Count = {images.Count}, texts.Count = {texts.Count}");
