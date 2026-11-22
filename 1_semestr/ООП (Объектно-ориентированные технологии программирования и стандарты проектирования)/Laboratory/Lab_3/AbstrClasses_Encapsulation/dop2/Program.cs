using System;

public abstract class Character
{
    // Поля защищены, но доступны для чтения через свойства
    public string Name { get; protected set; }
    public int Level { get; protected set; }
    public int Experience { get; protected set; }

    private double _healthy;
    public double Healthy
    {
        get => _healthy;
        protected set => _healthy = value < 0 ? 0 : value;
    }

    public double Strong { get; protected set; }
    public double Dexterity { get; protected set; }
    public double Intellect { get; protected set; }

    public abstract void Attack(Character target);
    public abstract void TakeDamage(double damage);

    protected void LevelUp()
    {
        Level += 1;
    }

}

public class Warrior : Character
{
    public bool IsFury { get; private set; }
    public bool IsBlocking { get; private set; }
    private int _attackCounter;

    public Warrior(string name, int level)
    {
        Name = name;
        Level = level;
        Healthy = 120 + 18 * level;
        Strong = 14 + 2 * level;
        Dexterity = 8 + 1 * level;
        Intellect = 5 + 1 * level;
    }

    public override void Attack(Character target)
    {
        IsBlocking = false;

        double damage = Strong * 2 + Dexterity;

        if (IsFury)
        {
            damage *= 1.25;
            Console.WriteLine($"{Name} наносит КРИТИЧЕСКИЙ удар ярости по {target.Name}!");
            IsFury = false;
            _attackCounter = 0;
        }
        else
        {
            _attackCounter++;
            Console.WriteLine($"{Name} атакует {target.Name}. (Обычных атак: {_attackCounter}/3)");
            if (_attackCounter >= 3)
            {
                IsFury = true;
                Console.WriteLine($"{Name} впадает в состояние ярости! Следующий удар будет усилен.");
            }
        }

        target.TakeDamage(damage);
    }

    public override void TakeDamage(double damage)
    {
        if (IsBlocking)
        {
            damage *= 0.2;
            Console.WriteLine($"{Name} заблокировал большую часть урона!");
            IsBlocking = false;
        }
        Healthy -= damage;
        Console.WriteLine($"{Name} получил {damage} урона. Осталось здоровья: {Healthy}");
    }

    public void Blocking()
    {
        Console.WriteLine($"{Name} встает в защитную стойку!");
        IsBlocking = true;
    }
}

public class Mage : Character
{
    public int Mana { get; private set; }

    public Mage(string name, int level)
    {
        Name = name;
        Level = level;
        Healthy = 70 + 8 * level;
        Strong = 6 + 1 * level;
        Dexterity = 7 + 1 * level;
        Intellect = 16 + 3 * level;
        Mana = 50 + 15 * level;
    }

    public override void Attack(Character target)
    {
        Console.WriteLine($"\nХод {Name}. Выберите заклинание:\n1 - Fireball (Стоимость: 5 MP)\n2 - Inferno (Стоимость: 20 MP)");
        string input = Console.ReadLine();

        double damage = 0;

        switch (input)
        {
            case "1":
                if (Mana >= 5)
                {
                    Mana += 5;
                    damage = Intellect + Strong;
                    Console.WriteLine($"{Name} кастует Fireball в {target.Name}!");
                    target.TakeDamage(damage);
                }
                else Console.WriteLine("Недостаточно маны! Пропуск хода.");
                break;
            case "2":
                if (Mana >= 20)
                {
                    Mana -= 15;
                    damage = Intellect * 2.5;
                    Console.WriteLine($"{Name} обрушивает Inferno на {target.Name}!");
                    target.TakeDamage(damage);
                }
                else Console.WriteLine("Недостаточно маны! Пропуск хода.");
                break;
            default:
                Console.WriteLine("Заклинание не распознано. Пропуск хода.");
                break;
        }
    }

    public override void TakeDamage(double damage)
    {
        Healthy -= damage;
        Console.WriteLine($"{Name} получил {damage} урона. Осталось здоровья: {Healthy}");
    }
}

public class Archer : Character
{
    public double Accuracy { get; private set; } // Меткость

