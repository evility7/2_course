using System;
using System.Linq;
using System.Reflection;

public interface ITestInterface { void DoSomething(); }

public class TestClass : ITestInterface
{
    private string _secretToken;
    public static int Counter;
    protected double score;

    public string Name { get; set; }
    public int Age { get; private set; }

    public TestClass() { }
    private TestClass(string token) { _secretToken = token; }

    public void DoSomething() { }
    private int CalculateHash(string input) => input.GetHashCode();
    protected internal void InternalWarning() { }
}

class Program
{
    private static string GetAccessModifier(FieldInfo field)
    {
        if (field.IsPublic) return "public";
        if (field.IsPrivate) return "private";
        if (field.IsFamily) return "protected";
        if (field.IsAssembly) return "internal";
        if (field.IsFamilyOrAssembly) return "protected internal";
        if (field.IsFamilyAndAssembly) return "private protected";
        return "";
    }

    private static string GetAccessModifier(MethodBase method)
    {
        if (method.IsPublic) return "public";
        if (method.IsPrivate) return "private";
        if (method.IsFamily) return "protected";
        if (method.IsAssembly) return "internal";
        if (method.IsFamilyOrAssembly) return "protected internal";
        if (method.IsFamilyAndAssembly) return "private protected";
        return "";
    }

    public void getInformation(Type type)
    {
        Console.WriteLine($"Имя: {type.Name}\n" +
            $"Пространство имен: {type.Namespace}\n" +
            $"Базовый класс: {type.BaseType}\n" +
            $"Реализуемый интерфейс: ");

        var interfaces = type.GetInterfaces();

        if (interfaces.Length > 0)
        {
            foreach (var i in interfaces)
            {
                Console.WriteLine($"  - {i.FullName}");
            }
        }
        else
        {
            Console.WriteLine("  Нет реализуемых интерфейсов.");
        }

        BindingFlags flags = BindingFlags.Public | BindingFlags.NonPublic |
                            BindingFlags.Instance | BindingFlags.Static |
                            BindingFlags.DeclaredOnly;

        FieldInfo[] fields = type.GetFields(flags);

        Console.WriteLine($"\nПоля: ");

        if (fields.Length > 0)
        {
            foreach (var field in fields)
            {
                string access = GetAccessModifier(field);
                string staticStr = field.IsStatic ? "static " : "";
                Console.WriteLine($"  {access} {staticStr}{field.FieldType.Name} {field.Name}");
            }
        }
        else
        {
            Console.WriteLine("Поля отсутствуют.");
        }

        Console.WriteLine("\nСвойства");
        var properties = type.GetProperties(flags);
        if (properties.Length > 0)
        {
            foreach (var prop in properties)
            {
                // Получаем методы get и set отдельно
                MethodInfo getMethod = prop.GetGetMethod(true);
                MethodInfo setMethod = prop.GetSetMethod(true);

                string getStr = "";
                string setStr = "";

                // Формируем строку для геттера
                if (getMethod != null)
                {
                    string getAccess = GetAccessModifier(getMethod);
                    getStr = $"{getAccess} get; ";
                }

                // Формируем строку для сеттера
                if (setMethod != null)
                {
                    string setAccess = GetAccessModifier(setMethod);
                    setStr = $"{setAccess} set; ";
                }

                Console.WriteLine($"  {prop.PropertyType.Name} {prop.Name} {{ {getStr}{setStr}}}");
            }
        }
        else
        {
            Console.WriteLine("  Свойства отсутствуют.");
        }

        Console.WriteLine("\nКонструкторы");
        var constructors = type.GetConstructors(flags);
        foreach (var ctor in constructors)
        {
            string access = GetAccessModifier(ctor);
            string paramsStr = string.Join(", ", ctor.GetParameters().Select(p => $"{p.ParameterType.Name} {p.Name}"));
            Console.WriteLine($"  {access} {type.Name}({paramsStr})");
        }

        Console.WriteLine("\nМетоды");
        var methods = type.GetMethods(flags);
        var userMethods = methods.Where(m => !m.IsSpecialName);

        if (userMethods.Any())
        {
            foreach (var method in userMethods)
            {
                string access = GetAccessModifier(method);
                string staticStr = method.IsStatic ? "static " : "";
                string returnType = method.ReturnType.Name;
                string paramsStr = string.Join(", ", method.GetParameters().Select(p => $"{p.ParameterType.Name} {p.Name}"));

                Console.WriteLine($"  {access} {staticStr}{returnType} {method.Name}({paramsStr})");
            }
        }
        else
        {
            Console.WriteLine(" Пользовательские методы отсутствуют.");
        }
    }


    static void Main()
    {
        Program program = new Program();
        Type targetType = typeof(TestClass);
        program.getInformation(targetType);
    }
}
