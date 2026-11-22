/*1. Создайте асинхронный метод, который вычисляет сумму квадратов чисел от 1 до N.
 * Запустите для N = 10, 20, 30 параллельно.
2. Выведите результаты по мере завершения (не дожидаясь всех).
*/

using System;
using System.Threading.Tasks;
using System.Collections.Generic;

class Program {

    static async Task<int> getSumNumSqeard(int N)
    {
        int sum = 0;
        for (int i = 0; i < N; i++) 
        {
            await Task.Delay(100); // для имитации долгой задачи
            sum += i * i;
        }

        return sum;
    }
    static async Task Main(string[] args)
    {
        Console.WriteLine("Выполнение параллельных вычислений суммы квадраты чисел от 1 до 10, 20, 30");

        List<Task<int>> tasks = new List<Task<int>> {
        getSumNumSqeard(10),
        getSumNumSqeard(20),
        getSumNumSqeard(30)
    };
        while (tasks.Count > 0)
        {
            var task = await Task.WhenAny(tasks);
            int result = await task;

            Console.WriteLine($"Задача завершена с результатом: {result}");

            tasks.Remove(task);
        }
    }
}
