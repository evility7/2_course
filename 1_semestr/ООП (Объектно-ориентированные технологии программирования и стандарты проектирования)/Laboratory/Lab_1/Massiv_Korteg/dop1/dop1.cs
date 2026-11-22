/*Напишите программу для всестороннего анализа текстовой строки.
 * Программа должна принимать на вход произвольный текст и возвращать кортеж,
 * включающий количество слов в тексте, самое длинное слово, массив всех слов,
 * которые начинаются с заглавной буквы, и словарь со статистикой использования символов
 * , где для каждой буквы указано, сколько раз она встречается в тексте (без учета регистра).
*/

using System;
using System.Collections.Generic;
using System.IO;

class Program
{
    static (int counterWord, string longestWord, string[] arrayOfBigWords, Dictionary<char, int> Letters) TextAnalyze(string text)
    {
        char[] separators = { ' ', '.', ',', '!', '?', ';', ':', '—', '-', '"', '\'', '(', ')', '\r', '\n', '«', '»', '“', '”' };
        string[] words = text.Split(separators, StringSplitOptions.RemoveEmptyEntries);

        // проверка на пустую строку
        if (words.Length == 0)
        {
            return (0, "", new string[0], new Dictionary<char, int>());
        }

        int idx = 0;

        string longestWord = words[0];
        int counterWord = words.Length;
        string[] arrayOfBigWords = new string[counterWord];
        var Letters = new Dictionary<char, int>();

        // поиск самого длинного слова
        for (int i = 0; i < words.Length; i++)
        {

            if (words[i].Length > longestWord.Length)
            {
                longestWord = words[i];
            }
            if (char.IsUpper(words[i][0]))
            {
                arrayOfBigWords[idx++] = words[i];
            }

            for (int j = 0; j < words[i].Length; j++)
            {
                if (char.IsLetter(words[i][j]))
                {
                    char lowerCh = char.ToLower(words[i][j]);
                    if (Letters.ContainsKey(lowerCh))
                        Letters[lowerCh]++;
                    else
                        Letters[lowerCh] = 1;
                }
            }
        }

        Array.Resize(ref arrayOfBigWords, idx);
        return (counterWord, longestWord, arrayOfBigWords, Letters);
    }


    static void Main()
    {
        Console.Write("Введите анализируемый текст: ");

        // Метод считывает всю строку
        string text = Console.ReadLine();
        var (wordCount, longestWord, capitalizedWords, charFrequency) = TextAnalyze(text);

        Console.WriteLine($"Всего слов: {wordCount}");
        Console.WriteLine($"Самое длинное слово: \"{longestWord}\"");
        Console.WriteLine($"Слова с заглавной буквы: ");
        foreach (string word in capitalizedWords)
        {
            Console.Write(word + ", ");
        }
        Console.WriteLine("\nСтатистика букв:");
        foreach (var letter in charFrequency)
        {
            Console.WriteLine($"   '{letter.Key}': {letter.Value}");
        }
    }
}


