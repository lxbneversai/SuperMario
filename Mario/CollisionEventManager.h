#pragma once
#include <cstdint>
#include <unordered_map>
#include <vector>

#include "Collision.h"



using CollisionType = uint32_t;

namespace Layers {
    const CollisionType None = 0;
    const CollisionType Solid = 1 << 0; 
    const CollisionType Player = 1 << 1; 
    const CollisionType Enemy = 1 << 2; 
    const CollisionType P_Atk = 1 << 3; 
    const CollisionType E_Atk = 1 << 4; 
    const CollisionType Trigger = 1 << 5; 
}

class CollisionEventManager
{
private:
    std::unordered_map<CollisionType, uint32_t> maskMatrix;
    static CollisionEventManager* __instance;

public:
    CollisionEventManager(); 

    // Define the interaction rules
    void Initialize(); 

    // Processes the collided events that passed the SweptAABB filter
    void Update(const std::vector<LPCOLLISIONEVENT>& CEvents);
       
    // Singleton Instance Accessor
    static CollisionEventManager* GetInstance(); 
};