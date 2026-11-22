/*Создайте класс Student с полями Name, Group, Grades (List<int>). 
 * Используйте Dictionary<string, List<Student>> для группировки 
 * студентов по группам. Реализуйте методы:
•	Добавление студента
•	Удаление студента
•	Поиск студентов по группе
•	Вычисление среднего балла для каждого студента
•	Сортировка студентов в группе по среднему баллу
•	Вывод статистики по каждой группе (количество студентов, средний балл группы)
*/

using System;
using System.Collections.Generic;
using System.Linq;

public class Student
{
    public string Name { get; set; }
    public string Group { get; set; }
    public List<int> Grades { get; set; } = new List<int>();

    // Вычисление среднего балла студента
    public double AverageGrade => Grades.Any() ? Grades.Average() : 0;
}

public class University
{
    // Словарь: Ключ = Название группы, Значение = Список студентов
    private Dictionary<string, List<Student>> groups = new Dictionary<string, List<Student>>();

    // Добавление студента
    public void AddStudent(Student student)
    {
        if (!groups.ContainsKey(student.Group))
            groups[student.Group] = new List<Student>();

        groups[student.Group].Add(student);
    }

    // Удаление студента
    public void RemoveStudent(string groupName, string studentName)
    {
        if (groups.TryGetValue(groupName, out var list))
        {
            list.RemoveAll(s => s.Name == studentName);
            if (list.Count == 0) groups.Remove(groupName); // чистим пустую группу
        }
    }

    // Поиск студентов по группе
    public List<Student> GetStudentsByGroup(string groupName)
    {
        return groups.TryGetValue(groupName, out var list) ? list : new List<Student>();
    }

    // Сортировка студентов в группе по среднему баллу (по убыванию)
    public void SortStudentsInGroup(string groupName)
    {
        if (groups.TryGetValue(groupName, out var list))
            groups[groupName] = list.OrderByDescending(s => s.AverageGrade).ToList();
    }

    // Вывод статистики по каждой группе
    public void PrintStatistics()
    {
        foreach (var (groupName, students) in groups)
        {
            double groupAverage = students.Any() ? students.Average(s => s.AverageGrade) : 0;

            Console.WriteLine($"Группа: {groupName}");
            Console.WriteLine($"  Количество студентов: {students.Count}");
            Console.WriteLine($"  Средний балл группы: {groupAverage:F2}");
        }
    }
}
