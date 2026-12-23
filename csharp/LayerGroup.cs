namespace Motion;

public class LayerGroup<T> where T : IScalable
{
    private readonly List<T> _items = new();

    public string Name { get; }

    public int Count
    {
        get { return _items.Count; }
    }

    public T this[int index]
    {
        get { return _items[index]; }
    }

    public LayerGroup(string name)
    {
        Name = name;
    }

    public void Add(T item)
    {
        _items.Add(item);
    }

    public void ScaleAll(double factor)
    {
        foreach (T item in _items)
        {
            item.Scale(factor);
        }
    }

    public List<T> ReleaseAll()
    {
        var released = new List<T>(_items);
        _items.Clear();
        return released;
    }

    public void TakeAll<U>(LayerGroup<U> other) where U : T
    {
        foreach (U item in other.ReleaseAll())
        {
            _items.Add(item);
        }
    }
}
