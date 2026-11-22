/*1. Создайте массив из 12 миллионов случайных чисел. Используя Parallel.
 * For, найдите среднее арифметическое всех элементов. Сравните с последовательным вычислением.
2. Реализуйте параллельный подсчет суммы цифр для каждого числа в массиве
(например, для числа 123 сумма цифр = 6). Выведите общее время выполнения.
*/

using System;
using System.Diagnostics;
using System.Runtime.CompilerServices;
using System.Threading.Tasks;

class Program
{
    private static object locker = new object();
    static void Main()
    {
        // ЧАСТЬ 1
        int size = 12_000_000;
        int[] numbers = new int[size];
        Random rand = new Random(42);
        for (int i = 0; i < size; i++)
        {
            numbers[i] = rand.Next(1, 100);
        }

        // последовательное вычисление
        Stopwatch sw = Stopwatch.StartNew();
        long sum = 0;

        for (int i = 0; i < size; i++)
        {
            sum += numbers[i];
        }
        double avrg = (double)sum / size;

        sw.Stop();
        Console.WriteLine($"Среднее арифметическое элементов массива: {avrg:F2}");
        Console.WriteLine($"Время: {sw.ElapsedMilliseconds} мс");

        // параллельное вычисление
        sw.Restart();
        long parSum = 0;

        Parallel.For(0, size, () => 0L, (i, loopState, localSum) =>
        {
            localSum += numbers[i];
            return localSum;
        }, 
        localSum =>
        {
            lock (locker)
            {
                parSum += localSum;
            }
        });
        double parAvrg = (double)parSum / size;

        sw.Stop();
        Console.WriteLine($"Среднее арифметическое элементов массива: {parAvrg:F2}");
        Console.WriteLine($"Время: {sw.ElapsedMilliseconds} мс");

        // ЧАСТЬ 2
        int[] results = new int[size];

        sw.Restart();
        Parallel.For(0, size, i =>
        {
            int sumNum = 0;
            int num = numbers[i];
            while (num > 0)
            {
                sumNum += num % 10;
                num /= 10; 
            }

            results[i] = sumNum;
        });

        sw.Stop();

        Console.WriteLine($"Первые 3 вычисления: {numbers[0]} = {results[0]}, {numbers[1]} = {results[1]}, {numbers[2]} = {results[2]}");
        Console.WriteLine($"Время: {sw.ElapsedMilliseconds} мс");
    }
}