/*Создайте класс Calculator со статическими методами для арифметических операций (Add, Subtract, Multiply, Divide).
 * Добавьте нестатическое поле history(строка), которое хранит последнюю выполненную операцию.
 * В каждом методе обновляйте историю. Продемонстрируйте работу.*/
using System;

class Calculator
{
    public string history = "История пуста";

    public static double Add(double a, double b, Calculator calc)
    {
        double result = a + b;
        calc.history = $"{a} + {b} = {result}";
        return result;
    }

    public static double Subtract(double a, double b, Calculator calc)
    {
        double result = a - b;
        calc.history = $"{a} - {b} = {result}";
        return result;
    }

    public static double Multiply(double a, double b, Calculator calc)
    {
        double result = a * b;
        calc.history = $"{a} * {b} = {result}";
        return result;
    }

    public static double Divide(double a, double b, Calculator calc)
    {
        if (b == 0)
        {
            calc.history = $"Ошибка: Деление {a} на ноль";
            Console.WriteLine("Ошибка: Деление на ноль!");
            return double.NaN;
        }
        double result = a / b;
        calc.history = $"{a} / {b} = {result}";
        return result;
    }
}

class Program
{
    static void Main()
    {
        Calculator myCalc = new Calculator();

        Console.WriteLine($"Начальное состояние истории: {myCalc.history}\n");

        double res1 = Calculator.Add(10, 5, myCalc);
        Console.WriteLine($"Результат сложения: {res1}");
        Console.WriteLine($"Последняя операция: {myCalc.history}\n");

        double res2 = Calculator.Multiply(4, 3, myCalc);
        Console.WriteLine($"Результат умножения: {res2}");
        Console.WriteLine($"Последняя операция: {myCalc.history}\n");

        Calculator.Divide(8, 0, myCalc);
        Console.WriteLine($"Последняя операция: {myCalc.history}\n");
    }
}
