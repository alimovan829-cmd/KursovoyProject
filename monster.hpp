#pragma once
#include <iostream>
#include <cstdint>
#include <string>
#include <string_view>
#include "move.hpp"
#include <vector>
#include <memory>
#include <format>


namespace game
{
    class Level;

    class BaseSpecie {
    protected:
        std::string m_name = "-";
        int m_base_hp = 1;
        BaseSpecie(std::string name, int base_hp)
            : m_name(std::move(name))
            , m_base_hp(base_hp) 
        {}
    public:
        virtual ~BaseSpecie() = default;
        virtual std::unique_ptr<BaseSpecie> Clone() const = 0;
        virtual std::unique_ptr<MoveBox<BaseMove>> PutMoves() const = 0;
        int PutHp(int lvl) const {
            return (m_base_hp * lvl / 100 + lvl + 10);
        }
        const std::string GetName() const {
            return m_name;
        }
    };

    class Dragon : public BaseSpecie {
    public:
        Dragon() 
            : BaseSpecie("Дракон", 300)
        {
        }
        std::unique_ptr<BaseSpecie> Clone() const override {
            return std::make_unique<Dragon>(*this);
        }
        std::unique_ptr<MoveBox<BaseMove>> PutMoves() const override {
            auto box = std::make_unique<MoveBox<BaseMove>>();
            box->Add(BaseMove::MakeMove(MoveTypes::FireBall));
            box->Add(BaseMove::MakeMove(MoveTypes::Dance));
            return box;
        }
    };
    class Mermaid : public BaseSpecie {
    public:
        Mermaid()
            : BaseSpecie("Русалка", 100)
        {
        }
        std::unique_ptr<BaseSpecie> Clone() const override {
            return std::make_unique<Mermaid>(*this);
        }
        std::unique_ptr<MoveBox<BaseMove>> PutMoves() const override {
            auto box = std::make_unique<MoveBox<BaseMove>>();
            box->Add(BaseMove::MakeMove(MoveTypes::Splash));
            box->Add(BaseMove::MakeMove(MoveTypes::WaterCannon));
            return box;
        }
    };
    class Gnome : public BaseSpecie {
    public:
        Gnome()
            : BaseSpecie("Гном", 200)
        {
        }
        std::unique_ptr<BaseSpecie> Clone() const override {
            return std::make_unique<Gnome>(*this);
        }
        std::unique_ptr<MoveBox<BaseMove>> PutMoves() const override {
            auto box = std::make_unique<MoveBox<BaseMove>>();
            box->Add(BaseMove::MakeMove(MoveTypes::Dig));
            return box;
        }
    };
    class Imp : public BaseSpecie {
    public:
        Imp()
            : BaseSpecie("Имп", 150)
        {
        }
        std::unique_ptr<BaseSpecie> Clone() const override {
            return std::make_unique<Imp>(*this);
        }
        std::unique_ptr<MoveBox<BaseMove>> PutMoves() const override {
            auto box = std::make_unique<MoveBox<BaseMove>>();
            box->Add(BaseMove::MakeMove(MoveTypes::Bite));
            box->Add(BaseMove::MakeMove(MoveTypes::Dance));
            return box;
        }
    };
    class Leshy : public BaseSpecie {
    public:
        Leshy()
            : BaseSpecie("Леший", 400)
        {
        }
        std::unique_ptr<BaseSpecie> Clone() const override {
            return std::make_unique<Leshy>(*this);
        }
        std::unique_ptr<MoveBox<BaseMove>> PutMoves() const override {
            auto box = std::make_unique<MoveBox<BaseMove>>();
            box->Add(BaseMove::MakeMove(MoveTypes::Dig));
            return box;
        }
    };
    class Dummy : public BaseSpecie {
    public:
        Dummy()
            : BaseSpecie("Груша", 100)
        {
        }
        std::unique_ptr<BaseSpecie> Clone() const override {
            return std::make_unique<Dummy>(*this);
        }
        std::unique_ptr<MoveBox<BaseMove>> PutMoves() const override {
            auto box = std::make_unique<MoveBox<BaseMove>>();
            return box;
        }
    };

