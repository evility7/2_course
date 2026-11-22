/*1.	Напишите программу, которая демонстрирует "парадокс"
 * ссылочных типов. Создайте переменную string original = "text".
 * Присвойте её другой переменной string copy = original. Затем измените copy,
 * добавив к ней символ. Выведите обе переменные. Объясните, почему copy изменилась,
 * а original нет, хотя string - ссылочный тип. Затем проделайте тот же эксперимент
 * с объектом, который хранит число, и объясните разницу в поведении.*/

using System;

class Program
{
    static void Main()
    {
        string original = "text";
        string copy = original;
        Console.WriteLine($"До изменения: original = {original}, copy = {copy}");
        copy = copy + " new"; // выделяется память в куче под новое значение "text new"
        Console.WriteLine($"После изменения: original = {original}, copy = {copy}");

        object originalObj = 10;
        object copyObj = originalObj;
        Console.WriteLine($"До изменения: originalObj = {originalObj}, copyObj = {copyObj}");
        copyObj = (int)copyObj + 5; // выделяется новая память под объкт со значением 15
        Console.WriteLine($"После изменения: originalObj = {originalObj}, copyObj = {copyObj}");
    }
}