#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>
#include <iostream>


namespace game
{
    enum class MoveTypes { FireBall, Splash, WaterCannon, Song, Dig, RockThrow, Dance, Poison, Bite, Scratch, SadFace };
    
    class Monster;

    class BaseMove
    {

    protected:
        MoveTypes m_type = MoveTypes::FireBall;
        int m_maxUse = 0;
        int m_leftUse = 0;

    public:
        BaseMove();  //Конструктор по умолчанию
        BaseMove(MoveTypes type, int maxUse);   //Конструктор с параметрами
        BaseMove(const BaseMove& other) = default;    //Конструктор копирования
        BaseMove(BaseMove&& other) = default;     //Конструктор перемещения

        virtual ~BaseMove() noexcept;    //Виртуальный деструктор

        static std::string MovesToString(MoveTypes move);
        static std::shared_ptr<BaseMove> MakeMove(MoveTypes move);

        virtual std::string Describe() const = 0;
        virtual void Check() const = 0;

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

    class IUsable {
    public:
        virtual ~IUsable() = default;
        virtual void Use(std::shared_ptr<Monster> mon, std::shared_ptr<Monster> enemy) = 0;
    };

    class Attack : public BaseMove, public IUsable {
    private:
        int m_damage = 0;

    public:
        Attack(MoveTypes type, int maxUse, int damage);
        ~Attack() noexcept override;
        Attack(const Attack& other) = default;
        Attack(Attack&& other) = default;


        void Use(std::shared_ptr<Monster> mon, std::shared_ptr<Monster> enemy) override;

        [[nodiscard]] auto GetDamage() const
        {
            return m_damage;
        }

        std::string Describe() const override;
        void Check() const override;

    };

    class Heal final : public BaseMove, public IUsable {
    private:
        int m_heal = 0;

    public:
        Heal(MoveTypes type, int maxUse, int heal);
        ~Heal() noexcept override;
        Heal(const Heal& other) = default;
        Heal(Heal&& other) = default;

        void Use(std::shared_ptr<Monster> mon, std::shared_ptr<Monster> enemy) override final; 

        [[nodiscard]] auto GetHeal() const
        {
            return m_heal;
        }

        std::string Describe() const override;
        void Check() const override;

    };

    std::ostream& operator<<(std::ostream& out, const BaseMove& move);

    template <typename T>
    requires std::derived_from<T, BaseMove>
    class MoveBox {
    private:
        std::vector<std::shared_ptr<T>> m_knownMoves;
    public:
        explicit MoveBox()
        {}

        void Add(std::shared_ptr<T> move) {
            m_knownMoves.push_back(std::move(move));
        }

        void ReplenishUse()
        {
            for (const auto& move : m_knownMoves)
            {
                move->SetLeftUse(move->GetMaxUse());
            }
        }

        std::vector<std::shared_ptr<T>> ReleaseAll()
        {
            return std::exchange(m_knownMoves, {});
        }

        template <typename U>
        requires std::derived_from<U,T>
        void TakeAll(MoveBox<U>& other) {
            for (auto& move : other.ReleaseAll()) {
                m_knownMoves.push_back(std::move(move));
            }
        }

        [[nodiscard]] auto GetMoves() const
        {
            return m_knownMoves;
        }
        
    };

} // namespace game