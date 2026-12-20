
namespace CoffeeVendingNetwork
{
    public class SnackMachine : BaseMachine
    {
        public int Slots { get; }

        public SnackMachine(string id, string location, int slots, int inventoryNumber = 0)
            : base(id, location, inventoryNumber)
        {
            Slots = slots;
        }

        public new string GetCategory() => "Снековый автомат";

        public override string Describe()
            => $"SNACK MACHINE -> ID: {Id}, slots: {Slots}";
    }
}
