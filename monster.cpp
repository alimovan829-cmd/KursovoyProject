#include "monster.hpp"
#include "move.hpp"
#include <iostream>
#include <memory>

namespace game
{

    Monster::Monster()
        : m_id{ ++m_nextID }
        , m_specie{ Species::missing }
        , m_lvl{ 1 }
        , m_exp{ 0 }
        , m_knownMoves{ PutMoves(Species::missing) }
        , m_maxhp{ PutHp(Species::missing, 1) }
        , m_lefthp{ m_maxhp }
    {
        std::cout << "Вызов коструктора по умолчанию класса Monster" << std::endl;
    }

    Monster::Monster(Species specie, int lvl)
        : m_id{ m_nextID++ }
        , m_specie{ specie }
        , m_lvl{ lvl }
        , m_exp{ 0 }
        , m_knownMoves {PutMoves(specie)}
        , m_maxhp{PutHp(specie, lvl)}
        , m_lefthp{ m_maxhp }

    {
        if (m_knownMoves.size() == 0) {
            m_knownMoves = PutMoves(Species::missing);
        }
        std::cout << "Вызов коструктора с параметрами класса Monster" << std::endl;
    }

    Monster::Monster(const Monster& other)
        : m_id{ m_nextID++ }
        , m_specie{ other.m_specie }
        , m_lvl{ other.m_lvl }
        , m_exp{ 0 }
        , m_knownMoves {PutMoves(m_specie)}
        , m_maxhp{other.GetMaxHp()}
        , m_lefthp{ m_maxhp }

    {
        if (m_knownMoves.size() == 0) {
            m_knownMoves = PutMoves(Species::missing);
        }
    }
    
    Monster::~Monster()
    {
        std::cout << "Объект класса Monster (монстр) уничтожен" << std::endl;
    }

    std::string Monster::SpeciesToString(Species species) {
        switch (species) {
        case Species::dragon:  return "Дракон";
        case Species::mermaid: return "Русалка";
        case Species::gnome:   return "Гном";
        case Species::imp:     return "Имп";
        case Species::leshy:   return "Леший";
        default:               return "Пропал";
        }
    }
 

    std::vector<std::shared_ptr<BaseMove>> Monster::PutMoves(Species species) {
        switch (species) {
        case Species::dragon:  return { BaseMove::MakeMove(MoveTypes::FireBall), BaseMove::MakeMove(MoveTypes::Dance) };
        case Species::mermaid: return { BaseMove::MakeMove(MoveTypes::Splash), BaseMove::MakeMove(MoveTypes::WaterCannon)};
        case Species::gnome:   return { BaseMove::MakeMove(MoveTypes::Dig) };
        case Species::imp:     return { BaseMove::MakeMove(MoveTypes::Bite), BaseMove::MakeMove(MoveTypes::Dance) };
        case Species::leshy:   return { BaseMove::MakeMove(MoveTypes::Dig) };
        case Species::missing: return { BaseMove::MakeMove(MoveTypes::Struggle) };
        default:               return {};
        }
    }

    int Monster::PutHp(Species species, int lvl) {
        int base = 0;
        switch (species) {
        case Species::dragon:  base = 300; break;
        case Species::mermaid: base = 100; break;
        case Species::gnome:   base = 200; break;
        case Species::imp:     base = 150; break;
        case Species::leshy:   base = 400; break;
        case Species::missing: base = 10; break;
        default:               base = 0; break;
        }
        return (base * lvl / 100 + lvl + 10);
    }

    void Monster::UpdateExp(int exp)
    {
        
    }
    
} // namespace game