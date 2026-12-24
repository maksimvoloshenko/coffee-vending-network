using System;

namespace CoffeeVendingNetwork
{
    public class TeaMachine : BaseMachine, IPreparable
    {
        private int _teaBags = 1;

        public TeaMachine(string id, string location, int inventoryNumber = 0)
            : base(id, location, inventoryNumber) { }

        public new string GetCategory() => "Чайный автомат";

        public override string Describe() => $"TeaMachine -> ID: {Id}";

        public bool IsReady => _teaBags > 0;

        public void PrepareDrink(string drinkName)
        {
            if (_teaBags == 0)
                throw new NoIngredientsException(drinkName);
            _teaBags--;
            Console.WriteLine($"Чайный автомат {Id} заварил: {drinkName}");
        }
    }
}
