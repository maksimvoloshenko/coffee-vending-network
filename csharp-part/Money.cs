using System;

namespace CoffeeVendingNetwork
{
    public readonly struct Money : IEquatable<Money>, IComparable<Money>
    {
        public long Kopeks { get; }

        public Money(long kopeks)
        {
            Kopeks = kopeks;
        }

        public static Money FromRubles(long rubles, int kopecks = 0)
            => new Money(rubles * 100 + kopecks);

        public static Money operator +(Money left, Money right)
            => new Money(left.Kopeks + right.Kopeks);

        public static Money operator *(Money price, int count)
            => new Money(price.Kopeks * count);

        public static Money operator *(int count, Money price)
            => price * count;

        public static bool operator ==(Money left, Money right)
            => left.Kopeks == right.Kopeks;

        public static bool operator !=(Money left, Money right)
            => !(left == right);

        public static bool operator <(Money left, Money right)
            => left.Kopeks < right.Kopeks;

        public static bool operator >(Money left, Money right)
            => left.Kopeks > right.Kopeks;

        public static bool operator <=(Money left, Money right)
            => left.Kopeks <= right.Kopeks;

        public static bool operator >=(Money left, Money right)
            => left.Kopeks >= right.Kopeks;

        public bool Equals(Money other) => this == other;

        public override bool Equals(object? obj)
            => obj is Money other && Equals(other);

        public override int GetHashCode() => Kopeks.GetHashCode();

        public int CompareTo(Money other) => Kopeks.CompareTo(other.Kopeks);

        public override string ToString()
            => $"{Kopeks / 100},{Kopeks % 100:D2} руб.";
    }
}
