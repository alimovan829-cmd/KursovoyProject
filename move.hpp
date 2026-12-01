#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>
#include <iostream>


namespace game
{
    enum class MoveTypes { FireBall, Splash, WaterCannon, Song, Dig, RockThrow, Dance, Poison, Bite, Scratch, SadFace, Struggle };
    
    class Monster;

    class BaseMove
    {

    protected:
        MoveTypes m_type = MoveTypes::Struggle;
        int m_maxUse = 0;
        int m_leftUse = 0;

    public:
        BaseMove();  //Конструктор по умолчанию
        BaseMove(MoveTypes type, int maxUse);   //Конструктор с параметрами
        BaseMove(const BaseMove& other) = default;    //Конструктор копирования
        BaseMove(BaseMove&& other) = default;     //Конструктор перемещения

        virtual ~BaseMove();    //Виртуальный деструктор

        virtual void Use(std::shared_ptr<Monster> mon, std::shared_ptr<Monster> enemy) = 0 {
            if (m_leftUse > 0) {
                m_leftUse--;
            }
        }

        static std::string MovesToString(MoveTypes move);
        static std::shared_ptr<BaseMove> MakeMove(MoveTypes move);

        [[nodiscard]] auto GetType() const
        {
            return m_type;
        }

        [[nodiscard]] auto GetMaxUse() const
        {
            return m_maxUse;
        }

        [[nodiscard]] auto GetLeftUse() const
        {
            return m_leftUse;
        }

        void SetType(MoveTypes type)
        {
            m_type = type;
        }

        void SetMaxUse(int maxUse)
        {
            m_maxUse = maxUse;
        }

        void SetLeftUse(int leftUse)
        {
            m_leftUse = leftUse;
        }

    };

    class Attack : public BaseMove {
    private:
        int m_damage = 0;

    public:
        Attack(MoveTypes type, int maxUse, int damage);
        ~Attack() override;
        Attack(const Attack& other) = default;
        Attack(Attack&& other) = default;


        void Use(std::shared_ptr<Monster> mon, std::shared_ptr<Monster> enemy) override;

        [[nodiscard]] auto GetDamage() const
        {
            return m_damage;
        }

    };

    class Heal final : public BaseMove {
    private:
        int m_heal = 0;

    public:
        Heal(MoveTypes type, int maxUse, int heal);
        ~Heal() override;
        Heal(const Heal& other) = default;
        Heal(Heal&& other) = default;

        void Use(std::shared_ptr<Monster> mon, std::shared_ptr<Monster> enemy) override final; 

        [[nodiscard]] auto GetHeal() const
        {
            return m_heal;
        }

    };

    

} // namespace game