/*Создайте интерфейс IPlugin с методами Initialize(), Execute() и Shutdown(). Реализуйте несколько плагинов:
•	LoggerPlugin - логирует все действия
•	TimerPlugin - засекает время выполнения
•	ValidatorPlugin - проверяет входные данные
Создайте класс PluginManager, который загружает список плагинов и выполняет их в определенном порядке. Продемонстрируйте, как плагины могут расширять функциональность программы без изменения основного кода.
*/

using System;
using System.Diagnostics;

interface IPlugin
{
    void Initialize();
    void Shutdown();
    void Execute();
}

class LoggerPlugin : IPlugin
{
    public void Initialize()
{
    Console.WriteLine("[Logger] Инициализация: подключение к системе логов...");
}

public void Execute()
{
    Console.WriteLine("[Logger] Выполнение: запись операции в лог-файл.");
}

public void Shutdown()
{
    Console.WriteLine("[Logger] Завершение: сохранение и закрытие лога.");
}
}

class TimerPlugin : IPlugin
{
    private Stopwatch stopwatch;

    public void Initialize()
    {
        stopwatch = new Stopwatch();
        Console.WriteLine("[Timer] Инициализация: таймер готов.");
    }

    public void Execute()
    {
        stopwatch.Start();
        Console.WriteLine("[Timer] Выполнение: замер времени запущен...");

        // Имитация работы
        Thread.Sleep(300);

        stopwatch.Stop();
        Console.WriteLine($"[Timer] Время выполнения операции: {stopwatch.ElapsedMilliseconds} мс.");
    }

    public void Shutdown()
    {
        Console.WriteLine("[Timer] Завершение: сброс таймера.");
    }
}

class ValidatorPlugin : IPlugin
{
    public void Initialize()
    {
        Console.WriteLine("[Validator] Инициализация: проверка готовности правил валидации...");
    }

    public void Execute()
    {
        Console.WriteLine("[Validator] Выполнение: проверка входных данных... Данные корректны!");
    }

    public void Shutdown()
    {
        Console.WriteLine("[Validator] Завершение: очистка ресурсов валидатора.");
    }
}
class PluginManager
{
    private List<IPlugin> plugins = new List<IPlugin>();

    // Регистрация нового плагина
    public void RegisterPlugin(IPlugin plugin)
    {
        plugins.Add(plugin);
    }

    // Инициализация всех зарегистрированных плагинов
    public void InitializeAll()
    {
        Console.WriteLine("ИНИЦИАЛИЗАЦИЯ ПЛАГИНОВ");
        foreach (var plugin in plugins)
        {
            plugin.Initialize();
        }
    }

    // Выполнение всех плагинов
    public void ExecuteAll()
    {
        Console.WriteLine(" ВЫПОЛНЕНИЕ ПЛАГИНОВ");
        foreach (var plugin in plugins)
        {
            plugin.Execute();
        }
    }

    // Завершение работы всех плагинов
    public void ShutdownAll()
    {
        Console.WriteLine("ЗАВЕРШЕНИЕ РАБОТЫ ПЛАГИНОВ");
        foreach (var plugin in plugins)
        {
            plugin.Shutdown();
        }
    }
}

class Program
{
    static void Main()
    {
        // Создаем менеджер плагинов
        PluginManager manager = new PluginManager();

        // Регистрируем плагины в нужной последовательности
        manager.RegisterPlugin(new ValidatorPlugin());
        manager.RegisterPlugin(new LoggerPlugin());
        manager.RegisterPlugin(new TimerPlugin());

        // Запускаем полный жизненный цикл плагинов
        manager.InitializeAll();
        manager.ExecuteAll();
        manager.ShutdownAll();
    }
}
