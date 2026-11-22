/*Создайте класс Logger, который подсчитывает количество созданных объектов этого класса.
 * Добавьте статическое поле InstanceCount, увеличивающееся при каждом вызове конструктора. 
 * Добавьте статический метод GetInstanceCount(0, возвращающий текущее количество.
 * Продемонстрируйте создание нескольких объектов и вывод счетчика.*/
using System;

    class Logger
    {
        private static int InstanceCount = 0;

        public static int GetInstanceCount()
        {
            return InstanceCount;
        }

        public Logger()
        {
            InstanceCount++;
        }
    }

    class Program
    {
        static void Main()
        {
            Logger log1 = new Logger();
            Console.WriteLine($"Номер объекта - {Logger.GetInstanceCount()}");

            Logger log2 = new Logger();
            Console.WriteLine($"Номер объекта - {Logger.GetInstanceCount()}");

            Logger log3 = new Logger();
            Console.WriteLine($"Номер объекта - {Logger.GetInstanceCount()}");
        }
    }
