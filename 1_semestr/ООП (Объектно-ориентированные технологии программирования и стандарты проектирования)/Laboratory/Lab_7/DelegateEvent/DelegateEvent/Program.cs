/*1. Используя Func<T, TResult>, создайте цепочку преобразований (число -> строка -> длина строки).
2. Создайте класс Auction с событием BidPlaced. При новой ставке уведомляйте всех участников. Реализуйте логику повышения ставки.
*/

using System;
using System.Collections.Specialized;

// данные сообщения о ставке (кто, сколько)
class BidEventArgs
{
    public string BidderName { get; } // Имя того, кто ставит
    public decimal BidAmount { get; } // Сумма ставки

    public BidEventArgs(string bidderName, decimal bidAmount)
    {
        BidderName = bidderName;
        BidAmount = bidAmount;
    }
}

class Auction
{
    // объявляем событие
    public event EventHandler<BidEventArgs> BidPlaced;
    public string nameObject {  get; private set; }
    private decimal price { set; get; }

    public Auction(string name, int price)
    {
        this.nameObject = name;
        this.price = price;
    }

    public void PlaceBid(string bidderName, decimal amount)
    {
        if (amount > price)
        {
            price = amount;

            BidPlaced?.Invoke(this, new BidEventArgs(bidderName, amount));
        }
        else
        {
            Console.WriteLine("Отказано ставка слишком мала");
        }
    }

}

public class Person
{
    public string Name { get; set; }

    public Action OnClick { get; set; }

    public void Click()
    {
        OnClick?.Invoke();
    }
}

public delegate double OperationDelegate(double a, double b);

public static class MathOperations
{
    public static double Add(double a, double b)
    {
        Console.WriteLine($"Сложение: {a} + {b} = {a + b}");
        return a + b;
    }

    public static double Subtract(double a, double b)
    {
        Console.WriteLine($"Вычитание: {a} - {b} = {a - b}");
        return a - b;
    }

    public static double Multiply(double a, double b)
    {
        Console.WriteLine($"Умножение: {a} * {b} = {a * b}");
        return a * b;
    }

    public static double Divide(double a, double b)
    {
        if (b == 0)
        {
            throw new DivideByZeroException("Деление на ноль невозможно.");
        }
        Console.WriteLine($"Деление: {a} / {b} = {a / b}");
        return a / b;
    }
}

class Program
{
    static void Main(string[] args)
    {
        
        Console.WriteLine("Вызов всех 4 методов послеедовательно");
        OperationDelegate operations = MathOperations.Add;
        operations += MathOperations.Subtract;
        operations += MathOperations.Multiply;
        operations += MathOperations.Divide;

        // Вызываем цепочку
        double resultAll = operations(10, 2);


        Console.WriteLine("После удаления");
        operations -= MathOperations.Subtract;
        operations -= MathOperations.Multiply;
       
        double resultFiltered = operations(10, 2);





        Person person = new Person();
        person.Name = "Анна";

        Func<string> getName = () => person.Name;


        Func<int, string> numberToString = (x) => $"Число: {x}";

        Func<string, int> getStringLength = (str) => str.Length ;

        int number = 11;
        string str = numberToString(number);
        int lenStr = getStringLength(str);

        Console.WriteLine(str);
        Console.WriteLine(lenStr);

        // 2 задание Event
        Auction auction = new Auction("Retro Car", 10000);

        auction.BidPlaced += (sender, e) =>
        Console.WriteLine($"Участник Илья услышал: {e.BidderName} поставил {e.BidAmount}$!");

        auction.BidPlaced += (sender, e) =>
            Console.WriteLine($"Участник Анна услышала: Ого, новая цена {e.BidAmount}$ от {e.BidderName}!");

        auction.PlaceBid("Иван", 12000);

        auction.PlaceBid("Ольга", 11500);
    }
}