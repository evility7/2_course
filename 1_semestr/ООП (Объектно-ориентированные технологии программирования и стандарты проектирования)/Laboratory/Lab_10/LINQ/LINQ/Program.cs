using System;
using System.Collections.Generic;
using System.Linq;

// Класс студента
public class Student
{
    public string Name { get; set; }          // Имя студента
    public string Faculty { get; set; }       // Название факультета
    public List<int> Grades { get; set; }     // Список оценок студента

    public double AverageGrade => Grades.Average();
}

class Program
{
    static void Main()
    {
        List<Student> students = new List<Student>
        {
            new Student { Name = "Иван Петров", Faculty = "ФИТ", Grades = new List<int> { 5, 4, 5, 4 } },
            new Student { Name = "Анна Смирнова", Faculty = "ФИТ", Grades = new List<int> { 3, 4, 3, 5 } },
            new Student { Name = "Петр Сидоров", Faculty = "Экономика", Grades = new List<int> { 5, 5, 5, 5 } },
            new Student { Name = "Мария Иванова", Faculty = "ФИТ", Grades = new List<int> { 4, 4, 4, 4 } },
            new Student { Name = "Ольга Кузнецова", Faculty = "Экономика", Grades = new List<int> { 3, 3, 4, 3 } }
        };

        string targetFaculty = "ФИТ";          
        double minAverage = 4.0;


        var querySyntaxResult = from student in students
                                where student.Faculty == targetFaculty &&
                                      student.AverageGrade >= minAverage
                                orderby student.Name
               select new 
               {
                   FullName = student.Name,
                   Avg = student.AverageGrade
               };

        // Вывод результатов первого запроса
        Console.WriteLine("Результат (синтаксис запросов):");

        // Здесь происходит реальное выполнение запроса
        foreach (var item in querySyntaxResult)
        {
            Console.WriteLine($"  {item.FullName} — {item.Avg:F2}");
        }

        // Пустая строка для разделения результатов
        Console.WriteLine();

        var methodSyntaxResult = students
            .Where(s => s.Faculty == targetFaculty &&
                   s.AverageGrade >= minAverage)
            .OrderBy(s => s.Name)                                
            .Select(s => new
            {
                FullName = s.Name,
                Avg = s.AverageGrade
            });

        // Вывод результатов второго запроса
        Console.WriteLine("Результат (синтаксис методов):");

        // Здесь происходит реальное выполнение запроса
        foreach (var item in methodSyntaxResult)
        {
            Console.WriteLine($"  {item.FullName} — {item.Avg:F2}");
        }

    }
}
