/*Проверить, является ли заданная матрица N x N магическим квадратом
 * (суммы по всем строкам, столбцам и двум главным диагоналям равны)
 * . Если да — вернуть эту сумму, если нет — вернуть кортеж с номерами строк/столбцов, где сумма отличается.*/
using System;
using System.Collections.Generic;

class Program
{
    // Метод, возвращающий кортеж с min и max
    static (bool isMagic, int sum, int[] row, int[] col) IsMagicBox(int[,] array, int N)
    {
        bool isMagic = true;
        int TotalSum = 0;
        var row = new List<int>();
        var col = new List<int>();
        int sum = 0;

        // Берём сумму первой строки в качестве эталона для сравнения
        int targetSum = 0;
        for (int j = 0; j <N; j++)
        {
            TotalSum += array[0, j];
        }

        // проверка по строкам
        for (int i = 1; i < N; i++)
        {
            sum = 0;
            for (int j = 0; j < N; j++)
            {
                sum += array[i, j];
            }
            if (sum != TotalSum)
            {
                row.Add(i);
                isMagic = false;
            }
            sum = 0;
        }

        // проверка по столбам
        for (int j = 0; j < N; j++)
        {
            sum = 0;
            for (int i = 0; i < N; i++)
            {
                sum += array[i, j];
            }
            if (sum != TotalSum)
            {
                col.Add(j);
                isMagic = false;
            }
            sum = 0;
        }

        // проверка главной диагонали
        for (int j = 0; j < N; j ++)
        {
            sum += array[j, j];
        }
        if (sum != TotalSum)
        {
            isMagic = false;
        }
        sum = 0;

        // проверка побочной диагонали
        for (int i = 0; i < N; i++)
        {
            sum += array[i, N - 1 - i];
        }
        if (sum != TotalSum)
        {
            isMagic = false;
        }
        sum = 0;

        if (isMagic)
        {
            return (true, TotalSum, Array.Empty<int>(), Array.Empty<int>());
        }
        else
        {
            return (false, -1, row.ToArray(), col.ToArray());
        }

    }

    static void Main()
    {
        // правльный
        int[,] goodMatrix = {
            { 2, 7, 6 },
            { 9, 5, 1 },
            { 4, 3, 8 }
        };

        // неправильный
        int[,] badMatrix = {
            { 2, 7, 6 },
            { 9, 5, 9 },
            { 4, 3, 8 }
        };

        // Проверка правильного квадрата
        var res1 = IsMagicBox(goodMatrix, 3);
        Console.WriteLine($"(Правильный): Магический? {res1.isMagic}. Сумма: {res1.sum}");

        // Проверка неправильного квадрата
        var res2 = IsMagicBox(badMatrix, 3);
        Console.WriteLine($"(Неправильный): Магический? {res2.isMagic}.");
        Console.WriteLine($"   Плохие строки (индексы): {string.Join(", ", res2.row)}");
        Console.WriteLine($"   Плохие столбцы (индексы): {string.Join(", ", res2.col)}");
    }

}
