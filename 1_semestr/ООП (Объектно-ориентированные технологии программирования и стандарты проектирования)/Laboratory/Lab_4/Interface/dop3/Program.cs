/*	Создайте класс Department с полями Name и List
Employee. Реализуйте интерфейс ICloneable для создания глубокой копии объекта
(чтобы копия имела свою независимую копию списка сотрудников).
Продемонстрируйте разницу между поверхностным и глубоким копированием.*/

using System;

interface IMyCloneable
{
    object Clone();
}

class Employee
{
    public string Name { get; set; }

    public Employee(string name)
    {
        Name = name;
    }
}

class Department : IMyCloneable
{
    public string Name { get; set; }
    public List<Employee> Employees { get; set; }

    public Department(string name, List<Employee> employees)
    {
        Name = name;
        Employees = employees;
    }

    // Поверхностная копия (ссылка на список общая)
    public Department ShallowCopy()
    {
        return (Department)this.MemberwiseClone();
    }

    // Глубокая копия
    public object Clone()
    {
        List<Employee> clonedEmployees = new List<Employee>();

        foreach (var emp in Employees)
        {
            clonedEmployees.Add(new Employee(emp.Name));
        }

        return new Department(Name, clonedEmployees);
    }

    public void Print()
    {
        Console.WriteLine($"Отдел: {Name}");
        foreach (var emp in Employees)
        {
            Console.WriteLine($" - {emp.Name}");
        }
    }
}

class Program
{
    static void Main()
    {
        var original = new Department("IT", new List<Employee>
        {
            new Employee("Иван"),
            new Employee("Анна")
        });

        // Клонируем через интерфейс IMyCloneable
        IMyCloneable cloneable = original;
        Department deep = (Department)cloneable.Clone();

        Department shallow = original.ShallowCopy();

        // Меняем данные в оригинале
        original.Employees[0].Name = "ИВАН (ИЗМЕНЕН)";

        Console.WriteLine("Исходный отдел");
        original.Print();

        Console.WriteLine("\nПоверхностная копия (изменилась)");
        shallow.Print();

        Console.WriteLine("\nГлубокая копия через IMyCloneable (не изменилась)");
        deep.Print();
    }
}