    class Monster
    {
    private:
        int m_id;
        std::unique_ptr<BaseSpecie> m_specie;
        std::unique_ptr<Level> m_level;
        std::unique_ptr<MoveBox<BaseMove>> m_movebox;
        int m_maxhp;
        int m_lefthp;

        inline static int m_nextID = 0;

    public:
        Monster();
        Monster(std::unique_ptr<BaseSpecie> specie, int lvl);
        Monster(const Monster& other);
        Monster(Monster&& other) noexcept = default;

        Monster& operator=(const Monster&) = delete;
        Monster& operator=(Monster&&) = delete;

        ~Monster() noexcept;

        void Struggle(std::shared_ptr<Monster> target, bool safe_mode);


        // Unique ID
        [[nodiscard]] auto GetId() const
        {
            return m_id;
        }

        // Monster specie
        [[nodiscard]] const BaseSpecie& GetSpecie() const
        {
            return *m_specie;
        }

        // Monster lvl
        [[nodiscard]] Level& GetLevel() const
        {
            return *m_level;
        }

        [[nodiscard]] MoveBox<BaseMove>& GetMoveBox() const
        {
            return *m_movebox;
        }

        [[nodiscard]] auto GetMaxHp() const
        {
            return m_maxhp;
        }

        [[nodiscard]] auto GetLeftHp() const
        {
            return m_lefthp;
        }

        void SetId( int id)
        {
            m_id = id;
        }

        void SetSpecie(std::unique_ptr<BaseSpecie> specie)
        {
            m_specie = std::move(specie);
        }

        void SetLevel(std::unique_ptr<Level> level)
        {
            m_level = std::move(level);
        }

        void SetMaxHp(int maxhp)
        {
            m_maxhp = maxhp;
        }

        void SetLeftHp(int lefthp)
        {
            m_lefthp = lefthp;
        }

        void SetMoveBox(std::unique_ptr<MoveBox<BaseMove>> movebox) {
            m_movebox = std::move(movebox);
        }

        void UpdateExp( std::shared_ptr<Monster> enemy);
        void UpdateExp(int value);

        friend std::ostream& operator<<(std::ostream&out, const Monster& mon) {
            return out << mon.m_specie->GetName();
        }

    };

    class Level {
    private:
        int m_exp{ 1 };
        int m_lvl{ 1 };
    public:
        Level() = default;
        explicit Level(int lvl, int exp = 0) {
            m_exp = int(std::pow(lvl, 3)) + exp;
            m_lvl = int(std::cbrt(m_exp));
        }

        bool UpdateLvl(int value);

        Level& operator+=(Level other)
        {
            m_lvl += other.m_lvl;
            m_exp = int(std::pow(m_lvl, 3));
            return *this;
        }

        friend Level operator+(Level left, Level right)
        {
            left += right;
            return left;
        }

        friend Level operator*(Level level, int count)
        {
            level.m_lvl *= count;
            level.m_exp = int(std::pow(level.m_lvl, 3));
            return level;
        }

        friend Level operator*(int count, Level level)
        {
            return level * count;
        }

        auto operator<=>(const Level&) const = default;

        int GetLvl() {
            return m_lvl;
        }

        int GetExp() {
            return m_exp - int(std::pow(m_lvl,3));
        }

        friend std::ostream& operator<<(std::ostream& out, const Level& level) {
            return out << "(lvl " << level.m_lvl << ")";
        }
    };



    class LevelCapReached : public std::runtime_error {
    public:
        explicit LevelCapReached() : std::runtime_error{ "Достигнут уровень 100" } {}
    };

    class SpecieCantLevelUp : public std::runtime_error {
    public:
        explicit SpecieCantLevelUp() : std::runtime_error{ "Невозможно повысить уровень" } {}
    };

} // namespace game

template <typename T> concept Summable = requires(T a, T b) {
    { a + b } -> std::same_as<T>;
};
template <Summable T>
T Sum(T a, T b)
{
    return a + b;
}