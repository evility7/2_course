using System;
using System.Collections.Generic;
using System.Linq;

namespace OnlineShop;

// ---------- Товар ----------
public class Product
{
    public int Id { get; }
    public string Name { get; }
    public decimal Price { get; }

    public Product(int id, string name, decimal price)
    {
        Id = id; Name = name; Price = price;
    }
}

// ---------- Покупатель ----------
public class Customer
{
    public string Name { get; }
    public string Email { get; }
    public int OrdersCount { get; set; }

    // постоянный клиент: 3 и более оформленных заказа
    public bool IsRegular => OrdersCount >= 3;

    public Customer(string name, string email, int ordersCount = 0)
    {
        Name = name; Email = email; OrdersCount = ordersCount;
    }
}

// ---------- Позиция корзины ----------
public class CartItem
{
    public Product Product { get; }
    public int Quantity { get; set; }
    public decimal Total => Product.Price * Quantity;

    public CartItem(Product product, int quantity)
    {
        Product = product; Quantity = quantity;
    }
}

// ---------- Корзина ----------
public class Cart
{
    private readonly List<CartItem> _items = new();

    public Customer Customer { get; }
    public IReadOnlyList<CartItem> Items => _items;
    public int TotalQuantity => _items.Sum(i => i.Quantity);
    public decimal Subtotal => _items.Sum(i => i.Total);

    public Cart(Customer customer) => Customer = customer;

    public void Add(Product product, int quantity = 1)
    {
        if (quantity <= 0) throw new ArgumentException("Количество должно быть > 0");
        var item = _items.FirstOrDefault(i => i.Product.Id == product.Id);
        if (item != null) item.Quantity += quantity;
        else _items.Add(new CartItem(product, quantity));
    }

    public void Remove(int productId) => _items.RemoveAll(i => i.Product.Id == productId);

    public void Clear() => _items.Clear();
}

// ---------- Скидки (наследование) ----------
public abstract class Discount
{
    public string Name { get; }
    protected Discount(string name) => Name = name;

    /// <summary>Возвращает сумму скидки для корзины.</summary>
    public abstract decimal Calculate(Cart cart);
}

public class PercentDiscount : Discount
{
    private readonly decimal _percent;
    public PercentDiscount(decimal percent) : base($"Процентная скидка {percent}%") => _percent = percent;

    public override decimal Calculate(Cart cart) => cart.Subtotal * _percent / 100m;
}

public class FixedDiscount : Discount
{
    private readonly decimal _amount;
    public FixedDiscount(decimal amount) : base($"Фиксированная скидка {amount} руб.") => _amount = amount;

    public override decimal Calculate(Cart cart) => Math.Min(_amount, cart.Subtotal);
}

public class QuantityDiscount : Discount
{
    private readonly int _minQuantity;
    private readonly decimal _percent;

    public QuantityDiscount(int minQuantity, decimal percent)
        : base($"Скидка {percent}% за {minQuantity}+ товаров")
    {
        _minQuantity = minQuantity; _percent = percent;
    }

    public override decimal Calculate(Cart cart) =>
        cart.TotalQuantity >= _minQuantity ? cart.Subtotal * _percent / 100m : 0m;
}

public class LoyaltyDiscount : Discount
{
    private readonly decimal _percent;
    public LoyaltyDiscount(decimal percent) : base($"Скидка постоянному клиенту {percent}%") => _percent = percent;

    public override decimal Calculate(Cart cart) =>
        cart.Customer.IsRegular ? cart.Subtotal * _percent / 100m : 0m;
}

// ---------- Оплата ----------
public enum PaymentMethod { Card, Cash, Online }
public enum PaymentStatus { Pending, Paid, Failed }

public class Payment
{
    public decimal Amount { get; }
    public PaymentMethod Method { get; }
    public PaymentStatus Status { get; private set; } = PaymentStatus.Pending;

    public Payment(decimal amount, PaymentMethod method)
    {
        Amount = amount; Method = method;
    }

    public bool Process()
    {
        Status = Amount > 0 ? PaymentStatus.Paid : PaymentStatus.Failed;
        return Status == PaymentStatus.Paid;
    }
}

// ---------- Заказ ----------
public enum OrderStatus { Created, Paid, Cancelled }

public class Order
{
    private static int _nextId = 1;

    public int Id { get; } = _nextId++;
    public Customer Customer { get; }
    public List<CartItem> Items { get; }
    public List<(string Name, decimal Amount)> AppliedDiscounts { get; } = new();
    public decimal Subtotal { get; }
    public decimal DiscountTotal { get; }
    public decimal Total => Subtotal - DiscountTotal;
    public OrderStatus Status { get; private set; } = OrderStatus.Created;
    public Payment? Payment { get; private set; }

    // Каждая скидка считается от исходной суммы корзины; общая скидка не превышает сумму заказа.
    public Order(Cart cart, IEnumerable<Discount> discounts)
    {
        if (cart.Items.Count == 0) throw new InvalidOperationException("Корзина пуста");

        Customer = cart.Customer;
        Items = cart.Items.Select(i => new CartItem(i.Product, i.Quantity)).ToList();
        Subtotal = cart.Subtotal;

        decimal sum = 0;
        foreach (var d in discounts)
        {
            decimal amount = d.Calculate(cart);
            if (amount > 0)
            {
                AppliedDiscounts.Add((d.Name, amount));
                sum += amount;
            }
        }
        DiscountTotal = Math.Min(sum, Subtotal);
    }

    public bool Pay(PaymentMethod method)
    {
        Payment = new Payment(Total, method);
        if (Payment.Process())
        {
            Status = OrderStatus.Paid;
            Customer.OrdersCount++;
            return true;
        }
        return false;
    }

    public void PrintReceipt()
    {
        Console.WriteLine($"\n===== Заказ №{Id} | {Customer.Name} =====");
        foreach (var i in Items)
            Console.WriteLine($"{i.Product.Name,-18} {i.Quantity} x {i.Product.Price,8:F2} = {i.Total,9:F2}");
        Console.WriteLine($"{"Сумма без скидок:",-30}{Subtotal,10:F2}");
        foreach (var (name, amount) in AppliedDiscounts)
            Console.WriteLine($"  - {name,-34}-{amount,8:F2}");
        Console.WriteLine($"{"ИТОГО К ОПЛАТЕ:",-30}{Total,10:F2}");
        Console.WriteLine($"Статус: {Status}");
    }
}

// ---------- Демонстрация ----------
public static class Program
{
    public static void Main()
    {
        var laptop = new Product(1, "Ноутбук", 55000m);
        var mouse = new Product(2, "Мышь", 1200m);
        var pad = new Product(3, "Коврик", 500m);

        var customer = new Customer("Иван Петров", "ivan@mail.ru", ordersCount: 5); // постоянный клиент
        var cart = new Cart(customer);
        cart.Add(laptop);
        cart.Add(mouse, 3);
        cart.Add(pad, 2);

        var discounts = new List<Discount>
        {
            new PercentDiscount(5),
            new FixedDiscount(1000),
            new QuantityDiscount(5, 3),
            new LoyaltyDiscount(2)
        };

        var order = new Order(cart, discounts);
        order.Pay(PaymentMethod.Card);
        order.PrintReceipt();

        // Новый клиент: скидка за лояльность не применяется
        var newbie = new Customer("Анна Смирнова", "anna@mail.ru");
        var cart2 = new Cart(newbie);
        cart2.Add(mouse);
        var order2 = new Order(cart2, discounts);
        order2.Pay(PaymentMethod.Online);
        order2.PrintReceipt();
    }
}