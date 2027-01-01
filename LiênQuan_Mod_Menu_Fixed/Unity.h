#pragma once

#include "Vector3.hpp"
#include "Quaternion.hpp"

// Simple Unity class definitions for mod
class Camera {
public:
    static Camera* get_main();
    Vector3 WorldToScreenPoint(Vector3 position);
};

class ValueLinkerComponent {
public:
    int get_actorHp();
    int get_actorHpTotal();
};

class ActorLinker {
public:
    ValueLinkerComponent* ValueComponent();
    Vector3 get_position();
    Quaternion get_rotation();
    bool IsHostCamp();
    bool IsHostPlayer();
    bool get_bVisible();
};