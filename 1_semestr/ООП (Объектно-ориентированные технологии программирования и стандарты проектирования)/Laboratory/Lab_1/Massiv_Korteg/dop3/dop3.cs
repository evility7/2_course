/*Создать двумерный массив N x M и заполнить его числами от 1 до N*M
 * по спирали (или «змейкой» — слева направо, затем справа налево
 * в следующей строке и т.д.). Вывести полученную матрицу*/
using System;

class Program
{
    static void Main()
    {
        Console.Write("Введите количество строк: ");
        int n = int.Parse(Console.ReadLine());

        Console.Write("Введите количество столбцов: ");
        int m = int.Parse(Console.ReadLine());

        int[,] matrix = new int[n, m];
        int currentNumber = 1; // Число, которым заполняем матрицу

        // Заполнение матрицы "змейкой"
        for (int i = 0; i < n; i++)
        {
            if (i % 2 == 0)
            {
                // Четная строка: идем слева направо
                for (int j = 0; j < m; j++)
                {
                    matrix[i, j] = currentNumber++;
                }
            }
            else
            {
                // Нечетная строка: идем справа налево
                for (int j = m - 1; j >= 0; j--)
                {
                    matrix[i, j] = currentNumber++;
                }
            }
        }

        // Вывод матрицы
        Console.WriteLine("\nПолученная матрица-змейка:");
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                // PadRight(5) выравнивает числа по левому краю, выделяя 5 символов на число
                Console.Write(matrix[i, j].ToString().PadRight(5));
            }
            Console.WriteLine();
        }
    }
}
