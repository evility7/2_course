/*1. 2.	Реализуйте метод, который принимает два параметра:
 * один по значению, другой по ссылке (ref). Внутри метода
 * присвойте обоим параметрам новые значения. В вызывающем
 * коде создайте переменные, передайте их в метод и выведите
 * после вызова. Объясните, почему одна переменная изменилась,
 * а другая нет. Затем поменяйте параметры местами и объясните,
 * зависит ли результат от порядка передачи.*/

using System;

class Program
{
    static void ModifyValue(int x, ref int y)
    {
        x = 8;
        y = 8;
        Console.WriteLine($"Внутри ModifyValue: x = {x}");
        Console.WriteLine($"Внутри ModifyValueRef (ref): y = {y}");
    }

    static void ModifyValueRevers(ref int x, int y)
    {
        x = 10;
        y = 10;
        Console.WriteLine($"Внутри ModifyValue: x = {x}");
        Console.WriteLine($"Внутри ModifyValueRef (ref): y = {y}");
    }

    static void Main()
    {
        int x = 5, y = 6;
        Console.WriteLine($"До вызова ModifyValue: x = {x}, y = {y}");
        ModifyValue(x, ref y);
        Console.WriteLine($"После вызова ModifyValue: x = {x}, y = {y}\n");

        Console.WriteLine($"До вызова ModifyValue: x = {x}, y = {y}");
        ModifyValueRevers(ref x, y);
        Console.WriteLine($"После вызова ModifyValue: x = {x}, y = {y}\n");
    } 
}