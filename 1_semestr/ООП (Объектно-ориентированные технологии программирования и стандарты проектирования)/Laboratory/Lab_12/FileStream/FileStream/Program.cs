/*1. Создайте программу, которая объединяет содержимое нескольких текстовых файлов
 * в один большой файл.
2. Напишите программу, которая выводит список всех дисков на компьютере
и информацию о свободном месте.
*/

using System;
using System.IO;
using System.Net.Http.Headers;


class Program
{
    static void Main()
    {
        // ЧАСТЬ 1
        // создание нескольких маленьких файлов
        string[] filesName = { "file1.txt", "file2.txt" };
        string bigFileName = "big.txt";

        try
        {
            File.WriteAllLines("file1.txt", new[] { "line1", "line2" });
            File.WriteAllLines("file2.txt", new[] { "line3", "line4" });

            if (File.Exists(bigFileName))
            {
                File.Delete(bigFileName);
            }

            // чтение и запись
            foreach (string file in filesName)
            {
                if (File.Exists(file))
                {
                    string[] lines = File.ReadAllLines(file);
                    File.AppendAllLines(bigFileName, lines);
                    Console.WriteLine($"Запись {file} успешно завершена!");
                }
                else
                {
                    Console.WriteLine($"Файл {file} недоступен.");
                }
            }

        }
        catch (Exception ex)
        {
            Console.WriteLine($"Error: {ex.Message}");
        }

        FileInfo f = new FileInfo(bigFileName);
        Console.WriteLine($"Путь к {bigFileName}: {f.FullName}");

        // ЧАСТЬ 2
        static double ToGb(long bytes)
        {
            return bytes / 1024.0 / 1024.0 / 1024.0;
        }

        try
        {
            DriveInfo[] drives = DriveInfo.GetDrives();

            Console.WriteLine("\nСписок дисков: ");
            foreach (DriveInfo drive in drives)
            {
                Console.WriteLine($"Диск: {drive.Name}");
                Console.WriteLine($"Cвободно: {ToGb(drive.TotalFreeSpace):F2} ГБ");
                Console.WriteLine();
            }
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Error: {ex.Message}");
        }
    }
}