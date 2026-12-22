#include "monster.hpp"
#include "move.hpp"
#include <format>
#include <iostream>
#include <memory>
#include <math.h>

namespace game
{

    Monster::Monster()
        : m_id{ ++m_nextID }
        , m_lvl{ 1 }
        , m_exp{ 1 }
        , m_specie{ std::make_unique<Dummy>() }
    {
        m_knownMoves = m_specie->PutMoves();
        m_maxhp = m_specie->PutHp(1);
        m_lefthp = m_maxhp;
        std::cout << "Вызов коструктора по умолчанию класса Monster" << std::endl;
    }

    Monster::Monster(std::unique_ptr<BaseSpecie> specie, int lvl)
        : m_id{ m_nextID++ }
        , m_specie{ std::move(specie) }
        , m_lvl{ lvl }
        , m_exp{ int(std::pow(lvl, 3)) }
        , m_knownMoves { m_specie->PutMoves() }
        , m_maxhp{ m_specie->PutHp(lvl) }
        , m_lefthp{ m_maxhp }

    {
        std::cout << "Вызов коструктора с параметрами класса Monster" << std::endl;
    }

    Monster::Monster(const Monster& other)
        : m_id{ m_nextID++ }
        , m_specie{ other.m_specie->Clone() }
        , m_lvl{ other.m_lvl }
        , m_exp{ 0 }
        , m_knownMoves {m_specie->PutMoves()}
        , m_maxhp{other.GetMaxHp()}
        , m_lefthp{ m_maxhp }

    {
    }
    
    Monster::~Monster() noexcept
    {
        std::cout << "Объект класса Monster (монстр) уничтожен" << std::endl;
    }


    void Monster::Struggle(std::shared_ptr<Monster> target, bool safe_mode) {
        std::cout << std::format("{} борется как может! Нанесено {} урона!", m_specie->GetName(), 10) << std::endl;
        int a = target->GetLeftHp() - 10;
        target->SetLeftHp(a > 0 ? a : 0);

        if (!safe_mode) {
            std::cout << std::format(" {} урона отдачи!", this->GetMaxHp() / 4);
            a = this->GetLeftHp() - this->GetMaxHp() / 4;
            this->SetLeftHp(a > 0 ? a : 0);
        }
        std::cout << std::endl;
    }

    

    void Monster::UpdateExp(std::shared_ptr<Monster> enemy)
    {
        if (const auto* isdummy = dynamic_cast<const Dummy*>(&this->GetSpecie()) ) {
            throw SpecieCantLevelUp();
        }
        if (this->GetLvl() >= 100) {
            throw LevelCapReached();
        }
        this->SetExp(this->GetExp() + enemy->GetMaxHp() * enemy->GetLvl());
        this->UpdateLvl();
    }

    void Monster::UpdateLvl()
    {
        if (std::pow(this->GetLvl()+1, 3) <= this->GetExp()) {
            this->SetLvl(std::cbrt(this->GetExp()));
            std::cout << std::format("{} поднялся до {} уровня!", m_specie->GetName(), this->GetLvl()) << std::endl;
            int a = this->GetSpecie().PutHp(this->GetLvl());
            if (this->GetLeftHp()>= this->GetMaxHp()) {
                this->SetLeftHp(a);
            }
            this->SetMaxHp(a);
        }
    }
    
} // namespace game