/*Реализуйте класс AlternatingArray, который при сложении с другим массивом
 * чередует их элементы: [1,2,3] + [4,5,6,7,8] должно дать [1,4,2,5,3,6,7,8].
 * Если один массив длиннее, оставшиеся элементы дописываются в конец.
 * Перегрузите оператор * для "размножения" массива: [1,2,3] * 3 должно дать [1,2,3,1,2,3,1,2,3].*/
using System;

class AlternatingArray
{
    public int[] numbers;

    public AlternatingArray(int[] items)
    {
        numbers = items;
    }
    public static AlternatingArray operator +(AlternatingArray a, AlternatingArray b)
    {
        int[] result = new int[a.numbers.Length + b.numbers.Length];

        int maxLength = Math.Max(a.numbers.Length, b.numbers.Length);
        int index = 0;

        for (int i = 0; i < maxLength; i++)
        {
            if (i < a.numbers.Length)
            {
                result[index] = a.numbers[i];
                index++;
            }

            if (i < b.numbers.Length)
            {
                result[index] = b.numbers[i];
                index++;
            }
        }

        return new AlternatingArray(result);
    }
    public static AlternatingArray operator *(AlternatingArray arr, int count)
    {
        int[] result = new int[arr.numbers.Length * count];
        int index = 0;

        for (int c = 0; c < count; c++)
        {
            for (int i = 0; i < arr.numbers.Length; i++)
            {
                result[index] = arr.numbers[i];
                index++;
            }
        }

        return new AlternatingArray(result);
    }

    public override string ToString()
    {
        return string.Join(" ", numbers);
    }
}

class Program
{
    static void Main()
    {
        AlternatingArray arr1 = new AlternatingArray(new int[] { 1, 2, 3 });
        AlternatingArray arr2 = new AlternatingArray(new int[] { 4, 5, 6, 7, 8 });

        Console.WriteLine($"Массив 1: {arr1}");
        Console.WriteLine($"Массив 2: {arr2}");

        AlternatingArray sum = arr1 + arr2;
        Console.WriteLine($"Чередование: {sum}");

        AlternatingArray multiplied = arr1 * 3;
        Console.WriteLine($"Размножение: {multiplied}");
    }
}
