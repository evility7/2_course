/*Создайте метод CompareObjects, который принимает два объекта 
 * и сравнивает их значения всех публичных свойств. Метод должен
 * возвращать true, если значения всех свойств совпадают, и false
 * в противном случае. Используйте рефлексию для получения и 
 * сравнения значений свойств.*/

using System;
using System.Reflection;

class Program
{
    static void Main()
    {
        User user1 = new User { Id = 1, Name = "Alice" };
        User user2 = new User { Id = 1, Name = "Alice" };
        User user3 = new User { Id = 2, Name = "Bob" };

        Console.WriteLine(CompareObjects(user1, user2)); // True
        Console.WriteLine(CompareObjects(user1, user3)); // False
    }

    public static bool CompareObjects(object obj1, object obj2)
    {
        if (obj1 == null && obj2 == null) return true;
        if (obj1 == null || obj2 == null) return false;

        Type type1 = obj1.GetType();
        Type type2 = obj2.GetType();

        if (type1 != type2) return false;

        PropertyInfo[] properties = type1.GetProperties(BindingFlags.Public | BindingFlags.Instance);

        foreach (PropertyInfo property in properties)
        {
            if (property.GetIndexParameters().Length > 0) continue;

            object val1 = property.GetValue(obj1);
            object val2 = property.GetValue(obj2);

            if (val1 == null && val2 == null) continue;
            if (val1 == null || !val1.Equals(val2)) return false;
        }

        return true;
    }
}

class User
{
    public int Id { get; set; }
    public string Name { get; set; }
}
