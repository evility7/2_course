/*Создайте программу для синхронизации двух папок. 
 * Программа должна сравнивать содержимое двух папок 
 * и копировать из источника в приемник все файлы, 
 * которые отсутствуют в приемнике. Добавьте возможность 
 * удаления файлов в приемнике, которых нет в источнике.
 */

using System;
using System.IO;
using System.Linq;

class Program
{
    static void Main()
    {
        string src = @"C:\Source";  // Откуда
        string dst = @"C:\Target";  // Куда

        if (!Directory.Exists(dst)) Directory.CreateDirectory(dst);

        // ПОЛУЧАЕМ СПИСКИ ИМЕН ФАЙЛОВ
        var srcFiles = Directory.GetFiles(src).Select(Path.GetFileName).ToHashSet();
        var dstFiles = Directory.GetFiles(dst).Select(Path.GetFileName).ToHashSet();

        // КОПИРУЕМ
        foreach (var name in srcFiles)
        {
            string srcPath = Path.Combine(src, name);
            string dstPath = Path.Combine(dst, name);

            if (!dstFiles.Contains(name) || File.GetLastWriteTime(srcPath) > File.GetLastWriteTime(dstPath))
            {
                File.Copy(srcPath, dstPath, true);
                Console.WriteLine($"Скопирован: {name}");
            }
        }

        // УДАЛЯЕМ
        foreach (var name in dstFiles.Where(name => !srcFiles.Contains(name)))
        {
            File.Delete(Path.Combine(dst, name));
            Console.WriteLine($"Удален: {name}");
        }

        Console.WriteLine("Готово!");
    }
}
