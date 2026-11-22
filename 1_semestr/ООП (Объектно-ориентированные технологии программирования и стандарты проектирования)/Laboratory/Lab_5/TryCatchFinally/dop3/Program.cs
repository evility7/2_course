/*Создайте класс CalculatorWithHistory, который хранит
 * историю выполненных операций. Каждая операция должна
 * быть обратимой. При возникновении исключения во время
 * выполнения операции, все изменения должны быть откачены,
 * а в историю должна быть добавлена запись об ошибке.
 * Используйте вложенные try-catch и собственные исключения
 * для разных типов ошибок
*/

using System;
using System.Collections.Generic;

// Базовое исключение для ошибок калькулятора
public class CalculatorException : Exception
{
    public CalculatorException(string message) : base(message) { }
    public CalculatorException(string message, Exception inner) : base(message, inner) { }
}

// Ошибка деления на ноль
public class DivideByZeroCalculatorException : CalculatorException
{
    public DivideByZeroCalculatorException(string message) : base(message) { }
}

// Ошибка переполнения
public class OverflowCalculatorException : CalculatorException
{
    public OverflowCalculatorException(string message, Exception inner) : base(message, inner) { }
}

// Ошибка некорректного ввода или операции
public class InvalidOperationCalculatorException : CalculatorException
{
    public InvalidOperationCalculatorException(string message) : base(message) { }
}

public class HistoryItem
{
    public string Operation { get; }
    public double PreviousResult { get; }
    public double NewResult { get; }
    public bool IsSuccess { get; }
    public string ErrorMessage { get; }

    public HistoryItem(string operation, double prevResult, double newResult)
    {
        Operation = operation;
        PreviousResult = prevResult;
        NewResult = newResult;
        IsSuccess = true;
        ErrorMessage = null;
    }

    public HistoryItem(string operation, double prevResult, string errorMessage)
    {
        Operation = operation;
        PreviousResult = prevResult;
        NewResult = prevResult;
        IsSuccess = false;
        ErrorMessage = errorMessage;
    }

    public override string ToString()
    {
        if (IsSuccess)
            return $"[Успех] {Operation} | Баланс до: {PreviousResult} -> После: {NewResult}";

        return $"[Откат]  {Operation} | Ошибка: {ErrorMessage} (Значение сохранено: {PreviousResult})";
    }
}

public class CalculatorWithHistory
{
    public double CurrentResult { get; private set; }
    private readonly List<HistoryItem> _history = new List<HistoryItem>();

    public CalculatorWithHistory(double initialValue = 0)
    {
        CurrentResult = initialValue;
    }

    public IReadOnlyList<HistoryItem> GetHistory() => _history.AsReadOnly();

    public void Execute(char operation, double value)
    {
        double previousValue = CurrentResult;
        string opDescription = $"{previousValue} {operation} {value}";

        // Внутренний блок try-catch: Выполнение математической операции и откат
        try
        {
            switch (operation)
            {
                case '+':
                    CurrentResult = ExecuteAdd(CurrentResult, value);
                    break;
                case '-':
                    CurrentResult = ExecuteSubtract(CurrentResult, value);
                    break;
                case '*':
                    CurrentResult = ExecuteMultiply(CurrentResult, value);
                    break;
                case '/':
                    CurrentResult = ExecuteDivide(CurrentResult, value);
                    break;
                default:
                    throw new InvalidOperationCalculatorException($"Операция '{operation}' не поддерживается!");
            }

            // Если операция прошла успешно — добавляем в историю
            _history.Add(new HistoryItem(opDescription, previousValue, CurrentResult));
        }
        catch (CalculatorException ex)
        {
            // ОТКАТ ИЗМЕНЕНИЙ: возвращаем значение к состоянию до ошибки
            CurrentResult = previousValue;

            // Фиксируем сбой в истории
            _history.Add(new HistoryItem(opDescription, previousValue, ex.Message));

            // Пробрасываем исключение наверх для внешней обработки в вызывающем коде
            throw;
        }
    }

    private double ExecuteAdd(double a, double b)
    {
        try
        {
            double res = checked(a + b);
            if (double.IsInfinity(res)) throw new OverflowException();
            return res;
        }
        catch (OverflowException ex)
        {
            throw new OverflowCalculatorException("Переполнение при сложении!", ex);
        }
    }

    private double ExecuteSubtract(double a, double b)
    {
        try
        {
            double res = checked(a - b);
            if (double.IsInfinity(res)) throw new OverflowException();
            return res;
        }
        catch (OverflowException ex)
        {
            throw new OverflowCalculatorException("Переполнение при вычитании!", ex);
        }
    }

    private double ExecuteMultiply(double a, double b)
    {
        try
        {
            double res = checked(a * b);
            if (double.IsInfinity(res)) throw new OverflowException();
            return res;
        }
        catch (OverflowException ex)
        {
            throw new OverflowCalculatorException("Переполнение при умножении!", ex);
        }
    }

    private double ExecuteDivide(double a, double b)
    {
        if (b == 0)
        {
            throw new DivideByZeroCalculatorException("Ошибка: Деление на 0 невозможно!");
        }

        try
        {
            double res = checked(a / b);
            if (double.IsInfinity(res)) throw new OverflowException();
            return res;
        }
        catch (OverflowException ex)
        {
            throw new OverflowCalculatorException("Переполнение при делении!", ex);
        }
    }
}

class Program
{
    static void Main()
    {
        Console.WriteLine("Калькулятор с историей и откатом транзакций\n");

        CalculatorWithHistory calc = new CalculatorWithHistory(10);

        // Список тестовых операций (включая заведомо ошибочные)
        var testOperations = new (char op, double val)[]
        {
            ('+', 5),            // 10 + 5 = 15 (Успех)
            ('*', 2),            // 15 * 2 = 30 (Успех)
            ('/', 0),            // Ошибка: деление на 0 (Откат к 30)
            ('-', 10),           // 30 - 10 = 20 (Успех)
            ('^', 3),            // Ошибка: неизвестная операция (Откат к 20)
            ('*', double.MaxValue) // Ошибка: переполнение (Откат к 20)
        };

        foreach (var (op, val) in testOperations)
        {
            // Внешний try-catch: Обработка исключений в вызывающем коде
            try
            {
                calc.Execute(op, val);
            }
            catch (DivideByZeroCalculatorException ex)
            {
                Console.WriteLine($"Перехвачено в Main {ex.Message}");
            }
            catch (OverflowCalculatorException ex)
            {
                Console.WriteLine($"Перехвачено в Main {ex.Message}");
            }
            catch (InvalidOperationCalculatorException ex)
            {
                Console.WriteLine($"Перехвачено в Main {ex.Message}");
            }
            catch (CalculatorException ex)
            {
                Console.WriteLine($"Перехвачено в Main Ошибка калькулятора: {ex.Message}");
            }
        }

        Console.WriteLine("\nИСТОРИЯ ОПЕРАЦИЙ");
        foreach (var item in calc.GetHistory())
        {
            Console.WriteLine(item);
        }

        Console.WriteLine($"\nФинальное значение калькулятора: {calc.CurrentResult}");
        Console.ReadKey();
    }
}