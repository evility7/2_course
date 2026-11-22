/*Создайте программу, которая выполняет несколько математических операций асинхронно.
 * Реализуйте асинхронные методы для вычисления факториала, возведения в степень
 * и вычисления суммы ряда. Запустите все три операции параллельно и выведите результаты. 
 * Добавьте отображение времени выполнения каждой операции и общего времени.*/

using System;
using System.Diagnostics;
using System.Threading.Tasks;

class Programm
{
    static async Task<(string Name, int Result, long ElapsedMs)> fac(int n)
    {
        var sw = Stopwatch.StartNew();
        int fac = 1;

        for (int i = 1; i <= n; i++)
        {
            await Task.Delay(100);
            fac *= i;
        }

        sw.Stop();
        return ("Факториал", fac, sw.ElapsedMilliseconds);
    }

    static async Task<(string Name, int Result, long ElapsedMs)> pow (int n, int p)
    {
        var sw = Stopwatch.StartNew();
        int result = 1;
        for (int i = 0; i < p; i++)
        {
            await Task.Delay(100);
            result *= n;
        }
        sw.Stop();
        return ("Степень", result, sw.ElapsedMilliseconds);
    }

    static async Task<(string Name, int Result, long ElapsedMs)> suma(int[] arr)
    {
        var sw = Stopwatch.StartNew();
        int suma = 0;
        for (int i = 0;i < arr.Length;i++)
        {
            await Task.Delay(100);
            suma += arr[i];
        }
        sw.Stop();
        return ("Сумма ряды", suma, sw.ElapsedMilliseconds);
    }
    static async Task Main()
    {
        int[] array = { 1, 2, 3, 4, 5, 6 };
        Console.WriteLine("Выполнение параллельных вычислений");

        var totalSw = Stopwatch.StartNew();

        var tasks = new List<Task<(string Name, int Result, long ElapsedMs)>>
        {
            fac(5),
            pow(2, 5),
            suma(array)
        };

        while (tasks.Count > 0)
        {
            var task = await Task.WhenAny(tasks);

            var (name, result, elapsedMs) = await task;

            Console.WriteLine($"{name} завершена. Результат: {result}. Время: {elapsedMs} мс.");

            tasks.Remove(task);
        }

        totalSw.Stop();
        Console.WriteLine($"Общее время выполнения программы: {totalSw.ElapsedMilliseconds} мс.");
    }
}