using static Lab3Part1.Team;
using static Lab3Part1.Monster;
using static Lab3Part1.BaseMove;
using Lab3Part1;
using System.Runtime.CompilerServices;
using static System.Math;


Screen currentScreen = Screen.MainMenu;
bool running = true;

Monster m1 = new (0, Monster.Species.dragon, 1), m2 = new (1, Monster.Species.mermaid, 5), m3 = new (2, Monster.Species.gnome, 1), m4 = new (3, Monster.Species.gnome, 10), m5 = new (4, Monster.Species.leshy, 3), m6 = new (5, Monster.Species.imp, 4), m7 = new (6, Monster.Species.leshy, 7);
Team current_team = new Team(new List<Monster> {m1, m2, m3, m4});
List<Monster> collection = new List<Monster> { m1, m2, m3, m4, m5, m6, m7 };

Console.WriteLine("Чудесный мир битв\n");
Console.WriteLine("Добро пожаловать!");

while (running)
{
    switch (currentScreen)
    {
        case Screen.MainMenu:
            Console.WriteLine("\nГлавное Меню");
            Console.WriteLine("1. Настроить отряд");
            Console.WriteLine("2. Прогулка");
            Console.WriteLine("3. Тренировочный зал");
            Console.WriteLine("4. Демонстрация");
            Console.WriteLine("5. Выход");
            switch (Console.ReadKey(true).KeyChar)
            {
                case '1':
                    currentScreen = Screen.TeamView;
                    break;
                case '2':
                    currentScreen=Screen.Walk;
                    break;
                case '3':
                    currentScreen = Screen.Training;
                    break;
                case '4':
                    currentScreen = Screen.Demonstration;
                    break;
                case '5':
                    running = false;
                    break;

            }
            break;

        case Screen.TeamView:
            Console.WriteLine("\nВаш отряд:");
            {
                int n = 0;
                foreach (Monster mon in current_team.List_m)
                {
                    Console.Write($"{++n}. {Monster.SpeciesToString(mon.Specie)}, lvl {mon.Lvl} [ ");

                    List<BaseMove> moves = mon.KnownMoves;

                    for (int i = 0; i < moves.Count(); ++i)
                    {
                        Console.Write($"{BaseMove.MoveToString(moves[i].Type)} ({moves[i].MaxUse}/{moves[i].LeftUse})");

                        if (i < moves.Count() - 1)
                        {
                            Console.Write(", ");
                        }
                        else Console.Write(" ]\n");
                    }
                }
            }

            Console.WriteLine("\nЧто хотите сделать?");
            Console.WriteLine("1. Добавить монстра в отряд");
            Console.WriteLine("2. Убрать монстра из отряда");
            Console.WriteLine("3. Назад");

            switch (Console.ReadKey(true).KeyChar)
            {
                case '1': currentScreen = Screen.Collection; break;
                case '3': currentScreen = Screen.MainMenu; break;
                case '2':
                    {
                        int num;
                        do
                        {
                            Console.WriteLine("Выберите монстра: ");
                            if (!int.TryParse(Console.ReadLine(), out num) || num < 1 || num > current_team.List_m.Count()) Console.WriteLine("Такого монстра нет!");
                        } while (num < 1 || num > current_team.List_m.Count());

                        current_team.RemoveMonster(num - 1);
                        break;
                    }
            }
            break;

        case Screen.Walk:
            int mon_index = 0;
            char ch = '\0';
            int mv = 0;
            bool lost = false;
            Monster ally;
            Monster enemy;

            do
            {
                enemy = new Monster(0, Monster.Species.leshy, 7);
                do
                {
                    Console.Clear();
                    do
                    {
                        ally = current_team.List_m[mon_index];
                        if (ally.LeftHp<=0)
                        {
                            ally = null;
                            mon_index++;
                        }
                    } while (ally==null && mon_index<current_team.List_m.Count());

                    if (ally!=null)
                    {
                        Console.WriteLine("Битва:");
                        Console.WriteLine($"{Monster.SpeciesToString(ally.Specie)} (lvl {ally.Lvl}) {ally.LeftHp}/{ally.MaxHp} HP \t\tvs\t\t {enemy.LeftHp}/{enemy.MaxHp} HP {Monster.SpeciesToString(enemy.Specie)} (lvl {enemy.Lvl})");
                        Console.WriteLine("\nВыберите действие:");

                        for (int i = 0; i<ally.KnownMoves.Count; i++)
                        {
                            Console.WriteLine($"{i+1}. {BaseMove.MoveToString( ally.KnownMoves[i].Type)} ({ally.KnownMoves[i].LeftUse}/{ally.KnownMoves[i].MaxUse})");
                        }

                        do
                        {
                            string? input = Console.ReadLine();
                            bool result = int.TryParse(input, out mv);

                            if (mv < 1 || mv > ally.KnownMoves.Count() || !result)
                            {
                                Console.WriteLine("Такого действия нет!");
                            }
                            else if (ally.KnownMoves[mv - 1].LeftUse <= 0) Console.WriteLine("Монстр слишком устал!");
                        } while (mv<1 || mv > ally.KnownMoves.Count || ally.KnownMoves[mv-1].LeftUse <=0);

                        ally.KnownMoves[mv - 1].Use(ally, enemy);
                        Console.ReadKey();
                        if (enemy.LeftHp > 0)
                        {
                            enemy.KnownMoves[0].Use(enemy, ally);
                            if (ally.LeftHp <=0 )
                            {
                                Console.WriteLine($"{Monster.SpeciesToString(ally.Specie)} теряет сознание!");
                            }
                            Console.ReadKey();
                        }
                    }
                    else
                    {
                        Console.WriteLine("Вы проиграли!");
                        lost = true;
                        mon_index = 0;
                        Console.ReadKey();
                    }

                } while (enemy.LeftHp>0 && !lost);

                if (!lost)
                {
                    Console.WriteLine("Вы победили!");
                    enemy = null;
                    Console.WriteLine("Продолжить прогулку? (N - нет, любая клавиша - да)");
                    ch = Console.ReadKey(true).KeyChar;
                }

            }
            while ((ch != 'N' && ch != 'n') && !lost);

            foreach (Monster mons in current_team.List_m)
            {
                mons.LeftHp = mons.MaxHp;
            }

            currentScreen = Screen.MainMenu;
            break;

        case Screen.Training:
            currentScreen = Screen.MainMenu;
            break;

        case Screen.Collection:
            Console.WriteLine("\nВаша коллекция:");

            {
                int n = 0;
                foreach (Monster mon in collection)
                {
                    Console.Write($"{++n}. {Monster.SpeciesToString(mon.Specie)}, lvl {mon.Lvl} [ ");

                    List<BaseMove> moves = mon.KnownMoves;

                    for (int i = 0; i < moves.Count(); ++i)
                    {
                        Console.Write($"{BaseMove.MoveToString(moves[i].Type)} ({moves[i].MaxUse}/{moves[i].LeftUse})");

                        if (i < moves.Count() - 1)
                        {
                            Console.Write(", ");
                        }
                        else Console.Write(" ]\n");
                    }
                }
                int num;
                do
                {
                    Console.WriteLine("Выберите монстра: ");
                    if (!int.TryParse(Console.ReadLine(), out num) || num < 1 || num > collection.Count()) Console.WriteLine("Такого монстра нет!");
                } while (num < 1 || num > collection.Count());

                current_team.AddMonster(collection[num - 1]);

                currentScreen = Screen.TeamView;
                break;
            }
        case Screen.Demonstration:
            currentScreen = Screen.MainMenu;
            Console.ReadKey(true);
            break;
    }
}
enum Screen { MainMenu, TeamView, Walk, Training, Collection, Demonstration };