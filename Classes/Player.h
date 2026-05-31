#pragma once

#include <iostream>
#include <string>
#include "../Rasiel/Rasiel.h"

namespace Classes {

    class Player : public Rasiel::Behavior
    {
    public:
        int hp = 100;

        void damage(int amount)
        {
            std::cout << "owner = " << owner << "\n";
            hp -= amount;

            std::cout << "[Player] HP = " << hp << "\n";

            if (owner)
                owner->notify("hp_changed");
        }

        void onChanged(const std::string& e) override {
            std::cout << "[Player] onChanged: " << e << "\n";
        }

        void onCreate(Rasiel::Instance& inst) override
        {
            std::cout << "[Player] created\n";
        }
    };

} // namespace Game