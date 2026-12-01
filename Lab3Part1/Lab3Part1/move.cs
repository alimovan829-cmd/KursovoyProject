using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using static Lab3Part1.BaseMove;
using static Lab3Part1.Monster;

namespace Lab3Part1
{
    public abstract class BaseMove
    {
        public enum MoveTypes { FireBall, Splash, WaterCannon, Song, Dig, RockThrow, Dance, Poison, Bite, Scratch, SadFace, Struggle }
        public static string MoveToString(MoveTypes move)
        {
            switch (move)
            {
                case MoveTypes.FireBall: return "Огненный шар";
                case MoveTypes.Splash: return "Плеск";
                case MoveTypes.WaterCannon: return "Водяная пушка";
                case MoveTypes.Song: return "Песня";
                case MoveTypes.Dig: return "Копать";
                case MoveTypes.RockThrow: return "Бросок камня";
                case MoveTypes.Dance: return "Танец";
                case MoveTypes.Poison: return "Отравить";
                case MoveTypes.Bite: return "Укус";
                case MoveTypes.Scratch: return "Царапать";
                case MoveTypes.SadFace: return "Грустный взгляд";
                default: return "missing";
            }
        }

        protected MoveTypes _type;
        protected int _maxUse;
        protected int _leftUse;
        public MoveTypes Type
        {
            get => _type;
        }
        public int MaxUse
        {
            get => _maxUse;
        }
        public int LeftUse
        {
            get => _leftUse;
        }
        protected BaseMove(MoveTypes type, int maxUse)
        {
            _type = type;
            _maxUse = maxUse;
            _leftUse = maxUse;
        }

        public virtual void Use(Monster ally, Monster enemy)
        {
            if (_leftUse > 0)
            {
                _leftUse--;
            }
        }

        public override string ToString()
        {
            return $"{MoveToString(_type)} ({_maxUse}/{_leftUse})";
        }

        public static BaseMove MakeMove(MoveTypes move)
        {
            switch (move)
            {
                case MoveTypes.FireBall: return new Attack(move, 25, 20);
                case MoveTypes.Splash: return new Attack(move, 35, 10);
                case MoveTypes.WaterCannon: return new Attack(move, 10, 50);
                case MoveTypes.Song: return new Heal(move, 5, 100);
                case MoveTypes.Dig: return new Attack(move, 35, 10);
                case MoveTypes.RockThrow: return new Attack(move, 25, 20);
                case MoveTypes.Dance: return new Heal(move, 35, 50);
                case MoveTypes.Poison: return new Attack(move, 15, 30);
                case MoveTypes.Bite: return new Attack(move, 30, 15);
                case MoveTypes.Scratch: return new Attack(move, 35, 10);
                case MoveTypes.SadFace: return new Heal(move, 35, 10);
                default: return new Attack(move, 35, 0);
            }
        }
    }

    public class  Attack : BaseMove
    {
        public Attack(MoveTypes type, int maxUse, int damage) : base(type, maxUse)
        {
            _damage = damage;
        }

        private int _damage;
        public int Damage { get => _damage; }

        public override void Use(Monster ally, Monster enemy)
        {
            base.Use(ally, enemy);
            if(_leftUse > 0)
            {
                Console.WriteLine($"{Monster.SpeciesToString(ally.Specie)} использовал атаку {BaseMove.MoveToString(_type)}! Нанесено {_damage} урона!");
            }
            int a = enemy.LeftHp - this._damage;
            enemy.LeftHp = a > 0 ? a : 0;
        }
    }

    public class Heal : BaseMove
    {
        public Heal(MoveTypes type, int maxUse, int damage) : base(type, maxUse)
        {
            _heal = damage;
        }

        private int _heal;
        public int Damage { get => _heal; }

        public override void Use(Monster ally, Monster enemy)
        {
            int a = ally.LeftHp + this._heal;
            int b = ally.MaxHp;
            if (_leftUse > 0)
            {
                _leftUse--;
                Console.WriteLine($"{Monster.SpeciesToString(ally.Specie)} использовал лечащее действие {BaseMove.MoveToString(_type)}! Восстановлено {_heal - (a < b ? 0 : a - b)} единиц здоровья!");
            }
            ally.LeftHp = a < b ? a : b;
        }
    }
}
