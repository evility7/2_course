/*
 * 1. Создайте обобщенный интерфейс IStatisticCollection<T> 
 * с операциями: Add(T item), GetAverage() (где T — числовой тип),
 * GetMin(), GetMax(), GetSum().
 * 2. Реализуйте обобщенный класс StatisticCollection<T>
 * где T : struct, IComparable<T>, который наследует
 * интерфейс IStatisticCollection<T>. Внутри используйте
 * массив для хранения элементов. Реализуйте методы интерфейса
 * с обработкой исключений (пустая коллекция) и блоком finally 
 * для логирования. Проверьте работу с типами int, float, double.
 */

using System;
using System.Numerics;

interface IStatisticCollection<T>
{
    void Add(T item);
    double GetAverage();
    T GetMax();
    T GetMin();
    T GetSum();
}
class StatisticCollection<T> : IStatisticCollection<T> where T : struct, IComparable<T>, INumber<T>
{
    private T[] items = new T[0];
    z
    public void Add(T item)
    {
        try
        {
            Array.Resize(ref items, items.Length + 1);
            items[items.Length - 1] = item;
        }
        finally
        {
            Console.WriteLine($"[Лог] Метод Add выполнен. Добавлен элемент: {item}. Всего элементов: {items.Length}");
        }
    }

    public T GetSum()
    {
        try
        {
            if (items.Length == 0)
            {
                throw new InvalidOperationException("Коллекция пуста! Невозможно вычислить сумму.");
            }

            T suma = default(T);
            for (int i = 0; i < items.Length; i++)
            {
                suma = suma + items[i];
            }
            return suma;
        }
        finally
        {
            Console.WriteLine("[Лог] Завершен вызов метода GetSum.");
        }
    }

    public double GetAverage()
    {
        try
        {
            if (items.Length == 0)
            {
                throw new InvalidOperationException("Коллекция пуста! Невозможно вычислить среднее значение.");
            }

            T suma = this.GetSum();
            return Convert.ToDouble(suma) / items.Length;
        }
        finally
        {
            Console.WriteLine("[Лог] Завершен вызов метода GetAverage.");
        }
    }

    public T GetMin()
    {
        try
        {
            if (items.Length == 0)
            {
                throw new InvalidOperationException("Коллекция пуста! Невозможно найти минимальный элемент.");
            }

            T min = items[0];
            for (int i = 1; i < items.Length; i++)
            {
                if (items[i].CompareTo(min) < 0)
                {
                    min = items[i];
                }
            }
            return min;
        }
        finally
        {
            Console.WriteLine("[Лог] Завершен вызов метода GetMin.");
        }
    }

    public T GetMax()
    {
        try
        {
            if (items.Length == 0)
            {
                throw new InvalidOperationException("Коллекция пуста! Невозможно найти максимальный элемент.");
            }

            T max = items[0];
            for (int i = 1; i < items.Length; i++)
            {
                if (items[i].CompareTo(max) > 0)
                {
                    max = items[i];
                }
            }
            return max;
        }
        finally
        {
            Console.WriteLine("[Лог] Завершен вызов метода GetMax.");
        }
    }
}

class Program
{
    static void Main(string[] args)
    {
        Console.WriteLine("=== Тест 1: Работа с int ===");
        StatisticCollection<int> intCollection = new StatisticCollection<int>();
        intCollection.Add(10);
        intCollection.Add(20);
        intCollection.Add(5);

        Console.WriteLine($"Сумма: {intCollection.GetSum()}");
        Console.WriteLine($"Минимум: {intCollection.GetMin()}");
        Console.WriteLine($"Максимум: {intCollection.GetMax()}");
        Console.WriteLine($"Среднее: {intCollection.GetAverage()}\n");

        Console.WriteLine("=== Тест 2: Работа с float ===");
        StatisticCollection<float> floatCollection = new StatisticCollection<float>();
        floatCollection.Add(1.5f);
        floatCollection.Add(3.2f);
        floatCollection.Add(0.8f);

        Console.WriteLine($"Сумма: {floatCollection.GetSum()}");
        Console.WriteLine($"Минимум: {floatCollection.GetMin()}");
        Console.WriteLine($"Максимум: {floatCollection.GetMax()}");
        Console.WriteLine($"Среднее: {floatCollection.GetAverage()}\n");

        Console.WriteLine("=== Тест 3: Работа с double ===");
        StatisticCollection<double> doubleCollection = new StatisticCollection<double>();
        doubleCollection.Add(10.5);
        doubleCollection.Add(20.3);
        doubleCollection.Add(5.2);

        Console.WriteLine($"Сумма: {doubleCollection.GetSum()}");
        Console.WriteLine($"Минимум: {doubleCollection.GetMin()}");
        Console.WriteLine($"Максимум: {doubleCollection.GetMax()}");
        Console.WriteLine($"Среднее: {doubleCollection.GetAverage()}\n");

        Console.WriteLine("=== Тест 4: Обработка исключения на пустой коллекции ===");
        StatisticCollection<int> emptyCollection = new StatisticCollection<int>();
        try
        {
            emptyCollection.GetMin();
        }
        catch (InvalidOperationException ex)
        {
            Console.WriteLine($"Перехвачено исключение: {ex.Message}");
        }
    }
}