using System;
using System.Linq;

#region 1. Перечисления
public enum DeviceType { Light, Heater, Cooler, WaterValve, FireAlarm }
public enum DeviceStatus { Off, On }
public enum Priority { Low, Medium, High }
#endregion

#region 2. Структуры данных
public struct Device
{
    public int Id { get; set; }
    public DeviceType Type { get; set; }
    public DeviceStatus Status { get; set; }
    public double PowerUsage { get; set; } // Потребление в ваттах

    public Device(int id, DeviceType type, double power)
    {
        Id = id;
        Type = type;
        Status = DeviceStatus.Off;
        PowerUsage = power;
    }
}

public struct Room
{
    public string Name { get; set; }
    public double Temperature { get; set; }
    public double Humidity { get; set; }
    public int[] DeviceIds { get; set; } // ID устройств в этой комнате

    public Room(string name, double temp, double hum, int[] deviceIds)
    {
        Name = name;
        Temperature = temp;
        Humidity = hum;
        DeviceIds = deviceIds;
    }
}

public struct Scenario
{
    public string Name { get; set; }
    public Priority Priority { get; set; }

    // Условия активации
    public bool TriggeredByTemp { get; set; }
    public double TargetTemp { get; set; }
    public bool IsTriggered { get; set; }

    // Действия (какое устройство включить/выключить)
    public int TargetDeviceId { get; set; }
    public DeviceStatus ActionStatus { get; set; }

    public Scenario(string name, Priority priority, bool trigTemp, double targetTemp, int deviceId, DeviceStatus action)
    {
        Name = name;
        Priority = priority;
        TriggeredByTemp = trigTemp;
        TargetTemp = targetTemp;
        TargetDeviceId = deviceId;
        ActionStatus = action;
        IsTriggered = false;
    }
}

public struct SmartHome
{
    public Room[] Rooms { get; set; }
    public Device[] Devices { get; set; }
    public Scenario[] Scenarios { get; set; }

    // 1. Автоматическое управление климатом
    public void AutoClimateControl()
    {
        Console.WriteLine("\n[Климат-контроль] Проверка комнат...");

        // Локальная копия для безопасности внутри структуры
        var devicesCopy = this.Devices;

        for (int i = 0; i < Rooms.Length; i++)
        {
            foreach (int devId in Rooms[i].DeviceIds)
            {
                int dIndex = Array.FindIndex(devicesCopy, d => d.Id == devId);
                if (dIndex == -1) continue;

                // Если холодно (< 18) — включаем обогреватель
                if (Rooms[i].Temperature < 18 && Devices[dIndex].Type == DeviceType.Heater)
                {
                    Devices[dIndex].Status = DeviceStatus.On;
                    Console.WriteLine($"В комнате {Rooms[i].Name} холодно ({Rooms[i].Temperature}°C). Включен обогреватель.");
                }
                // Если жарко (> 25) — включаем кондиционер (Cooler)
                else if (Rooms[i].Temperature > 25 && Devices[dIndex].Type == DeviceType.Cooler)
                {
                    Devices[dIndex].Status = DeviceStatus.On;
                    Console.WriteLine($"В комнате {Rooms[i].Name} жарко ({Rooms[i].Temperature}°C). Включено охлаждение.");
                }
            }
        }
    }

    // 2. Обнаружение нештатных ситуаций (Пожар/Протечка)
    public void SecurityCheck()
    {
        Console.WriteLine("\n[Безопасность] Сканирование датчиков...");
        for (int i = 0; i < Rooms.Length; i++)
        {
            // Пожар: температура выше 60 градусов
            if (Rooms[i].Temperature > 60)
            {
                Console.WriteLine($"ТРЕВОГА! Пожар в комнате {Rooms[i].Name}! Температура: {Rooms[i].Temperature}°C!");
                for (int d = 0; d < Devices.Length; d++)
                {
                    if (Devices[d].Type == DeviceType.FireAlarm) Devices[d].Status = DeviceStatus.On;
                }
            }
            // Протечка: влажность 100%
            if (Rooms[i].Humidity >= 100)
            {
                Console.WriteLine($"ТРЕВОГА! Протечка воды в комнате {Rooms[i].Name}!");
                for (int d = 0; d < Devices.Length; d++)
                {
                    if (Devices[d].Type == DeviceType.WaterValve) Devices[d].Status = DeviceStatus.Off;
                }
            }
        }
    }

