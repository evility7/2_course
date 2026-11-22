/*Разработайте класс PredicateComposer<T>, который позволяет комбинировать
 * предикаты с помощью методов And, Or, Not. Каждый метод должен принимать
 * лямбда-выражение и возвращать новый композер. Реализуйте метод Build,
 * возвращающий итоговый Predicate<T>. Пример использования: composer
 * .And(x => x > 5).Or(x => x < 0).Not().Build(). */

using System;

public class PredicateComposer<T>
{
    private Predicate<T> _predicate;

    // Конструктор по умолчанию инициализирует предикат значением true
    public PredicateComposer()
    {
        _predicate = x => true;
    }

    // Приватный конструктор для создания нового экземпляра с переданным предикатом
    private PredicateComposer(Predicate<T> predicate)
    {
        _predicate = predicate;
    }

    // Логическое И (AND)
    public PredicateComposer<T> And(Predicate<T> other)
    {
        return new PredicateComposer<T>(x => _predicate(x) && other(x));
    }

    // Логическое ИЛИ (OR)
    public PredicateComposer<T> Or(Predicate<T> other)
    {
        return new PredicateComposer<T>(x => _predicate(x) || other(x));
    }

    // Логическое НЕ (NOT) для всего текущего предиката
    public PredicateComposer<T> Not()
    {
        return new PredicateComposer<T>(x => !_predicate(x));
    }

    // Возврат итогового предиката Predicate<T>
    public Predicate<T> Build()
    {
        return _predicate;
    }
}

// Пример использования
class Program
{
    static void Main()
    {
        var composer = new PredicateComposer<int>();

        // Сборка условия
        Predicate<int> myPredicate = composer
            .And(x => x > 5)
            .Or(x => x < 0)
            .Not()
            .Build();

        // Проверка значений
        int[] numbers = { 10, 3, -2, 0, 5, 7 };

        foreach (var num in numbers)
        {
            Console.WriteLine($"Число {num}: {myPredicate(num)}");
        }
    }
}