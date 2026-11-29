using System.Text;
using Motion;

Console.OutputEncoding = Encoding.UTF8;

Console.WriteLine("=== 1. Полиморфный массив BaseElement[] + переопределение + static ===");
var logoFile = new SourceFile("assets/promo/logo.png");
BaseElement[] scene =
{
    new Image("logo_main", logoFile, 100, 50),
    new TextElement("title_sale", "SALE 50%", "Roboto", 48, 300, 200)
};

foreach (BaseElement element in scene)
{
    Console.WriteLine($"  {element.Describe()} | IsReady={element.IsReady}");
}
Console.WriteLine($"  Всего создано элементов (BaseElement.CreatedCount): {BaseElement.CreatedCount}");

Console.WriteLine("\n=== 2. Поверхностная (MemberwiseClone) и глубокая копия ===");
var bannerFile = new SourceFile("banner_v1.png");
var original = new Image("banner", bannerFile, 0, 0);

Image shallow = original.ShallowCopy();
shallow.RenameSource("banner_v2.png");
Console.WriteLine($"  После shallow.RenameSource -> original: {original.Describe()}");
Console.WriteLine($"                                shallow:  {shallow.Describe()}");

Image deep = original.DeepCopy();
deep.RenameSource("banner_deep.png");
Console.WriteLine($"  После deep.RenameSource    -> original: {original.Describe()}");
Console.WriteLine($"                                deep:     {deep.Describe()}");

Console.WriteLine("\n=== 3. Сравнение по содержимому (Equals и GetHashCode) ===");
var file1 = new SourceFile("logo.png");
var file2 = new SourceFile("logo.png");
Console.WriteLine($"  SourceFile: ReferenceEquals={ReferenceEquals(file1, file2)}, Equals={file1.Equals(file2)}, HashEqual={file1.GetHashCode() == file2.GetHashCode()}");

var text1 = new TextElement("t1", "SALE", "Roboto", 48);
var text2 = new TextElement("t2", "SALE", "Roboto", 48);
var text3 = new TextElement("t3", "NEW", "Roboto", 48);
Console.WriteLine($"  TextElement (t1 vs t2): Equals={text1.Equals(text2)}, HashEqual={text1.GetHashCode() == text2.GetHashCode()}");
Console.WriteLine($"  TextElement (t1 vs t3): Equals={text1.Equals(text3)}");

Console.WriteLine("\n=== 4. this (передача в Project) и экспорт полиморфной сцены ===");
var project = new Project("promo", 1920, 1080, 30, 4);
original.ReportTo(project);
project.AddElement(original.Clone());
project.AddElement(text1.Clone());
Console.WriteLine(project);
project.Export();
Console.WriteLine($"  Итого создано элементов: {BaseElement.CreatedCount}");
