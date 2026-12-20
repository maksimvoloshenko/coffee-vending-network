using System;

namespace CoffeeVendingNetwork
{
    public abstract class BaseMachine : IComparable<BaseMachine>
    {
        public string Id { get; }
        public string Location { get; }
        public int InventoryNumber { get; }

        protected BaseMachine(string id, string location = "", int inventoryNumber = 0)
        {
            Id = id;
            Location = location;
            InventoryNumber = inventoryNumber;
        }

        public string GetCategory() => "Базовая машина";

        public virtual string Describe() => $"Автомат {Id}";

        // В C# аналог operator<< — переопределение ToString()
        public override string ToString() => Describe();

        public int CompareTo(BaseMachine? other)
        {
            return string.Compare(Id, other?.Id, StringComparison.Ordinal);
        }
    }
}
