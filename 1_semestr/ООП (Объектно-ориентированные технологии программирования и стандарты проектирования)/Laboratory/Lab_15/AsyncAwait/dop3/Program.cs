/*Создайте систему асинхронной обработки задач с ограничением на количество
 * одновременно выполняемых задач. Реализуйте очередь задач и механизм,
 * который запускает не более 3 задач одновременно. При завершении задачи из
 * очереди берется следующая. Выводите информацию о выполняемых и ожидающих задачах.*/
using System;
using System.Collections.Generic;
using System.Threading;
using System.Threading.Tasks;

class Program
{
    private static readonly SemaphoreSlim Throttler = new SemaphoreSlim(3, 3);
    private static int _waitingCount = 0;

    static async Task Main()
    {
        Console.WriteLine("Старт системы обработки (Лимит: 3 задачи одновременно)");

        var tasksToRun = new List<(string Name, int Duration)>
        {
            ("Задача А", 1500),
            ("Задача Б", 800),
            ("Задача В", 2000),
            ("Задача Г", 500),
            ("Задача Д", 1200),
            ("Задача Е", 1000),
            ("Задача Ж", 600)
        };

        _waitingCount = tasksToRun.Count;
        var trackingTasks = new List<Task>();

        foreach (var taskInfo in tasksToRun)
        {
            trackingTasks.Add(ProcessTaskAsync(taskInfo.Name, taskInfo.Duration));
        }

        await Task.WhenAll(trackingTasks);

        Console.WriteLine("Все задачи успешно обработаны");
    }

    static async Task ProcessTaskAsync(string name, int durationMs)
    {
        Console.WriteLine($" {name} добавлена. Всего ожидают в очереди: {_waitingCount}");

        await Throttler.WaitAsync();

        Interlocked.Decrement(ref _waitingCount);

        try
        {
            Console.WriteLine($" {name} начала выполнение (длительность: {durationMs}мс). Ожидают: {_waitingCount}");

            await Task.Delay(durationMs);

            Console.WriteLine($" {name} завершена.");
        }
        finally
        {
            Throttler.Release();
        }
    }
}
