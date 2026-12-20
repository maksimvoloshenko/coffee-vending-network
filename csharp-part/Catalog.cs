using System;
using System.Collections.Generic;
using System.Linq;

namespace CoffeeVendingNetwork
{
    public class Catalog<T> where T : IPreparable
    {
        public string Name { get; }
        private readonly List<T> _items = new();

        public Catalog(string name)
        {
            Name = name;
        }

        public void Add(T item) => _items.Add(item);

        public int Count => _items.Count;

        // Индексатор вместо operator[]
        public T this[int index] => _items[index];

        public int CountAvailable() => _items.Count(item => item.IsReady);

        public List<T> ReleaseAll()
        {
            var released = new List<T>(_items);
            _items.Clear();
            return released;
        }

        // Обобщённый метод со своим параметром U
        public void TakeAll<U>(Catalog<U> other) where U : T
        {
            foreach (var item in other.ReleaseAll())
            {
                _items.Add(item);
            }
        }
    }
}
