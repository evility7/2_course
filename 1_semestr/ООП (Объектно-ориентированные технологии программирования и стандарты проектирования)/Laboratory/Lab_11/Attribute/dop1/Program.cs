/*Создайте атрибут TrackChangesAttribute, который помечает свойства объекта,
 * за изменениями которых нужно следить. Реализуйте класс ChangeTracker,
 * который принимает объект, анализирует его свойства, помеченные этим 
 * атрибутом, и сохраняет их начальные значения. Добавьте метод GetChanges, 
 * который возвращает список измененных свойств с указанием старого и нового 
 * значения. Также реализуйте метод AcceptChanges, который обновляет сохраненные
 * значения до текущих, считая их новой точкой отсчета. Продемонстрируйте 
 * работу на примере класса Employee с полями имени, должности и оклада.*/

using System;
using System.Collections.Generic;
using System.Linq;
using System.Reflection;

[AttributeUsage(AttributeTargets.Property)]
public class TrackChangesAttribute : Attribute { }

public class PropertyChange
{
    public string PropertyName { get; set; }
    public object OldValue { get; set; }
    public object NewValue { get; set; }

    public override string ToString() => $"{PropertyName}: '{OldValue}' -> '{NewValue}'";
}

public class ChangeTracker<T> where T : class
{
    private readonly T _target;
    private readonly List<PropertyInfo> _trackedProperties;
    private readonly Dictionary<PropertyInfo, object> _oldValues = new();

    public ChangeTracker(T target)
    {
        _target = target ?? throw new ArgumentNullException(nameof(target));
        _trackedProperties = typeof(T)
            .GetProperties()
            .Where(p => p.GetCustomAttribute<TrackChangesAttribute>() != null)
            .ToList();

        AcceptChanges();
    }

    public List<PropertyChange> GetChanges()
    {
        var changes = new List<PropertyChange>();

        foreach (var prop in _trackedProperties)
        {
            var currentValue = prop.GetValue(_target);
            var oldValue = _oldValues[prop];

            if (!Equals(oldValue, currentValue))
            {
                changes.Add(new PropertyChange
                {
                    PropertyName = prop.Name,
                    OldValue = oldValue,
                    NewValue = currentValue
                });
            }
        }

        return changes;
    }

    public void AcceptChanges()
    {
        foreach (var prop in _trackedProperties)
        {
            _oldValues[prop] = prop.GetValue(_target);
        }
    }
}

public class Employee
{
    public string Name { get; set; }

    [TrackChanges]
    public string Position { get; set; }

    [TrackChanges]
    public decimal Salary { get; set; }

    public Employee(string name, string position, decimal salary)
    {
        Name = name;
        Position = position;
        Salary = salary;
    }
}

class Program
{
    static void Main()
    {
        var emp = new Employee("Иван", "Разработчик", 100000m);
        var tracker = new ChangeTracker<Employee>(emp);

        emp.Name = "Алексей"; // Без [TrackChanges]
        emp.Position = "Senior Разработчик";
        emp.Salary = 150000m;

        Console.WriteLine("Изменения:");
        foreach (var change in tracker.GetChanges())
        {
            Console.WriteLine(change);
        }

        tracker.AcceptChanges();

        emp.Salary = 160000m;

        Console.WriteLine("\nИзменения после AcceptChanges:");
        foreach (var change in tracker.GetChanges())
        {
            Console.WriteLine(change);
        }
    }
}