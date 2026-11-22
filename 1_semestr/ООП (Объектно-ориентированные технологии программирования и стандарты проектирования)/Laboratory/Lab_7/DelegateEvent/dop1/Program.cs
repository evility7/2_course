/*Создайте класс MathOperations со статическими методами
 * для арифметических операций (сложение, вычитание, 
 * умножение, деление). Используйте делегат, который позволяет
 * пользователю выбрать, какая операция будет выполнена.
 * Реализуйте возможность последовательного выполнения нескольких
 * операций над числом (как в калькуляторе с памятью).
 * Добавьте возможность отмены последней операции.*/

using System;
using System.Collections.Generic;

namespace CalculatorApp
{
    public delegate double OperationDelegate(double a, double b);

    public static class MathOperations
    {
        public static double Add(double a, double b) => a + b;
        public static double Subtract(double a, double b) => a - b;
        public static double Multiply(double a, double b) => a * b;

        public static double Divide(double a, double b)
        {
            if (b == 0)
            {
                throw new DivideByZeroException("Деление на ноль невозможно.");
            }
            return a / b;
        }
    }

    public class Calculator
    {
        private Stack<double> _history = new Stack<double>();

        public double CurrentValue { get; private set; }

        public Calculator(double initialValue = 0)
        {
            CurrentValue = initialValue;
        }

        public double Execute(OperationDelegate operation, double operand)
        {
            _history.Push(CurrentValue);

            CurrentValue = operation(CurrentValue, operand);
            return CurrentValue;
        }

        public bool Undo()
        {
            if (_history.Count > 0)
            {
                CurrentValue = _history.Pop();
                return true;
            }

            Console.WriteLine("История операций пуста. Отмена невозможна.");
            return false;
        }

        public void Clear(double initialValue = 0)
        {
            _history.Clear();
            CurrentValue = initialValue;
        }
    }

    class Program
    {
        static void Main(string[] args)
        {
            Calculator calc = new Calculator(10);
            Console.WriteLine($"Начальное значение: {calc.CurrentValue}");

            // Подписчики
            OperationDelegate add = MathOperations.Add;
            OperationDelegate subtract = MathOperations.Subtract;
            OperationDelegate multiply = MathOperations.Multiply;
            OperationDelegate divide = MathOperations.Divide;

            Console.WriteLine("\n--- Последовательные операции ---");

            calc.Execute(add, 5);
            Console.WriteLine($"Прибавили 5: {calc.CurrentValue}");

            calc.Execute(multiply, 2); 
            Console.WriteLine($"Умножили на 2: {calc.CurrentValue}");

            calc.Execute(subtract, 4);  
            Console.WriteLine($"Вычли 4: {calc.CurrentValue}");

            calc.Execute(divide, 2);
            Console.WriteLine($"Разделили на 2: {calc.CurrentValue}");

            Console.WriteLine("\n--- Отмена последних операций ---");

            calc.Undo();
            Console.WriteLine($"После 1-й отмены (возврат к 26): {calc.CurrentValue}");

            calc.Undo(); 
            Console.WriteLine($"После 2-й отмены (возврат к 30): {calc.CurrentValue}");

            calc.Execute(add, 10);     
            Console.WriteLine($"\nПрибавили 10: {calc.CurrentValue}");
        }
    }
}