/*Параллельный анализ текста с несколькими критериями 
 * Напишите программу, которая параллельно анализирует 
 * большой текст (не менее 1 миллиона слов). Текст должен 
 * храниться в массиве строк. Программа должна одновременно 
 * подсчитывать: количество слов, начинающихся с заглавной 
 * буквы; количество слов, содержащих хотя бы одну цифру; 
 * количество слов-палиндромов; общую длину всех слов. 
 * Используйте один проход по массиву с накоплением результатов 
 * в локальных переменных каждого потока с последующим объединением. */

using System;
using System.Diagnostics;
using System.Threading.Tasks;

class Program
{
    // Структура для агрегации метрик в потоках
    public struct TextMetrics
    {
        public long CapitalizedCount;
        public long HasDigitsCount;
        public long PalindromeCount;
        public long TotalLength;
    }

    static void Main()
    {
        string[] wordsArray = GenerateLargeTextArray(1_200_000);
        object lockObj = new object();
        TextMetrics globalMetrics = new TextMetrics();

        Stopwatch sw = Stopwatch.StartNew();

        Parallel.ForEach(
            wordsArray,
            // Инициализация локального хранилища потока
            () => new TextMetrics(),

            // Обработка одного слова внутри потока
            (word, state, localMetrics) =>
            {
                if (string.IsNullOrEmpty(word)) return localMetrics;

                int len = word.Length;
                localMetrics.TotalLength += len;

                if (char.IsUpper(word[0]))
                {
                    localMetrics.CapitalizedCount++;
                }

                bool hasDigit = false;
                bool isPalindrome = true;

                // Проверка слова на палиндром и наличие цифр за один проход
                for (int i = 0; i < len; i++)
                {
                    if (char.IsDigit(word[i]))
                    {
                        hasDigit = true;
                    }

                    if (i < len / 2 && word[i] != word[len - 1 - i])
                    {
                        isPalindrome = false;
                    }
                }

                if (hasDigit) localMetrics.HasDigitsCount++;
                if (isPalindrome) localMetrics.PalindromeCount++;

                return localMetrics;
            },

            // Финальное слияние локальных результатов потока с глобальными
            (localMetrics) =>
            {
                lock (lockObj)
                {
                    globalMetrics.CapitalizedCount += localMetrics.CapitalizedCount;
                    globalMetrics.HasDigitsCount += localMetrics.HasDigitsCount;
                    globalMetrics.PalindromeCount += localMetrics.PalindromeCount;
                    globalMetrics.TotalLength += localMetrics.TotalLength;
                }
            }
        );

        sw.Stop();

        Console.WriteLine($"Слов с заглавной буквы: {globalMetrics.CapitalizedCount}");
        Console.WriteLine($"Слов с цифрами:         {globalMetrics.HasDigitsCount}");
        Console.WriteLine($"Слов-палиндромов:       {globalMetrics.PalindromeCount}");
        Console.WriteLine($"Общая длина всех слов:  {globalMetrics.TotalLength}");
        Console.WriteLine($"Время выполнения:       {sw.ElapsedMilliseconds} мс");
    }

    private static string[] GenerateLargeTextArray(int size)
    {
        string[] pool = { "Hello", "world", "Radar", "Level", "C#", "Task2026", "Parallel", "123", "Kayak" };
        Random rand = new Random();
        string[] result = new string[size];
        for (int i = 0; i < size; i++)
        {
            result[i] = pool[rand.Next(pool.Length)];
        }
        return result;
    }
}
