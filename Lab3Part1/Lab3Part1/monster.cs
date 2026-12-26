using System;
using System.Collections.Generic;
using System.Data;
using System.Linq;
using System.Numerics;
using System.Security.Cryptography;
using System.Text;
using System.Threading.Tasks;
using static Lab3Part1.BaseMove;

namespace Lab3Part1
{
    public class Monster : IDisposable
    {
        
        public abstract class ISpecie
        {
            protected string _name = "-";
            protected int _base_hp = 1;
            protected ISpecie(string name, int base_hp)
            {
                this._name = name;
                this._base_hp = base_hp;
            }
            public abstract ISpecie Clone();
            public abstract Movebox<BaseMove> PutMoves();
            public int PutHp(int lvl)
            {
                return (_base_hp * lvl / 100 + lvl + 10);
            }

            public string Name { get => _name; private set => _name = value; }
        }

        public class Dragon : ISpecie
        {
            public Dragon() : base("Дракон", 300)
            {
            }
            public override ISpecie Clone()
            {
                return (Dragon)this.MemberwiseClone();
            }
            public override Movebox<BaseMove> PutMoves()
            {
                Movebox<BaseMove> box = new Movebox<BaseMove>();
                box.Add(BaseMove.MakeMove(MoveTypes.FireBall));
                box.Add(BaseMove.MakeMove(MoveTypes.Dance));
                return box;
            }
        }
        public class Mermaid : ISpecie
        {
            public Mermaid() : base("Русалка", 100)
            {
            }
            public override ISpecie Clone()
            {
                return (Mermaid)this.MemberwiseClone();
            }
            public override Movebox<BaseMove> PutMoves()
            {
                Movebox<BaseMove> box = new Movebox<BaseMove>();
                box.Add(BaseMove.MakeMove(MoveTypes.Splash));
                box.Add(BaseMove.MakeMove(MoveTypes.WaterCannon));
                return box;
            }
        }
        public class Gnome : ISpecie
        {
            public Gnome() : base("Гном", 200)
            {
            }
            public override ISpecie Clone()
            {
                return (Gnome)this.MemberwiseClone();
            }
            public override Movebox<BaseMove> PutMoves()
            {
                Movebox<BaseMove> box = new Movebox<BaseMove>();
                box.Add(BaseMove.MakeMove(MoveTypes.Dig));
                return box;
            }
        }
        public class Imp : ISpecie
        {
            public Imp() : base("Имп", 150)
            {
            }
            public override ISpecie Clone()
            {
                return (Imp)this.MemberwiseClone();
            }
            public override Movebox<BaseMove> PutMoves()
            {
                Movebox<BaseMove> box = new Movebox<BaseMove>();
                box.Add(BaseMove.MakeMove(MoveTypes.Bite));
                box.Add(BaseMove.MakeMove(MoveTypes.Dance));
                return box;
            }
        }
        public class Leshy : ISpecie
        {
            public Leshy() : base("Леший", 400)
            {
            }
            public override ISpecie Clone()
            {
                return (Leshy)this.MemberwiseClone();
            }
            public override Movebox<BaseMove> PutMoves()
            {
                Movebox<BaseMove> box = new Movebox<BaseMove>();
                box.Add(BaseMove.MakeMove(MoveTypes.Dig));
                return box;
            }
        }
        public class Dummy : ISpecie
        {
            public Dummy() : base("Груша", 100)
            {
            }
            public override ISpecie Clone()
            {
                return (Dummy)this.MemberwiseClone();
            }
            public override Movebox<BaseMove> PutMoves()
            {
                Movebox<BaseMove> box = new Movebox<BaseMove>();
                return box;
            }
        }

        private int _id;
        private ISpecie _specie;
        private LevelBox _level;
        private int _maxhp;
        private int _lefthp;
        private Movebox<BaseMove> _movebox;
        private static int _nextID = 0;
        public int Id { get => _id ; }
        public ISpecie Specie { get => _specie; }
        public LevelBox Level { get => _level; private set => _level = value; }
        public int MaxHp { get => _maxhp; set => _maxhp = value; }
        public int LeftHp { get => _lefthp; set => _lefthp = value; }
        public Movebox<BaseMove> Movebox { get => _movebox; set => _movebox = value; }

        public Monster(ISpecie specie, int lvl)
        {
            _id = _nextID++;
            _specie = specie;
            _level = new LevelBox(lvl);
            _maxhp = specie.PutHp(lvl);
            _lefthp = _maxhp;
            _movebox = specie.PutMoves();
        }

        public Monster() : this(new Dummy(), 1) { }

        public Monster DeepCopy()
        {
            var copy = (Monster)MemberwiseClone();
            copy._specie = _specie.Clone();
            copy._movebox = _specie.PutMoves();
            return copy;
        }

