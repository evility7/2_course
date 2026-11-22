/*1. Создайте структуру TrainSchedule с полями: номер поезда, станция отправления,
 * станция прибытия, время отправления, время в пути. Реализуйте метод для расчета
 * времени прибытия. Создайте массив из 5 поездов и найдите самый быстрый.
2. Создайте перечисление CoffeeSize (Small=1, Medium=2, Large=3) и CoffeeType
(Espresso, Americano, Latte, Cappuccino). Напишите метод,
который принимает тип и размер и возвращает итоговую цену (базовые цены задайте сами).
*/

using System;
using static System.Runtime.InteropServices.JavaScript.JSType;

// 1 Задание
struct TrainSchedule
{
    public int numberTrain;
    public string Start;
    public string End;
    public DateTime StartTime;
    public TimeSpan wayTime;

    public TrainSchedule(int numberTrain, string Start, string End, DateTime StartTime, TimeSpan wayTime) {
        this.numberTrain = numberTrain;
        this.Start = Start; 
        this.End = End;
        this.StartTime = StartTime;
        this.wayTime = wayTime;
    }

    public DateTime GetEndTime()
    {
        return (StartTime + wayTime);
    }

    public void getInfo()
    {
        Console.WriteLine("Данные поездки");
        Console.WriteLine($"Поезд: {numberTrain}\n" +
            $"Станция отправления: {Start}\n" +
            $"Станция прибытия: {End}\n" +
            $"Время отправления: {StartTime}\n" +
            $"Время в пути: {wayTime:%h}ч {wayTime:%m}м\n" +
            $"Время прибытия: {GetEndTime():dd.MM HH:mm}\n");
    }
}

// 2 Задание

public enum CoffeeSize { 
    Small = 1, 
    Medium = 2, 
    Large = 3 
}

public enum CoffeeType
{
    Espresso = 3, 
    Americano = 4, 
    Latte = 6, 
    Cappuccino = 5
}

class Program
{

    public static double GetCoffeePrice (CoffeeType type, CoffeeSize size)
    {
        double basePrice = (double)type;

        double sizeBonus = size switch
        {
            CoffeeSize.Small => 0.0,
            CoffeeSize.Medium => 1.5, // +1.5 руб за средний
            CoffeeSize.Large => 3.0,  // +3.0 руб за большой
            _ => 0.0
        };

        return basePrice + sizeBonus;
    }
    static void Main()
    {
        DateTime today = DateTime.Today;
        TrainSchedule[] trains = new TrainSchedule[]
      {
            new TrainSchedule(101, "Минск", "Брест", today.AddHours(8).AddMinutes(30), new TimeSpan(3, 15, 0)),
            new TrainSchedule(202, "Гомель", "Минск", today.AddHours(14).AddMinutes(15), new TimeSpan(4, 5, 0)),
            new TrainSchedule(303, "Гродно", "Витебск", today.AddHours(22).AddMinutes(0), new TimeSpan(8, 45, 0)),
            new TrainSchedule(404, "Минск", "Могилев", today.AddHours(11).AddMinutes(10), new TimeSpan(2, 50, 0)), // Самый быстрый
            new TrainSchedule(505, "Полоцк", "Минск", today.AddHours(6).AddMinutes(0), new TimeSpan(3, 30, 0))
      };

        Console.WriteLine("Список всех поездов:");
        foreach (var train in trains)
        {
            train.getInfo();
        }

        // Поиск самого быстрого поезда
        TrainSchedule fastestTrain = trains[0];
        for (int i = 1; i < trains.Length; i++)
        {
            if (trains[i].wayTime < fastestTrain.wayTime)
            {
                fastestTrain = trains[i];
            }
        }

        Console.WriteLine("\n--- Самый быстрый поезд ---");
        fastestTrain.getInfo();

        CoffeeType coffee = CoffeeType.Latte; // Базовая цена: 6
        CoffeeSize size = CoffeeSize.Large;   // Доплата: 3

        Console.WriteLine($"Цена за {size} {coffee}: {GetCoffeePrice(coffee, size)} руб.");
    }
}