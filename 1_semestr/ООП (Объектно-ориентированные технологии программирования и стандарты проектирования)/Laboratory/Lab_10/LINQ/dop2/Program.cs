/*
 Многоуровневая группировка и визуализация. Создайте коллекцию данных
о сотрудниках (отдел, пол, возраст, зарплата). С помощью LINQ выполните
двухуровневую группировку (сначала по отделу, затем по полу внутри отдела).
Для каждой мини-группы вычислите средний возраст и среднюю зарплату.
Выведите результат в виде форматированной таблицы.*/

using System;
using System.Collections.Generic;
using System.Linq;

class Employee
{
    public string Department { get; set; }
    public string Gender { get; set; }
    public int Age { get; set; }
    public decimal Salary { get; set; }
}

class Program
{
    static void Main()
    {
        var employees = new List<Employee>
        {
            new Employee { Department = "IT", Gender = "Мужской", Age = 28, Salary = 120000m },
            new Employee { Department = "IT", Gender = "Мужской", Age = 34, Salary = 150000m },
            new Employee { Department = "IT", Gender = "Женский", Age = 25, Salary = 110000m },
            new Employee { Department = "Бухгалтерия", Gender = "Женский", Age = 45, Salary = 90000m },
            new Employee { Department = "Бухгалтерия", Gender = "Женский", Age = 38, Salary = 85000m },
            new Employee { Department = "Бухгалтерия", Gender = "Мужской", Age = 30, Salary = 80000m },
            new Employee { Department = "Маркетинг", Gender = "Женский", Age = 29, Salary = 95000m },
            new Employee { Department = "Маркетинг", Gender = "Мужской", Age = 32, Salary = 100000m }
        };

        var groupedData = employees
            .GroupBy(e => e.Department)
            .Select(deptGroup => new
            {
                Department = deptGroup.Key,
                SubGroups = deptGroup
                    .GroupBy(e => e.Gender)
                    .Select(genderGroup => new
                    {
                        Gender = genderGroup.Key,
                        AvgAge = genderGroup.Average(e => e.Age),
                        AvgSalary = genderGroup.Average(e => e.Salary)
                    })
            });

        Console.WriteLine(new string('-', 68));
        Console.WriteLine($"| {"Отдел",-15} | {"Пол",-10} | {"Ср. возраст",-12} | {"Ср. зарплата",-15} |");
        Console.WriteLine(new string('-', 68));

        foreach (var dept in groupedData)
        {
            foreach (var subGroup in dept.SubGroups)
            {
                Console.WriteLine($"| {dept.Department,-15} | {subGroup.Gender,-10} | {subGroup.AvgAge,12:F1} | {subGroup.AvgSalary,15:F2} |");
            }
            Console.WriteLine(new string('-', 68));
        }
    }
}