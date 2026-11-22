using System;
using System.IO;

class Program
{
    static void Main()
    {
        Console.WriteLine("Работа с классом DriveInfo\n");

        // Получаем список всех дисков
        DriveInfo[] drives = DriveInfo.GetDrives();
        Console.WriteLine($"Найдено дисков: {drives.Length}\n");

        foreach (DriveInfo drive in drives)
        {
            Console.WriteLine($"Диск: {drive.Name}");
            Console.WriteLine($" Тип: {drive.DriveType}");

            // Проверяем готовность диска перед чтением свойств
            if (drive.IsReady)
            {
                Console.WriteLine($" Метка тома: {drive.VolumeLabel}");
                Console.WriteLine($" Файловая система: {drive.DriveFormat}");
                Console.WriteLine($" Общий размер: {ToGb(drive.TotalSize):F2} ГБ");
                Console.WriteLine($" Свободно: {ToGb(drive.TotalFreeSpace):F2} ГБ");
                Console.WriteLine($" Доступно пользователю: {ToGb(drive.AvailableFreeSpace):F2} ГБ");

                if (drive.TotalSize > 0)
                {
                    double usedPercent = 100.0 * (drive.TotalSize - drive.TotalFreeSpace) / drive.TotalSize;
                    Console.WriteLine($" Занято: {usedPercent:F1} %");
                }
            }
            else
            {
                Console.WriteLine("  Диск не готов (нет носителя)");
            }

            Console.WriteLine();
        }

        // Определяем диск, на котором находится текущий каталог
        string currentPath = Directory.GetCurrentDirectory();
        DriveInfo currentDrive = new DriveInfo(Path.GetPathRoot(currentPath));
        Console.WriteLine($"Текущий каталог: {currentPath}");
        Console.WriteLine($"Находится на диске: {currentDrive.Name}");

        // Перевод байтов в гигабайты
        static double ToGb(long bytes)
        {
            return bytes / 1024.0 / 1024.0 / 1024.0;
        }

    }
}


