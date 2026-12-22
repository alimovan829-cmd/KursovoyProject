#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <memory>
#include "monster.hpp"


namespace game
{

    class Team
    {

    private:
        std::vector<std::shared_ptr<Monster>> m_list;
    public:
        Team(const std::vector<std::shared_ptr<Monster>> monsters);
        Team(const Team&) = default;
        ~Team() noexcept;

        Team() = delete;
        Team(Team&&) = delete;
        Team& operator=(const Team&) = delete;
        Team& operator=(Team&&) = delete;

        [[nodiscard]] auto GetList() const
        {
            return m_list;
        }


        void UpdateExp(int exp);
        void AddMonster(std::shared_ptr<Monster>& monster);
        void RemoveMonster(int index);
    };

    class NoSpaceLeft : public std::runtime_error {
    public:
        explicit NoSpaceLeft() : std::runtime_error{ "Слишком много монстров в отряде!" }
        {}
    };
    class AlreadyInTeam : public std::runtime_error {
    public:
        explicit AlreadyInTeam() : std::runtime_error{ "Монстр уже в отряде!" }
        {}
    };

} // namespace game