/*1. Заполните массив из 16 целых чисел случайными значениями от -20 до 40.
 * Переставьте элементы массива в обратном порядке без использования дополнительного массива.
 * Выведите исходный и преобразованный массивы.
2.  Создайте метод для анализа массива вещественных чисел, который возвращает кортеж: количество элементов,
превышающих заданное пороговое значение (порог передается параметром), их среднее арифметическое и индекс
первого такого элемента. Проверьте метод на массиве из 12 чисел с порогом 7.5.
*/

using System;
using System.ComponentModel;

class Program
{
    static (int excess, float arf, int idx) WorkWithArray(float[] array, double lim) {
        int excess = 0, idx = 0;
        float sum = 0, arf = 0;

        for (int i = 0; i < array.Length; i++)
        {
            if (array[i] > lim)
            {
                excess++;
                sum += array[i];
            }
        }
        for (int i = 0; i < array.Length; i++)
        {
            if (array[i] > lim)
            {
                idx =i;
                break;
            }
        }
            arf = sum / excess;

        return (excess, arf, idx);
    }


    static void Main()
    {
        // Создание и инициализация массива
        int[] numbers = new int[16];
        Random rand = new Random(); // создаем генератор случайных чисел
        for (int i = 0; i < numbers.Length; i++)
        {
            numbers[i] = rand.Next(-20, 41);
        }

        // Вывод массива
        Console.Write("Массив: ");
        foreach (int num in numbers)
        {
            Console.Write(num + " ");
        }
        Console.WriteLine();

        // Реверсия массива
        for (int i = 0; i < numbers.Length / 2; i++)
        {
            int dop = numbers[i];
            numbers[i] = numbers[numbers.Length - 1 - i];
            numbers[numbers.Length - 1 - i] = dop;
        }

        // Вывод массива
        Console.Write("Массив: ");
        foreach (int num in numbers)
        {
            Console.Write(num + " ");
        }
        Console.WriteLine();

        float[] array = new float[12];
        for (int i = 0; i < array.Length; i++)
        {
            array[i] = rand.Next(0, 15);
        }

        // Вывод массива
        Console.Write("Массив (float): ");
        foreach (int num in array)
        {
            Console.Write(num + " ");
        }
        Console.WriteLine();
        double lim = 7.5;
        var result = WorkWithArray(array, 7.5);

        Console.WriteLine($" Количество элементов > {lim}: {result.excess}");
        Console.WriteLine($"Cреднее арифметическое данных эл-ов: {result.arf}");
        Console.WriteLine($"Индекс первого элемента > {lim}: {result.idx}");



    }
}

