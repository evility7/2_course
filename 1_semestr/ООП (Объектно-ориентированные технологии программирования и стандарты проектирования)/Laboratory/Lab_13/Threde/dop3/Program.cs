using System;
using System.Diagnostics;
using System.Threading;

class Program
{
    // Обычное слияние двух отсортированных подмассивов
    static void Merge(int[] array, int left, int mid, int right)
    {
        int[] temp = new int[right - left + 1];
        int i = left, j = mid + 1, k = 0;

        while (i <= mid && j <= right)
            temp[k++] = array[i] <= array[j] ? array[i++] : array[j++];

        while (i <= mid) temp[k++] = array[i++];
        while (j <= right) temp[k++] = array[j++];

        Array.Copy(temp, 0, array, left, temp.Length);
    }

    // Однопоточная сортировка слиянием
    static void MergeSort(int[] array, int left, int right)
    {
        if (left >= right) return;
        int mid = left + (right - left) / 2;

        MergeSort(array, left, mid);
        MergeSort(array, mid + 1, right);
        Merge(array, left, mid, right);
    }

    // Многопоточная сортировка слиянием
    static void ParallelMergeSort(int[] array, int left, int right, int depth)
    {
        if (left >= right) return;
        int mid = left + (right - left) / 2;

        // Ограничиваем глубину создания потоков, чтобы не перегрузить систему
        if (depth > 0)
        {
            Thread leftThread = new Thread(() => ParallelMergeSort(array, left, mid, depth - 1));
            Thread rightThread = new Thread(() => ParallelMergeSort(array, mid + 1, right, depth - 1));

            leftThread.Start();
            rightThread.Start();

            leftThread.Join();
            rightThread.Join();
        }
        else
        {
            // Если глубина исчерпана, досортировываем в текущем потоке
            MergeSort(array, left, mid);
            MergeSort(array, mid + 1, right);
        }

        Merge(array, left, mid, right);
    }

    static void Main()
    {
        int size = 10_000_000; // 10 миллионов элементов
        int[] arr1 = new int[size];
        int[] arr2 = new int[size];

        Random rand = new Random();
        for (int i = 0; i < size; i++)
        {
            arr1[i] = rand.Next(1, 100_000);
            arr2[i] = arr1[i];
        }

        Stopwatch sw = new Stopwatch();

        // Тест однопоточной версии
        sw.Start();
        MergeSort(arr1, 0, size - 1);
        sw.Stop();
        Console.WriteLine($"Однопоточная сортировка: {sw.ElapsedMilliseconds} мс");

        // Тест многопоточной версии (глубина 2 дает 4 потока)
        sw.Restart();
        ParallelMergeSort(arr2, 0, size - 1, depth: 2);
        sw.Stop();
        Console.WriteLine($"Многопоточная сортировка: {sw.ElapsedMilliseconds} мс");
    }
}
