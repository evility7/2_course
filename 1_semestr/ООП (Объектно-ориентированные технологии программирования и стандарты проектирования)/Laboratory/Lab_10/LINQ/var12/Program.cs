/*
1.Создайте коллекцию строк. Найдите самое длинное слово в коллекции.
Если таких несколько, верните первое из них. 
2. Из той же коллекции создайте словарь (Dictionary), 
где ключом является слово, а значением — количество его вхождений в коллекцию.
*/

using System;
using System.Linq;
using System.Threading.Tasks.Dataflow;

public class Student
{
    // Свойство для хранения имени студента
    public string SurName { get; set; }
    public string Name { get; set; }
}
class Program {
    static void Main(string[] args)
    {
        // коллекция строк
        List<string> list = new List<string>();
        list.Add("bro");
        list.Add("bro");
        list.Add("bro");

        list.Add("hello");

        list.Add("hi");
        list.Add("hi");

        list.Add("good");
        list.Add("morning");
        list.Add("break");

        // самое длинное слово
        string longestWord = list.OrderByDescending(w => w.Length)
            .FirstOrDefault();

        //Console.WriteLine($"Самое длинное слово: {longestWord}");
       // Console.WriteLine();

        Dictionary<string, int> countWords = list
            .GroupBy(w => w)
            .ToDictionary(g => g.Key, g => g.Count());

        //foreach (var group in countWords) {
        //    Console.WriteLine($"Слово: {group.Key} встречалось {group.Value} раз");
        //}


        List<Student> students = new List<Student>
        {
            new Student { Name = "Иван", SurName = "Петров" },
            new Student { Name = "Анна", SurName = "Cмирнова" },
            new Student { Name = "Петр", SurName = "Сидорова" },
            new Student { Name = "Мария", SurName = "Иванова"},
            new Student { Name = "Ольга", SurName = "Кузнецова" }
        };

        var mx = students.OrderByDescending(w => w.SurName.Length)
            .FirstOrDefault();

        var mn = students.OrderBy(w => w.SurName.Length)
            .FirstOrDefault();

        var mxStu = students.Max(w => w.SurName.Length);
        var mnStu = students.Min(w => w.SurName.Length);

        foreach (var student in students)
        {
            if (student.SurName.Length == mxStu)
            {
                Console.WriteLine($"Максимальная длина фамилии: {student.Name} {student.SurName}");
                return;
            }
        }

        foreach (var student in students)
        {
            if (student.SurName.Length == mnStu)
            {
                Console.WriteLine($"Минимальная длина фамилии: {student.Name} {student.SurName}");
                return;
            }
        }

        Console.WriteLine($"Средняя длина фамилии: {students.Average(el => el.SurName.Length)}");
    }
  }
