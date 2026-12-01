#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include "move.hpp"
#include <vector>
#include <memory>

namespace game
{
    
    enum class Species { dragon, mermaid, gnome, imp, leshy, missing };

    class Monster
    {
    private:
        int m_id;
        Species m_specie;
        int m_lvl;
        int m_exp;
        std::vector<std::shared_ptr<BaseMove>> m_knownMoves;
        int m_maxhp;
        int m_lefthp;

        inline static int m_nextID = 0;

    public:
        Monster();
        Monster(Species specie, int lvl);
        Monster(const Monster& other);
        Monster(Monster&& other) noexcept = default;

        Monster& operator=(const Monster&) = delete;
        Monster& operator=(Monster&&) = delete;

        ~Monster();

        static std::string SpeciesToString(Species species);
        static std::vector<std::shared_ptr<BaseMove>> PutMoves(Species species);
        static int PutHp(Species species, int lvl);

        // Unique ID
        [[nodiscard]] auto GetId() const
        {
            return m_id;
        }

        // Monster specie
        [[nodiscard]] auto GetSpecie() const
        {
            return m_specie;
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

        void SetSpecie(Species specie)
        {
            m_specie = specie;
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

        void UpdateExp(int exp);


    };

} // namespace game