using System;

public abstract class Sportsman
{
    public string Name { get; protected set; }
    public string SportName { get; protected set; }

    private int _countMedal;
    public int CountMedal
    {
        get { return _countMedal; }
    }

    protected Sportsman(string name, string sportName, int countMedal)
    {
        Name = name;
        SportName = sportName;
        _countMedal = countMedal;
    }

    public void AddMedal()
    {
        _countMedal++;
        Console.WriteLine($"{Name} получает заслуженную медаль! Всего медалей: {_countMedal}");
    }

    public abstract void Train();
}

public class Footballer : Sportsman
{
    public int GoalsScored { get; private set; } = 0;

    public Footballer(string name, int countMedal) : base(name, "Футбол", countMedal) { }

    public override void Train()
    {
        Console.WriteLine($"{Name} отрабатывает удары по воротам на футбольном поле.");
    }

    public void ScoreGoal()
    {
        GoalsScored++;
        Console.WriteLine($"ГООООЛЛЛ! {Name} забил гол! Всего голов: {GoalsScored}");
    }
}

public class Swimmer : Sportsman
{
    public int TotalDistance { get; private set; } = 0;

    public Swimmer(string name, int countMedal) : base(name, "Плавание", countMedal) { }

    public override void Train()
    {
        Console.WriteLine($"{Name} тренирует дыхание и технику в бассейне.");
    }

    public void SwimDistance(int meters)
    {
        TotalDistance += meters;
        Console.WriteLine($"{Name} проплыл дистанцию {meters} м. Всего проплыл: {TotalDistance} м.");
    }
}

public class Runner : Sportsman
{
    public int TotalDistance { get; private set; } = 0;

    public Runner(string name, int countMedal) : base(name, "Легкая атлетика", countMedal) { }

    public override void Train()
    {
        Console.WriteLine($"{Name} бегает на стадионе.");
    }
    public void RunDistance(int meters)
    {
        TotalDistance += meters;
        Console.WriteLine($"{Name} пробежал дистанцию {meters} м. Всего пробежал: {TotalDistance} м.");
    }
}

class Program
{
    static void Main()
    {

        Footballer footballer = new Footballer("Лионель", 7);
        Swimmer swimmer = new Swimmer("Майкл", 23);
        Runner runner = new Runner("Усэйн", 8);

        Console.WriteLine($"Футболиста {footballer.Name}");
        footballer.Train();
        footballer.ScoreGoal();
        footballer.AddMedal();

        Console.WriteLine($"\nПлавец {swimmer.Name}");
        swimmer.Train();
        swimmer.SwimDistance(200);
        swimmer.AddMedal();

        Console.WriteLine($"\nБегун {runner.Name}");
        runner.Train();
        runner.RunDistance(100);
        runner.AddMedal();

        int AllMedal = footballer.CountMedal + swimmer.CountMedal + runner.CountMedal;
        Console.WriteLine($"Всего медалей завоевано - {AllMedal}");
    }
}
