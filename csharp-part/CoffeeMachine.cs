using System;

namespace CoffeeVendingNetwork
{
    public class CoffeeMachine : BaseMachine, IPreparable, IEquatable<CoffeeMachine>
    {
        private int _cupsAvailable = 1;
        public string CoffeeType { get; }

        // Перегруженный конструктор 1
        public CoffeeMachine(string id, string location)
            : this(id, location, "Arabica") { }

        // Перегруженный конструктор 2
        public CoffeeMachine(string id, string location, string coffeeType, int inventoryNumber = 0)
            : base(id, location, inventoryNumber)
        {
            CoffeeType = coffeeType;
        }

        public new string GetCategory() => "Кофейный автомат";

        public override string Describe()
            => $"CoffeeMachine [{Id}] at {Location} | Coffee: {CoffeeType}";

        public bool IsReady => _cupsAvailable > 0;

        public void PrepareDrink(string drinkName)
        {
            if (_cupsAvailable == 0)
                throw new NoIngredientsException(drinkName);
            _cupsAvailable--;
            Console.WriteLine($"Кофейный автомат {Id} приготовил: {drinkName}");
        }

        public bool Equals(CoffeeMachine? other)
            => other is not null && Id == other.Id;

        public override bool Equals(object? obj)
            => obj is CoffeeMachine other && Equals(other);

        public override int GetHashCode() => Id.GetHashCode();

        public static bool operator ==(CoffeeMachine? left, CoffeeMachine? right)
            => Equals(left, right);

        public static bool operator !=(CoffeeMachine? left, CoffeeMachine? right)
            => !Equals(left, right);
    }
}
