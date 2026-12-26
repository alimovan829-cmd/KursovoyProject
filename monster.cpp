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
        , m_level{ std::make_unique<Level>()}
        , m_specie{ std::make_unique<Dummy>() }
        , m_movebox{ m_specie->PutMoves() }
        , m_maxhp{ m_specie->PutHp(1) }
        , m_lefthp{ m_maxhp }
    {
        std::cout << "Вызов коструктора по умолчанию класса Monster" << std::endl;
    }

    Monster::Monster(std::unique_ptr<BaseSpecie> specie, int lvl)
        : m_id{ m_nextID++ }
        , m_specie{ std::move(specie) }
        , m_level{ std::make_unique<Level>(lvl) }
        , m_movebox{ m_specie->PutMoves() }
        , m_maxhp{ m_specie->PutHp(lvl) }
        , m_lefthp{ m_maxhp }

    {
        std::cout << "Вызов коструктора с параметрами класса Monster" << std::endl;
    }

    Monster::Monster(const Monster& other)
        : m_id{ m_nextID++ }
        , m_specie{ other.m_specie->Clone() }
        , m_level{ std::make_unique<Level>(other.m_level->GetLvl(), other.m_level->GetExp()) }
        , m_movebox {m_specie->PutMoves()}
        , m_maxhp{other.GetMaxHp()}
        , m_lefthp{ m_maxhp }

    {
    }
    
    Monster::~Monster() noexcept
    {
        std::cout << "Объект класса Monster (монстр) уничтожен" << std::endl;
    }


    void Monster::Struggle(std::shared_ptr<Monster> target, bool safe_mode = false) {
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
        if (this->GetLevel().GetLvl() >= 100) {
            throw LevelCapReached();
        }
        int value = enemy->GetMaxHp() * enemy->GetLevel().GetLvl();
        if (this->GetLevel().UpdateLvl(value)) {
            std::cout << std::format("{} поднялся до {} уровня!", m_specie->GetName(), this->GetLevel().GetLvl()) << std::endl;
            int a = this->GetSpecie().PutHp(this->GetLevel().GetLvl());
            if (this->GetLeftHp() >= this->GetMaxHp()) {
                this->SetLeftHp(a);
            }
            this->SetMaxHp(a);
        }
    }

    void Monster::UpdateExp(int value) {
        if (const auto* isdummy = dynamic_cast<const Dummy*>(&this->GetSpecie())) {
            throw SpecieCantLevelUp();
        }
        if (this->GetLevel().GetLvl() >= 100) {
            throw LevelCapReached();
        }
        if (this->GetLevel().UpdateLvl(value)) {
            std::cout << std::format("{} поднялся до {} уровня!", m_specie->GetName(), this->GetLevel().GetLvl()) << std::endl;
            int a = this->GetSpecie().PutHp(this->GetLevel().GetLvl());
            if (this->GetLeftHp() >= this->GetMaxHp()) {
                this->SetLeftHp(a);
            }
            this->SetMaxHp(a);
        }
    }

    bool Level::UpdateLvl(int value)
    {
        m_exp += value;
        if (std::pow(m_lvl + 1, 3) <= m_exp) {
            m_lvl = int(std::cbrt(m_exp));
            return true;
        }
        else return false;
    }
    
} // namespace game