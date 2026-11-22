/*1. Создайте Stack<string> для проверки правильности скобок в выражении.
 * Реализуйте функцию, которая проверяет, что все скобки закрыты правильно.
2. Создайте Dictionary<string, int> для хранения результатов голосования.
Добавьте 5 кандидатов и голоса. Определите победителя.
*/

using System;

class Program
{
    static void Main()
    {
        // Stack
        Stack<char> stack = new Stack<char>();
        bool isCorrect = true;
        Console.WriteLine("Введите строку: ");
        string symbols = Console.ReadLine();

        for (int i = 0; i < symbols.Length; i++)
        {
            char c = symbols[i];
            if (c == '(' || c == '[' || c == '{')
            {
                stack.Push(c);
            }
            else if (c == ')' || c == ']' || c == '}')
            {
                if (stack.Count == 0)
                {
                    isCorrect = false;
                    break;
                }
                char close = c;
                char open = stack.Peek();
                if (!(open == '(' && close == ')') &&
                    !(open == '[' && close == ']') &&
                    !(open == '{' && close == '}'))
                {
                    isCorrect = false;
                    break;
                }
                stack.Pop();
            }
        }

        if (!(stack.Count == 0))
        {
            isCorrect = false;
        }

        if (isCorrect)
        {
            Console.WriteLine("Скобки расставлены корректно!");
        }
        else
        {
            Console.WriteLine("Скобки расставлены НЕ корректно!");
        }

        // Dictionary<string, int>
        Dictionary<string, int> dictionary = new Dictionary<string, int>();
        dictionary.Add("Михаил", 34);
        dictionary.Add("Мария", 72);
        dictionary.Add("Дмитрий", 52);
        dictionary.Add("Анастасия", 66);
        dictionary["Альберт"] = 89;

        string winner = "";
        int maxValue = 0;

        foreach (KeyValuePair<string, int> element in dictionary)
        {
            if (element.Value > maxValue)
            {
                maxValue =element.Value;
                winner = element.Key;
            }
        }

        Console.WriteLine($"Победил {winner}, набрав {maxValue} очков!");
    }
}
