namespace Motion;

public class SourceFile
{
    public string Path { get; private set; }
    public bool IsAvailable { get; private set; }

    public SourceFile()
        : this(string.Empty, false)
    {
    }

    public SourceFile(string path, bool isAvailable = true)
    {
        Path = path;
        IsAvailable = isAvailable;
    }

    public SourceFile(SourceFile other)
        : this(other.Path, other.IsAvailable)
    {
    }

    public void UpdatePath(string newPath)
    {
        Path = newPath;
    }

    public void MarkMissing()
    {
        IsAvailable = false;
    }

    public void Restore()
    {
        IsAvailable = true;
    }

    public override bool Equals(object? obj)
    {
        if (ReferenceEquals(this, obj))
        {
            return true;
        }

        if (obj is SourceFile other)
        {
            return Path == other.Path;
        }

        return false;
    }

    public override int GetHashCode()
    {
        return Path.GetHashCode();
    }

    public override string ToString()
    {
        return $"{Path} {(IsAvailable ? "(доступен)" : "(ОТСУТСТВУЕТ)")}";
    }
}
