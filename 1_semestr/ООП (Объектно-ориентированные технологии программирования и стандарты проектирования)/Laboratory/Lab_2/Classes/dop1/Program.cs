/*Создайте класс Document с полями id, title и статическим полем nextId.
 * Реализуйте конструктор, который автоматически присваивает документу
 * следующий по порядку ID, увеличивая статический счетчик. Добавьте статический метод ResetIdCounter(),
 * сбрасывающий счетчик в начальное значение.*/
using System;

    class Order
    {
        public string orderID;
        public string customerName;
        public int amount;

    public Order()
    {
        orderID = "Неизвестно";
        customerName = "Неизвестно";
        amount = 0;
        Console.WriteLine("Вызван конструктор без параметров.");
    }

    public Order(string customerName) : this()
    {
        this.customerName = customerName;
        Console.WriteLine("Вызван конструктор с параметром customerName.");
    }

    public Order(string customerName, int amount) : this(customerName)
    {
        this.amount = amount;
        Console.WriteLine("Вызван конструктор с параметрами customerName и amount.");
    }
    public void DisplayInfo()
    {
        Console.WriteLine($"Заказ ID: {orderID}, Клиент: {customerName}, Сумма: {amount}\n");
    }
}

    class Program
    {
        static void Main()
        {
        Console.WriteLine("Создание первого заказа");
        Order order1 = new Order();
        order1.DisplayInfo();

        Console.WriteLine("Создание второго заказа");
        Order order2 = new Order("Алексей");
        order2.DisplayInfo();

        Console.WriteLine("Создание третьего заказа");
        Order order3 = new Order("Мария", 1500);
        order3.DisplayInfo();
    }
    }
