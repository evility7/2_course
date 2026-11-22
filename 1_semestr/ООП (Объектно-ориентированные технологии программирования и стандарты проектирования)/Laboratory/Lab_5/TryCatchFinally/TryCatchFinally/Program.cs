/*1. Напишите программу, которая выполняет арифметические операции
 * над двумя числами. Используйте switch для выбора операции.
 * Обработайте исключение при неизвестной операции.
2. Создайте собственное исключение InvalidPhoneNumberException.
Напишите метод ValidatePhone, который проверяет, что номер
содержит только цифры и имеет определенную длину.
*/

using System;

class InvalidPhoneNumberException : Exception
{
    // Конструктор по умолчанию
    public InvalidPhoneNumberException() : base() { }

    // Конструктор с сообщением
    public InvalidPhoneNumberException(string message) : base(message) { }

    // Конструктор с сообщением и внутренним исключением
    public InvalidPhoneNumberException(string message, Exception inner) : base(message, inner) { }
}

class Program
{
    const int NUMERLEN = 12;
    static void ValidatePhone(string number)
    {
        InvalidPhoneNumberException ex_len = new InvalidPhoneNumberException(
                "ERROR: Некорректная длина номера!");
        if (number.Length != NUMERLEN) throw ex_len;

        for (int i = 0; i < number.Length; i++)
        {
            if (!char.IsDigit(number[i]))
            {
                InvalidPhoneNumberException ex_sym = new InvalidPhoneNumberException(
        "ERROR: Недопустимый символ!");
                throw ex_sym;
            }
        }
    }

    static int Calculator(int x, int y, char opperation)
    {
        switch (opperation)
        {
            case '+':
                return x + y;
            case '-':
                return x - y;
            case '*':
                return x * y;
            case '/':
                if (y == 0) throw new DivideByZeroException();
                return x / y;
            default:
                throw new ArgumentException("ERROR: Неизвестная операция!");
        }
    }

    static void Main()
    {
        // Проверка калькулятора
        try
        {
            int result = Calculator(2, 3, 'N');
        }
        catch (Exception e)
        {
            Console.WriteLine(e.Message);
        }

        // Проверка валидации номера
        try
        {
            ValidatePhone("375623456789023456");
        }
        catch (InvalidPhoneNumberException e)
        {
            Console.WriteLine(e.Message);
        }

        finally
        {
            Console.WriteLine("Код проверен!");
            Console.ReadKey();
        }
    }
}