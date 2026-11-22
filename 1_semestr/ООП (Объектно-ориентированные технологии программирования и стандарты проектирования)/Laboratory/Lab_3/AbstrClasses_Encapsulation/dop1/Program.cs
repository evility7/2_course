/*.Реализуйте иерархию классов для банковских счетов. Абстрактный класс BankAccount
 * содержит поля номера счета, владельца, баланса, даты открытия и PIN-кода для
 * подтверждения операций. Добавьте абстрактные методы Deposit() (пополнение)
 * и Withdraw() (снятие). Реализуйте классы SavingsAccount (сберегательный
 * с процентами, начисляемыми ежемесячно), CheckingAccount (расчетный с комиссией
 * за каждую операцию) и CreditAccount (кредитный с долгом и процентной ставкой).
 * Инкапсулируйте баланс так, чтобы его нельзя было изменить напрямую. Добавьте
 * логирование всех операций с возможностью получения выписки за определенный период.
 * Реализуйте проверку PIN-кода перед каждой операцией и блокировку счета после трех неверных попыток.*/

using System;
using System.Collections.Generic;

// Базовый класс для всех счетов
public abstract class BankAccount
{
    public string Number { get; }
    public string Owner { get; }
    public string Pin { get; }

    // Баланс закрыт для изменения напрямую из других классов
    public double Balance { get; protected set; }

    private int _errors = 0; // Счетчик неверных попыток ввода PIN

    // Список строк для хранения истории операций
    protected List<string> History = new List<string>();

    public BankAccount(string number, string owner, double balance, string pin)
    {
        Number = number;
        Owner = owner;
        Balance = balance;
        Pin = pin;
    }

    // Метод проверки PIN-кода перед любой операцией
    protected bool CheckPin(string inputPin)
    {
        if (_errors >= 3)
        {
            Console.WriteLine($"Счет {Number} ЗАБЛОКИРОВАН. Операция невозможна.");
            return false;
        }

        if (Pin == inputPin)
        {
            _errors = 0; // Сбрасываем ошибки при верном вводе
            return true;
        }

        _errors++;
        Console.WriteLine($"Неверный PIN! Осталось попыток: {3 - _errors}");
        return false;
    }

    // Абстрактные методы, которые каждый класс реализует по-своему
    public abstract void Deposit(double amount, string pin);
    public abstract void Withdraw(double amount, string pin);

    // Печать истории операций
    public void ShowHistory()
    {
        Console.WriteLine($"\n--- История операций по счету {Number} ({Owner}) ---");
        foreach (string record in History)
        {
            Console.WriteLine(record);
        }
        Console.WriteLine($"Текущий баланс: {Balance}\n");
    }
}

// 1. СБЕРЕГАТЕЛЬНЫЙ СЧЕТ (начисление % раз в месяц)
public class SavingsAccount : BankAccount
{
    private double _percent = 0.05; // 5% в месяц

    public SavingsAccount(string number, string owner, double balance, string pin)
        : base(number, owner, balance, pin) { }

    public override void Deposit(double amount, string pin)
    {
        if (!CheckPin(pin)) return;
        Balance += amount;
        History.Add($"Пополнение: +{amount}");
    }

    public override void Withdraw(double amount, string pin)
    {
        if (!CheckPin(pin)) return;
        if (Balance >= amount)
        {
            Balance -= amount;
            History.Add($"Снятие: -{amount}");
        }
        else Console.WriteLine("Недостаточно средств!");
    }

    // Начисление процентов
    public void AddPercent()
    {
        double bonus = Balance * _percent;
        Balance += bonus;
        History.Add($"Начислены проценты: +{bonus}");
    }
}

// 2. РАСЧЕТНЫЙ СЧЕТ (с комиссией за каждую операцию)
public class CheckingAccount : BankAccount
{
    private double _fee = 50; // Комиссия 50 рублей за операцию

    public CheckingAccount(string number, string owner, double balance, string pin)
        : base(number, owner, balance, pin) { }

    public override void Deposit(double amount, string pin)
    {
        if (!CheckPin(pin)) return;
        Balance += (amount - _fee);
        History.Add($"Пополнение: +{amount} (Комиссия: {_fee})");
    }

    public override void Withdraw(double amount, string pin)
    {
        if (!CheckPin(pin)) return;
        if (Balance >= (amount + _fee))
        {
            Balance -= (amount + _fee);
            History.Add($"Снятие: -{amount} (Комиссия: {_fee})");
        }
        else Console.WriteLine("Недостаточно денег для снятия и оплаты комиссии!");
    }
}

// 3. КРЕДИТНЫЙ СЧЕТ (можно уходить в минус до лимита)
public class CreditAccount : BankAccount
{
    private double _limit = 10000; // Кредитный лимит 10 тысяч
    private double _interest = 0.10; // 10% штраф на долг

    public CreditAccount(string number, string owner, double balance, string pin)
        : base(number, owner, balance, pin) { }

    public override void Deposit(double amount, string pin)
    {
        if (!CheckPin(pin)) return;
        Balance += amount;
        History.Add($"Внесение платежа: +{amount}");
    }

    public override void Withdraw(double amount, string pin)
    {
        if (!CheckPin(pin)) return;
        // Проверяем, не превысим ли мы лимит ухода в минус
        if (Balance - amount >= -_limit)
        {
            Balance -= amount;
            History.Add($"Снятие в кредит: -{amount}");
        }
        else Console.WriteLine("Превышен кредитный лимит!");
    }

    // Снятие процентов, если баланс отрицательный (в минусе)
    public void ChargeInterest()
    {
        if (Balance < 0)
        {
            double penalty = Math.Abs(Balance) * _interest;
            Balance -= penalty;
            History.Add($"Процент за долг: -{penalty}");
        }
    }
}

class Program
{
    static void Main()
    {
        // 1. Проверяем расчетный счет с его комиссией
        CheckingAccount myAcc = new CheckingAccount("1111", "Иван", 500, "1234");
        myAcc.Withdraw(100, "1234"); // Снимет 100 + 50 комиссии = 150. Остаток 350.

        // 2. Ломаем PIN-код (3 ошибки)
        myAcc.Deposit(100, "0000");
        myAcc.Deposit(100, "0000");
        myAcc.Deposit(100, "0000"); // Блокировка

        myAcc.Deposit(100, "1234"); // Даже с правильным PIN уже не пустит

        // Показываем историю
        myAcc.ShowHistory();

        Console.ReadLine();
    }
}
