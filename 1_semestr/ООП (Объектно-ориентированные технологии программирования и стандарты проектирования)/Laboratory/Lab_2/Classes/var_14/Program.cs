/*1. Создайте класс Elevator с полем currentFloor и полем maxFloor.
 * Добавьте методы MoveUp() и MoveDown(), перемещающие лифт на один
 * этаж (не выше max и не ниже 1). Добавьте метод ShowFloor().
 * Создайте лифт на 9 этажей, поднимитесь на 5-й, затем на 2-й.
2. Добавьте конструктор, принимающий максимальный этаж.
Текущий этаж устанавливайте 1. Добавьте свойство CurrentFloor.Добавьте метод Call(int floor), 
перемещающий лифт на указанный этаж.
*/
using System;

namespace Elevator
{
    class Elevator
    {
        private int currentFloor;
        public int maxFloor;

        public Elevator() // конструктор по умолчанию
        {
            currentFloor = 0;
            maxFloor = 0;   
        }

        public Elevator(int maxFloor) // конструктор с параметрами
        {
            this.maxFloor = maxFloor;
            currentFloor = 1;
        }
        public int CurrentFloor
        {
            get
            {
                return currentFloor;
            }
        }
        public void MoveUp()
        {
            if (currentFloor < maxFloor)
            {
                currentFloor++;
            }
        }
        public void MoveDown()
        {
            if (currentFloor > 1)
            {
                currentFloor--;
            }
        }

        public void ShowFloor()
        {
            Console.WriteLine($"Текущий этаж: {currentFloor}");
        }
        
        public void Call(int floor)
        {
            currentFloor = floor;
        }
    }

    class Program
    {
        static void Main()
        {
            Elevator elevator = new Elevator(9);

            elevator.MoveUp();  // 2
            elevator.MoveUp();  // 3
            elevator.MoveUp();  // 4
            elevator.MoveUp();  // 5
            elevator.ShowFloor();

            elevator.MoveDown(); // 4
            elevator.MoveDown(); // 3
            elevator.MoveDown(); // 2
            elevator.ShowFloor();

            elevator.Call(7);
            elevator.ShowFloor();
        }
    }
}
