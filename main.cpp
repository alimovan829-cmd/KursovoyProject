#include <iostream>
#include <format>
#include <conio.h>
#include <stdlib.h>
#include "move.hpp"
#include "monster.hpp"
#include "team.hpp"
#include <memory>

enum class Screen { MainMenu, TeamView, Walk, Training, Collection, Demonstration};

int main() {
	setlocale(LC_ALL, "");

	Screen currentScreen = Screen::MainMenu;
	bool running = true;

	std::cout << "Чудесный мир битв\n\n";
	std::cout << "Добро пожаловать!\n";

	std::shared_ptr<game::Monster> m1 = std::make_shared<game::Monster>(game::Species::dragon, 1); 
	std::shared_ptr<game::Monster> m2 = std::make_shared<game::Monster>(game::Species::mermaid, 5);
	std::shared_ptr<game::Monster>m3 = std::make_shared<game::Monster>(game::Species::gnome, 1);
	std::shared_ptr<game::Monster>m4 = std::make_shared<game::Monster>(game::Species::gnome, 10);
	std::shared_ptr<game::Monster>m5 = std::make_shared<game::Monster>(game::Species::leshy, 3);
	std::shared_ptr<game::Monster>m6 = std::make_shared<game::Monster>(game::Species::imp, 4);
	std::shared_ptr<game::Monster>m7 = std::make_shared<game::Monster>(game::Species::leshy, 7);
	std::vector<std::shared_ptr<game::Monster>> collection({ m1, m2, m3, m4, m5, m6, m7});
	game::Team current_team({ m1, m2, m3, m4});


	while (running) {
		switch (currentScreen) {
			case Screen::MainMenu:
				std::cout << "\nГлавное Меню" << std::endl;
				std::cout << "1. Настроить отряд" << std::endl;
				std::cout << "2. Прогулка" << std::endl;
				std::cout << "3. Тренировочный зал" << std::endl;
				std::cout << "4. Демонстрация" << std::endl;
				std::cout << "5. Выход" << std::endl;
				switch (_getch()) {
					case '1': currentScreen = Screen::TeamView; break;
					case '2': currentScreen = Screen::Walk; break;
					case '3': currentScreen = Screen::Training; break;
					case '4': currentScreen = Screen::Demonstration; break;
					case '5': running = false; break;
				}
				break;

			case Screen::TeamView:

				std::cout << "\nВаш отряд:\n";
				{
					int n = 0;
					for (std::shared_ptr<game::Monster> mon : current_team.GetList()) {
						std::cout << ++n << ". " << game::Monster::SpeciesToString(mon->GetSpecie()) << ", lvl " << mon->GetLvl() << " { ";

						const auto& moves = mon->GetMoves();

						for (size_t i = 0; i < moves.size(); ++i) {
							std::cout << std::format("{} ({}/{})", game::BaseMove::MovesToString(moves[i]->GetType()), moves[i]->GetLeftUse(), moves[i]->GetMaxUse());

							if (i < moves.size() - 1) {
								std::cout << ", ";
							}
							else std::cout << " }";
						}

						std::cout << std::endl << std::endl;
					}
				}

				std::cout << "Что хотите сделать?" << std::endl;
				std::cout << "1. Добавить монстра в отряд" << std::endl;
				std::cout << "2. Убрать монстра из отряда" << std::endl;
				std::cout << "3. Назад" << std::endl;

				switch (_getch()) {
					case '1': currentScreen = Screen::Collection; break;
					case '3': currentScreen = Screen::MainMenu; break;
					case '2':
						int num = 0;
						do {
							std::cout << "Выберите монстра: ";
							std::cin >> num;
							while (std::cin.get() != '\n')
								continue;
							if (num < 1 || num > current_team.GetList().size()) std::cout << "Такого монстра нет!" << std::endl;
						} while (num < 1 || num > current_team.GetList().size());

						current_team.RemoveMonster(num - 1);
						break;
				}

				break;

			case Screen::Walk:
			{
				int mon_index = 0;
				char ch = 0;
				int mv = 0;
				bool lost = false;
				std::shared_ptr < game::Monster> mon;
				std::shared_ptr<game::Monster> enemy;

				do {		 //encounters 
					enemy = std::make_unique<game::Monster>(game::Species::leshy, 7);
					do {		 //turns
						system("cls");

						do {
							mon = current_team.GetList()[mon_index];
							if (mon->GetLeftHp() <= 0) {
								mon = nullptr;
								mon_index++;
							}
						} while (!mon && mon_index < current_team.GetList().size());

						if (mon) {

							std::cout << "Битва:" << std::endl;
							std::cout << std::format("{} (lvl {}) {}/{} HP \t\tvs\t\t {}/{} HP {} (lvl {})", game::Monster::SpeciesToString(mon->GetSpecie()), mon->GetLvl(), mon->GetLeftHp(), mon->GetMaxHp(), enemy->GetLeftHp(), enemy->GetMaxHp(), game::Monster::SpeciesToString(enemy->GetSpecie()), enemy->GetLvl()) << std::endl;
							std::cout << "\nВыберите действие:" << std::endl;

							const auto& moves = mon->GetMoves();

							for (size_t i = 0; i < moves.size(); i++) {
								std::cout << std::format("{}. {} ({}/{})", i + 1, game::BaseMove::MovesToString(moves[i]->GetType()), moves[i]->GetLeftUse(), moves[i]->GetMaxUse());
								std::cout << std::endl;
							}

							do {
								std::cin >> mv;
								while (std::cin.get() != '\n')
									continue;

								if (mv < 1 || mv > moves.size()) {
									std::cout << "Такого действия нет!" << std::endl;
								}
								else if (moves[mv - 1]->GetLeftUse() <= 0) std::cout << "Монстр слишком устал!" << std::endl;
							} while (mv < 1 || mv > moves.size() || moves[mv - 1]->GetLeftUse() <= 0);

							moves[mv - 1]->Use(mon, enemy);
							_getch();
							if (enemy->GetLeftHp() > 0) {
								enemy->GetMoves()[0]->Use(enemy, mon);
								if (mon->GetLeftHp() <= 0) {
									std::cout << std::format("{} теряет сознание!", game::Monster::SpeciesToString(mon->GetSpecie())) << std::endl;
								}
								_getch();
							}
						}
						else {
							std::cout << "Вы проиграли!" << std::endl;
							lost = true;
							mon_index = 0;
							_getch();
						}
					} while (enemy->GetLeftHp()>0 && !lost);

					if (!lost) {
						std::cout << "Вы победили!" << std::endl << std::endl;
						enemy.reset();
						std::cout << "Продолжить прогулку? (N - нет, любая клавиша - да) " << std::endl;
						ch = _getch();
					}
					
				} while ((ch != 'N' && ch != 'n') && !lost);

				for (std::shared_ptr<game::Monster> mon : current_team.GetList()) {
					mon->SetLeftHp(mon->GetMaxHp());
				}

				currentScreen = Screen::MainMenu;
				break;
			}

			case Screen::Training:
			{
				currentScreen = Screen::MainMenu;
				break;
			}

			case Screen::Collection:
			{
				std::cout << "\nВаша коллекция:\n";

				int n = 0;
				for (std::shared_ptr<game::Monster> mon : collection) {
					std::cout << ++n << ". " << game::Monster::SpeciesToString(mon->GetSpecie()) << ", lvl " << mon->GetLvl() << " { ";

					const auto& moves = mon->GetMoves();

					for (size_t i = 0; i < moves.size(); ++i) {
						std::cout << std::format("{} ({}/{})", game::BaseMove::MovesToString(moves[i]->GetType()), moves[i]->GetLeftUse(), moves[i]->GetMaxUse());

						if (i < moves.size() - 1) {
							std::cout << ", ";
						}
						else std::cout << " }";
					}

					std::cout << std::endl;
				}
				int num = 0;
				do {
					std::cout << "Выберите монстра: ";
					std::cin >> num;
					if (num < 1 || num > collection.size()) std::cout << "Такого монстра нет!" << std::endl;
				} while (num < 1 || num > collection.size());

				current_team.AddMonster(collection[num - 1]);

				currentScreen = Screen::TeamView;

				break;
				}
			case Screen::Demonstration:
				std::cout << std::endl;
				std::cout << "Демонстрация работы поверхностного и глубокого копирования." << std::endl;
				std::cout << "Поверхностная копия:" << std::endl;
				std::cout << "Создаётся объект класса Team:" << std::endl;
				game::Team team({ m1, m5, m4 });
				int n = 0;
				for (std::shared_ptr<game::Monster> mon : team.GetList()) {
					std::cout << ++n << ". " << game::Monster::SpeciesToString(mon->GetSpecie()) << ", lvl " << mon->GetLvl() << " { ";

					const auto& moves = mon->GetMoves();

					for (size_t i = 0; i < moves.size(); ++i) {
						std::cout << std::format("{} ({}/{})", game::BaseMove::MovesToString(moves[i]->GetType()), moves[i]->GetLeftUse(), moves[i]->GetMaxUse());

						if (i < moves.size() - 1) {
							std::cout << ", ";
						}
						else std::cout << " }";
					}

					std::cout << std::endl;
				}
				std::cout << "Создаётся копия объекта team_copy:" << std::endl;
				game::Team team_copy = team;
				n = 0;
				for (std::shared_ptr<game::Monster> mon : team_copy.GetList()) {
					std::cout << ++n << ". " << game::Monster::SpeciesToString(mon->GetSpecie()) << ", lvl " << mon->GetLvl() << " { ";

					const auto& moves = mon->GetMoves();

					for (size_t i = 0; i < moves.size(); ++i) {
						std::cout << std::format("{} ({}/{})", game::BaseMove::MovesToString(moves[i]->GetType()), moves[i]->GetLeftUse(), moves[i]->GetMaxUse());

						if (i < moves.size() - 1) {
							std::cout << ", ";
						}
						else std::cout << " }";
					}

					std::cout << std::endl;
				}
				std::cout << "Вид первого монстра в team_copy меняется через метод SetSpecie():" << std::endl;
				team_copy.GetList()[0]->SetSpecie(game::Species::imp);
				n = 0;
				for (std::shared_ptr<game::Monster> mon : team_copy.GetList()) {
					std::cout << ++n << ". " << game::Monster::SpeciesToString(mon->GetSpecie()) << ", lvl " << mon->GetLvl() << " { ";

					const auto& moves = mon->GetMoves();

					for (size_t i = 0; i < moves.size(); ++i) {
						std::cout << std::format("{} ({}/{})", game::BaseMove::MovesToString(moves[i]->GetType()), moves[i]->GetLeftUse(), moves[i]->GetMaxUse());

						if (i < moves.size() - 1) {
							std::cout << ", ";
						}
						else std::cout << " }";
					}

					std::cout << std::endl;
				}
				std::cout << std::format("Вид первого монстра в первоначальном team тоже изменится, так как объекты содержат указатели на одни и те же объекты класса Monster:") << std::endl;
				n = 0;
				for (std::shared_ptr<game::Monster> mon : team.GetList()) {
					std::cout << ++n << ". " << game::Monster::SpeciesToString(mon->GetSpecie()) << ", lvl " << mon->GetLvl() << " { ";

					const auto& moves = mon->GetMoves();

					for (size_t i = 0; i < moves.size(); ++i) {
						std::cout << std::format("{} ({}/{})", game::BaseMove::MovesToString(moves[i]->GetType()), moves[i]->GetLeftUse(), moves[i]->GetMaxUse());

						if (i < moves.size() - 1) {
							std::cout << ", ";
						}
						else std::cout << " }";
					}

					std::cout << std::endl;
				}


				std::cout << std::endl << "Глубокая копия:" << std::endl;
				std::cout << "Создаётся объект monster класса Monster:" << std::endl;
				game::Monster monster(game::Species::gnome, 12 );
				std::cout << "Создаётся копия объекта monster_copy:" << std::endl;
				game::Monster monster_copy = monster;
				std::cout << "Вызывется метод Use() (использовать) первого действия монстра:" << std::endl;
				monster.GetMoves()[0]->Use(std::make_shared<game::Monster>(monster), std::make_shared<game::Monster>(monster));
				std::cout << std::format("Количество использований уменьшилось у monster: {}", monster.GetMoves()[0]->GetLeftUse()) << std::endl;
				std::cout << std::format("И не уменьшилось у monster_copy: {}", monster_copy.GetMoves()[0]->GetLeftUse()) << std::endl;
				std::cout << "Так происходит, потому что у каждого объекта Monster свои объекты действия. " << std::endl;

				_getch();
				currentScreen = Screen::MainMenu;
				break;
		}
		
	}


	return 0;
}
