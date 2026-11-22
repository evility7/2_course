using System;
using System.Linq;

class Program
{
    static void Main()
    {
        // Создание и инициализация массива
        int[] numbers = { 5, 12, 8, 3, 15, 7 };

        // Вывод массива
        Console.Write("Массив: ");
        foreach (int num in numbers)
        {
            Console.Write(num + " ");
        }
        Console.WriteLine();

        // Нахождение суммы
       //  int sum = 0;
        // for (int i = 0; i < numbers.Length; i++)
        // {
        //    sum += numbers[i];
       // }

        int sum = numbers[numbers.Length - 3] + numbers[numbers.Length - 4];
        Console.WriteLine($"Сумма элементов: {sum}");

        Array.Sort(numbers);
        Console.WriteLine(numbers);

        Array.Reverse(numbers);
        Console.WriteLine(numbers);

        int index = Array.IndexOf(numbers, 5);
        Console.WriteLine(index);

        Array.Clear(numbers, 0, numbers.Length);

        int sm = numbers.Sum();
        int mx = numbers.Max();
        int mn = numbers.Min();
        int first = numbers.First();
        int last = numbers.Last();

        int[] Array2 = new int[6];
        Array.Copy(numbers, 1, Array2, 0, 3);

        int row = numbers.GetLength(0);
    }
}
