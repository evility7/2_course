/*1. Создайте базовый класс HotelRoom с полями RoomNumber и PricePerNight,
 * виртуальным методом CalculateCost(int nights). Создайте производные классы
 * StandardRoom и Suite (люкс с доплатой 50% за ночь).
2. Добавьте поле IsBooked. В классе Suite переопределите метод так,
чтобы при бронировании от 7 ночей скидка 10%. Добавьте метод BookRoom(int nights),
который помечает комнату забронированной и возвращает стоимость.
*/

using System;

class HotelRoom
{
    public int RoomNumber { get; set; }
    public double PricePerNight { get; set; }
    public bool IsBooked { get; protected set; }

    public HotelRoom(int Room, double Price)
    {
        RoomNumber = Room;
        PricePerNight = Price;
        IsBooked = false;
    }

    public virtual double BookRoom(int CountNight)
    {
        return PricePerNight;
    }
}

class StandardRoom : HotelRoom
{
    public int CountNight;
    public StandardRoom(int Room, double Price, int CountNight)
        : base(Room, Price)
    {
        this.CountNight = CountNight;
    }

    public override double BookRoom(int CountNight)
    {
        IsBooked = true;
        return PricePerNight * CountNight;
    }
}

class Suite : HotelRoom
{
    public int CountNight;
    public Suite(int Room, double Price, int CountNight)
        : base(Room, Price)
    {
        this.CountNight = CountNight;
    }

    public override double BookRoom(int CountNight)
    {
        IsBooked = true;

        if (CountNight > 6)
        {
            return (PricePerNight + PricePerNight * 0.5) * CountNight * 0.9;
        }
        return (PricePerNight + PricePerNight * 0.5) * CountNight;
    }
}

class Program 
{ 
    static void Main()
    {
        StandardRoom standardRoom = new StandardRoom(101, 1000.0, 3);
        Suite suiteShort = new Suite(201, 2000.0, 3);
        Suite suiteLong = new Suite(202, 2000.0, 7);

        Console.WriteLine($"Комната {standardRoom.RoomNumber} забронирована: {standardRoom.IsBooked}");
        Console.WriteLine($"Комната {suiteShort.RoomNumber} забронирована: {suiteShort.IsBooked}");
        Console.WriteLine($"Комната {suiteLong.RoomNumber} забронирована: {suiteLong.IsBooked}\n");

        double costStandard = standardRoom.BookRoom(3);
        Console.WriteLine($"Стандартный номер {standardRoom.RoomNumber} (3 ночи):");
        Console.WriteLine($"Стоимость: {costStandard} руб. | Забронировано: {standardRoom.IsBooked}\n");

        double costSuiteShort = suiteShort.BookRoom(3);
        Console.WriteLine($"Люкс {suiteShort.RoomNumber} (3 ночи, доплата 50%):");
        Console.WriteLine($"Стоимость: {costSuiteShort} руб. | Забронировано: {suiteShort.IsBooked}\n");

        double costSuiteLong = suiteLong.BookRoom(7);
        Console.WriteLine($"Люкс {suiteLong.RoomNumber} (7 ночей, доплата 50% + скидка 10%):");
        Console.WriteLine($"Стоимость: {costSuiteLong} руб. | Забронировано: {suiteLong.IsBooked}\n");
    }
}
