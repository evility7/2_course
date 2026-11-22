/*Создайте базовый класс Shape с полем Color и виртуальными методами GetArea() и GetPerimeter().
 * Реализуйте классы Circle, Rectangle, Triangle. Добавьте в базовый класс виртуальный метод
 * CanContain(Shape other), который определяет, может ли текущая фигура вместить другую
 * фигуру (по площади). В классе Rectangle переопределите этот метод так, чтобы он проверял,
 * может ли прямоугольник вместить другой прямоугольник (по ширине и высоте). В классе Circle 
 * переопределите метод так, чтобы круг мог вместить только другую окружность меньшего радиуса.
 * Продемонстрируйте работу.*/

using System;

public class Shape
{
    public string Color { get; set; }

    public Shape(string color)
    {
        Color = color;
    }

    public virtual double GetArea()
    {
        return 0;
    }

    public virtual double GetPerimeter()
    {
        return 0;
    }

    public virtual bool CanContain(Shape other)
    {
        if (other == null) return false;
        return this.GetArea() >= other.GetArea();
    }
}

public class Circle : Shape
{
    public double Radius { get; set; }

    public Circle(string color, double radius) : base(color)
    {
        Radius = radius;
    }

    public override double GetArea()
    {
        return Math.PI * Radius * Radius;
    }

    public override double GetPerimeter()
    {
        return 2 * Math.PI * Radius;
    }

    public override bool CanContain(Shape other)
    {
        if (other != null && other.GetType() == typeof(Circle))
        {
            Circle otherCircle = (Circle)other;
            return this.Radius >= otherCircle.Radius;
        }
        return false;
    }
}

public class Rectangle : Shape
{
    public double Width { get; set; }
    public double Height { get; set; }

    public Rectangle(string color, double width, double height) : base(color)
    {
        Width = width;
        Height = height;
    }

    public override double GetArea()
    {
        return Width * Height;
    }

    public override double GetPerimeter()
    {
        return 2 * (Width + Height);
    }

    public override bool CanContain(Shape other)
    {
        if (other != null && other.GetType() == typeof(Rectangle))
        {
            Rectangle otherRect = (Rectangle)other;
            bool directFit = this.Width >= otherRect.Width && this.Height >= otherRect.Height;
            bool rotatedFit = this.Width >= otherRect.Height && this.Height >= otherRect.Width;
            return directFit || rotatedFit;
        }

        return base.CanContain(other);
    }
}

public class Triangle : Shape
{
    public double SideA { get; set; }
    public double SideB { get; set; }
    public double SideC { get; set; }

    public Triangle(string color, double sideA, double sideB, double sideC) : base(color)
    {
        SideA = sideA;
        SideB = sideB;
        SideC = sideC;
    }

    public override double GetPerimeter()
    {
        return SideA + SideB + SideC;
    }

    public override double GetArea()
    {
        double p = GetPerimeter() / 2;
        return Math.Sqrt(p * (p - SideA) * (p - SideB) * (p - SideC));
    }
}

class Program
{
    static void Main()
    {
        Circle c1 = new Circle("Red", 10);
        Circle c2 = new Circle("Blue", 5);
        Rectangle r1 = new Rectangle("Green", 10, 20);
        Rectangle r2 = new Rectangle("Yellow", 15, 8);
        Triangle t = new Triangle("White", 3, 4, 5);

        Console.WriteLine(c1.CanContain(c2));
        Console.WriteLine(c1.CanContain(t));
        Console.WriteLine(r1.CanContain(r2));
        Console.WriteLine(r1.CanContain(t));
    }
}