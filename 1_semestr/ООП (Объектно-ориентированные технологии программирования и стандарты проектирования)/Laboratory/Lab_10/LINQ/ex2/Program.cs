using System;
using System.Collections.Generic;
using System.Linq;

// Класс Student представляет сущность "студент"
public class Student
{
    // Свойство для хранения имени студента
    public string Name { get; set; }

    // Свойство для хранения названия факультета, на котором учится студент
    public string Faculty { get; set; }

    // Коллекция (список) оценок студента
    public List<int> Grades { get; set; }

    // Вычисляемое свойство, возвращающее средний балл студента
    // Используется LINQ метод Average(), который вычисляет среднее арифметическое
    public double AverageGrade => Grades.Average();
}

class Program
{
    static void Main()
    {
        // Создание и инициализация списка студентов
        List<Student> students = new List<Student>
        {
            new Student { Name = "Иван Петров", Faculty = "ФИТ", Grades = new List<int> { 5, 4, 5, 4 } },
            new Student { Name = "Анна Смирнова", Faculty = "ФИТ", Grades = new List<int> { 3, 4, 3, 5 } },
            new Student { Name = "Петр Сидоров", Faculty = "Экономика", Grades = new List<int> { 5, 5, 5, 5 } },
            new Student { Name = "Мария Иванова", Faculty = "ФИТ", Grades = new List<int> { 4, 4, 4, 4 } },
            new Student { Name = "Ольга Кузнецова", Faculty = "Экономика", Grades = new List<int> { 5, 5, 5, 4 } }
        };

        // ========== ГРУППИРОВКА ДАННЫХ ==========
        // GroupBy(s => s.Faculty) - группирует студентов по факультету
        // Результат: последовательность групп, где ключ - название факультета
        var facultyGroups = students
            .GroupBy(s => s.Faculty)  // Группировка по факультету
            .Select(g => new           // Проекция каждой группы в анонимный тип
            {
                // g.Key - ключ группы (название факультета)
                FacultyName = g.Key,

                // g.Count() - количество элементов в группе (студентов на факультете)
                StudentCount = g.Count(),

                // g.Average(s => s.AverageGrade) - средний балл по всем студентам группы
                AverageGradeFaculty = g.Average(s => s.AverageGrade),

                // Дополнительная фильтрация внутри группы: выбираем студентов со средним баллом > 4.5
                // ToList() - материализует результаты в список (немедленное выполнение)
                TopStudents = g.Where(s => s.AverageGrade > 4.5)
                               .Select(s => s.Name)  // Берем только имена студентов
                               .ToList()
            });

        // Вывод заголовка статистики
        Console.WriteLine("Статистика по факультетам:");

        // Перебор всех групп (факультетов)
        foreach (var group in facultyGroups)
        {
            // Вывод информации о факультете
            Console.WriteLine($"\nФакультет: {group.FacultyName}");
            Console.WriteLine($"  Количество студентов: {group.StudentCount}");
            Console.WriteLine($"  Средний балл факультета: {group.AverageGradeFaculty:F2}");
            Console.WriteLine("  Лучшие студенты (ср. балл > 4.5):");

            // Проверка, есть ли лучшие студенты на факультете
            // group.TopStudents.Any() - возвращает true, если коллекция не пуста
            if (group.TopStudents.Any())
            {
                // Перебор всех лучших студентов
                foreach (var name in group.TopStudents)
                {
                    Console.WriteLine($"    - {name}");
                }
            }
            else
            {
                Console.WriteLine("    нет");
            }
        }

        // ========== КВАНТОРНЫЕ ОПЕРАЦИИ ==========
        // Any() - проверяет, существует ли хотя бы один элемент, удовлетворяющий условию
        // students.Any(s => s.AverageGrade > 4.8) - есть ли студенты со средним баллом выше 4.8?
        bool hasExcellentStudents = students.Any(s => s.AverageGrade > 4.8);
        Console.WriteLine($"\nЕсть ли студенты со средним баллом > 4.8? {(hasExcellentStudents ? "Да" : "Нет")}");

        // ========== АГРЕГАТНЫЕ ФУНКЦИИ ==========
        // Max() - находит максимальное значение среди всех элементов
        // Здесь находим максимальный средний балл среди всех студентов
        double maxAverage = students.Max(s => s.AverageGrade);

        // Min() - находит минимальное значение среди всех элементов
        // Здесь находим минимальный средний балл среди всех студентов
        double minAverage = students.Min(s => s.AverageGrade);

        // Вывод результатов агрегации
        Console.WriteLine($"Максимальный средний балл: {maxAverage:F2}");
        Console.WriteLine($"Минимальный средний балл: {minAverage:F2}");
    }
}
