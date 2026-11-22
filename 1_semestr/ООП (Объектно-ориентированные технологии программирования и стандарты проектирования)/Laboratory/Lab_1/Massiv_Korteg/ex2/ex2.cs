using System;

class Program
{
    // Метод, возвращающий кортеж с min и max
    static (int min, int max) FindMinMax(int[] array)
    {
        if (array.Length == 0)
            return (0, 0); // или выбросить исключение

        int min = array[0];
        int max = array[0];

        foreach (int num in array)
        {
            if (num < min) min = num;
            if (num > max) max = num;
        }

        return (min, max);
    }

    static void Main()
    {
        int[] numbers = { 15, 7, 23, 4, 42, 8, 16 };

        // Вызов метода и получение кортежа
        var result = FindMinMax(numbers);

        Console.WriteLine($"Массив: [{string.Join(", ", numbers)}]");
        Console.WriteLine($"Минимальный элемент: {result.min}");
        Console.WriteLine($"Максимальный элемент: {result.max}");
        // Можно также использовать деконструкцию
        (int minimum, int maximum) = FindMinMax(numbers);
        Console.WriteLine($"\nДеконструкция: min={minimum}, max={maximum}");
    }
}
