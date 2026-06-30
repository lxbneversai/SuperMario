#include "CollisionEventManager.h"

#include "GameObject.h"


CollisionEventManager* CollisionEventManager::__instance = nullptr;

CollisionEventManager::CollisionEventManager() {
    Initialize();
}

// Define the interaction rules
void CollisionEventManager::Initialize() {
    // We define which layers should even be checked against each other
    maskMatrix[Layers::Player] = Layers::Solid | Layers::Enemy | Layers::E_Atk | Layers::Trigger;
    maskMatrix[Layers::Enemy] = Layers::Solid | Layers::P_Atk;
    maskMatrix[Layers::P_Atk] = Layers::Enemy;
    maskMatrix[Layers::E_Atk] = Layers::Player;

    // Triggers generally don't initiate scans themselves, but Player scans them.
    maskMatrix[Layers::Trigger] = Layers::None;
}

// Processes the collided events that passed the SweptAABB filter
void CollisionEventManager::Update(const std::vector<LPCOLLISIONEVENT>& CEvents) {
    for (auto& ev : CEvents) {
        if (ev->isDeleted) continue;

        LPGAMEOBJECT src = ev->src_obj;
        LPGAMEOBJECT dest = ev->obj;

        if (!src || !dest) continue;

        // Grab the collision mask for the source object
        CollisionType srcLayer;
        CollisionType destLayer;

        src->GetLayer(srcLayer);

        uint32_t mask = maskMatrix[srcLayer];
        dest->GetLayer(destLayer);


        if (mask & destLayer) {

            // ─── DISPATCH CUSTOM COLLISION EVENTS HERE ──────────────────
            // You can either call a generic OnCollision function on your objects,
            // or handle specific layer combinations right here:

            if (srcLayer == Layers::Player && destLayer == Layers::Trigger) {
                // src->OnTriggerEnter(dest);
            }
            else if (srcLayer == Layers::Player && destLayer == Layers::E_Atk) {
                // src->TakeDamage(dest->GetDamage());
            }
            else if (srcLayer == Layers::P_Atk && destLayer == Layers::Enemy) {
                // dest->TakeDamage(src->GetDamage());
            }

            // Keep this standard fallback so objects physically block each other
            src->OnCollisionWith(ev);
        }
    }
}

// Singleton Instance Accessor
CollisionEventManager* CollisionEventManager::GetInstance() {
    if (__instance == nullptr) {
        __instance = new CollisionEventManager();
    }
    return __instance;
}