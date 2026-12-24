using System;
using System.Collections.Generic;
using System.Linq;

namespace CoffeeVendingNetwork
{
    public record OrderRecord(string Customer, string MachineId, int OverdueDays, bool Completed);

    public abstract record Payment;
    public record Cash(Money Amount) : Payment;
    public record Card(Money Amount, string LastDigits) : Payment;
    public record Waiver(string Reason) : Payment;

    public class FineCalculator
    {
        private Func<OrderRecord, Money> _rule;

        public FineCalculator(Func<OrderRecord, Money> rule)
        {
            _rule = rule;
        }

        public void SetRule(Func<OrderRecord, Money> rule) => _rule = rule;

        public Money Calculate(OrderRecord order) => _rule(order);
    }

    public class Program
    {
        static Money TotalMoney(ReadOnlySpan<Money> amounts)
        {
            Money sum = new Money(0);
            foreach (var amount in amounts)
            {
                sum += amount;
            }
            return sum;
        }

        // Замена обобщённой лямбды в C# — обобщённый метод
        static void PrintContainer<T>(IEnumerable<T> items)
        {
            foreach (var item in items)
            {
                Console.Write($"{item} ");
            }
            Console.WriteLine();
        }

        public static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            // ========================================================
            // 1. КОНТЕЙНЕРЫ
            // ========================================================
            Console.WriteLine("=== 1. Контейнеры ===");

            Money[] drinkPrices = {
                Money.FromRubles(100),
                Money.FromRubles(150),
                Money.FromRubles(200)
            };

            var network = new List<BaseMachine>
            {
                new CoffeeMachine("CM-01", "Холл", "Arabica", 1),
                new TeaMachine("TM-01", "2 этаж", 2),
                new SnackMachine("SM-01", "1 этаж", 20, 3)
            };

            var refillQueue = new LinkedList<string>(new[] { "CM-01", "TM-01", "SM-01" });

            var debts = new SortedDictionary<string, Money>
            {
                { "Петров", Money.FromRubles(120) },
                { "Иванов", Money.FromRubles(30) }
            };
            debts["Сидоров"] = debts.GetValueOrDefault("Сидоров") + Money.FromRubles(15);

            Console.WriteLine($"Цена среднего напитка: {drinkPrices[1]}");
            Console.WriteLine($"Сумма всех цен: {TotalMoney(drinkPrices)}");
            Console.WriteLine($"Сумма первых двух цен: {TotalMoney(drinkPrices.AsSpan(0, 2))}");

            Console.WriteLine("Долги:");
            foreach (var kv in debts)
            {
                Console.WriteLine($"  {kv.Key}: {kv.Value}");
            }

            var node = refillQueue.Find("TM-01");
            if (node != null) refillQueue.Remove(node);
            Console.WriteLine($"Очередь дозаправки после удаления TM-01: {refillQueue.Count}");

            // ========================================================
            // 2. LINQ
            // ========================================================
            Console.WriteLine("\n=== 2. LINQ ===");

            var sortedNetwork = network.OrderBy(m => m.Id).ToList();
            var foundTea = network.FirstOrDefault(m => m.Id == "TM-01");
            Console.WriteLine($"Найден автомат: {foundTea}");

            var orders = new List<OrderRecord>
            {
                new("Иванов", "CM-01", 0, true),
                new("Петров", "CM-01", 12, false),
                new("Сидорова", "TM-01", 40, false),
                new("Козлов", "SM-01", 2, false)
            };

            var maxOverdue = orders.MaxBy(o => o.OverdueDays);
            var minOverdue = orders.MinBy(o => o.OverdueDays);
            Console.WriteLine($"Макс. просрочка: {maxOverdue?.Customer} ({maxOverdue?.OverdueDays} дн.)");
            Console.WriteLine($"Мин. просрочка: {minOverdue?.Customer} ({minOverdue?.OverdueDays} дн.)");

            var overdueOrders = orders.Where(o => o.OverdueDays > 0 && !o.Completed).ToList();
            Console.WriteLine($"Просроченных заказов: {overdueOrders.Count}");

            var fines = orders.Select(o => Money.FromRubles(10) * o.OverdueDays).ToList();
            Console.WriteLine($"Общая сумма штрафов: {TotalMoney(fines.ToArray())}");

            Console.WriteLine($"Есть должник > 30 дней: {orders.Any(o => o.OverdueDays > 30)}");

            var debtorNames = orders
                .Where(o => o.OverdueDays > 10 && !o.Completed)
                .Select(o => o.Customer)
                .ToList();
            Console.WriteLine($"Должники (>10 дней): {string.Join(", ", debtorNames)}");

            orders.RemoveAll(o => o.Completed);
            Console.WriteLine($"Заказов после удаления завершённых: {orders.Count}");

            // ========================================================
            // 3. Аналог std::variant
            // ========================================================
            Console.WriteLine("\n=== 3. Оплата (record + switch) ===");
            var payments = new List<Payment>
            {
                new Cash(Money.FromRubles(120)),
                new Card(Money.FromRubles(400), "4421"),
                new Waiver("сотрудник")
            };

            foreach (var payment in payments)
            {
                string text = payment switch
                {
                    Cash c => $"наличными {c.Amount}",
                    Card c => $"картой *{c.LastDigits} {c.Amount}",
                    Waiver w => $"списан: {w.Reason}",
                    _ => "неизвестно"
                };
                Console.WriteLine(text);
            }

            // ========================================================
            // 4. Захват переменной
            // ========================================================
            Console.WriteLine("\n=== 4. Захват переменной (C#) ===");
            int limit = 10;
            Func<OrderRecord, bool> byRef = o => o.OverdueDays > limit;
            limit = 30;
            Console.WriteLine($"count по byRef после limit=30: {overdueOrders.Count(byRef)}");

            int graceDays = 3;
            int debtorsByThis = overdueOrders.Count(o => o.OverdueDays > graceDays);
            Console.WriteLine($"Должников (льгота 3 дня): {debtorsByThis}");

            // ========================================================
            // 5. Func<> в поле
            // ========================================================
            Console.WriteLine("\n=== 5. Func<T,R> в поле ===");
            var calculator = new FineCalculator(o => Money.FromRubles(10) * o.OverdueDays);
            var sample = new OrderRecord("Петров", "CM-01", 12, false);
            Console.WriteLine($"Обычный штраф за 12 дней: {calculator.Calculate(sample)}");

            calculator.SetRule(o =>
            {
                var raw = Money.FromRubles(5) * o.OverdueDays;
                return raw > Money.FromRubles(100) ? Money.FromRubles(100) : raw;
            });
            Console.WriteLine($"Студенческий штраф за 12 дней: {calculator.Calculate(sample)}");

            // ========================================================
            // 6. Обобщённый метод
            // ========================================================
            Console.WriteLine("\n=== 6. Обобщённый метод (замена generic lambda) ===");
            PrintContainer(new[] { "CM-01", "TM-01", "SM-01" });
            PrintContainer(drinkPrices);
        }
    }
}