using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using static Lab3Part1.Monster;

namespace Lab3Part1
{
    public class Monster : IDisposable
    {
        public enum Species { dragon, mermaid, gnome, imp, leshy, missing };
        public static string SpeciesToString(Species spiecie)
        {
            switch (spiecie) {
                case Species.dragon: return "Дракон";
                case Species.mermaid: return "Русалка";
                case Species.gnome: return "Гном";
                case Species.imp: return "Имп";
                case Species.leshy: return "Леший";
                default: return "Пропал";
            }
        }

        private int _id;
        private Species _specie;
        private int _lvl;
        private int _maxhp;
        private int _lefthp;
        private List<BaseMove> _knownMoves;
        private static int _nextID = 0;
        public int Id { get => _id ; }
        public Species Specie { get => _specie; }
        public int Lvl { get => _lvl; private set => _lvl+=1 ;}
        public int MaxHp { get => _maxhp; set => _maxhp = value; }
        public int LeftHp { get => _lefthp; set => _lefthp = value; }
        public List<BaseMove> KnownMoves { get => _knownMoves; }
        
        public Monster(int id, Species specie, int lvl)
        {
            _id = _nextID++;
            _specie = specie;
            _lvl = lvl;
            _maxhp = PutHp(specie, lvl);
            _lefthp = _maxhp;
            _knownMoves = PutMoves(specie);
        }

        public Monster DeepCopy()
        {
            var copy = (Monster)MemberwiseClone();
            copy._knownMoves = PutMoves(copy._specie);
            return copy;
        }

        public Monster(Monster other)
        {
            this._id = _nextID++;
            this._specie = other._specie;
            this._lvl = other._lvl;
            this._maxhp = other._maxhp;
            this._lefthp = _maxhp;
            this._knownMoves = PutMoves(_specie);
        }

        public override bool Equals(object? obj) =>
            obj is Monster other && MaxHp == other.MaxHp && Lvl == other.Lvl && Specie == other.Specie && KnownMoves == other.KnownMoves;
        public override int GetHashCode() => Id.GetHashCode();

        List<BaseMove> PutMoves(Species specie)
        {
            switch (specie)
            {
                case Species.dragon: return new List<BaseMove> { BaseMove.MakeMove(BaseMove.MoveTypes.FireBall), BaseMove.MakeMove(BaseMove.MoveTypes.Dance) };
                case Species.mermaid: return new List<BaseMove> { BaseMove.MakeMove(BaseMove.MoveTypes.Splash), BaseMove.MakeMove(BaseMove.MoveTypes.WaterCannon) };
                case Species.gnome: return new List<BaseMove> { BaseMove.MakeMove(BaseMove.MoveTypes.Dig) };
                case Species.imp: return new List<BaseMove> { BaseMove.MakeMove(BaseMove.MoveTypes.Bite), BaseMove.MakeMove(BaseMove.MoveTypes.Dance) };
                case Species.leshy: return new List<BaseMove> { BaseMove.MakeMove(BaseMove.MoveTypes.Dig) };
                case Species.missing: return new List<BaseMove> { BaseMove.MakeMove(BaseMove.MoveTypes.Struggle) };
                default: return new List<BaseMove> { };
            }
        }

        public int PutHp(Species spiecie, int lvl)
        {
            int hp = 0;
            switch (spiecie) {
                case Species.dragon: hp = 300; break;
                case Species.mermaid: hp = 100; break;
                case Species.gnome: hp = 200; break;
                case Species.imp: hp = 150; break;
                case Species.leshy: hp = 400; break;
                case Species.missing: hp = 10; break;
                default: hp= 0; break;
            }
            return (hp * lvl / 100 + lvl + 10);
        }

        public void Dispose() => Console.WriteLine($"Монстр {SpeciesToString(_specie)} отпущен");

        public override string ToString()
        {
            string a = $"{SpeciesToString(_specie)} (lvl {_lvl}): ";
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
    }

}
