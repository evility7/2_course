using System;
using System.Collections.Generic;
using System.Linq;

namespace University;

public enum AcademicStatus { Excellent, Good, Satisfactory, Failing, NoGrades }

public class Student
{
    private readonly List<Grade> _grades = new();

    public int Id { get; }
    public string FullName { get; }
    public Group? Group { get; internal set; }
    public IReadOnlyList<Grade> Grades => _grades;

    public Student(int id, string fullName) { Id = id; FullName = fullName; }

    internal void AddGrade(Grade g) => _grades.Add(g);

    public double AverageScore => _grades.Count == 0 ? 0 : _grades.Average(g => g.Score);

    // 5 – отличник, 4 – хорошист, 3 – троечник
    public AcademicStatus Status
    {
        get
        {
            if (_grades.Count == 0) return AcademicStatus.NoGrades;
            if (_grades.Any(g => g.Score == 2)) return AcademicStatus.Failing;
            double avg = AverageScore;
            if (avg >= 4.5) return AcademicStatus.Excellent;
            if (avg >= 3.5) return AcademicStatus.Good;
            return AcademicStatus.Satisfactory;
        }
    }

    public static string StatusName(AcademicStatus s) => s switch
    {
        AcademicStatus.Excellent => "отличник",
        AcademicStatus.Good => "хорошист",
        AcademicStatus.Satisfactory => "троечник",
        AcademicStatus.Failing => "неуспевающий",
        _ => "нет оценок"
    };
}

public class Group
{
    private readonly List<Student> _students = new();

    public string Name { get; }
    public IReadOnlyList<Student> Students => _students;

    public Group(string name) => Name = name;

    public void AddStudent(Student s)
    {
        if (s.Group != null) throw new InvalidOperationException($"{s.FullName} уже в группе {s.Group.Name}");
        _students.Add(s);
        s.Group = this;
    }
}

public class Teacher
{
    private readonly List<Course> _courses = new();

    public int Id { get; }
    public string FullName { get; }
    public IReadOnlyList<Course> Courses => _courses;

    public Teacher(int id, string fullName) { Id = id; FullName = fullName; }

    internal void AddCourse(Course c) => _courses.Add(c);

    /// <summary>Выставление оценки за экзамен (только преподаватель курса).</summary>
    public Grade SetGrade(Student student, Exam exam, int score)
    {
        if (exam.Course.Teacher != this)
            throw new InvalidOperationException($"{FullName} не ведёт курс «{exam.Course.Name}»");
        if (student.Group == null || !exam.Course.Groups.Contains(student.Group))
            throw new InvalidOperationException($"Группа студента не изучает курс «{exam.Course.Name}»");
        if (score is < 2 or > 5)
            throw new ArgumentOutOfRangeException(nameof(score), "Оценка от 2 до 5");

        var grade = new Grade(student, exam, score, this);
        student.AddGrade(grade);
        return grade;
    }
}

public class Course
{
    private readonly List<Group> _groups = new();

    public string Name { get; }
    public int Hours { get; }
    public Teacher? Teacher { get; private set; }
    public IReadOnlyList<Group> Groups => _groups;

    public Course(string name, int hours) { Name = name; Hours = hours; }

    public void AssignTeacher(Teacher t)
    {
        Teacher = t;
        t.AddCourse(this);
    }

    public void AddGroup(Group g) => _groups.Add(g);
}

public class Exam
{
    public Course Course { get; }
    public DateTime Date { get; }
    public Exam(Course course, DateTime date) { Course = course; Date = date; }
}

public class Grade
{
    public Student Student { get; }
    public Exam Exam { get; }
    public int Score { get; }
    public Teacher Teacher { get; }
    public DateTime Date { get; } = DateTime.Now;

    public Grade(Student student, Exam exam, int score, Teacher teacher)
    {
        Student = student; Exam = exam; Score = score; Teacher = teacher;
    }
}

// Ведомость успеваемости студента
public class Transcript
{
    public Student Student { get; }
    public Transcript(Student student) => Student = student;

    public void Print()
    {
        Console.WriteLine($"\n=== Ведомость: {Student.FullName} (группа {Student.Group?.Name}) ===");
        Console.WriteLine($"{"Дисциплина",-22}{"Дата",-12}{"Оценка",-8}Преподаватель");
        foreach (var g in Student.Grades)
            Console.WriteLine($"{g.Exam.Course.Name,-22}{g.Exam.Date:dd.MM.yyyy,-12}{g.Score,-8}{g.Teacher.FullName}");
        Console.WriteLine($"Средний балл: {Student.AverageScore:F2}");
        Console.WriteLine($"Статус: {Student.StatusName(Student.Status)}");
    }
}

public static class Program
{
    public static void Main()
    {
        // Группа и студенты
        var group = new Group("ИС-21");
        var s1 = new Student(1, "Иванов Иван");
        var s2 = new Student(2, "Петрова Мария");
        var s3 = new Student(3, "Сидоров Олег");
        group.AddStudent(s1); group.AddStudent(s2); group.AddStudent(s3);

        // Преподаватели и курсы
        var t1 = new Teacher(1, "Козлов А.В.");
        var t2 = new Teacher(2, "Орлова Е.С.");
        var math = new Course("Математика", 120);
        var prog = new Course("Программирование", 144);
        var db = new Course("Базы данных", 96);
        math.AssignTeacher(t1);
        prog.AssignTeacher(t2);
        db.AssignTeacher(t2);
        foreach (var c in new[] { math, prog, db }) c.AddGroup(group);

        // Экзамены
        var eMath = new Exam(math, new DateTime(2026, 1, 12));
        var eProg = new Exam(prog, new DateTime(2026, 1, 16));
        var eDb = new Exam(db, new DateTime(2026, 1, 20));

        // Выставление оценок
        t1.SetGrade(s1, eMath, 5); t2.SetGrade(s1, eProg, 5); t2.SetGrade(s1, eDb, 5);
        t1.SetGrade(s2, eMath, 4); t2.SetGrade(s2, eProg, 5); t2.SetGrade(s2, eDb, 4);
        t1.SetGrade(s3, eMath, 3); t2.SetGrade(s3, eProg, 3); t2.SetGrade(s3, eDb, 4);

        // Попытка выставить оценку «чужим» преподавателем
        try { t1.SetGrade(s1, eProg, 5); }
        catch (InvalidOperationException ex) { Console.WriteLine("Ошибка: " + ex.Message); }

        // Ведомости
        foreach (var s in group.Students) new Transcript(s).Print();

        // Сводка по группе
        Console.WriteLine($"\n--- Сводка по группе {group.Name} ---");
        foreach (var s in group.Students.OrderByDescending(x => x.AverageScore))
            Console.WriteLine($"{s.FullName,-18}{s.AverageScore,5:F2}  {Student.StatusName(s.Status)}");
    }
}