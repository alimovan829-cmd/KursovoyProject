#include <iostream>
#include <format>
#include <conio.h>
#include <stdlib.h>
#include "move.hpp"
#include "monster.hpp"
#include "team.hpp"
#include <memory>

enum class Screen { MainMenu, TeamView, Walk, Collection, Demonstration};

int main() {
	setlocale(LC_ALL, "");

	Screen currentScreen = Screen::MainMenu;
	bool running = true;
	bool safe_mode = false;

	std::cout << "�������� ��� ����\n\n";
	std::cout << "����� ����������!\n";

	std::shared_ptr<game::Monster> m1 = std::make_shared<game::Monster>(std::make_unique<game::Dragon>(), 1);
	std::shared_ptr<game::Monster> m2 = std::make_shared<game::Monster>(std::make_unique<game::Mermaid>(), 5);
	std::shared_ptr<game::Monster>m3 = std::make_shared<game::Monster>(std::make_unique<game::Gnome>(), 1);
	std::shared_ptr<game::Monster>m4 = std::make_shared<game::Monster>(std::make_unique<game::Gnome>(), 10);
	std::shared_ptr<game::Monster>m5 = std::make_shared<game::Monster>(std::make_unique<game::Leshy>(), 3);
	std::shared_ptr<game::Monster>m6 = std::make_shared<game::Monster>(std::make_unique<game::Imp>(), 4);
	std::shared_ptr<game::Monster>m7 = std::make_shared<game::Monster>(std::make_unique<game::Leshy>(), 7);
	std::vector<std::shared_ptr<game::Monster>> collection({ m1, m2, m3, m4, m5, m6, m7});
	game::Team current_team({ m1, m2, m3, m4});


	while (running) {
		switch (currentScreen) {
			case Screen::MainMenu:
				std::cout << "\n������� ����" << std::endl;
				std::cout << "1. ��������� �����" << std::endl;
				std::cout << "2. ��������" << std::endl;
				std::cout << "3. ������������� ���" << std::endl;
				std::cout << "4. ������������" << std::endl;
				std::cout << "5. �����" << std::endl;
				switch (_getch()) {
					case '1': currentScreen = Screen::TeamView; break;
					case '2': currentScreen = Screen::Walk; safe_mode = false;  break;
					case '3': currentScreen = Screen::Walk; safe_mode = true;  break;
					case '4': currentScreen = Screen::Demonstration; break;
					case '5': running = false; break;
				}
				break;

			case Screen::TeamView:

				std::cout << "\n��� �����:\n";
				{
					int n = 0;
					for (const auto& mon : current_team.GetList()) {
						//std::cout << ++n << ". " << mon->GetSpecie().GetName() << ", lvl " << mon->GetLvl() << " { ";
						std::cout << ++n << ". " << *mon << " { ";

						const auto& moves = mon->GetMoveBox().GetMoves();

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

				std::cout << "��� ������ �������?" << std::endl;
				std::cout << "1. �������� ������� � �����" << std::endl;
				std::cout << "2. ������ ������� �� ������" << std::endl;
				std::cout << "3. �����" << std::endl;

				switch (_getch()) {
					case '1': currentScreen = Screen::Collection; break;
					case '3': currentScreen = Screen::MainMenu; break;
					case '2':
						int num = 0;
						do {
							std::cout << "�������� �������: ";
							std::cin >> num;
							while (std::cin.get() != '\n')
								continue;
							if (num < 1 || num > current_team.GetList().size()) std::cout << "������ ������� ���!" << std::endl;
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
					if (!safe_mode) {
						enemy = std::make_unique<game::Monster>(std::make_unique<game::Leshy>(), 7);
					}
					else {
						enemy = std::make_unique<game::Monster>();
					}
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

							std::cout << "�����:" << std::endl;
							//std::cout << std::format("{} (lvl {}) {}/{} HP \t\tvs\t\t {}/{} HP {} (lvl {})", mon->GetSpecie().GetName(), mon->GetLvl(), mon->GetLeftHp(), mon->GetMaxHp(), enemy->GetLeftHp(), enemy->GetMaxHp(), enemy->GetSpecie().GetName(), enemy->GetLvl()) << std::endl << std::endl;
							std::cout << *mon << mon->GetLevel() << std::format(" {}/{} HP \t\tvs\t\t {}/{} HP ", mon->GetLeftHp(), mon->GetMaxHp(), enemy->GetLeftHp(), enemy->GetMaxHp()) << *enemy << enemy->GetLevel() << std::endl << std::endl;

							const auto& moves = mon->GetMoveBox().GetMoves();

							bool can_act = false;
							for (size_t i = 0; i < moves.size(); i++) {
								if (moves[i]->GetLeftUse() > 0) {
									can_act = true; 
									break;
								}
							}

							if (can_act) {
								std::cout << "�������� ��������:" << std::endl;

								for (size_t i = 0; i < moves.size(); i++) {
									std::cout << std::format("{}. {} ({}/{})", i + 1, game::BaseMove::MovesToString(moves[i]->GetType()), moves[i]->GetLeftUse(), moves[i]->GetMaxUse());
									std::cout << std::endl;
								}

								do {
									std::cin >> mv;
									while (std::cin.get() != '\n')
										continue;

									if (mv < 1 || mv > moves.size()) {
										std::cout << "������ �������� ���!" << std::endl;
									}
									else if (moves[mv - 1]->GetLeftUse() <= 0) std::cout << "������ ������� �����!" << std::endl;
								} while (mv < 1 || mv > moves.size() || moves[mv - 1]->GetLeftUse() <= 0);

								if (auto* usable = dynamic_cast<game::IUsable*>(moves[mv - 1].get())) {
									usable->Use(mon, enemy);
								}

								_getch();
							}
							else {
								mon->Struggle(enemy, safe_mode);
								_getch();
							}

							if (enemy->GetLeftHp() > 0 && !safe_mode) {
								if (auto* usable = dynamic_cast<game::IUsable*>(enemy->GetMoveBox().GetMoves()[0].get())) {
									usable->Use(enemy, mon);
								}
								if (mon->GetLeftHp() <= 0) {
									std::cout << std::format("{} ������ ��������!", mon->GetSpecie().GetName()) << std::endl;
								}
								_getch();
							}
						}
						else {
							std::cout << "�� ���������!" << std::endl;
							lost = true;
							mon_index = 0;
							_getch();
						}
					} while (enemy->GetLeftHp()>0 && !lost);

					if (!lost) {
						std::cout << "�� ��������!" << std::endl << std::endl;
						try
						{
							mon->UpdateExp(enemy);
						}
						catch (const game::LevelCapReached& error)
						{
							std::cout << error.what();
						}
						catch (const game::SpecieCantLevelUp& error)
						{
							std::cout << error.what();
						}
						
						enemy.reset();
						std::cout << "���������� ��������? (N - ���, ����� ������� - ��) " << std::endl;
						ch = _getch();
					}
					
				} while ((ch != 'N' && ch != 'n') && !lost);

				for (std::shared_ptr<game::Monster> mon : current_team.GetList()) {
					mon->SetLeftHp(mon->GetMaxHp());
					mon->GetMoveBox().ReplenishUse();
				}

				currentScreen = Screen::MainMenu;
				break;
			}

			case Screen::Collection:
			{
				std::cout << "\n���� ���������:\n";

				int n = 0;
				for (std::shared_ptr<game::Monster> mon : collection) {
					std::cout << ++n << ". " << *mon << " { ";

					const auto& moves = mon->GetMoveBox().GetMoves();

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
					std::cout << "�������� �������: ";
					std::cin >> num;
					if (num < 1 || num > collection.size()) std::cout << "������ ������� ���!" << std::endl;
				} while (num < 1 || num > collection.size());

				try 
				{
					current_team.AddMonster(collection[num - 1]);
				}
				catch (const game::AlreadyInTeam& error)
				{
					std::cout << error.what();
				}
				catch (const game::NoSpaceLeft& error)
				{
					std::cout << error.what();
				}
				catch (const std::exception& error)
				{
					std::cout << error.what();
				}

				currentScreen = Screen::TeamView;

				break;
				}
			case Screen::Demonstration:

				int a = Sum(4, 8);
				double b = Sum(1.6, 4.5);
				game::Level l = Sum(game::Level{ 2, 800 }, game::Level{5});
				//std::string s = Sum("dfg", "t"); 
				std::cout << a << std::endl << b << std::endl << l << std::endl;

				game::Level l1 = game::Level{ 5 };
				game::Level l2 = game::Level{ 9 };
				game::Level l3 = game::Level{ 2, 9000 }; //������� 2 ���������� ������� 20 ��-�� ���������� 9000 ����� �����
				std::cout << l1 << " + " << l2 << " = " << (l1 + l2) << std::endl;
				std::cout << l1 << " + " << l3 << " = " << (l1 + l3) << std::endl;
				std::cout << l1 << " * " << 6 << " = " << (l1 * 6) << std::endl;
				std::cout << 2 << " * " << l1 << " = " << (2 * l1) << std::endl;
				std::cout << l2 << " > " << l1 << " - " << (l2 > l1) << std::endl;
				std::cout << l3 << " <= " << l2 << " - " << (l3 <= l2) << std::endl;

				_getch();
				currentScreen = Screen::MainMenu;
				break;
		}
		
	}


	return 0;
}
