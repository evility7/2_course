/*
 * 1. Создайте класс Order с полями orderId, customer, amount. 
 * Добавьте методы Process() и Cancel(). Используя рефлексию, 
 * определите, есть ли у класса статические методы.
2. Получите список всех свойств класса Order и выведите их типы.
 */

using System;
using System.Diagnostics.Metrics;
using System.Reflection;

class Order
{
    static public int counter = 0;
    public int orderId { get; set; }
    public string customer { get; set; }
    public decimal amount { get; set; }

    public Order(int id, string customer, decimal amount)
    {
        orderId=id;
        this.customer=customer;
        this.amount=amount;
        counter++;
    }

    public static int TotalOrdersCount() {
        return counter;
    }
    public void Process()
    {
        Console.WriteLine($"Заказ #{orderId} для {customer} на сумму {amount} BYN успешно обработан.");
    }

    public void Cancel()
    {
        Console.WriteLine($"Заказ #{orderId} отменен.");
    }
}

class Program
{
    static void Main()
    {
        Type type = typeof( Order );

        // Задание 1

        MethodInfo[] methods = type.GetMethods(BindingFlags.Instance | BindingFlags.Public | BindingFlags.Static);

        bool hasStatic = false;

        foreach (var item in methods)
        {
            if (item.IsStatic)
            {
                hasStatic = true;
                Console.WriteLine($"Найден статический метод: {item.Name}");
            }
        }

        if (!hasStatic) {
            Console.WriteLine("У класса Order НЕТ статических методов.");
        }

        // Задание 2
        Console.WriteLine();

        PropertyInfo[] properties = type.GetProperties(
            BindingFlags.Public |
            BindingFlags.NonPublic |
            BindingFlags.Instance |
            BindingFlags.Static);

        foreach (var property in properties)
        {
            Console.WriteLine($"Cвойство: {property.Name} Тип: {property.PropertyType}");
        }
    }
}