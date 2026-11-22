/*Создайте класс CyclicArray, который представляет массив, зацикленный на самом себе.
 * Перегрузите оператор ++ так, чтобы он сдвигал все элементы на одну позицию вправо,
 * причем последний элемент становился первым. Перегрузите оператор -- для сдвига влево.
 * Добавьте индексатор, который позволяет обращаться к элементам с любым индексом
 * (отрицательным или очень большим) благодаря зацикленности. Например, если массив
 * из 5 элементов, то arr[-1] должен возвращать последний элемент.*/

using System;

class CyclicArray
{
    public int[] numbers;

    public CyclicArray(int size)
    {
        numbers = new int[size];
    }

    public int this[int index]
    {
        get
        {
            int realIndex = index % numbers.Length;

            if (realIndex < 0)
            {
                realIndex += numbers.Length;
            }

            return numbers[realIndex];
        }
        set
        {
            int realIndex = index % numbers.Length;

            if (realIndex < 0)
            {
                realIndex += numbers.Length;
            }

            numbers[realIndex] = value;
        }
    }

    public static CyclicArray operator ++(CyclicArray arr)
    {
        int last = arr.numbers[arr.numbers.Length - 1];

        // Сдвигаем всё вправо
        for (int i = arr.numbers.Length - 1; i > 0; i--)
        {
            arr.numbers[i] = arr.numbers[i - 1];
        }

        arr.numbers[0] = last;
        return arr;
    }
    public static CyclicArray operator --(CyclicArray arr)
    {
        int first = arr.numbers[0];

        for (int i = 0; i < arr.numbers.Length - 1; i++)
        {
            arr.numbers[i] = arr.numbers[i + 1];
        }

        arr.numbers[arr.numbers.Length - 1] = first;
        return arr;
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
        CyclicArray arr = new CyclicArray(5);
        arr[0] = 10;
        arr[1] = 20;
        arr[2] = 30;
        arr[3] = 40;
        arr[4] = 50;

        Console.WriteLine($"Массив: {arr}");

        Console.WriteLine($"arr[-1] (последний): {arr[-1]}");
        Console.WriteLine($"arr[-2] (предпоследний): {arr[-2]}");

        Console.WriteLine($"arr[5] (зациклилось на начало): {arr[5]}");

        arr++;
        Console.WriteLine($"После arr++: {arr}");

        arr--;
        Console.WriteLine($"После arr--: {arr}");
    }
}