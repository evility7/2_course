/*
 * Анализ продаж компании. Реализуйте приложение для анализа данных о продажах.
 * Создайте классы Product, Customer, Sale. Данные хранятся в трех коллекциях.
 * Необходимо с помощью LINQ выполнить следующие задачи: найти топ-5 самых 
 * продаваемых товаров (по количеству продаж); определить самого прибыльного клиента
 * (клиента, купившего товаров на наибольшую сумму); вывести статистику продаж по 
 * месяцам с нарастающим итогом; найти товары, которые ни разу не продавались; 
 * для каждого клиента определить средний чек его покупок.
 */

using System;
using System.Linq;

class Product
{
    public int Id { get; set; }
    public string Name { get; set; }
    public decimal Price { get; set; }
}

class Customer
{
    public int Id { get; set; }
    public string Name { get; set; }

}

class Sale
{
    public int Id { get; set; } // id операции
    public int ProductId { get; set; } // id проданного продукта
    public int CustomerId { get; set; } // id покупателя
    public int Quantity { get; set; } // количество проданного товара
    public DateTime SaleDate { get; set; } // дата и время продажи
}
class Program
{
    static void Main()
    {
        var products = new List<Product>
            {
                new Product { Id = 1, Name = "Ноутбук", Price = 50000m },
                new Product { Id = 2, Name = "Смартфон", Price = 25000m },
                new Product { Id = 3, Name = "Наушники", Price = 3000m },
                new Product { Id = 4, Name = "Монитор", Price = 15000m },
                new Product { Id = 5, Name = "Мышь", Price = 1500m },
                new Product { Id = 6, Name = "Клавиатура", Price = 2500m },
                new Product { Id = 7, Name = "Планшет", Price = 20000m }, // Без продаж
                new Product { Id = 8, Name = "Принтер", Price = 12000m }   // Без продаж
            };

        var customers = new List<Customer>
            {
                new Customer { Id = 1, Name = "Иван Иванов" },
                new Customer { Id = 2, Name = "Пётр Петров" },
                new Customer { Id = 3, Name = "Анна Сидорова" },
                new Customer { Id = 4, Name = "Елена Кузнецова" }
            };

        var sales = new List<Sale>
            {
                new Sale { Id = 1, ProductId = 1, CustomerId = 1, Quantity = 1, SaleDate = new DateTime(2026, 1, 15) },
                new Sale { Id = 2, ProductId = 3, CustomerId = 1, Quantity = 2, SaleDate = new DateTime(2026, 1, 20) },
                new Sale { Id = 3, ProductId = 2, CustomerId = 2, Quantity = 1, SaleDate = new DateTime(2026, 2, 10) },
                new Sale { Id = 4, ProductId = 5, CustomerId = 3, Quantity = 5, SaleDate = new DateTime(2026, 2, 14) },
                new Sale { Id = 5, ProductId = 1, CustomerId = 2, Quantity = 2, SaleDate = new DateTime(2026, 3, 05) },
                new Sale { Id = 6, ProductId = 6, CustomerId = 4, Quantity = 3, SaleDate = new DateTime(2026, 3, 22) },
                new Sale { Id = 7, ProductId = 3, CustomerId = 2, Quantity = 10, SaleDate = new DateTime(2026, 4, 11) },
                new Sale { Id = 8, ProductId = 4, CustomerId = 1, Quantity = 1, SaleDate = new DateTime(2026, 4, 18) },
                new Sale { Id = 9, ProductId = 5, CustomerId = 4, Quantity = 2, SaleDate = new DateTime(2026, 4, 25) }
            };

        Console.WriteLine("АНАЛИЗ ДАННЫХ О ПРОДАЖАХ\n");

        // найти топ-5 самых продаваемых товаров(по количеству продаж);

        Console.WriteLine("Самые продаваемые товары\n");

        var nsoldProducts = sales.GroupBy(p => p.ProductId)
            .Select(p => new
            {
                productID = p.Key,
                sumaCount = p.Sum(g => g.Quantity)
            }
            )
            .OrderByDescending(k => k.sumaCount)
            .Take(5);

        foreach (var element in nsoldProducts)
        {
            Console.WriteLine($"ID товара: {element.productID} продано {element.sumaCount} единиц");
        }

        // определить самого прибыльного клиента (клиента, купившего товаров на наибольшую сумму);

        var bestCustomer = customers
            .Select(c => new
            {
                customerName = c.Name,
                customerAllPrice = sales
                .Where(s => s.CustomerId == c.Id)
                .Sum(s => s.Quantity * products.First(p => p.Id == s.ProductId).Price)
            })
        .OrderByDescending(c => c.customerAllPrice)
        .FirstOrDefault();

        Console.WriteLine($"Самый прибыльный клиент: {bestCustomer.customerName}\n");

        // вывести статистику продаж по месяцам с нарастающим итогом;

        var salesStatistic = sales
            .GroupBy(s => new { s.SaleDate.Year, s.SaleDate.Month })
            .Select(g => new
            {
                Year = g.Key.Year,
                Month = g.Key.Month,
                Suma = g.Sum(s => s.Quantity * products.First(p => p.Id == s.ProductId).Price)
            })
            .OrderBy(s => s.Year).ThenBy(s => s.Month)
            .ToList();

        decimal Total = 0;

        foreach (var monthData in salesStatistic)
        {
            Total = Total + monthData.Suma; // Прибавляем сумму месяца

            Console.WriteLine("Месяц: " + monthData.Month +
                              ", Год: " + monthData.Year +
                              " -> За месяц: " + monthData.Suma +
                              " | Итого: " + Total);
        }

        // найти товары, которые ни разу не продавались

        var unSalesProducts = products
            .Where(p => !sales.Any(s => p.Id == s.ProductId));

        foreach (var product in unSalesProducts)
        {
            Console.WriteLine($"Товар: {product.Name} (ID: {product.Id})");
        }

        // для каждого клиента определить средний чек его покупок

        var customerAverageCheck = customers
            .Select(c => new
            {
                customerName = c.Name,
                averagePrice = sales
            .Where(s => s.CustomerId == c.Id)
            // Группируем продажи клиента по дате (один чек = одна дата)
            .GroupBy(s => s.SaleDate)
            .Select(g => g.Sum(s => s.Quantity * products.First(p => p.Id == s.ProductId).Price))
            .DefaultIfEmpty(0)
            .Average()
            });

        foreach (var item in customerAverageCheck)
        {
            Console.WriteLine($"Клиент: {item.customerName,-16} | Средний чек: {item.averagePrice:F2}");
        }
    }
}
