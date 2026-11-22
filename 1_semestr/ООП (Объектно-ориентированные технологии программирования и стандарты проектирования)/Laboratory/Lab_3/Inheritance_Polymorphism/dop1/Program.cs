/*Создайте базовый класс Employee с полями Name, BaseSalary и HireDate. Добавьте виртуальный метод CalculateSalary(),
 * который возвращает базовую зарплату. Создайте производные классы:
•	Manager - добавляет бонус 20% от зарплаты
•	Developer - добавляет бонус 10% от зарплаты + 500 за каждый год стажа
•	SalesPerson - добавляет бонус 5% от объема продаж (объем продаж передавать в конструктор)
Добавьте статический метод GetTotalSalary(Employee[] employees), который возвращает общую сумму зарплат всех сотрудников.
Добавьте метод FindHighestPaid(Employee[] employees), который возвращает сотрудника с самой высокой зарплатой. 
Продемонстрируйте работу с разными типами сотрудников.
*/
using System;

class Employee
{
    public string Name { get; private set; }
    public double BaseSalary { get; private set; }
    public DateOnly HireDate { get; private set; }

    public Employee(string name, double baseSalary, DateOnly hireDate)
    {
        this.Name = name;
        this.BaseSalary = baseSalary;
        this.HireDate = hireDate;
    }

    public virtual double CalculateSalary()
    {
        return BaseSalary;
    }
}

class Manager : Employee
{
    public Manager(string name, double baseSalary, DateOnly hireDate)
        : base(name, baseSalary, hireDate)
    { }

    public override double CalculateSalary()
    {
        return BaseSalary * 1.2;
    }
}

class Developer : Employee
{
    public Developer(string name, double baseSalary, DateOnly hireDate)
        : base(name, baseSalary, hireDate)
    { }

    public override double CalculateSalary()
    {
        int currentYear = DateTime.Today.Year;
        int experienceYears = currentYear - HireDate.Year;

        DateOnly today = DateOnly.FromDateTime(DateTime.Today);
        if (HireDate > today.AddYears(-experienceYears))
        {
            experienceYears--;
        }

        if (experienceYears < 0) experienceYears = 0;

        return (BaseSalary * 1.1) + (500 * experienceYears);
    }
}
class SalesPerson : Employee
{
    public double SalesVolume { get; private set; }
    public SalesPerson(string name, double baseSalary, DateOnly hireDate, double salesVolume)
        : base(name, baseSalary, hireDate)
    {
        SalesVolume = salesVolume;
    }
    public override double CalculateSalary()
    {
        return BaseSalary + (SalesVolume * 0.05);
    }
}

class Program
{
    public static double GetTotalSalary(Employee[] employees)
    {
        double total = 0;
        foreach (Employee employee in employees)
        {
            total += employee.CalculateSalary();
        }
        return total;
    }

    public static Employee FindHighestPaid(Employee[] employees)
    {
        if (employees == null || employees.Length == 0) return null;

        Employee maxEmployee = employees[0];
        foreach (Employee employee in employees)
        {
            if (employee.CalculateSalary() > maxEmployee.CalculateSalary())
            {
                maxEmployee = employee;
            }
        }
        return maxEmployee;
    }
    static void Main()
    {
        Employee[] employees = new Employee[]
        {
            new Manager("Алиса", 100000, new DateOnly(2023, 5, 10)),
            new Developer("Боб", 80000, new DateOnly(2020, 3, 15)),
            new SalesPerson("Чарли", 50000, new DateOnly(2024, 1, 1), 600000)
        };

        double total = GetTotalSalary(employees);
        Console.WriteLine($"Общая сумма зарплат: {total:F2} руб.");

        Employee richest = FindHighestPaid(employees);
        Console.WriteLine($"Самая высокая зарплата у: {richest.Name} ({richest.CalculateSalary():F2} руб.)");
    }
}
