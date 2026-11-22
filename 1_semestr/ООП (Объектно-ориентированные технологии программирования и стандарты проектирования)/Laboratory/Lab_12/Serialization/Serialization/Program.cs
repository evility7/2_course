/*1. Создайте класс University с полями: Name, Address,
 * Students (список объектов Student). 
 * Реализуйте JSON-сериализацию и десериализацию.
2. Используйте вложенные объекты и покажите, как они сериализуются.
*/

using System;
using System.IO;
using System.Text.Json;
using System.Text.Json.Serialization;


public class Student
{
    public string FirstName { get; set; }
    public string LastName { get; set; }

    public Student(string firstName, string lastName)
    {
        FirstName = firstName;
        LastName = lastName;
    }
    public Student() { }
}

public class University
{
    public string Name { get; set; }
    public string Address { get; set; }
    public List<Student> Students { get; set; } = new List<Student>();

    public University(string name, string address)
    {
        Name = name;
        Address = address;
    }
    public University() { }
}

class Program
{
    static void Main()
    {
        University university = new University("БГТУ", "Минск Свердлова 19");
        university.Students.Add(new Student("Алина", "Филон"));
        university.Students.Add(new Student("Анна", "Ивашко"));
        university.Students.Add(new Student("Дарья", "Богдан"));

        string jsonFile = "students.json";
        // вывод данных
        Console.WriteLine("Список студентов");
        foreach (Student student in university.Students)
        {
            Console.WriteLine(student.FirstName + " " + student.LastName);
        }

        try
        {
            // сериализация JSON
            JsonSerializerOptions jsonSerializerOptions = new JsonSerializerOptions
            {
                WriteIndented = true,              // Форматирование с отступами
                PropertyNamingPolicy = JsonNamingPolicy.CamelCase, // camelCase для свойств
                Encoder = System.Text.Encodings.Web.JavaScriptEncoder.UnsafeRelaxedJsonEscaping // Поддержка русских символов
            };

            string json = JsonSerializer.Serialize(university, jsonSerializerOptions);
            File.WriteAllText(jsonFile, json);

            Console.WriteLine($"Данные записаны в файл {jsonFile}");

            Console.WriteLine($"Содержание файла: ");
            Console.WriteLine(json);

            // десериализация JSON

            string resultJson = File.ReadAllText(jsonFile);

            University desResult = JsonSerializer.Deserialize<University>(resultJson, jsonSerializerOptions);

            Console.WriteLine($"Университет: {desResult.Name} Адрес: {desResult.Address}");
            Console.WriteLine("Список студентов");
            foreach (Student student in desResult.Students)
            {
                Console.WriteLine(student.FirstName + " " + student.LastName);
            }
        }
        catch (Exception ex) {
            Console.WriteLine($"Error: {ex.Message}");
        }

    }
}