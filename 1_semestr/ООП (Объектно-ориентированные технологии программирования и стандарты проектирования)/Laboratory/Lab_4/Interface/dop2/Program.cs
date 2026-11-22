/*Создайте интерфейсы IFlyable, ISwimmable, IRunnable. Реализуйте классы:
•	Duck - реализует все три интерфейса
•	Fish - реализует только ISwimmable
•	Dog - реализует IRunnable и ISwimmable
Создайте список животных и выполните действия, соответствующие их возможностям (проверяйте наличие интерфейса через as). Подсчитайте, сколько животных умеет плавать, летать, бегать.
*/
using System;

// Интерфейсы возможностей
interface IFlyable
{
    void Fly();
}

interface ISwimmable
{
    void Swim();
}

interface IRunnable
{
    void Run();
}

// Классы животных
class Duck : IFlyable, ISwimmable, IRunnable
{
    public void Fly() => Console.WriteLine("Утка летит");
    public void Swim() => Console.WriteLine("Утка плывет");
    public void Run() => Console.WriteLine("Утка бежит");
}

class Fish : ISwimmable
{
    public void Swim() => Console.WriteLine("Рыба плывет");
}

class Dog : IRunnable, ISwimmable
{
    public void Run() => Console.WriteLine("Собака бежит");
    public void Swim() => Console.WriteLine("Собака плывет");
}

class Program
{
    static void Main()
    {
        // Список различных животных
        List<object> animals = new List<object>
        {
            new Duck(),
            new Fish(),
            new Dog(),
            new Duck()
        };

        // Счетчики способностей
        int flyCount = 0;
        int swimCount = 0;
        int runCount = 0;

        Console.WriteLine("Действия животных");

        foreach (var animal in animals)
        {
            Console.WriteLine($"\nОбъект: {animal.GetType().Name}");

            // Проверка и выполнение для IFlyable
            IFlyable flyable = animal as IFlyable; // Оператор as вернет null, если интерфейс не реализован
            if (flyable != null)
            {
                flyable.Fly();
                flyCount++;
            }

            // Проверка и выполнение для ISwimmable
            ISwimmable swimmable = animal as ISwimmable;
            if (swimmable != null)
            {
                swimmable.Swim();
                swimCount++;
            }

            // Проверка и выполнение для IRunnable
            IRunnable runnable = animal as IRunnable;
            if (runnable != null)
            {
                runnable.Run();
                runCount++;
            }
        }

        // Подсчет результатов
        Console.WriteLine("\nСТАТИСТИКА");
        Console.WriteLine($"Умеют летать: {flyCount}");
        Console.WriteLine($"Умеют плавать: {swimCount}");
        Console.WriteLine($"Умеют бегать:  {runCount}");
    }
}