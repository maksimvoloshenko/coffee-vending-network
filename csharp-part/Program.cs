using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;

namespace CoffeeVendingNetwork
{
    public class Program
    {
        // Перегрузка методов: поиск по Id (строка) и по инвентарному номеру (int)
        static BaseMachine? Find(List<BaseMachine> network, string id)
        {
            return network.FirstOrDefault(m => m.Id == id);
        }

        static BaseMachine? Find(List<BaseMachine> network, int inventoryNumber)
        {
            return network.FirstOrDefault(m => m.InventoryNumber == inventoryNumber);
        }

        // Обобщённый метод с ограничением INumber<T> (.NET 7+)
        static double Percent<T>(T part, T whole) where T : INumber<T>
        {
            if (whole == T.Zero)
                throw new ArgumentException("Percent: whole == 0");
            return 100.0 * double.CreateChecked(part) / double.CreateChecked(whole);
        }

        public static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            Console.WriteLine("=== 1. Перегрузка методов Find ===");
            var network = new List<BaseMachine>
            {
                new CoffeeMachine("CM-01", "Холл", "Arabica", inventoryNumber: 0),
                new SnackMachine("SM-01", "1 этаж", 20, inventoryNumber: 1)
            };

            var byId = Find(network, "SM-01");
            var byInv = Find(network, 0);
            Console.WriteLine($"Найдено по id: {byId?.Id}");
            Console.WriteLine($"Найдено по инв. номеру 0: {byInv?.Id}");

            Console.WriteLine("\n=== 2. Money и перегрузка операторов ===");
            var fine = Money.FromRubles(10);
            var deposit = Money.FromRubles(250, 50);
            Money total = fine * 12 + deposit;
            total += Money.FromRubles(0, 99);
            Console.WriteLine($"Итого штраф+залог: {total}");
            Console.WriteLine($"fine < deposit: {fine < deposit}");
            Console.WriteLine($"fine == 10 руб.: {fine == Money.FromRubles(10)}");

            Console.WriteLine("\n=== 3. Сравнение объектов иерархии ===");
            var cm1 = new CoffeeMachine("CM-01", "Холл");
            var cm2 = new CoffeeMachine("CM-01", "Другой холл", "Robusta");
            Console.WriteLine($"cm1 == cm2 (по Id): {cm1 == cm2}");

            Console.WriteLine("\n=== 4. Вывод иерархии через ToString() ===");
            foreach (var machine in network)
            {
                Console.WriteLine(machine.ToString());
            }

            Console.WriteLine("\n=== 5. Обобщённый метод Percent ===");
            Console.WriteLine($"Percent(3, 12) = {Percent(3, 12)}%");
            Console.WriteLine($"Percent(1.5, 6.0) = {Percent(1.5, 6.0)}%");

            Console.WriteLine("\n=== 6. Обобщённый класс Catalog ===");
            var coffeeCatalog = new Catalog<CoffeeMachine>("Кофейные автоматы");
            coffeeCatalog.Add(new CoffeeMachine("CM-02", "Буфет"));
            coffeeCatalog.Add(new CoffeeMachine("CM-03", "Вестибюль"));

            Console.WriteLine($"В каталоге кофемашин: {coffeeCatalog.Count}, доступно: {coffeeCatalog.CountAvailable()}");
            Console.WriteLine($"Описание coffeeCatalog[0]: {coffeeCatalog[0].Describe()}");

            var forLending = new Catalog<IPreparable>("Готовые к выдаче");
            forLending.Add(new TeaMachine("TM-02", "3 этаж"));
            forLending.TakeAll(coffeeCatalog);

            Console.WriteLine($"После TakeAll: forLending = {forLending.Count}, coffeeCatalog = {coffeeCatalog.Count}");

            for (int i = 0; i < forLending.Count; i++)
            {
                try
                {
                    forLending[i].PrepareDrink("Latte");
                }
                catch (NoIngredientsException e)
                {
                    Console.WriteLine($"[Исключение] {e.Message}");
                }
            }
        }
    }
}
