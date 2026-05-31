#include "Rasiel/Rasiel.h"
#include "Classes/Player.h"
#include <iostream>

using namespace Rasiel;

int main()
{
    Rasiel::App app;
    Rasiel::ClassRegistry::Register("Player", []()
    {
        return std::make_shared<Classes::Player>();
    });

    auto scene1 = Rasiel::Explorer::createObject("Folder", app.root, "Scene1");
    auto playerNode = Rasiel::Explorer::createObject("Player", scene1, "Player");

    auto found = Explorer::FindByPath(app, "Scene1/Player");

    auto player = found->getComponent<Classes::Player>();

    player->damage(20);

    Rasiel::debug(app.root);

    player->damage(20);

    return 0;
}