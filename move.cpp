#include "move.hpp"
#include "monster.hpp"
#include <conio.h>
#include <format>

namespace game
{
    BaseMove::BaseMove()
        : m_type{MoveTypes::FireBall }
        , m_maxUse{ 0 }
        , m_leftUse{ 0 }
    {
        std::cout << "Вызов коструктора по умолчанию абстрактного класса BaseMove" << std::endl;
    }

    BaseMove::BaseMove(MoveTypes type, int maxUse)
        : m_type{ type }
        , m_maxUse{ maxUse }
        , m_leftUse{ maxUse }
    {
        std::cout << "Вызов коструктора с параметрами абстрактного класса BaseMove" << std::endl;
    }

    BaseMove::~BaseMove() noexcept
    {
        std::cout << "Объект класса BaseMove уничтожен" << std::endl;
    }

    std::shared_ptr<BaseMove> BaseMove::MakeMove(MoveTypes move) {
        switch (move) {
        case MoveTypes::FireBall:  return std::make_shared<Attack>(move, 25, 20);
        case MoveTypes::Splash: return std::make_shared<Attack>(move, 35, 10);
        case MoveTypes::WaterCannon:   return std::make_shared<Attack>(move, 10, 50);
        case MoveTypes::Song:     return std::make_shared<Heal>(move, 5, 100);
        case MoveTypes::Dig:   return std::make_shared<Attack>(move, 35, 10);
        case MoveTypes::RockThrow:  return std::make_shared<Attack>(move, 25, 20);
        case MoveTypes::Dance: return std::make_shared<Heal>(move, 10, 50);
        case MoveTypes::Poison:   return std::make_shared<Attack>(move, 15, 30);
        case MoveTypes::Bite:     return std::make_shared<Attack>(move, 30, 15);
        case MoveTypes::Scratch:     return std::make_shared<Attack>(move, 35, 10);
        case MoveTypes::SadFace:     return std::make_shared<Heal>(move, 35, 10);
        default:               return std::make_shared<Attack>(move, 35, 0);
        }
    }


    std::string BaseMove::MovesToString(MoveTypes move) {
        switch (move) {
        case MoveTypes::FireBall:  return "Огненный шар";
        case MoveTypes::Splash: return "Плеск";
        case MoveTypes::WaterCannon:   return "Водяная пушка";
        case MoveTypes::Song:     return "Песня";
        case MoveTypes::Dig:   return "Копать";
        case MoveTypes::RockThrow:  return "Бросок камня";
        case MoveTypes::Dance: return "Танец";
        case MoveTypes::Poison:   return "Отравить";
        case MoveTypes::Bite:     return "Укус";
        case MoveTypes::Scratch:     return "Царапать";
        case MoveTypes::SadFace:     return "Грустный взгляд";
        default:               return "missing";
        }
    }

    std::string BaseMove::Describe() const {
        return "Объект BaseMove";
    }


    Attack::Attack(MoveTypes type, int maxUse, int damage)
        : BaseMove{ type, maxUse }
        , m_damage{ damage }
    { 
        std::cout << "Вызов коструктора c параметрами производного класса Attack" << std::endl;
    }

    Attack::~Attack() noexcept
    {
        std::cout << "Объект класса Attack уничтожен" << std::endl;
    }

    void Attack::Use(std::shared_ptr<Monster> mon, std::shared_ptr<Monster> enemy) {
        if (m_leftUse > 0) {
            m_leftUse--;
            std::cout << std::format("{} использовал атаку {}! Нанесено {} урона!", mon->GetSpecie().GetName(), BaseMove::MovesToString(m_type), m_damage) << std::endl;
        }
        int a = enemy->GetLeftHp() - this->GetDamage();
        enemy->SetLeftHp(a>0?a:0);
    }

    std::string Attack::Describe() const {
        return  "Объект Attack";
    }
    void Attack::Check() const {
        std::cout << std::format("Урон = {}", m_damage) << std::endl;
    }

    Heal::Heal(MoveTypes type, int maxUse, int heal)
        : BaseMove{ type, maxUse }
        , m_heal{ heal }
    {
        std::cout << "Вызов коструктора c параметрами производного класса Heal" << std::endl;
    }

    Heal::~Heal() noexcept
    {
        std::cout << "Объект класса Heal уничтожен" << std::endl;
    }

    void Heal::Use(std::shared_ptr<Monster> mon, std::shared_ptr<Monster> enemy) {
        int a = mon->GetLeftHp() + this->GetHeal();
        int b = mon->GetMaxHp();
        if (m_leftUse > 0) {
            m_leftUse--;
            std::cout << std::format("{} использовал лечащее действие {}! Восстановлено {} единиц здоровья!", mon->GetSpecie().GetName(), BaseMove::MovesToString(m_type), m_heal - (a < b ? 0 : a-b) )
                << std::endl;
        }
        mon->SetLeftHp(a<b?a:b);
    }

    std::string Heal::Describe() const {
        return "Объект Heal" ;
    }
    void Heal::Check() const {
        std::cout << std::format("Исцеление = {}", m_heal) << std::endl;
    }

    std::ostream& operator<<(std::ostream& out, const BaseMove& move) {
        return out << move.Describe();
    }

} // namespace game