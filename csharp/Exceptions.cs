namespace Motion;

public class InvalidOpacityException : Exception
{
    public InvalidOpacityException(double opacity)
        : base($"недопустимая прозрачность: {opacity} (ожидается 0..100)")
    {
    }
}

public class InvalidScaleException : Exception
{
    public InvalidScaleException(double factor)
        : base($"недопустимый масштаб: {factor} (ожидается > 0)")
    {
    }
}

public class ProjectNotReadyException : Exception
{
    public ProjectNotReadyException(string elementName)
        : base($"элемент не готов к экспорту: {elementName}")
    {
    }
}