        public Monster(Monster other)
        {
            this._id = _nextID++;
            this._specie = other._specie.Clone();
            this._level = other._level.Clone();
            this._maxhp = other._maxhp;
            this._lefthp = _maxhp;
            this._movebox = _specie.PutMoves();
        }

        public override bool Equals(object? obj) =>
            obj is Monster other && MaxHp == other.MaxHp && Level == other.Level && Specie == other.Specie;
        public override int GetHashCode() => Id.GetHashCode();

        public void Dispose() => Console.WriteLine($"Монстр {_specie.Name} отпущен");

        public override string ToString()
        {
            string a = $"{_specie.Name} {_level.ToString()}: [";
            for (int i = 0; i < _movebox.Count; ++i)
            {
                a = a + _movebox[i].ToString();
                if (i < _movebox.Count - 1)
                {
                    a = a + ", ";
                }
            }
            a = a + "]";
            return a;
        }

        public void Struggle(Monster target, bool safe_mode)
        {
            Console.WriteLine($"{_specie.Name} борется как может! Нанесено {10} урона!");
            int a = target.LeftHp - 10;
            target.LeftHp = a > 0 ? a : 0;

            if (!safe_mode)
            {
                Console.Write($" {this.MaxHp / 4} урона отдачи!");
                a = this.LeftHp - this.MaxHp / 4;
                this.LeftHp = a > 0 ? a : 0;
            }
            Console.WriteLine();
        }

        public void UpdateExp(Monster enemy)
        {
            if (this.Specie is Dummy) throw new SpecieCantLevelUpException();
            if (this.Level.Lvl >= 100) throw new LevelCapReachedException();
            int value = enemy.MaxHp * enemy.Level.Lvl;
            if (this.Level.UpdateLvl(value))
            {
                Console.WriteLine($"{_specie.Name} поднялся до {this.Level.Lvl} уровня!");
                int a = this.Specie.PutHp(this.Level.Lvl);
                if (this.LeftHp >= this.MaxHp) this.LeftHp = a;
                this.MaxHp = a;
            }

        }

        public void UpdateExp(int value)
        {
            if (this.Specie is Dummy) throw new SpecieCantLevelUpException();
            if (this.Level.Lvl >= 100) throw new LevelCapReachedException();
            if (this.Level.UpdateLvl(value))
            {
                Console.WriteLine($"{_specie.Name} поднялся до {this.Level.Lvl} уровня!");
                int a = this.Specie.PutHp(this.Level.Lvl);
                if (this.LeftHp >= this.MaxHp) this.LeftHp = a;
                this.MaxHp = a;
            }

        }

        public class LevelCapReachedException : Exception
        {
            public LevelCapReachedException() : base("Достигнут уровень 100") { }
        }
        public class SpecieCantLevelUpException : Exception
        {
            public SpecieCantLevelUpException() : base("Невозможно повысить уровень") { }
        }
    }

    public class LevelBox
    {
        private int _exp = 1;
        private int _lvl = 1;
        public int Exp { get => _exp; private set => _exp = value; }
        public int Lvl { get => _lvl; private set => _lvl = value; }
        public LevelBox(int lvl, int exp = 0)
        {
            _exp = Convert.ToInt32(Math.Pow(lvl, 3)) + exp;
            _lvl = Convert.ToInt32(Math.Cbrt(_exp));
        }
        public LevelBox() : this(1) { }
        public static LevelBox operator +(LevelBox left, LevelBox right) => new(left.Lvl + right.Lvl);
        public static LevelBox operator *(LevelBox level, int count) => new(level.Lvl * count);
        public static bool operator ==(LevelBox left, LevelBox right) => (left.Lvl ==right._lvl && left.Exp == right.Exp);
        public static bool operator !=(LevelBox left, LevelBox right) => !(left == right);
        public static bool operator <(LevelBox left, LevelBox right) => (left.Exp < right.Exp);
        public static bool operator >(LevelBox left, LevelBox right) => (left.Exp > right.Exp);

        public bool Equals(LevelBox other) => this == other;
        public override bool Equals(object? obj) =>
        obj is LevelBox other && Equals(other);
        public override int GetHashCode() => Exp.GetHashCode();
        public int CompareTo(LevelBox other) => Exp.CompareTo(other.Exp);
        public override string ToString() => $"(lvl {Lvl})";
        public LevelBox Clone()
        {
            return (LevelBox)this.MemberwiseClone();
        }

        public bool UpdateLvl(int value)
        {
            this.Exp += value;
            if (Math.Pow(this.Lvl + 1, 3) <= this.Exp)
            {
                this.Lvl = (int)Math.Cbrt(this.Exp);
                return true;
            }
            else return false;
        }

    }

    public static class Maths
    {
        public static T Sum<T>(T a, T b) where T : IAdditionOperators<T, T, T>
        {
            return a + b;
        }
    }
}
