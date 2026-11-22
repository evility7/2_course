/*Реализуйте класс SmartArray, который внутри хранит массив целых чисел,
 * но позволяет обращаться к элементам по индексу, начиная с 1, а не с 0.
 * Перегрузите операторы + и - так, чтобы они позволяли "сдвигать" весь
 * массив: arr + 3 должно увеличивать каждый элемент на 3, а arr - 2 — уменьшать.
 * Добавьте метод расширения Shuffle() для перемешивания элементов массива случайным
 * образом. Реализуйте логику так, чтобы при каждом вызове Shuffle() перемешивание было разным.*/

using System;
public class SmartArray
{
    private int[] Array;
    public int size;

    public SmartArray(int size)
    {
        this.size = size;
        Array = new int[size];
    }

    public int this[int index]
    {
        get
        {
            return Array[index - 1];
        }
        set
        {
            Array[index - 1] = value;
        }
    }

    public static SmartArray operator +(SmartArray arr, int number)
    {
        for (int i = 1; i <= arr.Array.Length; i++)
        {
            arr[i] += number;
        }
        return arr;
    }
    public static SmartArray operator -(SmartArray arr, int number)
    {
        for (int i = 1; i <= arr.size; i++)
        {
            arr[i] -= number;
        }
        return arr;
    }

    public override string ToString()
    {
        return string.Join(" ", Array);
    }
}
    public static class ArrayExtensions
    {
        // Один общий генератор случайных чисел
        static Random rnd = new Random();

        public static void Shuffle(this SmartArray arr)
        {

            for (int i = 1; i <= arr.size; i++)
            {
                int randomIndex = rnd.Next(1, arr.size + 1);

                int temp = arr[i];
                arr[i] = arr[randomIndex];
                arr[randomIndex] = temp;
            }
        }
    }
    class Program
{
    static void Main()
    {
        SmartArray arr = new SmartArray(5);

        arr[1] = 10;
        arr[2] = 20;
        arr[3] = 30;
        arr[4] = 40;
        arr[5] = 50;

        Console.WriteLine($"Исходный массив: {arr}");
        Console.WriteLine($"Элемент под номером 1: {arr[1]}");


        SmartArray plusThree = arr + 3;
        Console.WriteLine($"Массив + 3: {plusThree}");

        SmartArray minusTwo = arr - 2;
        Console.WriteLine($"Массив - 2: {minusTwo}");


        arr.Shuffle();
        Console.WriteLine($"После 1-го перемешивания: {arr}");

        arr.Shuffle();
        Console.WriteLine($"После 2-го перемешивания: {arr}");
    }
}
