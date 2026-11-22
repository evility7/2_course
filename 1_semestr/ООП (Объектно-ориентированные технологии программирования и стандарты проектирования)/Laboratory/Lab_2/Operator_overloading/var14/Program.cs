/*Создайте класс Book с полями Title, Author и Pages.
 * Перегрузите операторы: > и < (сравнение по количеству страниц),
 * + (объединение двух книг в одну с суммой страниц), == и != (сравнение по названию).
 * Реализуйте методы расширения для char: IsVowel() (проверка на гласную), IsConsonant()
 * (проверка на согласную), ToUpperIf() (заглавная, если условие).*/

using System;

class Book
{
    string Title;
    string Author;
    int Pages;

    // Перегрузка + (объединение множеств)
    public static bool operator >(Book a, Book b)
    {
        return a.Pages > b.Pages;
    }
    public static bool operator <(Book a, Book b)
    {
        return a.Pages < b.Pages;
    }

    public static Book operator +(Book a, Book b)
        {
        Book result = new Book();

        result.Title = a.Title + " - " + b.Title;
        result.Author = a.Author + ", " + b.Author;
        result.Pages = a.Pages + b.Pages;
        return result;
        }

    public static bool operator ==(Book a, Book b)
    {
        return a.Title == b.Title;
    }

    public static bool operator !=(Book a, Book b)
    {
        return a.Title != b.Title;
    }

    Book()
    {
        Title = "Неизвестно";
        Author = "Неизветсно";
        Pages = 0;
    }
    public Book(string title, string author, int pages)
    {
        Title=title;
        Author=author;
        Pages=pages;
    }



    // Вывод множества
    public override string ToString()
    {
        return "{ Название: " + Title + ", Автор: " + Author + ", Страницы: " + Pages + " }";
    }
}

public static class CharExtensions
{
    public static bool IsVowel(this char ch)
    {
        return "аоеёуыэяюи".Contains(char.ToLower(ch));
    }
    public static bool IsConsonant(this char ch)
    {
        return "бвгджзйклмнпрстфхцчшщ".Contains(char.ToLower(ch));
    }
    public static char ToUpperIf(this char ch, bool condition)
    {
        return condition ? char.ToUpper(ch) : ch;
    }
}

    class Program
{
    static void Main()
    {
        Book book1 = new Book("Война и мир", "Л. Толстой", 1225);
        Book book2 = new Book("Хоббит", "Дж. Р. Р. Толкин", 310);
        Book book3 = new Book("Хоббит", "Неизвестный автор", 150);

        Console.WriteLine($"Книга 1: {book1}");
        Console.WriteLine($"Книга 2: {book2}");
        Console.WriteLine($"Книга 3: {book3}\n");

        Console.WriteLine($"book1 > book2 : {book1 > book2}"); // True
        Console.WriteLine($"book1 < book2 : {book1 < book2}\n"); // False

        Book combinedBook = book1 + book2;
        Console.WriteLine($"Результат сложения: {combinedBook}\n");

        Console.WriteLine($"book1 == book2: {book1 == book2}"); // False
        Console.WriteLine($"book2 == book3: {book2 == book3}"); // True
        Console.WriteLine($"book1 != book2: {book1 != book2}\n");

        char c1 = 'а';
        char c2 = 'Б';
        char c3 = '!';

        // 4. Проверка IsVowel
        Console.WriteLine($"'{c1}' — гласная? {c1.IsVowel()}"); // True
        Console.WriteLine($"'{c2}' — гласная? {c2.IsVowel()}\n"); // False

        Console.WriteLine($"'{c1}' — согласная? {c1.IsConsonant()}"); // False
        Console.WriteLine($"'{c2}' — согласная? {c2.IsConsonant()}"); // True
        Console.WriteLine($"'{c3}' — согласная? {c3.IsConsonant()}\n"); // False

        Console.WriteLine($"'a' сделать заглавной, если true:  {'a'.ToUpperIf(true)}");  // 'A'
        Console.WriteLine($"'a' сделать заглавной, если false: {'a'.ToUpperIf(false)}"); // 'a'
    }
}
