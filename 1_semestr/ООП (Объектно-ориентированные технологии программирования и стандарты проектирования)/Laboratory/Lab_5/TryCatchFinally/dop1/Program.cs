/*
 Создайте класс Calculator с методами Add, Subtract,
Multiply, Divide. В методе Divide выбрасывайте
DivideByZeroException при делении на ноль. Добавьте
пользовательский интерфейс, который запрашивает операцию 
и числа, обрабатывает все возможные исключения 
(неверный ввод, деление на ноль, переполнение).
Программа должна продолжать работу после ошибки.*/
using System;
class Calculator
{
    public static double Add(double a, double b)
    {
        double result = a + b;
        if (double.IsInfinity(result))
            throw new OverflowException("Результат операции выходит за пределы допустимого диапазона чисел.");
        return result;
    }

    public static double Subtract(double a, double b)
    {
        double result = a - b;
        if (double.IsInfinity(result))
            throw new OverflowException("Результат операции выходит за пределы допустимого диапазона чисел.");
        return result;
    }

    public static double Multiply(double a, double b)
    {
        double result = a * b;
        if (double.IsInfinity(result))
            throw new OverflowException("Результат операции выходит за пределы допустимого диапазона чисел.");
        return result;
    }

    public static double Divide(double a, double b)
    {
        if (b == 0)
        {
            throw new DivideByZeroException("Ошибка: Деление на ноль невозможно!");
        }

        double result = a / b;
        if (double.IsInfinity(result))
            throw new OverflowException("Результат операции выходит за пределы допустимого диапазона чисел.");
        return result;
    }
}

class Program
{
    static void Main()
    {
        Console.WriteLine("Простой калькулятор");

        while (true)
        {
            try
            {
                Console.WriteLine("\n----------------------------------");
                Console.Write("Введите операцию (+, -, *, /) или 'exit' для выхода: ");
                string op = Console.ReadLine()?.Trim();

                if (string.Equals(op, "exit", StringComparison.OrdinalIgnoreCase))
                {
                    Console.WriteLine("Завершение работы программы...");
                    break;
                }

                if (op != "+" && op != "-" && op != "*" && op != "/")
                {
                    throw new ArgumentException("Неизвестная операция! Допустимы только +, -, *, /");
                }

                Console.Write("Введите первое число: ");
                double num1 = ReadNumber();

                Console.Write("Введите второе число: ");
                double num2 = ReadNumber();

                double result = 0;

                switch (op)
                {
                    case "+":
                        result = Calculator.Add(num1, num2);
                        break;
                    case "-":
                        result = Calculator.Subtract(num1, num2);
                        break;
                    case "*":
                        result = Calculator.Multiply(num1, num2);
                        break;
                    case "/":
                        result = Calculator.Divide(num1, num2);
                        break;
                }

                Console.WriteLine($"Результат: {result}");
            }
            // Обработка деления на ноль
            catch (DivideByZeroException ex)
            {
                Console.WriteLine($"Исключение {ex.Message}");
            }
            // Обработка переполнения (слишком большие/маленькие числа)
            catch (OverflowException ex)
            {
                Console.WriteLine($"Исключение {ex.Message}");
            }
            // Обработка неверного ввода числа
            catch (FormatException ex)
            {
                Console.WriteLine($"Исключение {ex.Message}");
            }
            // Обработка некорректной операции
            catch (ArgumentException ex)
            {
                Console.WriteLine($"Исключение {ex.Message}");
            }
            // Ловля всех остальных непредвиденных ошибок
            catch (Exception ex)
            {
                Console.WriteLine($"Неизвестная ошибка {ex.Message}");
            }
        }
    }
    static double ReadNumber()
    {
        string input = Console.ReadLine();

        return Convert.ToDouble(input);
    }
}