    // 3. Оптимизация энергопотребления (Эко-режим)
    public void OptimizeEnergy()
    {
        Console.WriteLine("\n[Эко-режим] Выключение лишнего света...");
        for (int i = 0; i < Devices.Length; i++)
        {
            if (Devices[i].Type == DeviceType.Light && Devices[i].Status == DeviceStatus.On)
            {
                Devices[i].Status = DeviceStatus.Off;
                Console.WriteLine($"Устройство {Devices[i].Id} (Свет) выключено для экономии.");
            }
        }
    }

    // 4. Сбор статистики
    public void DisplayStats()
    {
        double totalPower = 0;
        int activeDevices = 0;

        foreach (var dev in Devices)
        {
            if (dev.Status == DeviceStatus.On)
            {
                totalPower += dev.PowerUsage;
                activeDevices++;
            }
        }

        Console.WriteLine("\nСТАТИСТИКА ДОМА:");
        Console.WriteLine($"Активных устройств: {activeDevices} шт.");
        Console.WriteLine($"Текущее потребление энергии: {totalPower} Вт");
    }

    // 5. Приоритезация действий при конфликте сценариев (ИСПРАВЛЕНО)
    public void RunScenarios()
    {
        Console.WriteLine("\n[Сценарии] Проверка триггеров...");

        // ИСПРАВЛЕНИЕ ОШИБКИ CS1673: Копируем массивы структуры в локальные переменные
        var roomsLocal = this.Rooms;
        var scenariosLocal = this.Scenarios;
        var devicesLocal = this.Devices;

        // Шаг 1: Проверяем условия активации сценариев
        for (int s = 0; s < scenariosLocal.Length; s++)
        {
            if (scenariosLocal[s].TriggeredByTemp)
            {
                // Используем локальный массив 'roomsLocal' вместо поля 'Rooms'
                Scenarios[s].IsTriggered = roomsLocal.Any(r => r.Temperature < scenariosLocal[s].TargetTemp);
            }
        }

        // Обновляем локальную копию после изменения IsTriggered
        scenariosLocal = this.Scenarios;

        // Шаг 2: Разрешаем конфликты по приоритету для каждого устройства
        for (int d = 0; d < devicesLocal.Length; d++)
        {
            int devId = devicesLocal[d].Id;

            // Используем локальный массив 'scenariosLocal'
            var activeConflicts = scenariosLocal
                .Where(s => s.TargetDeviceId == devId && s.IsTriggered)
                .OrderByDescending(s => s.Priority)
                .ToArray();

            if (activeConflicts.Length > 0)
            {
                var winningScenario = activeConflicts[0];
                Devices[d].Status = winningScenario.ActionStatus;
                Console.WriteLine($"Сценарий '{winningScenario.Name}' (Приоритет: {winningScenario.Priority}) перехватил управление устройством {devId}. Статус: {Devices[d].Status}");
            }
        }
    }
}
#endregion

class Program
{
    static void Main()
    {
        // 1. Создаем устройства
        Device[] mainDevices = new Device[]
        {
            new Device(1, DeviceType.Heater, 1500),
            new Device(2, DeviceType.Light, 60),
            new Device(3, DeviceType.FireAlarm, 10),
            new Device(4, DeviceType.WaterValve, 25)
        };

        // 2. Создаем комнаты (В гостиной холодно: 15 градусов)
        Room[] homeRooms = new Room[]
        {
            new Room("Гостиная", 15.0, 45.0, new int[] { 1, 2 }),
            new Room("Кухня", 22.0, 100.0, new int[] { 4 })
        };

        // 3. Создаем конфликтующие сценарии для устройства №1 (Обогреватель)
        Scenario[] homeScenarios = new Scenario[]
        {
            new Scenario("Эко-обогрев", Priority.Low, true, 18.0, 1, DeviceStatus.Off),
            new Scenario("ЗАМОРОЗКА! Прогрев", Priority.High, true, 16.0, 1, DeviceStatus.On)
        };

        // 4. Инициализируем Умный Дом
        SmartHome myHome = new SmartHome { Devices = mainDevices, Rooms = homeRooms, Scenarios = homeScenarios };

        // Изначально включим свет для теста эко-режима
        myHome.Devices[1].Status = DeviceStatus.On;

        // Демонстрация работы систем умного дома
        myHome.AutoClimateControl();
        myHome.SecurityCheck();
        myHome.RunScenarios();       // Запуск сценариев с приоритетом (Выиграет High)
        myHome.OptimizeEnergy();
        myHome.DisplayStats();
    }
}
