using System;
using System.Collections.Generic;
using System.Collections.Immutable;
using System.ComponentModel.DataAnnotations;
using System.Reflection;

// атрибут приоритета
[AttributeUsage(AttributeTargets.Method, AllowMultiple = false)]
class PriorityAttribute : Attribute
{

    public int Priority;

    public PriorityAttribute(int priority)
    {
        Priority = priority;
    }
}

[AttributeUsage(AttributeTargets.Field, AllowMultiple = false)]
class RangeAttribute : Attribute
{

    public int MinNumber;
    public int MaxNumber;

    public RangeAttribute(int min, int max)
    {
        MinNumber = min;
        MaxNumber = max;
    }
}

public static class RangeValidator
{
    public static bool Validate(object obj)
    {
        if (obj == null) return false;

        foreach (var field in obj.GetType().GetFields())
        {
            var attr = field.GetCustomAttribute<RangeAttribute>();
            if (attr != null)
            {

                int val = Convert.ToInt32(field.GetValue(obj));
                if (val < attr.MinNumber || val > attr.MaxNumber)
                    return false;
            }
        }
        return true;
    }
}

public static class Runner
{
    // метод вызова
    public static void Run(object obj)
    {
        MethodInfo[] methods = obj.GetType().GetMethods(BindingFlags.Instance | BindingFlags.Public);

        Array.Sort(methods, (a, b) =>
        {
            var el1 = a.GetCustomAttribute<PriorityAttribute>()?.Priority ?? int.MaxValue;
            var el2 = b.GetCustomAttribute<PriorityAttribute>()?.Priority ?? int.MaxValue;
            return el1.CompareTo(el2);
        });

        foreach (MethodInfo method in methods)
        {
            if (method.GetCustomAttribute<PriorityAttribute>() != null)
            {
                method.Invoke(obj, null);
            }
        }
    }
}

public class Sample
{
    [Range(18, 65)]
    public int Age;

    public Sample(int age) => Age = age;

    [Priority(3)]
    public void Step3() => Console.WriteLine("Шаг 3 (приоритет 3)");

    [Priority(1)]
    public void Step1() => Console.WriteLine("Шаг 1 (приоритет 1)");

    [Priority(2)]
    public void Step2() => Console.WriteLine("Шаг 2 (приоритет 2)");
}

class Program
{
    static void Main()
    {
        var validObj = new Sample(25);
        var invalidObj = new Sample(10); // Выходит за диапазон [18, 65]

        Console.WriteLine("Вызов методов по приоритету ");
        Runner.Run(validObj);

        Console.WriteLine("\n Проверка диапазонов");
        Console.WriteLine($"validObj (Age = 25): {RangeValidator.Validate(validObj)}");     // True
        Console.WriteLine($"invalidObj (Age = 10): {RangeValidator.Validate(invalidObj)}"); // False
    }
}