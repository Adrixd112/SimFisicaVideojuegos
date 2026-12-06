#pragma once
#include "Scene.h"
class Scene_4_muelles :public Scene
{
public:
    explicit Scene_4_muelles(std::string name) : Scene(std::move(name)) { sCamera = new Camera({ -50,20,0 }, { 1,0,0 }); }

    void init() override;
};

