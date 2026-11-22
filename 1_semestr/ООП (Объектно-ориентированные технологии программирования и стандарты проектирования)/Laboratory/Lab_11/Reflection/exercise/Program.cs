using System;
using System.Linq;
using System.Reflection;

namespace ReflectionDemo
{
    abstract class TargetClass
    {
        // Статический метод
        public static void MyStaticMethod() { }

        // Обычный метод экземпляра
        public void RegularMethod() { }

        // Виртуальный метод
        public virtual void MyVirtualMethod() { }

        // Абстрактный метод
        public abstract void MyAbstractMethod();

        // Перегруженные методы 
        public void ProcessData(string text) { }
        public void ProcessData(int number) { }
        public void ProcessData(int number, bool flag) { }

        // Приватный метод
        private void HiddenPrivateMethod() { }
    }
    class Program
    {
        static void Main(string[] args)
        {

            Type targetType = typeof(TargetClass);

            MethodInfo[] allMethods = targetType.GetMethods(
                BindingFlags.Public |
                BindingFlags.NonPublic |
                BindingFlags.Instance |
                BindingFlags.Static |
                BindingFlags.DeclaredOnly
            );

            Console.WriteLine($"Всего найдено методов: {allMethods.Length}\n");

            var staticMethods = allMethods.Where(m => m.IsStatic);
            PrintGroup("(Static)", staticMethods);

            var abstractMethods = allMethods.Where(m => m.IsAbstract);
            PrintGroup("(Abstract)", abstractMethods);

            var virtualMethods = allMethods.Where(m => m.IsVirtual && !m.IsAbstract);
            PrintGroup("(Virtual)", virtualMethods);

            var overloadedMethods = allMethods
                .GroupBy(m => m.Name)
                .Where(group => group.Count() > 1)
                .SelectMany(group => group);
            PrintGroup("(Overloaded)", overloadedMethods);

            var privateMethods = allMethods.Where(m => m.IsPrivate && !m.IsStatic);
            PrintGroup("(Private)", privateMethods);

            Console.ReadLine();
        }

        static void PrintGroup(string groupTitle, IEnumerable<MethodInfo> methods)
        {
            Console.WriteLine(groupTitle);

            if (!methods.Any())
            {
                Console.WriteLine("  (методы не найдены)");
                Console.WriteLine();
                return;
            }

            foreach (MethodInfo method in methods)
            {
                var parameters = method.GetParameters()
                    .Select(p => $"{p.ParameterType.Name} {p.Name}");
                string paramString = string.Join(", ", parameters);

                Console.WriteLine($"{method.Name}({paramString})");
            }
            Console.WriteLine();
        }
    }
}
