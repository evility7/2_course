using System;

// Интерфейс трансформации
interface ITransform
{
    string Transform(string text);
}

// Интерфейс для цепочки
interface IChainable
{
    ITransform Chain(ITransform next);
}

// Трансформация в верхний регистр
class UpperCaseTransform : ITransform, IChainable
{
    private ITransform next;
    public ITransform Chain(ITransform next)
    {
        this.next = next;
        return this;
    }

    public string Transform(string text)
    {
        string result = text.ToUpper();
        return next != null ? next.Transform(result) : result;
    }
}

class LowerCaseTransform : ITransform, IChainable
{
    private ITransform next;

    public ITransform Chain(ITransform next)
    {
        this.next = next;
        return this;
    }

    public string Transform(string text)
    {
        string result = text.ToLower();
        return next != null ? next.Transform(result) : result;
    }
}

class Program
{
    static void Main()
    {
        string text = "Hello World";

        // Проверка задания 1
        ITransform upper = new UpperCaseTransform();
        ITransform lower = new LowerCaseTransform();

        Console.WriteLine(upper.Transform(text)); // HELLO WORLD
        Console.WriteLine(lower.Transform(text)); // hello world

        // Проверка задания 2 (Цепочка: Lower -> Upper)
        var chain = new LowerCaseTransform();
        chain.Chain(new UpperCaseTransform());

        Console.WriteLine(chain.Transform(text)); // HELLO WORLD
    }
}