    public Archer(string name, int level)
    {
        Name = name;
        Level = level;
        Healthy = 90 + 12 * level;
        Strong = 9 + 1 * level;
        Dexterity = 15 + 3 * level;
        Intellect = 8 + 1 * level;
        Accuracy = 70 + 2 * level; // Базовый шанс попасть %
    }

    public override void Attack(Character target)
    {
        Random rand = new Random();
        // Проверка на попадание
        if (rand.Next(1, 101) > Accuracy)
        {
            Console.WriteLine($"{Name} промахнулся по {target.Name}!");
            return;
        }

        double damage = Dexterity * 1.5 + Strong;

        // Шанс критического удара зависит от ловкости
        double critChance = Dexterity / 2;
        if (rand.Next(1, 161) <= critChance)
        {
            damage *= 2;
            Console.WriteLine($"КРИТИЧЕСКОЕ ПОПАДАНИЕ! {Name} попал в уязвимое место {target.Name}!");
        }
        else
        {
            Console.WriteLine($"{Name} успешно поражает стрелой {target.Name}.");
        }

        target.TakeDamage(damage);
    }

    public override void TakeDamage(double damage)
    {
        Healthy -= damage;
        Console.WriteLine($"{Name} получил {damage} урона. Осталось здоровья: {Healthy}");
    }
}

class Program
{
    static void Main(string[] args)
    {

        Console.WriteLine("ДОБРО ПОЖАЛОВАТЬ НА АРЕНУ ГЕРОЕВ");

        // Создаем персонажей 5-го уровня
        Warrior warrior = new Warrior("Конан (Воин)", 2);
        Mage mage = new Mage("Гэндальф (Маг)", 4);
        Archer archer = new Archer("Леголас (Лучник)", 4);

        // Выбираем двух бойцов для дуэли
        Character player1 = warrior;
        Character player2 = mage;

        Console.WriteLine($"\nСегодня на арене сражаются: {player1.Name} и {player2.Name}!");
        Console.WriteLine("--------------------------------------------------");
        Console.WriteLine($"Характеристики {player1.Name}: HP={player1.Healthy}, Сила={player1.Strong}");
        Console.WriteLine($"Характеристики {player2.Name}: HP={player2.Healthy}, Интеллект={player2.Intellect}, MP={mage.Mana}");
        Console.WriteLine("--------------------------------------------------\n");

        int round = 1;
        Random rand = new Random();

        // Цикл боя, пока оба живы
        while (player1.Healthy > 0 && player2.Healthy > 0)
        {
            Console.ForegroundColor = ConsoleColor.Yellow;
            Console.WriteLine($"--- РАУНД {round} ---");
            Console.ResetColor();

            // --- ХОД ПЕРВОГО ИГРОКА (Воин) ---
            if (player1.Healthy > 0)
            {
                // ИИ для Воина: если здоровье меньше 40% и блок не активен, с шансом 40% встает в блок
                if (player1.Healthy < (120 + 18 * player1.Level) * 0.4 && rand.Next(1, 101) <= 40)
                {
                    ((Warrior)player1).Blocking();
                }
                else
                {
                    player1.Attack(player2);
                }
            }

            Console.WriteLine(); // Разделитель строк

            // --- ХОД ВТОРОГО ИГРОКА (Маг) ---
            if (player2.Healthy > 0)
            {
                // Для мага вызывается его Attack(), который попросит ввести 1 или 2 в консоли
                player2.Attack(player1);
            }

            Console.WriteLine("--------------------------------------------------");
            round++;
        }

        // Определение победителя
        Console.ForegroundColor = ConsoleColor.Green;
        Console.WriteLine("\nБОЙ ОКОНЧЕН");
        if (player1.Healthy > 0)
        {
            Console.WriteLine($"Победил {player1.Name}! Осталось здоровья: {player1.Healthy:F1}");
        }
        else if (player2.Healthy > 0)
        {
            Console.WriteLine($"Победил {player2.Name}! Осталось здоровья: {player2.Healthy:F1}");
        }
        else
        {
            Console.WriteLine("Взаимное уничтожение! Никто не выжил.");
        }
        Console.ResetColor();

        Console.ReadLine(); // Держим консоль открытой
    }
}
