/*1. Создайте переменную object obj = 42.
 * Выполните распаковку в long. Обработайте исключение,
 * если оно возникнет. Объясните, почему возникает ошибка.
2. Напишите метод, который принимает два числа по ссылке (ref) и присваивает им их сумму и разность соответственно.
*/
using System;

class Program
{
    static void ModifyValueRef(ref int x, ref int y)
    {
        x = x + y;
        y = x - y;
        Console.WriteLine($"Внутри ModifyValueRef (ref): x = {x}");
        Console.WriteLine($"Внутри ModifyValueRef (ref): y = {y}");
    }
    static void Main()
    {
        object obj = 42;
        try
        {
            int unboxObj = (int)obj;
            Console.WriteLine(unboxObj);
        }
        catch (InvalidCastException ex)
        {
            Console.WriteLine($"Ошибка: {ex.Message}");
            Console.WriteLine("Распаковать можно только в тот тип, который был упакован!");
        }

        int exam = 5;

        try
        {
            object exam_obj = exam;
            Console.WriteLine(exam_obj);
        }
        catch (InvalidCastException ex)
        {
            Console.WriteLine($"Ошибка: {ex.Message}");
            Console.WriteLine("Запаковка данных!");
        }

        // int x = 5, y = 3;
        // Console.WriteLine($"До вызова ModifyValueRef: x = {x}, y = {y}");
        // ModifyValueRef(ref x, ref y);
        // Console.WriteLine($"После вызова ModifyValueRef: x = {x}, y = {y}\n");
    }
}