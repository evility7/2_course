using System;

class Program
{
    static void Main()
    {
        Console.WriteLine("Упаковка и распаковка (Boxing/Unboxing)\n");

        // 1. Создаем переменную значимого типа
        int number = 42;
        Console.WriteLine($"Значимый тип int: number = {number}");
        Console.WriteLine($"Хранится в стеке\n");

        // 2. Упаковка (boxing) - значимый тип преобразуется в ссылочный object
        object boxedNumber = number; // значение number копируется из стека в кучу
        Console.WriteLine($"После упаковки: boxedNumber = {boxedNumber}");
        Console.WriteLine($"boxedNumber - это ссылочный тип, хранящийся в куче");
        Console.WriteLine($"Тип boxedNumber: {boxedNumber.GetType()}\n");

        // 3. Попытка изменить исходное число
        number = 100;
        Console.WriteLine($"Изменили исходное number на 100");
        Console.WriteLine($"number = {number}");
        Console.WriteLine($"boxedNumber = {boxedNumber} (не изменилось, т.к. это копия в куче)\n");

        // 4. Распаковка (unboxing) - извлечение значения из объекта в кучe
        int unboxedNumber = (int)boxedNumber; // требуется явное приведение
        Console.WriteLine($"После распаковки: unboxedNumber = {unboxedNumber}");

        // 5. Демонстрация ошибки при неправильной распаковке
        Console.WriteLine("\nОшибка при распаковке");
        object obj = 123; // упакованный int
        Console.WriteLine($"obj = {obj}, тип: {obj.GetType()}");

        try
        {
            // Пытаемся распаковать в другой тип
            double wrongUnbox = (double)obj;
        }
        catch (InvalidCastException ex)
        {
            Console.WriteLine($"Ошибка: {ex.Message}");
            Console.WriteLine("Распаковать можно только в тот тип, который был упакован!");
        }
    }
}
