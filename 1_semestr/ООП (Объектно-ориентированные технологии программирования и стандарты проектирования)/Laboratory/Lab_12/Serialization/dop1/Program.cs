using System;
using System.IO;
using System.Runtime.Serialization.Formatters.Binary;
using System.Text.Json;
using System.Xml.Serialization;

public enum SerializationType
{
    Auto,
    Xml,
    Json,
    Dat
};

class UniversalSerializer<T>
{
    private string GetFormat(string fileName, SerializationType type)
    {
        string format = type == SerializationType.Auto
            ? Path.GetExtension(fileName)
            : type.ToString();

        return format.TrimStart('.').ToLowerInvariant();
    }

    public void Save(T data, string fileName, SerializationType type = SerializationType.Auto)
    {
        string format = GetFormat(fileName, type);

        switch (format)
        {
            case "xml":
                {
                    var xmlSerializer = new XmlSerializer(typeof(T));
                    using (var fs = new FileStream(fileName, FileMode.Create))
                    {
                        xmlSerializer.Serialize(fs, data);
                    }
                    Console.WriteLine($"Объект сохранен в XML файл: {fileName}");
                    break;
                }
            case "json":
                {
                    var jsonSerializerOptions = new JsonSerializerOptions
                    {
                        WriteIndented = true,
                        PropertyNamingPolicy = JsonNamingPolicy.CamelCase,
                        Encoder = System.Text.Encodings.Web.JavaScriptEncoder.UnsafeRelaxedJsonEscaping
                    };

                    string json = JsonSerializer.Serialize(data, jsonSerializerOptions);
                    File.WriteAllText(fileName, json);
                    Console.WriteLine($"Объект сохранен в JSON файл: {fileName}");
                    break;
                }
            case "dat":
                {
#pragma warning disable SYSLIB0011
                    var formatter = new BinaryFormatter();
                    using (var fs = new FileStream(fileName, FileMode.Create))
                    {
                        formatter.Serialize(fs, data);
                    }
#pragma warning restore SYSLIB0011
                    Console.WriteLine($"Объект сохранен в DAT файл: {fileName}");
                    break;
                }
            default:
                throw new ArgumentException($"Error: Недопустимый или неподдерживаемый формат '{format}'");
        }
    }

    public T Load(string fileName, SerializationType type = SerializationType.Auto)
    {
        string format = GetFormat(fileName, type);

        switch (format)
        {
            case "xml":
                {
                    var xmlSerializer = new XmlSerializer(typeof(T));
                    using (var fs = new FileStream(fileName, FileMode.Open))
                    {
                        return (T)xmlSerializer.Deserialize(fs)!;
                    }
                }
            case "json":
                {
                    var jsonSerializerOptions = new JsonSerializerOptions
                    {
                        WriteIndented = true,
                        PropertyNamingPolicy = JsonNamingPolicy.CamelCase,
                        Encoder = System.Text.Encodings.Web.JavaScriptEncoder.UnsafeRelaxedJsonEscaping
                    };

                    string jsonText = File.ReadAllText(fileName);
                    return JsonSerializer.Deserialize<T>(jsonText, jsonSerializerOptions)!;
                }
            case "dat":
                {
#pragma warning disable SYSLIB0011
                    var formatter = new BinaryFormatter();
                    using (var fs = new FileStream(fileName, FileMode.Open))
                    {
                        return (T)formatter.Deserialize(fs)!;
                    }
#pragma warning restore SYSLIB0011
                }
            default:
                throw new ArgumentException($"Error: Недопустимый или неподдерживаемый формат '{format}'");
        }
    }
}

[Serializable]
public class Book
{
    public string Title { get; set; }
    public string Author { get; set; }
    public int Year { get; set; }
    public double Price { get; set; }

    public Book() { }
    public Book(string title, string author, int year, double price)
    {
        Title = title;
        Author = author;
        Year = year;
        Price = price;
    }

    public override string ToString()
    {
        return $"{Title} - {Author} ({Year}), цена: {Price}";
    }
}

class Program
{
    static void Main()
    {
        Book originalBook = new Book("Война и мир", "Лев Толстой", 1869, 1500.50);
        UniversalSerializer<Book> universalSerializer = new UniversalSerializer<Book>();

        // Сериализация
        universalSerializer.Save(originalBook, "book.xml");
        universalSerializer.Save(originalBook, "book.json", SerializationType.Json);
        universalSerializer.Save(originalBook, "book.dat", SerializationType.Dat);

        Console.WriteLine("\nДесериализация\n");

        // Десериализация
        Book xmlBook = universalSerializer.Load("book.xml");
        Book jsonBook = universalSerializer.Load("book.json");
        Book datBook = universalSerializer.Load("book.dat");

        // Вывод результатов
        Console.WriteLine(xmlBook);
        Console.WriteLine(jsonBook);
        Console.WriteLine(datBook);

        // Проверка обработки исключения для неизвестного расширения
        try
        {
            Console.WriteLine("\nПроверка ошибки неизвестного формата");
            universalSerializer.Save(originalBook, "book.unknown");
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Перехвачено исключение: {ex.Message}");
        }
    }
}