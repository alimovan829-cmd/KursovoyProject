using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using static Lab3Part1.BaseMove;
using static Lab3Part1.Monster;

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
            public abstract List<BaseMove> PutMoves();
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
            public override List<BaseMove> PutMoves()
            {
                return new List<BaseMove> { BaseMove.MakeMove(MoveTypes.FireBall), BaseMove.MakeMove(MoveTypes.Dance)};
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
            public override List<BaseMove> PutMoves()
            {
                return new List<BaseMove> { BaseMove.MakeMove(MoveTypes.Splash), BaseMove.MakeMove(MoveTypes.WaterCannon) };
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
            public override List<BaseMove> PutMoves()
            {
                return new List<BaseMove> { BaseMove.MakeMove(MoveTypes.Dig) };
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
            public override List<BaseMove> PutMoves()
            {
                return new List<BaseMove> { BaseMove.MakeMove(MoveTypes.Bite), BaseMove.MakeMove(MoveTypes.Dance) };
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
            public override List<BaseMove> PutMoves()
            {
                return new List<BaseMove> { BaseMove.MakeMove(MoveTypes.Dig) };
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
            public override List<BaseMove> PutMoves()
            {
                return new List<BaseMove> {  };
            }
        }

        private int _id;
        private ISpecie _specie;
        private int _lvl;
        private int _exp;
        private int _maxhp;
        private int _lefthp;
        private List<BaseMove> _knownMoves;
        private static int _nextID = 0;
        public int Id { get => _id ; }
        public ISpecie Specie { get => _specie; }
        public int Lvl { get => _lvl; private set => _lvl = value; }

        public int Exp { get => _exp; private set => _exp = value; }
        public int MaxHp { get => _maxhp; set => _maxhp = value; }
        public int LeftHp { get => _lefthp; set => _lefthp = value; }
        public List<BaseMove> KnownMoves { get => _knownMoves; }

        public Monster()
        {
            _id = _nextID++;
            _specie = new Dummy();
            _lvl = 1;
            _exp = 1;
            _maxhp = _specie.PutHp(1);
            _lefthp = _maxhp;
            _knownMoves = _specie.PutMoves();
        }
        public Monster(ISpecie specie, int lvl)
        {
            _id = _nextID++;
            _specie = specie;
            _lvl = lvl;
            _exp = (int)Math.Pow(lvl, 3);
            _maxhp = specie.PutHp(lvl);
            _lefthp = _maxhp;
            _knownMoves = specie.PutMoves();
        }

        public Monster DeepCopy()
        {
            var copy = (Monster)MemberwiseClone();
            copy._specie = _specie.Clone();
            copy._knownMoves = _specie.PutMoves();
            return copy;
        }

        public Monster(Monster other)
        {
            this._id = _nextID++;
            this._specie = other._specie.Clone();
            this._lvl = other._lvl;
            this._maxhp = other._maxhp;
            this._lefthp = _maxhp;
            this._knownMoves = _specie.PutMoves();
        }

        public override bool Equals(object? obj) =>
            obj is Monster other && MaxHp == other.MaxHp && Lvl == other.Lvl && Specie == other.Specie && KnownMoves == other.KnownMoves;
        public override int GetHashCode() => Id.GetHashCode();

        public void Dispose() => Console.WriteLine($"Монстр {_specie.Name} отпущен");

        public override string ToString()
        {
            string a = $"{_specie.Name} (lvl {_lvl}): ";
            for (int i = 0; i < _knownMoves.Count(); ++i)
            {
                a = a + _knownMoves[i].ToString();
                if (i < _knownMoves.Count() - 1)
                {
                    a = a + " ";
                }
            }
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
            if (this.Specie is Dummy)
            {
                throw new SpecieCantLevelUpException();
            }
            if (this.Lvl >= 100)
            {
                throw new LevelCapReachedException();
            }
            this.Exp = this.Exp + enemy.MaxHp * enemy.Lvl;
            this.UpdateLvl();
        }

        public void UpdateLvl()
        {
            if (Math.Pow(this.Lvl + 1, 3) <= this.Exp)
            {
                this.Lvl = (int)Math.Cbrt(this.Exp);
                Console.WriteLine($"{_specie.Name} поднялся до {this.Lvl} уровня!");
                int a = this.Specie.PutHp(this.Lvl);
                if (this.LeftHp >= this.MaxHp)
                {
                    this.LeftHp=a;
                }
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

}
