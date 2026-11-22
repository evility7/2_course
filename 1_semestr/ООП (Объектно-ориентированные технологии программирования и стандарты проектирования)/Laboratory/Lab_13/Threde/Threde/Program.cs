/*1. Создайте программу, имитирующую загрузку файлов. 
 * Несколько потоков одновременно "загружают" файлы разного размера. Выводите прогресс каждого потока.
2. Создайте программу, которая запускает поток и проверяет его состояние 
(IsAlive, ThreadState) в главном потоке.
*/

using System;
using System.Threading;
class Program
{
    // имитация загрузки файлов
    private static object locker = new object();

static void DownloadFile(string fileName, int totalSizeMb)
    {
        int downloaded = 0;

        while (downloaded < totalSizeMb)
        {
            // Имитация скачивания порции данных (1-3 МБ)
            int chunk = new Random().Next(1, 4);
            downloaded = Math.Min(totalSizeMb, downloaded + chunk);

            int progress = (int)((double)downloaded / totalSizeMb * 100);

            // Синхронизируем вывод в консоль, чтобы строки не перекрывали друг друга
            lock (locker)
            {
                Console.WriteLine($"Файл: {fileName} | Прогресс: {progress}% ({downloaded}/{totalSizeMb} МБ)");
            }

            // Имитация сетевой задержки
            Thread.Sleep(new Random().Next(100, 300));
        }
    }
        static void fileLoad()
    {
        // файл, размер
        (string, int)[] files =
        {
        ("file1.txt", 15),
        ("file2.txt", 23),
        ("file3.txt", 10)
    };

        Thread[] threades = new Thread[files.Length];

        for(int i = 0; i < threades.Length; i++) 
        {
            string fileName = files[i].Item1;
            int fileSize = files[i].Item2;
            threades[i] = new Thread((() => DownloadFile(fileName, fileSize)));
            threades[i].Start();
        }

        foreach (Thread t in threades) {
            t.Join();
        }
    }

    static void goWork()
    {
        Console.WriteLine($"Рабочий поток начал работу");
        for (int i = 0; i < 3; i++)
        {
            Console.WriteLine("Рабочий поток. Шаг 1...");
            Thread.Sleep(200);
        }
    }

    static void threadStatus()
    {
        Thread workThread = new Thread(goWork);

        Console.WriteLine($"Главный поток начал работу. Состояние рабочего потока: {workThread.ThreadState} isActive: {workThread.IsAlive}");

        workThread.Start();

        while (workThread.IsAlive)
        {
            Console.WriteLine($"Состояние рабочего потока: {workThread.ThreadState} isActive: {workThread.IsAlive}");
            Thread.Sleep(150);
        }

        workThread.Join();

        Console.WriteLine("\n Поток завершил работу");
        Console.WriteLine($"Состояние рабочего потока: {workThread.ThreadState} isActive: {workThread.IsAlive}");

    }
    static void Main()
    {
        fileLoad();

        threadStatus();
    }
}