#include "world_ambient_sprites.hh"
#include "utility/reverse_iterator.hh"

inline WorldAmbientSpriteController::SpriteOwner * WorldAmbientSpriteController::Data()
{
    return sprites.Data();
}

inline WorldAmbientSpriteController::SpriteOwner * WorldAmbientSpriteController::End()
{
    return sprites.End();
}

void WorldAmbientSpriteController::Draw(EntityDrawContext const & context)
{
    GameObject * world = entity->GetGameObject();
    WorldSpriteDrawBuffer * buffer = context.buffer;
    HardwareDmaQueue * queue = context.queue;
    SpriteOwner * first = Data();
    SpriteOwner * last = End();
    while (first != last) {
        if (first->Get())
            (*first)->Draw(world, buffer, queue);
        ++first;
    }
}

void WorldAmbientSpriteController::Update()
{
    SpriteOwner * first = Data();
    SpriteOwner * last = End();
    while (first != last) {
        if (first->Get())
            (*first)->Update();
        ++first;
    }
}

WorldAmbientSpriteController::~WorldAmbientSpriteController()
{
    typedef ReverseIterator<SpriteOwner *> Iterator;
    Iterator first(End());
    Iterator last(Data());
    while (first != last) {
        first->~SpriteOwner();
        ++first;
    }
}
