/*Создайте базовый класс BankAccount с полями AccountNumber, OwnerName, Balance. Добавьте виртуальные методы Deposit(decimal amount) и Withdraw(decimal amount). Реализуйте классы:
•	SavingsAccount - нельзя снять больше, чем есть на счете
•	CheckingAccount - можно снять больше, но комиссия 50 рублей при отрицательном балансе
•	SalaryAccount - пополнение только 5-го и 20-го числа (при попытке пополнить в другой день - ошибка), снятие без ограничений
Добавьте статический метод Transfer(BankAccount from, BankAccount to, decimal amount), который переводит деньги между счетами (снимает с одного и кладет на другой).
Продемонстрируйте работу с разными типами счетов и обработку ошибок.
*/

using System;

public class BankAccount
{
    public string AccountNumber { get; set; }
    public string OwnerName { get; set; }
    public decimal Balance { get; protected set; }

    public BankAccount(string accountNumber, string ownerName, decimal balance = 0)
    {
        AccountNumber = accountNumber;
        OwnerName = ownerName;
        Balance = balance;
    }

    public virtual void Deposit(decimal amount)
    {
        if (amount <= 0) throw new Exception("Сумма должна быть больше 0");
        Balance += amount;
    }

    public virtual void Withdraw(decimal amount)
    {
        if (amount <= 0) throw new Exception("Сумма должна быть больше 0");
        Balance -= amount;
    }

    public static void Transfer(BankAccount from, BankAccount to, decimal amount)
    {
        from.Withdraw(amount);
        to.Deposit(amount);
    }
}

public class SavingsAccount : BankAccount
{
    public SavingsAccount(string accountNumber, string ownerName, decimal balance = 0)
        : base(accountNumber, ownerName, balance) { }

    public override void Withdraw(decimal amount)
    {
        if (amount > Balance) throw new Exception("Недостаточно средств");
        base.Withdraw(amount);
    }
}

public class CheckingAccount : BankAccount
{
    public CheckingAccount(string accountNumber, string ownerName, decimal balance = 0)
        : base(accountNumber, ownerName, balance) { }

    public override void Withdraw(decimal amount)
    {
        base.Withdraw(amount);
        if (Balance < 0) Balance -= 50;
    }
}

public class SalaryAccount : BankAccount
{
    public SalaryAccount(string accountNumber, string ownerName, decimal balance = 0)
        : base(accountNumber, ownerName, balance) { }

    public override void Deposit(decimal amount)
    {
        int day = DateTime.Now.Day;
        if (day != 5 && day != 20) throw new Exception("Пополнение только 5 и 20 числа");
        base.Deposit(amount);
    }
}

class Program
{
    static void Main()
    {
        SavingsAccount sa = new SavingsAccount("1", "Иван", 500);
        CheckingAccount ca = new CheckingAccount("2", "Петр", 100);
        SalaryAccount sal = new SalaryAccount("3", "Анна", 1000);

        try
        {
            sa.Withdraw(600);
        }
        catch (Exception ex)
        {
            Console.WriteLine(ex.Message);
        }

        ca.Withdraw(150);
        Console.WriteLine(ca.Balance);

        try
        {
            sal.Deposit(500);
        }
        catch (Exception ex)
        {
            Console.WriteLine(ex.Message);
        }

        BankAccount.Transfer(sa, ca, 200);
        Console.WriteLine(sa.Balance);
        Console.WriteLine(ca.Balance);
    }
}