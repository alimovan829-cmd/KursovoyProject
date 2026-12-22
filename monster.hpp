#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include "move.hpp"
#include <vector>
#include <memory>

namespace game
{
    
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
        virtual std::vector<std::shared_ptr<BaseMove>> PutMoves() const = 0;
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
        std::vector<std::shared_ptr<BaseMove>> PutMoves() const override {
            return { BaseMove::MakeMove(MoveTypes::FireBall), BaseMove::MakeMove(MoveTypes::Dance) };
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
        std::vector<std::shared_ptr<BaseMove>> PutMoves() const override {
            return { BaseMove::MakeMove(MoveTypes::Splash), BaseMove::MakeMove(MoveTypes::WaterCannon) };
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
        std::vector<std::shared_ptr<BaseMove>> PutMoves() const override {
            return { BaseMove::MakeMove(MoveTypes::Dig) };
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
        std::vector<std::shared_ptr<BaseMove>> PutMoves() const override {
            return { BaseMove::MakeMove(MoveTypes::Bite), BaseMove::MakeMove(MoveTypes::Dance) };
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
        std::vector<std::shared_ptr<BaseMove>> PutMoves() const override {
            return { BaseMove::MakeMove(MoveTypes::Dig) };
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
        std::vector<std::shared_ptr<BaseMove>> PutMoves() const override {
            return { };
        }
    };

    class Monster
    {
    private:
        int m_id;
        std::unique_ptr<BaseSpecie> m_specie;
        int m_lvl;
        int m_exp;
        std::vector<std::shared_ptr<BaseMove>> m_knownMoves;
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
        [[nodiscard]] auto GetLvl() const
        {
            return m_lvl;
        }

        // Monster exp
        [[nodiscard]] auto GetExp() const
        {
            return m_exp;
        }

        // Known moves
        [[nodiscard]] auto GetMoves() const
        {
            return m_knownMoves;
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

        void SetLvl(int lvl)
        {
            m_lvl = lvl;
        }

        void SetExp(int exp)
        {
            m_exp = exp;
        }

        void SetMaxHp(int maxhp)
        {
            m_maxhp = maxhp;
        }

        void SetLeftHp(int lefthp)
        {
            m_lefthp = lefthp;
        }

        void SetMoves(std::vector<std::shared_ptr<BaseMove>> moves) {
            m_knownMoves = moves;
        }

        void UpdateExp( std::shared_ptr<Monster> enemy);

        void UpdateLvl();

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