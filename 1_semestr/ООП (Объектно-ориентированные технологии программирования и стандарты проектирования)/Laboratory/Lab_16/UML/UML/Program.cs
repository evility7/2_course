using System;
using System.Collections.Generic;
using System.Linq;

namespace MailSystem
{
    public enum MailStatus { CREATED, ACCEPT, INWAY, DELIVERED }

    public class Sender
    {
        public string NameSender { get; set; }
        public string SurnameSender { get; set; }

        public Sender(string name, string surname)
        {
            NameSender = name;
            SurnameSender = surname;
        }
    }

    public class Recipient
    {
        public string NameRecipient { get; set; }
        public string SurnameRecipient { get; set; }

        public Recipient(string name, string surname)
        {
            NameRecipient = name;
            SurnameRecipient = surname;
        }
    }

    public class Mail
    {
        public int MailId { get; private set; }
        public double Weight { get; set; }
        public Sender Sender { get; set; }
        public Recipient Recipient { get; set; }
        public Delivery Delivery { get; set; }
        private MailStatus status;

        public Mail(int mailId, double weight, Sender sender, Recipient recipient)
        {
            MailId = mailId;
            Weight = weight;
            Sender = sender;
            Recipient = recipient;
            status = MailStatus.CREATED;
        }

        public int GetId() => MailId;

        public string GetStatus() => status.ToString();

        public void ChangeStatusInternal(MailStatus newStatus)
        {
            status = newStatus;
        }
    }

    public class PostOffice
    {
        public int OfficeId { get; set; }
        public string Address { get; set; }
        public List<Mail> Mails { get; set; } = new List<Mail>();

        public PostOffice(int officeId, string address)
        {
            OfficeId = officeId;
            Address = address;
        }

        public void AcceptMail(Mail mail)
        {
            Mails.Add(mail);
            if (mail.GetStatus() == MailStatus.CREATED.ToString())
            {
                mail.ChangeStatusInternal(MailStatus.ACCEPT);
            }
        }

        public Mail RemoveMail(int id)
        {
            var mail = Mails.FirstOrDefault(m => m.MailId == id);
            if (mail != null)
            {
                Mails.Remove(mail);
            }
            return mail;
        }

        public Mail GetMail(int id)
        {
            return Mails.FirstOrDefault(m => m.MailId == id);
        }

        public void IssueMail(int id)
        {
            var mail = RemoveMail(id);
            if (mail != null)
            {
                mail.ChangeStatusInternal(MailStatus.DELIVERED);
            }
        }
    }

    public class Delivery
    {
        public MailStatus Status { get; set; }
        private Mail currentMail;

        public void ChangeStatus(MailStatus mailStatus)
        {
            Status = mailStatus;
            if (currentMail != null)
            {
                currentMail.ChangeStatusInternal(mailStatus);
            }
        }

        public void Arrive(int mailId, PostOffice fromOffice, PostOffice toOffice)
        {
            currentMail = fromOffice.RemoveMail(mailId);
            if (currentMail == null) return;

            currentMail.Delivery = this;
            ChangeStatus(MailStatus.INWAY);

            toOffice.AcceptMail(currentMail);
            currentMail = null;
        }
    }

    class Program
    {
        static void Main(string[] args)
        {
            Sender sender = new Sender("Иван", "Иванов");
            Recipient recipient = new Recipient("Анна", "Петрова");

            PostOffice postOfficeA = new PostOffice(101, "Минск");
            PostOffice postOfficeB = new PostOffice(202, "Брест");
            Delivery deliveryService = new Delivery();

            Mail mail = new Mail(777, 0.5, sender, recipient);

            postOfficeA.AcceptMail(mail);
            deliveryService.Arrive(777, postOfficeA, postOfficeB);
            postOfficeB.IssueMail(777);
        }
    }
}
