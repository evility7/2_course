/*1. Дан массив целых чисел. Используя лямбда-выражение с Array.FindAll,
 * найдите все числа, которые являются квадратами целых чисел (1, 4, 9, 16...).
 * Используя Array.ConvertAll, замените их на их квадратные корни. Выведите результаты.
2. Создайте Action<int, int> для вывода всех чисел в заданном диапазоне.
Примените её для вывода чисел от 1 до 20.
 */

using System;
class Program
{
    static void Main()
    {
        // 1 часть
        int[] numbers = { 1, 2, 3, 4, 5, 6, 7, 8, 16, 18, 19, 20 };

        int[] numbers2 = Array.FindAll(numbers, x =>
        {
            if (x < 0) return false;
            int root = (int)Math.Sqrt(x);
            return root * root == x;
        });
        Console.WriteLine(string.Join(", ", numbers2));

        // 2 часть
        Action<int, int> rangeWrite = (x, y) => {
            for (int i = x; i <= y; i++) {
                Console.Write($"{i} ");
                    }
        };

        int factor = 10;
        Func<int, int> multiply = x => x * factor;  // factor захватывается

        Console.WriteLine(multiply(5));  // 50

        factor = 20;
        Console.WriteLine(multiply(5));  // 100

        int counter = 0;

        Action increment = () => { counter++; };

        increment();
        increment();

        Console.WriteLine(counter);
    }
}