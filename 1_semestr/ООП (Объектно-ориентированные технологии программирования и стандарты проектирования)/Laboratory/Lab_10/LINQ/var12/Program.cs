/*
1.Создайте коллекцию строк. Найдите самое длинное слово в коллекции.
Если таких несколько, верните первое из них. 
2. Из той же коллекции создайте словарь (Dictionary), 
где ключом является слово, а значением — количество его вхождений в коллекцию.
*/

using System;
using System.Collections.Generic;
using System.Linq;

public class Student
{
    public string SurName { get; set; } = "";
    public string Name { get; set; } = "";
}

class Program
{
    static void Main()
    {
        List<Student> students = new List<Student>
        {
            new Student { Name = "Иван", SurName = "Петров" },
            new Student { Name = "Анна", SurName = "Смирнова" },
            new Student { Name = "Петр", SurName = "Сидоров" },
            new Student { Name = "Мария", SurName = "Иванова" },
            new Student { Name = "Ольга", SurName = "Кузнецова" }
        };

        // Студент с самой длинной фамилией
        Student? longestSurnameStudent = students
            .OrderByDescending(s => s.SurName.Length)
            .FirstOrDefault();

        // Студент с самой короткой фамилией
        Student? shortestSurnameStudent = students
            .OrderBy(s => s.SurName.Length)
            .FirstOrDefault();

        if (longestSurnameStudent != null)
        {
            Console.WriteLine($"Максимальная длина фамилии: {longestSurnameStudent.Name} {longestSurnameStudent.SurName} ({longestSurnameStudent.SurName.Length} букв)");
        }

        if (shortestSurnameStudent != null)
        {
            Console.WriteLine($"Минимальная длина фамилии: {shortestSurnameStudent.Name} {shortestSurnameStudent.SurName} ({shortestSurnameStudent.SurName.Length} букв)");
        }

        // Средняя длина фамилии
        double averageLength = students.Average(s => s.SurName.Length);
        Console.WriteLine($"Средняя длина фамилии: {averageLength:F2}");
    }
}
