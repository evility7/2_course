using System;
using System.Collections.Generic;
using System.Linq;

namespace HotelBooking;

public enum RoomType { Standard, HalfLux, Lux }

public class Room
{
    public int Number { get; }
    public RoomType Type { get; }
    public decimal PricePerNight { get; }

    public Room(int number, RoomType type)
    {
        Number = number; Type = type;
        PricePerNight = type switch
        {
            RoomType.Standard => 3000m,
            RoomType.HalfLux => 4500m,
            RoomType.Lux => 7000m,
            _ => throw new ArgumentOutOfRangeException(nameof(type))
        };
    }

    public override string ToString() => $"№{Number} ({Type}, {PricePerNight:F0} руб./ночь)";
}

public class Guest
{
    public string FullName { get; }
    public string Phone { get; }
    public Guest(string fullName, string phone) { FullName = fullName; Phone = phone; }
}

// Дополнительная услуга
public class Service
{
    public string Name { get; }
    public decimal Price { get; }
    public bool PerNight { get; } // true — цена за каждую ночь, false — разовая

    public Service(string name, decimal price, bool perNight)
    {
        Name = name; Price = price; PerNight = perNight;
    }

    public static Service Breakfast => new("Завтрак", 500m, true);
    public static Service Transfer => new("Трансфер", 1500m, false);
    public static Service Spa => new("СПА", 2500m, false);
}

public enum PaymentStatus { Pending, Paid, Refunded }

public class Payment
{
    public decimal Amount { get; }
    public PaymentStatus Status { get; private set; } = PaymentStatus.Pending;

    public Payment(decimal amount) => Amount = amount;

    public void Pay() => Status = PaymentStatus.Paid;
    public void Refund() { if (Status == PaymentStatus.Paid) Status = PaymentStatus.Refunded; }
}

public enum BookingStatus { Active, Cancelled }

public class Booking
{
    private static int _nextId = 1;
    private readonly List<Service> _services = new();

    public int Id { get; } = _nextId++;
    public Guest Guest { get; }
    public Room Room { get; }
    public DateTime CheckIn { get; }
    public DateTime CheckOut { get; }
    public BookingStatus Status { get; private set; } = BookingStatus.Active;
    public IReadOnlyList<Service> Services => _services;
    public Payment? Payment { get; private set; }

    public int Nights => (CheckOut - CheckIn).Days;

    public decimal Total =>
        Room.PricePerNight * Nights +
        _services.Sum(s => s.PerNight ? s.Price * Nights : s.Price);

    public Booking(Guest guest, Room room, DateTime checkIn, DateTime checkOut)
    {
        Guest = guest; Room = room; CheckIn = checkIn; CheckOut = checkOut;
    }

    public void AddService(Service service)
    {
        if (Status != BookingStatus.Active)
            throw new InvalidOperationException("Бронь отменена");
        _services.Add(service);
    }

    public void Pay()
    {
        Payment = new Payment(Total);
        Payment.Pay();
    }

    public void Cancel()
    {
        Status = BookingStatus.Cancelled;
        Payment?.Refund();
    }

    // пересечение интервалов [CheckIn, CheckOut)
    public bool Overlaps(DateTime from, DateTime to) =>
        Status == BookingStatus.Active && from < CheckOut && to > CheckIn;
}

public class Hotel
{
    private readonly List<Room> _rooms = new();
    private readonly List<Booking> _bookings = new();

    public string Name { get; }
    public IReadOnlyList<Booking> Bookings => _bookings;

    public Hotel(string name) => Name = name;

    public void AddRoom(Room room) => _rooms.Add(room);

    public bool IsAvailable(Room room, DateTime from, DateTime to) =>
        !_bookings.Any(b => b.Room.Number == room.Number && b.Overlaps(from, to));

    public List<Room> FindAvailable(DateTime from, DateTime to, RoomType? type = null) =>
        _rooms.Where(r => (type == null || r.Type == type) && IsAvailable(r, from, to)).ToList();

    public Booking Book(Guest guest, Room room, DateTime from, DateTime to)
    {
        if (to <= from) throw new ArgumentException("Дата выезда должна быть позже даты заезда");
        if (!IsAvailable(room, from, to))
            throw new InvalidOperationException($"Номер {room.Number} занят на выбранные даты");

        var booking = new Booking(guest, room, from, to);
        _bookings.Add(booking);
        return booking;
    }

    public void Cancel(int bookingId)
    {
        var b = _bookings.FirstOrDefault(x => x.Id == bookingId)
                ?? throw new KeyNotFoundException("Бронь не найдена");
        b.Cancel();
    }
}

public static class Program
{
    public static void Main()
    {
        var hotel = new Hotel("Гранд Отель");
        hotel.AddRoom(new Room(101, RoomType.Standard));
        hotel.AddRoom(new Room(102, RoomType.Standard));
        hotel.AddRoom(new Room(201, RoomType.HalfLux));
        hotel.AddRoom(new Room(301, RoomType.Lux));

        var from = new DateTime(2026, 11, 10);
        var to = new DateTime(2026, 11, 13);

        Console.WriteLine($"Свободные номера {from:dd.MM} – {to:dd.MM}:");
        hotel.FindAvailable(from, to).ForEach(r => Console.WriteLine("  " + r));

        // Бронирование
        var guest = new Guest("Мария Иванова", "+7 900 123-45-67");
        var room = hotel.FindAvailable(from, to, RoomType.HalfLux).First();
        var booking = hotel.Book(guest, room, from, to);
        booking.AddService(Service.Breakfast);
        booking.AddService(Service.Transfer);
        booking.AddService(Service.Spa);
        booking.Pay();

        Console.WriteLine($"\nБронь №{booking.Id}: {guest.FullName}, номер {room.Number}, {booking.Nights} ноч.");
        foreach (var s in booking.Services)
            Console.WriteLine($"  услуга: {s.Name} ({s.Price:F0} руб.{(s.PerNight ? "/ночь" : "")})");
        Console.WriteLine($"Итого: {booking.Total:F2} руб. Оплата: {booking.Payment!.Status}");

        // Проверка доступности
        Console.WriteLine($"\nСвободно после брони: {hotel.FindAvailable(from, to).Count} номера");
        try { hotel.Book(guest, room, from.AddDays(1), to.AddDays(1)); }
        catch (InvalidOperationException ex) { Console.WriteLine("Ошибка: " + ex.Message); }

        // Отмена
        hotel.Cancel(booking.Id);
        Console.WriteLine($"\nБронь отменена. Статус оплаты: {booking.Payment.Status}");
        Console.WriteLine($"Свободно после отмены: {hotel.FindAvailable(from, to).Count} номера");
    }
}