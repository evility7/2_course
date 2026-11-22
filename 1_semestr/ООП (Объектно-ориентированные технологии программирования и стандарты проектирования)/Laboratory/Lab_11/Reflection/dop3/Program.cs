/*Напишите программу, которая анализирует текущую сборку (где выполняется код)
 * и выводит полную информацию о ней: имя сборки, версию, путь к файлу, а также
 * статистику по всем типам, объявленным в сборке. Для каждого типа выведите его имя,
 * категорию (класс, структура, перечисление, интерфейс) и количество членов
 * (полей, свойств, методов, конструкторов). В конце выведите общую статистику по сборке.*/

using System;
using System.Linq;
using System.Reflection;

class Program
{
    static void Main()
    {
        // 1. Получение информации о текущей сборке
        Assembly assembly = Assembly.GetExecutingAssembly();
        AssemblyName assemblyName = assembly.GetName();

        Console.WriteLine("ИНФОРМАЦИЯ О СБОРКЕ");
        Console.WriteLine($"Имя сборки:    {assemblyName.Name}");
        Console.WriteLine($"Версия:        {assemblyName.Version}");
        Console.WriteLine($"Путь к файлу:  {assembly.Location}");
        Console.WriteLine(new string('-', 50));

        // Счетчики для общей статистики
        int totalClasses = 0;
        int totalStructs = 0;
        int totalEnums = 0;
        int totalInterfaces = 0;
        int totalOthers = 0;

        int totalFields = 0;
        int totalProperties = 0;
        int totalMethods = 0;
        int totalConstructors = 0;

        // Анализ типов в сборке
        Type[] types = assembly.GetTypes();

        Console.WriteLine("АНАЛИЗ ТИПОВ");
        foreach (Type type in types)
        {
            // Определение категории типа
            string category;
            if (type.IsInterface) { category = "Интерфейс"; totalInterfaces++; }
            else if (type.IsEnum) { category = "Перечисление"; totalEnums++; }
            else if (type.IsValueType && !type.IsPrimitive) { category = "Структура"; totalStructs++; }
            else if (type.IsClass) { category = "Класс"; totalClasses++; }
            else { category = "Другое"; totalOthers++; }

            // Подсчет членов для конкретного типа (всех уровней доступа)
            BindingFlags flags = BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Instance | BindingFlags.Static;

            int fieldsCount = type.GetFields(flags).Length;
            int propertiesCount = type.GetProperties(flags).Length;
            int methodsCount = type.GetMethods(flags).Length;
            int constructorsCount = type.GetConstructors(flags).Length;

            // Суммирование в общую статистику
            totalFields += fieldsCount;
            totalProperties += propertiesCount;
            totalMethods += methodsCount;
            totalConstructors += constructorsCount;

            // Вывод информации по типу
            Console.WriteLine($"Тип: {type.FullName} ({category})");
            Console.WriteLine($"  - Полей: {fieldsCount}, Свойств: {propertiesCount}, Методов: {methodsCount}, Конструкторов: {constructorsCount}");
            Console.WriteLine();
        }

        // Вывод общей статистики
        Console.WriteLine(new string('-', 50));
        Console.WriteLine("ОБЩАЯ СТАТИСТИКА СБОРКИ");
        Console.WriteLine($"Всего типов: {types.Length}");
        Console.WriteLine($"  - Классов:       {totalClasses}");
        Console.WriteLine($"  - Структур:      {totalStructs}");
        Console.WriteLine($"  - Перечислений:  {totalEnums}");
        Console.WriteLine($"  - Интерфейсов:   {totalInterfaces}");
        if (totalOthers > 0) Console.WriteLine($"  - Других типов:  {totalOthers}");
        Console.WriteLine();
        Console.WriteLine("Всего членов в сборке:");
        Console.WriteLine($"  - Полей:         {totalFields}");
        Console.WriteLine($"  - Свойств:       {totalProperties}");
        Console.WriteLine($"  - Методов:       {totalMethods}");
        Console.WriteLine($"  - Конструкторов: {totalConstructors}");
    }
}

// Тестовые типы для наполнения статистики при запуске
interface ITest { void Process(); }
struct Point { public int X; public int Y; }
enum Status { Active, Inactive }
class SampleClass
{
    private string _data;
    public int Number { get; set; }
    public SampleClass() { }
    public void Display() { }
}
