
#include "world_prop_entities.hh"

#include "entity_ui.hh"
#include "animal_actor.hh"
#include "event_state.hh"
#include <stdlib.h>

#include <new>
#include FOMT_TEXT_INCLUDE(world_prop_entities.cc)
extern "C" EntityEventSparklePosition const gEntityEventSparklePositions[] ALIGN(2) = {
    { 232, 104 }, { 168, 168 }, { 288, 128 }, { 304, 160 }, { 152, 96 },
};

// Three byte-sized Y coordinates; alignment before the following word
// array supplies the remaining three zero bytes in the original ROM.
extern "C" u8 const gEntityEventScrollingHeights[] ALIGN(2) = {
    160, 180, 200,
};

extern "C" u32 const gEntityEventScrollingSpeeds[] = {
    0x00001999, 0x00003333, 0x00004CCC,
};

extern "C" EntityEventScrollingSpriteType const gEntityEventScrollingSpriteTypes[] = {
    { 0, 3, 168, 0, 0 },
    { 1, 4, 200, 0, 0 },
    { 2, 5, 240, 0, 0 },
};

CoopEggEntity::CoopEggEntity(GameObjectBase * world, Location const & location)
    : AEntity(world, location)
{
}

asm_unified(
    ".text\n"
    ".include \"asm/macro.inc\"\n"
);

Box CoopEggEntity::GetBox() const
{
    return Box(0, 1, 0, 1, x_q16 >> 16, y_q16 >> 16);
}

EntityVisualController * CoopEggEntity::CreateVisualController()
{
    return new CoopEggVisualController(this);
}

CoopEggVisualController::CoopEggVisualController(CoopEggEntity * entity)
    : EntityVisualController(entity),
      sprite(entity->GetGameObject()->vfunc_64(), 125, entity->GetGameObject(), 2, 10)
{
}


void CoopEggVisualController::Update()
{
}


asm_unified(
    "    thumb_func_start Draw__23CoopEggVisualControllerRC17EntityDrawContext\n"
    "Draw__23CoopEggVisualControllerRC17EntityDrawContext:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, r8\n"
    "    push\t{r7}\n"
    "    sub\tsp, #28\n"
    "    adds\tr4, r0, #0\n"
    "    ldr\tr3, [r4, #0]\n"
    "    movs\tr0, #10\n"
    "    ldrsh\tr2, [r3, r0]\n"
    "    movs\tr5, #12\n"
    "    ldrsh\tr0, [r1, r5]\n"
    "    subs\tr2, r2, r0\n"
    "    mov\tr8, r2\n"
    "    movs\tr0, #14\n"
    "    ldrsh\tr2, [r3, r0]\n"
    "    movs\tr3, #14\n"
    "    ldrsh\tr0, [r1, r3]\n"
    "    subs\tr0, r2, r0\n"
    "    mov\tip, r0\n"
    "    ldr\tr0, [r1, #0]\n"
    "    ldr\tr3, [r1, #8]\n"
    "    str\tr0, [sp, #20]\n"
    "    str\tr3, [sp, #24]\n"
    "    movs\tr0, #128\t@ 0x80\n"
    "    lsls\tr0, r0, #8\n"
    "    subs\tr7, r0, r2\n"
    "    adds\tr5, r4, #0\n"
    "    adds\tr5, #8\n"
    "    adds\tr6, r4, #0\n"
    "    adds\tr6, #48\t@ 0x30\n"
    "    ldr\tr2, [r4, #8]\n"
    "    ldr\tr1, [r4, #16]\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    cmp\tr0, #0\n"
    "    bge .Lus_08037DE0\n"
    "    ldrh\tr0, [r5, #12]\n"
    "    adds\tr1, r4, #0\n"
    "    adds\tr1, #24\n"
    "    str\tr7, [sp, #0]\n"
    "    str\tr6, [sp, #4]\n"
    "    str\tr2, [sp, #8]\n"
    "    str\tr0, [sp, #12]\n"
    "    str\tr1, [sp, #16]\n"
    "    adds\tr0, r3, #0\n"
    "    mov\tr1, r8\n"
    "    mov\tr2, ip\n"
    "    movs\tr3, #170\t@ 0xaa\n"
    "    ldr r4, .Lus_08037DDC\n"
    "    bl _call_via_r4\n"
    "    b .Lus_08037DE2\n"
    "    .align 2, 0\n"
    ".Lus_08037DDC: .word SubmitWorldSpriteRecords\n"
    ".Lus_08037DE0:\n"
    "    movs\tr0, #0\n"
    ".Lus_08037DE2:\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08037E0C\n"
    "    adds\tr4, r5, #0\n"
    "    adds\tr4, #72\t@ 0x48\n"
    "    ldrb\tr0, [r4, #0]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08037E0C\n"
    "    ldr\tr1, [sp, #20]\n"
    "    adds\tr2, r6, #0\n"
    "    adds\tr2, #8\n"
    "    adds\tr0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds\tr1, r6, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r5, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs\tr0, #0\n"
    "    strb\tr0, [r4, #0]\n"
    ".Lus_08037E0C:\n"
    "    add\tsp, #28\n"
    "    pop\t{r3}\n"
    "    mov\tr8, r3\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r0}\n"
    "    bx\tr0\n"
);


ShippingBasketEntity::ShippingBasketEntity(GameObject * world, MoreItems * contents)
    : AEntity(world, contents->GetLocation()), contents(contents)
{
}

ShippingBasketEntity::~ShippingBasketEntity()
{
    contents->SetLocation(GetLocation());
}

EntityVisualController * ShippingBasketEntity::CreateVisualController()
{
    return new ShippingBasketVisualController(this);
}


#include "item.hh"
void ShippingBasketEntity::AppendItem(Product const & product)
{
    contents->PushBack(product.id);
    ShippingBasketVisualController * visual =
        static_cast<ShippingBasketVisualController *>(unk_10.Get());
    if (visual != 0)
        visual->StartItemBounce();
}

Box ShippingBasketEntity::GetBox() const
{
    return Box(-7, -4, 7, 5, x_q16 >> 16, y_q16 >> 16);
}

ShippingBasketVisualController::ShippingBasketVisualController(ShippingBasketEntity * entity)
    : EntityVisualController(entity),
      sprite(entity->GetGameObject()->vfunc_64(), 53, entity->GetGameObject(), 2, 8),
      bounce_countdown(0)
{
}


void ShippingBasketVisualController::Update()
{
    if (bounce_countdown != 0)
        --bounce_countdown;
}

void ShippingBasketVisualController::StartItemBounce()
{
    bounce_countdown = 10;
}


void ShippingBasketVisualController::Draw(EntityDrawContext const & context)
{
    i32 x = (entity->GetQ16X() >> 16) - context.camera_x;
    i32 pixel_y = entity->GetQ16Y() >> 16;
    i32 y = pixel_y - context.camera_y;
    GameSceneSpriteDrawContext sprites(context.queue, context.buffer);
    if (bounce_countdown != 0)
        y -= 2;
    u32 sort_key = 0x8000 - pixel_y;
    sprite.Draw(sprites, x, y, 0xAA, sort_key);
}


DogBallEntity::DogBallEntity(GameObject * world, Location * saved_location)
    : AEntity(world, *saved_location), saved_location(saved_location), height_q16(0),
      in_flight(false), carried(false), animation(49)
{
    DogActor * dog = static_cast<DogActor *>(world->GetEntity(ENTITY_FARM_DOG));
    if (dog != 0 && dog->GetMap() == GetMap() && IsDogActorCarryingBall(dog))
        SetCarriedPosition(dog->GetQ16X(), dog->GetQ16Y(), dog->GetAnim(), dog->GetFacing());
}


DogBallEntity::~DogBallEntity()
{
    *saved_location = GetLocation();
}


void DogBallEntity::Throw(u32 direction)
{
    throw_direction = direction;
    height_q16 = 0xA8 << 13;
    vertical_velocity_q16 = 0xC0 << 10;
    in_flight = true;
}

bool DogBallEntity::IsInFlight() const
{
    return in_flight;
}

asm_unified(
    "    .align 2, 0\n"
    "    thumb_func_start UpdateFlight__13DogBallEntity\n"
    "UpdateFlight__13DogBallEntity:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, r8\n"
    "    push\t{r7}\n"
    "    sub\tsp, #68\t@ 0x44\n"
    "    adds\tr6, r0, #0\n"
    "    adds\tr4, r6, #0\n"
    "    adds\tr4, #37\t@ 0x25\n"
    "    ldrb\tr0, [r4, #0]\n"
    "    cmp\tr0, #0\n"
    "    bne .Lus_08038126\n"
    "    b .Lus_080382F4\n"
    ".Lus_08038126:\n"
    "    ldr\tr7, [r6, #0]\n"
    "    ldrh\tr2, [r6, #4]\n"
    "    ldr\tr1, [r7, #0]\n"
    "    mov\tr0, sp\n"
    "    ldr\tr3, [r1, #52]\t@ 0x34\n"
    "    adds\tr1, r7, #0\n"
    "    bl _call_via_r3\n"
    "    mov\tr8, sp\n"
    "    ldr\tr1, [r6, #32]\n"
    "    ldr r0, .Lus_080381A0\n"
    "    adds\tr1, r1, r0\n"
    "    str\tr1, [r6, #32]\n"
    "    ldr\tr0, [r6, #28]\n"
    "    adds\tr0, r0, r1\n"
    "    str\tr0, [r6, #28]\n"
    "    cmp\tr0, #0\n"
    "    bgt .Lus_0803814C\n"
    "    b .Lus_0803825C\n"
    ".Lus_0803814C:\n"
    "    ldr\tr1, [r6, #20]\n"
    "    add\tr0, sp, #52\t@ 0x34\n"
    "    ldr\tr2, [r1, #12]\n"
    "    adds\tr1, r6, #0\n"
    "    bl _call_via_r2\n"
    "    ldr\tr1, [sp, #52]\t@ 0x34\n"
    "    ldr\tr2, [sp, #56]\t@ 0x38\n"
    "    str\tr1, [sp, #60]\t@ 0x3c\n"
    "    str\tr2, [sp, #64]\t@ 0x40\n"
    "    add\tr5, sp, #12\n"
    "    movs\tr2, #32\n"
    "    mov\tr8, r2\n"
    "    movs\tr1, #33\t@ 0x21\n"
    "    str\tr1, [sp, #12]\n"
    "    movs\tr0, #33\t@ 0x21\n"
    "    negs\tr0, r0\n"
    "    str\tr0, [r5, #4]\n"
    "    str\tr0, [r5, #8]\n"
    "    str\tr1, [r5, #12]\n"
    "    add\tr1, sp, #28\n"
    "    mov\tr0, sp\n"
    "    ldmia\tr0!, {r2, r3, r4}\n"
    "    stmia\tr1!, {r2, r3, r4}\n"
    "    ldr\tr3, [sp, #60]\t@ 0x3c\n"
    "    ldr\tr4, [sp, #64]\t@ 0x40\n"
    "    str\tr3, [sp, #40]\t@ 0x28\n"
    "    str\tr4, [sp, #44]\t@ 0x2c\n"
    "    mov\tr4, r8\n"
    "    str\tr4, [r5, #36]\t@ 0x24\n"
    "    ldr\tr4, [r6, #8]\n"
    "    ldr\tr7, [r6, #12]\n"
    "    adds\tr0, r6, #0\n"
    "    adds\tr0, #36\t@ 0x24\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    cmp\tr0, #1\n"
    "    beq .Lus_080381AE\n"
    "    cmp\tr0, #1\n"
    "    bgt .Lus_080381A4\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_080381D4\n"
    "    b .Lus_08038250\n"
    ".Lus_080381A0: .word 0xFFFFB85D\n"
    ".Lus_080381A4:\n"
    "    cmp\tr0, #2\n"
    "    beq .Lus_08038230\n"
    "    cmp\tr0, #3\n"
    "    beq .Lus_08038204\n"
    "    b .Lus_08038250\n"
    ".Lus_080381AE:\n"
    "    ldr\tr1, [sp, #16]\n"
    "    ldr\tr0, [sp, #48]\t@ 0x30\n"
    "    cmn\tr1, r0\n"
    "    bge .Lus_080381C0\n"
    "    adds\tr0, r5, #0\n"
    "    bl RefreshUp__21TerrainMovementBounds\n"
    "    ldr\tr0, [sp, #16]\n"
    "    b .Lus_080381C2\n"
    ".Lus_080381C0:\n"
    "    adds\tr0, r1, #0\n"
    ".Lus_080381C2:\n"
    "    lsls\tr1, r0, #16\n"
    "    ldr r0, .Lus_080381D0\n"
    "    cmp\tr1, r0\n"
    "    bgt .Lus_080381F0\n"
    "    ldr r5, .Lus_080381D0\n"
    "    adds\tr7, r7, r5\n"
    "    b .Lus_08038250\n"
    ".Lus_080381D0: .word 0xFFFE38E4\n"
    ".Lus_080381D4:\n"
    "    ldr\tr1, [sp, #12]\n"
    "    ldr\tr0, [sp, #48]\t@ 0x30\n"
    "    cmp\tr1, r0\n"
    "    ble .Lus_080381E6\n"
    "    adds\tr0, r5, #0\n"
    "    bl RefreshDown__21TerrainMovementBounds\n"
    "    ldr\tr0, [sp, #12]\n"
    "    b .Lus_080381E8\n"
    ".Lus_080381E6:\n"
    "    adds\tr0, r1, #0\n"
    ".Lus_080381E8:\n"
    "    lsls\tr1, r0, #16\n"
    "    ldr r0, .Lus_080381F4\n"
    "    cmp\tr1, r0\n"
    "    bgt .Lus_080381F8\n"
    ".Lus_080381F0:\n"
    "    adds\tr7, r7, r1\n"
    "    b .Lus_08038250\n"
    ".Lus_080381F4: .word 0x0001C71B\n"
    ".Lus_080381F8:\n"
    "    ldr r0, .Lus_08038200\n"
    "    adds\tr7, r7, r0\n"
    "    b .Lus_08038250\n"
    "    .align 2, 0\n"
    ".Lus_08038200: .word 0x0001C71C\n"
    ".Lus_08038204:\n"
    "    ldr\tr1, [sp, #24]\n"
    "    ldr\tr0, [sp, #48]\t@ 0x30\n"
    "    cmp\tr1, r0\n"
    "    ble .Lus_08038216\n"
    "    adds\tr0, r5, #0\n"
    "    bl RefreshRight__21TerrainMovementBounds\n"
    "    ldr\tr0, [sp, #24]\n"
    "    b .Lus_08038218\n"
    ".Lus_08038216:\n"
    "    adds\tr0, r1, #0\n"
    ".Lus_08038218:\n"
    "    lsls\tr1, r0, #16\n"
    "    ldr r0, .Lus_08038228\n"
    "    cmp\tr1, r0\n"
    "    ble .Lus_08038222\n"
    "    ldr r1, .Lus_0803822C\n"
    ".Lus_08038222:\n"
    "    adds\tr4, r4, r1\n"
    "    b .Lus_08038250\n"
    "    .align 2, 0\n"
    ".Lus_08038228: .word 0x0001C71B\n"
    ".Lus_0803822C: .word 0x0001C71C\n"
    ".Lus_08038230:\n"
    "    ldr\tr1, [sp, #20]\n"
    "    ldr\tr0, [sp, #48]\t@ 0x30\n"
    "    cmn\tr1, r0\n"
    "    bge .Lus_08038242\n"
    "    adds\tr0, r5, #0\n"
    "    bl RefreshLeft__21TerrainMovementBounds\n"
    "    ldr\tr0, [sp, #20]\n"
    "    b .Lus_08038244\n"
    ".Lus_08038242:\n"
    "    adds\tr0, r1, #0\n"
    ".Lus_08038244:\n"
    "    lsls\tr1, r0, #16\n"
    "    ldr r0, .Lus_08038258\n"
    "    cmp\tr1, r0\n"
    "    bgt .Lus_08038222\n"
    "    ldr r2, .Lus_08038258\n"
    "    adds\tr4, r4, r2\n"
    ".Lus_08038250:\n"
    "    str\tr4, [r6, #8]\n"
    "    str\tr7, [r6, #12]\n"
    "    b .Lus_080382F4\n"
    "    .align 2, 0\n"
    ".Lus_08038258: .word 0xFFFE38E4\n"
    ".Lus_0803825C:\n"
    "    movs\tr0, #0\n"
    "    str\tr0, [r6, #28]\n"
    "    strb\tr0, [r4, #0]\n"
    "    add\tr4, sp, #12\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr1, r6, #0\n"
    "    bl GetLocation__C7AEntity\n"
    "    ldr\tr0, [r6, #24]\n"
    "    adds\tr1, r4, #0\n"
    "    movs\tr2, #6\n"
    "    bl memcpy\n"
    "    ldr\tr0, [r6, #8]\n"
    "    ldr\tr1, [r6, #12]\n"
    "    asrs\tr0, r0, #19\n"
    "    mov\tip, r0\n"
    "    asrs\tr3, r1, #19\n"
    "    ldr\tr1, [sp, #0]\n"
    "    mov\tr5, r8\n"
    "    ldrh\tr0, [r5, #8]\n"
    "    cmp\tr1, #0\n"
    "    beq .Lus_080382A8\n"
    "    cmp\tip, r0\n"
    "    bhi .Lus_080382A8\n"
    "    ldrh\tr2, [r5, #10]\n"
    "    cmp\tr3, r2\n"
    "    bhi .Lus_080382A8\n"
    "    ldr\tr2, [sp, #4]\n"
    "    muls\tr0, r3\n"
    "    add\tr0, ip\n"
    "    cmp\tr2, #0\n"
    "    beq .Lus_080382A2\n"
    "    adds\tr0, r2, r0\n"
    "    ldrb\tr0, [r0, #0]\n"
    ".Lus_080382A2:\n"
    "    lsls\tr0, r0, #2\n"
    "    adds\tr0, r1, r0\n"
    "    b .Lus_080382AA\n"
    ".Lus_080382A8:\n"
    "    movs\tr0, #0\n"
    ".Lus_080382AA:\n"
    "    cmp\tr0, #0\n"
    "    bne .Lus_080382C2\n"
    "    ldr\tr0, [r7, #0]\n"
    "    movs\tr3, #158\t@ 0x9e\n"
    "    lsls\tr3, r3, #1\n"
    "    adds\tr0, r0, r3\n"
    "    ldr\tr2, [r0, #0]\n"
    "    adds\tr0, r7, #0\n"
    "    movs\tr1, #1\n"
    "    bl _call_via_r2\n"
    "    b .Lus_080382F4\n"
    ".Lus_080382C2:\n"
    "    ldr\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #30\n"
    "    cmp\tr0, #0\n"
    "    bge .Lus_080382DE\n"
    "    ldr\tr0, [r7, #0]\n"
    "    movs\tr4, #158\t@ 0x9e\n"
    "    lsls\tr4, r4, #1\n"
    "    adds\tr0, r0, r4\n"
    "    ldr\tr2, [r0, #0]\n"
    "    adds\tr0, r7, #0\n"
    "    movs\tr1, #0\n"
    "    bl _call_via_r2\n"
    "    b .Lus_080382F4\n"
    ".Lus_080382DE:\n"
    "    ldr\tr0, [r6, #0]\n"
    "    ldr\tr1, [r0, #0]\n"
    "    ldr\tr2, [r1, #64]\t@ 0x40\n"
    "    movs\tr1, #43\t@ 0x2b\n"
    "    bl _call_via_r2\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_080382F4\n"
    "    adds\tr1, r4, #0\n"
    "    bl NotifyDogActorBallLanded\n"
    ".Lus_080382F4:\n"
    "    add\tsp, #68\t@ 0x44\n"
    "    pop\t{r3}\n"
    "    mov\tr8, r3\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r0}\n"
    "    bx\tr0\n"
);

void DogBallEntity::Update(EntityUpdateContext const & context)
{
    if (unk_10.Get())
        unk_10->Update();
    UpdateFlight();
}

void DogBallEntity::UpdateWhileSuspended(EntityUpdateContext const & context)
{
    AEntity::UpdateWhileSuspended(context);
    UpdateFlight();
}

EntityVisualController * DogBallEntity::CreateVisualController()
{
    return new DogBallVisualController(this);
}


Box DogBallEntity::GetBox() const
{
    return Box(-4, -4, 4, 4, x_q16 >> 16, y_q16 >> 16);
}

i32 DogBallEntity::GetHeight() const
{
    return height_q16 >> 16;
}

void DogBallEntity::SetCarriedPosition(i32 x_q16, i32 y_q16, u32 dog_animation, u32 direction)
{
    carried = true;
    this->x_q16 = x_q16;
    this->y_q16 = y_q16;
    UpdateCarriedAnimation(dog_animation, direction);
}

asm_unified(
    "    .align 2, 0\n"
    "    thumb_func_start UpdateCarriedAnimation__13DogBallEntityUiUi\n"
    "UpdateCarriedAnimation__13DogBallEntityUiUi:\n"
    "    push\t{r4, r5, r6, lr}\n"
    "    adds\tr5, r0, #0\n"
    "    movs\tr3, #21\n"
    "    ldr r4, .Lus_080383B4\n"
    "    adds\tr0, r1, r4\n"
    "    cmp\tr0, #61\t@ 0x3d\n"
    "    bls .Lus_080383A8\n"
    "    b .Lus_080384CA\n"
    ".Lus_080383A8:\n"
    "    lsls\tr0, r0, #2\n"
    "    ldr r1, .Lus_080383B8\n"
    "    adds\tr0, r0, r1\n"
    "    ldr\tr0, [r0, #0]\n"
    "    mov\tpc, r0\n"
    "    .align 2, 0\n"
    ".Lus_080383B4: .word 0xFFFFFCC8\n"
    ".Lus_080383B8: .word .Lus_080383BC\n"
    ".Lus_080383BC: .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384B4\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384B8\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384BC\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384C0\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384C4\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384CA\n"
    "    .word .Lus_080384C8\n"
    ".Lus_080384B4:\n"
    "    movs r3, #0x19\n"
    "    b .Lus_080384CA\n"
    ".Lus_080384B8:\n"
    "    movs r3, #0x1d\n"
    "    b .Lus_080384CA\n"
    ".Lus_080384BC:\n"
    "    movs r3, #0x21\n"
    "    b .Lus_080384CA\n"
    ".Lus_080384C0:\n"
    "    movs r3, #0x25\n"
    "    b .Lus_080384CA\n"
    ".Lus_080384C4:\n"
    "    movs r3, #0x29\n"
    "    b .Lus_080384CA\n"
    ".Lus_080384C8:\n"
    "    movs r3, #0x2d\n"
    ".Lus_080384CA:\n"
    "    adds\tr1, r3, r2\n"
    "    adds\tr6, r1, #0\n"
    "    ldrh\tr0, [r5, #40]\t@ 0x28\n"
    "    cmp\tr1, r0\n"
    "    beq .Lus_080384F6\n"
    "    ldr\tr4, [r5, #16]\n"
    "    cmp\tr4, #0\n"
    "    beq .Lus_080384F4\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr0, #48\t@ 0x30\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    adds\tr0, r4, #0\n"
    "    adds\tr0, #68\t@ 0x44\n"
    "    movs\tr2, #0\n"
    "    movs\tr1, #1\n"
    "    strb\tr1, [r0, #0]\n"
    "    adds\tr0, #2\n"
    "    strb\tr2, [r0, #0]\n"
    "    adds\tr0, #1\n"
    "    strb\tr1, [r0, #0]\n"
    ".Lus_080384F4:\n"
    "    strh\tr6, [r5, #40]\t@ 0x28\n"
    ".Lus_080384F6:\n"
    "    pop\t{r4, r5, r6}\n"
    "    pop\t{r0}\n"
    "    bx\tr0\n"
);

void DogBallEntity::StopBeingCarried()
{
    if (animation != 49)
    {
        DogBallVisualController * visual =
            static_cast<DogBallVisualController *>(unk_10.Get());
        if (visual != 0)
            visual->sprite.SetAnimation(49);
        animation = 49;
    }
    carried = false;
}

DogBallVisualController::DogBallVisualController(DogBallEntity * entity)
    : EntityVisualController(entity),
      sprite(entity->GetGameObject()->vfunc_64(), entity->animation,
          entity->GetGameObject(), 2, 7, false)
{
}


void DogBallVisualController::Update()
{
    sprite.UpdateAnimation();
}

asm_unified(
    "    .align 2, 0\n"
    "    thumb_func_start Draw__23DogBallVisualControllerRC17EntityDrawContext\n"
    "Draw__23DogBallVisualControllerRC17EntityDrawContext:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, sl\n"
    "    mov\tr6, r9\n"
    "    mov\tr5, r8\n"
    "    push\t{r5, r6, r7}\n"
    "    sub\tsp, #80\t@ 0x50\n"
    "    adds\tr5, r0, #0\n"
    "    mov\tsl, r1\n"
    "    ldr\tr0, [r5, #0]\n"
    "    mov\tr9, r0\n"
    "    movs\tr1, #10\n"
    "    ldrsh\tr6, [r0, r1]\n"
    "    mov\tr2, sl\n"
    "    movs\tr3, #12\n"
    "    ldrsh\tr0, [r2, r3]\n"
    "    subs\tr0, r6, r0\n"
    "    str\tr0, [sp, #60]\t@ 0x3c\n"
    "    mov\tr0, r9\n"
    "    movs\tr1, #14\n"
    "    ldrsh\tr4, [r0, r1]\n"
    "    movs\tr3, #14\n"
    "    ldrsh\tr0, [r2, r3]\n"
    "    subs\tr0, r4, r0\n"
    "    str\tr0, [sp, #64]\t@ 0x40\n"
    "    mov\tr0, r9\n"
    "    adds\tr0, #38\t@ 0x26\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    str\tr0, [sp, #68]\t@ 0x44\n"
    "    movs\tr0, #128\t@ 0x80\n"
    "    lsls\tr0, r0, #8\n"
    "    subs\tr0, r0, r4\n"
    "    mov\tr8, r0\n"
    "    ldr\tr0, [sp, #68]\t@ 0x44\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_080385FC\n"
    "    movs\tr1, #1\n"
    "    negs\tr1, r1\n"
    "    add\tr8, r1\n"
    ".Lus_080385FC:\n"
    "    add\tr0, sp, #52\t@ 0x34\n"
    "    mov\tr2, sl\n"
    "    ldr\tr1, [r2, #0]\n"
    "    ldr\tr2, [r2, #8]\n"
    "    str\tr1, [sp, #52]\t@ 0x34\n"
    "    str\tr2, [r0, #4]\n"
    "    ldr\tr3, [sp, #64]\t@ 0x40\n"
    "    str\tr3, [sp, #72]\t@ 0x48\n"
    "    movs\tr7, #2\n"
    "    ldr\tr0, [sp, #68]\t@ 0x44\n"
    "    cmp\tr0, #0\n"
    "    bne .Lus_08038646\n"
    "    mov\tr0, r9\n"
    "    bl GetHeight__C13DogBallEntity\n"
    "    ldr\tr1, [sp, #64]\t@ 0x40\n"
    "    subs\tr1, r1, r0\n"
    "    str\tr1, [sp, #72]\t@ 0x48\n"
    "    cmp\tr0, #15\n"
    "    ble .Lus_08038646\n"
    "    mov\tr2, r9\n"
    "    ldrh\tr0, [r2, #4]\n"
    "    cmp\tr0, #8\n"
    "    bgt .Lus_08038644\n"
    "    cmp\tr0, #2\n"
    "    bne .Lus_08038646\n"
    "    ldr r3, .Lus_080386AC\n"
    "    adds\tr1, r6, r3\n"
    "    ldr r0, .Lus_080386B0\n"
    "    cmp\tr1, r0\n"
    "    bhi .Lus_08038646\n"
    "    cmp\tr4, #175\t@ 0xaf\n"
    "    ble .Lus_08038646\n"
    "    subs\tr0, #96\t@ 0x60\n"
    "    cmp\tr4, r0\n"
    "    bgt .Lus_08038646\n"
    ".Lus_08038644:\n"
    "    movs\tr7, #1\n"
    ".Lus_08038646:\n"
    "    adds\tr6, r5, #0\n"
    "    adds\tr6, #8\n"
    "    mov\tr0, sp\n"
    "    adds\tr0, #52\t@ 0x34\n"
    "    str\tr0, [sp, #76]\t@ 0x4c\n"
    "    adds\tr0, r7, #0\n"
    "    lsls\tr4, r0, #2\n"
    "    orrs\tr4, r0\n"
    "    lsls\tr1, r0, #4\n"
    "    orrs\tr4, r1\n"
    "    lsls\tr0, r0, #6\n"
    "    orrs\tr4, r0\n"
    "    ldr\tr1, [r5, #48]\t@ 0x30\n"
    "    ldr\tr3, [r1, #0]\n"
    "    ldrh\tr2, [r5, #60]\t@ 0x3c\n"
    "    lsls\tr2, r2, #2\n"
    "    ldr\tr0, [r5, #52]\t@ 0x34\n"
    "    adds\tr0, r0, r2\n"
    "    ldrh\tr2, [r0, #0]\n"
    "    add\tr0, sp, #20\n"
    "    ldr\tr3, [r3, #16]\n"
    "    bl _call_via_r3\n"
    "    add\tr7, sp, #20\n"
    "    ldr\tr1, [sp, #76]\t@ 0x4c\n"
    "    ldr\tr3, [r1, #4]\n"
    "    ldr\tr2, [r5, #8]\n"
    "    ldr\tr1, [r5, #16]\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    cmp\tr0, #0\n"
    "    bge .Lus_080386B8\n"
    "    ldrh\tr0, [r6, #12]\n"
    "    adds\tr1, r5, #0\n"
    "    adds\tr1, #24\n"
    "    mov\tr5, r8\n"
    "    str\tr5, [sp, #0]\n"
    "    adds\tr5, r7, #0\n"
    "    str\tr5, [sp, #4]\n"
    "    str\tr2, [sp, #8]\n"
    "    str\tr0, [sp, #12]\n"
    "    str\tr1, [sp, #16]\n"
    "    adds\tr0, r3, #0\n"
    "    ldr\tr1, [sp, #60]\t@ 0x3c\n"
    "    ldr\tr2, [sp, #72]\t@ 0x48\n"
    "    adds\tr3, r4, #0\n"
    "    ldr r4, .Lus_080386B4\n"
    "    bl _call_via_r4\n"
    "    b .Lus_080386BA\n"
    "    .align 2, 0\n"
    ".Lus_080386AC: .word 0xFFFFFEF0\n"
    ".Lus_080386B0: .word 0x000002AF\n"
    ".Lus_080386B4: .word SubmitWorldSpriteRecords\n"
    ".Lus_080386B8:\n"
    "    movs\tr0, #0\n"
    ".Lus_080386BA:\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_0803870E\n"
    "    adds\tr0, r6, #0\n"
    "    adds\tr0, #60\t@ 0x3c\n"
    "    ldrb\tr1, [r0, #0]\n"
    "    adds\tr5, r0, #0\n"
    "    cmp\tr1, #0\n"
    "    beq .Lus_0803870E\n"
    "    ldr\tr0, [sp, #76]\t@ 0x4c\n"
    "    ldr\tr1, [r0, #0]\n"
    "    adds\tr2, r7, #0\n"
    "    adds\tr2, #8\n"
    "    adds\tr0, r6, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds\tr0, r6, #0\n"
    "    adds\tr0, #61\t@ 0x3d\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_080386F0\n"
    "    adds\tr1, r7, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r6, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .Lus_0803870A\n"
    ".Lus_080386F0:\n"
    "    adds\tr4, r6, #0\n"
    "    adds\tr4, #62\t@ 0x3e\n"
    "    ldrb\tr0, [r4, #0]\n"
    "    cmp\tr0, #0\n"
    "    bne .Lus_0803870A\n"
    "    adds\tr1, r7, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r6, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs\tr0, #1\n"
    "    strb\tr0, [r4, #0]\n"
    ".Lus_0803870A:\n"
    "    movs\tr0, #0\n"
    "    strb\tr0, [r5, #0]\n"
    ".Lus_0803870E:\n"
    "    ldr\tr1, [sp, #68]\t@ 0x44\n"
    "    cmp\tr1, #0\n"
    "    bne .Lus_08038730\n"
    "    mov\tr2, r9\n"
    "    ldr\tr0, [r2, #0]\n"
    "    ldr\tr1, [r0, #0]\n"
    "    ldr\tr1, [r1, #88]\t@ 0x58\n"
    "    bl _call_via_r1\n"
    "    mov\tr3, sl\n"
    "    ldr\tr1, [r3, #8]\n"
    "    ldr\tr5, [sp, #68]\t@ 0x44\n"
    "    str\tr5, [sp, #0]\n"
    "    ldr\tr2, [sp, #60]\t@ 0x3c\n"
    "    ldr\tr3, [sp, #64]\t@ 0x40\n"
    "    bl Draw__C22EntityAuxiliarySpritesP21WorldSpriteDrawBufferiiUi\n"
    ".Lus_08038730:\n"
    "    add\tsp, #80\t@ 0x50\n"
    "    pop\t{r3, r4, r5}\n"
    "    mov\tr8, r3\n"
    "    mov\tr9, r4\n"
    "    mov\tsl, r5\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r0}\n"
    "    bx\tr0\n"
);

inline NewYearSunriseEffectState::NewYearSunriseEffectState(GameObject * world)
    : sprite(world->vfunc_70(), 0, world, 6, 27),
      y_q16(288 << 16), active(0), unk_51(0)
{
}

EntityEventEffectHost::EntityEventEffectHost(GameObject * world,
    GameEventState * event_state)
    : AEntity(world, Location(MAP_MOTHERS_HILL_SUMMIT, 0, 0)),
      event_state(event_state)
{
}

EntityVisualController * EntityEventEffectHost::CreateVisualController()
{
    return new EntityEventEffectController(this);
}

extern "C" void CreateEntityNewYearSunriseEffect(AEntity * entity)
{
    EntityVisualController * controller = entity->unk_10.Get();
    if (controller != nullptr)
        CreateControllerNewYearSunriseEffect(static_cast<EntityEventEffectController &>(*controller));
}

extern "C" void PlayEntityNewYearSunriseEffect(AEntity * entity)
{
    EntityVisualController * controller = entity->unk_10.Get();
    if (controller != nullptr)
        PlayControllerNewYearSunriseEffect(static_cast<EntityEventEffectController &>(*controller));
}

extern "C" bool IsEntityNewYearSunriseEffectComplete(AEntity * entity)
{
    EntityVisualController * controller = entity->unk_10.Get();
    if (controller != nullptr)
        return IsControllerNewYearSunriseEffectComplete(static_cast<EntityEventEffectController &>(*controller));
    return true;
}

extern "C" void DestroyEntityNewYearSunriseEffect(AEntity * entity)
{
    EntityVisualController * controller = entity->unk_10.Get();
    if (controller != nullptr)
        DestroyControllerNewYearSunriseEffect(static_cast<EntityEventEffectController &>(*controller));
}

extern "C" void PlayEntityStarSparkleEffect(AEntity * entity)
{
    EntityVisualController * controller = entity->unk_10.Get();
    if (controller != nullptr)
        PlayControllerStarSparkleEffect(static_cast<EntityEventEffectController *>(controller));
}

extern "C" bool HasEntityStarSparkleEffect(AEntity * entity)
{
    EntityVisualController * controller = entity->unk_10.Get();
    if (controller != nullptr)
        return HasControllerStarSparkleEffect(static_cast<EntityEventEffectController *>(controller));
    return false;
}


asm_unified(
    ".text\n"
    "thumb_func_start __27EntityEventEffectControllerP21EntityEventEffectHost\n"
    "__27EntityEventEffectControllerP21EntityEventEffectHost:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, r9\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #8\n"
    "    adds r7, r0, #0\n"
    "    mov r9, r1\n"
    "    str r1, [r7, #0]\n"
    "    ldr r0, .Lscalar_7452_0\n"
    "    str r0, [r7, #4]\n"
    "    ldr r0, [r1, #24]\n"
    "    adds r0, #84\n"
    "    ldrb r0, [r0, #0]\n"
    "    lsls r0, r0, #25\n"
    "    lsrs r0, r0, #30\n"
    "    mov sl, r0\n"
    "    cmp r0, #1\n"
    "    bne .Lscalar_7452_2\n"
    "    movs r0, #76\n"
    "    bl __builtin_new\n"
    "    adds r6, r0, #0\n"
    "    mov r0, r9\n"
    "    ldr r4, [r0, #0]\n"
    "    ldr r0, [r4, #0]\n"
    "    ldr r1, [r0, #116]\n"
    "    adds r0, r4, #0\n"
    "    bl _call_via_r1\n"
    "    adds r5, r0, #0\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #6\n"
    "    movs r3, #27\n"
    "    bl __19GameSceneSpriteBaseP14GameObjectBaseUii\n"
    "    ldr r0, .Lscalar_7452_1\n"
    "    str r0, [r6, #36]\n"
    "    movs r1, #40\n"
    "    adds r1, r1, r6\n"
    "    mov r8, r1\n"
    "    ldr r4, [r5, #0]\n"
    "    mov r0, sp\n"
    "    ldr r3, [r4, #12]\n"
    "    adds r1, r5, #0\n"
    "    movs r2, #0\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0]\n"
    "    ldrh r2, [r0, #0]\n"
    "    mov r0, r8\n"
    "    ldr r3, [r4, #16]\n"
    "    adds r1, r5, #0\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r0, #72\n"
    "    mov r5, sl\n"
    "    strb r5, [r0, #0]\n"
    "    b .Lscalar_7452_3\n"
    "    .align 2, 0\n"
    ".Lscalar_7452_0: .word __vt_27EntityEventEffectController\n"
    ".Lscalar_7452_1: .word __vt_20GameSceneGroupSprite\n"
    ".Lscalar_7452_2:\n"
    "    movs r6, #0\n"
    ".Lscalar_7452_3:\n"
    "    str r6, [r7, #8]\n"
    "    movs r0, #0\n"
    "    str r0, [r7, #12]\n"
    "    str r0, [r7, #16]\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #20\n"
    "    str r0, [r7, #20]\n"
    "    movs r0, #202\n"
    "    lsls r0, r0, #1\n"
    "    bl __builtin_new\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [r7, #0]\n"
    "    ldr r1, [r0, #0]\n"
    "    movs r2, #0\n"
    "    mov r5, r9\n"
    "    ldr r0, [r5, #24]\n"
    "    adds r0, #93\n"
    "    ldrb r0, [r0, #0]\n"
    "    lsls r0, r0, #28\n"
    "    lsrs r0, r0, #30\n"
    "    cmp r0, #1\n"
    "    bne .Lscalar_7452_4\n"
    "    movs r2, #1\n"
    ".Lscalar_7452_4:\n"
    "    adds r0, r3, #0\n"
    "    bl __21EventScrollingSpritesP10GameObjectb\n"
    "    mov r9, r4\n"
    "    mov r8, r0\n"
    "    ldr r6, [r7, #20]\n"
    "    cmp r8, r6\n"
    "    beq .Lscalar_7452_7\n"
    "    cmp r6, #0\n"
    "    beq .Lscalar_7452_7\n"
    "    ldr r1, [r6, #0]\n"
    "    lsls r0, r1, #2\n"
    "    adds r0, r0, r1\n"
    "    lsls r0, r0, #4\n"
    "    adds r0, #4\n"
    "    adds r5, r6, r0\n"
    "    adds r4, r6, #4\n"
    "    cmp r4, r5\n"
    "    beq .Lscalar_7452_6\n"
    ".Lscalar_7452_5:\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl _._19GameSceneSpriteBase\n"
    "    adds r4, #80\n"
    "    cmp r4, r5\n"
    "    bne .Lscalar_7452_5\n"
    ".Lscalar_7452_6:\n"
    "    adds r0, r6, #0\n"
    "    bl __builtin_delete\n"
    ".Lscalar_7452_7:\n"
    "    mov r0, r8\n"
    "    mov r1, r9\n"
    "    str r0, [r1, #0]\n"
    "    adds r0, r7, #0\n"
    "    add sp, #8\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov r9, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
);

asm_unified(
    ".text\n"
    "    thumb_func_start Update__27EntityEventEffectController\n"
    "Update__27EntityEventEffectController:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, r9\n"
    "    mov\tr6, r8\n"
    "    push\t{r6, r7}\n"
    "    sub\tsp, #4\n"
    "    mov\tr8, r0\n"
    "    ldr\tr0, [r0, #20]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_0803898A\n"
    "    adds\tr6, r0, #0\n"
    "    movs\tr7, #0\n"
    "    ldr\tr0, [r6, #0]\n"
    "    cmp\tr7, r0\n"
    "    bcs .Lus_0803898A\n"
    "    adds\tr4, r6, #0\n"
    "    adds\tr4, #64\t@ 0x40\n"
    "    adds\tr5, r6, #0\n"
    "    adds\tr5, #44\t@ 0x2c\n"
    ".Lus_0803894C:\n"
    "    ldrb\tr0, [r4, #3]\n"
    "    cmp\tr0, #0\n"
    "    bne .Lus_08038964\n"
    "    adds\tr0, r5, #0\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    lsls\tr0, r0, #30\n"
    "    cmp\tr0, #0\n"
    "    bge .Lus_08038968\n"
    "    movs\tr0, #1\n"
    "    strb\tr0, [r4, #0]\n"
    "    b .Lus_08038968\n"
    ".Lus_08038964:\n"
    "    movs\tr0, #0\n"
    "    strb\tr0, [r4, #3]\n"
    ".Lus_08038968:\n"
    "    ldr\tr1, [r4, #4]\n"
    "    ldr\tr0, [r4, #12]\n"
    "    subs\tr1, r1, r0\n"
    "    str\tr1, [r4, #4]\n"
    "    ldrb\tr0, [r4, #16]\n"
    "    lsls\tr0, r0, #16\n"
    "    cmn\tr1, r0\n"
    "    bge .Lus_0803897E\n"
    "    movs\tr0, #240\t@ 0xf0\n"
    "    lsls\tr0, r0, #17\n"
    "    str\tr0, [r4, #4]\n"
    ".Lus_0803897E:\n"
    "    adds\tr4, #80\t@ 0x50\n"
    "    adds\tr5, #80\t@ 0x50\n"
    "    adds\tr7, #1\n"
    "    ldr\tr0, [r6, #0]\n"
    "    cmp\tr7, r0\n"
    "    bcc .Lus_0803894C\n"
    ".Lus_0803898A:\n"
    "    mov\tr0, r8\n"
    "    ldr\tr1, [r0, #12]\n"
    "    cmp\tr1, #0\n"
    "    beq .Lus_080389B2\n"
    "    adds\tr3, r1, #0\n"
    "    adds\tr3, #80\t@ 0x50\n"
    "    ldrb\tr0, [r3, #0]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_080389B2\n"
    "    ldr\tr0, [r1, #76]\t@ 0x4c\n"
    "    ldr r2, .Lus_080389F4\n"
    "    adds\tr0, r0, r2\n"
    "    str\tr0, [r1, #76]\t@ 0x4c\n"
    "    movs\tr2, #168\t@ 0xa8\n"
    "    lsls\tr2, r2, #16\n"
    "    cmp\tr0, r2\n"
    "    bgt .Lus_080389B2\n"
    "    str\tr2, [r1, #76]\t@ 0x4c\n"
    "    movs\tr0, #0\n"
    "    strb\tr0, [r3, #0]\n"
    ".Lus_080389B2:\n"
    "    mov\tr1, r8\n"
    "    ldr\tr0, [r1, #16]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038A60\n"
    "    movs\tr2, #0\n"
    "    movs\tr7, #0\n"
    "    movs\tr1, #162\t@ 0xa2\n"
    "    lsls\tr1, r1, #1\n"
    "    adds\tr5, r0, r1\n"
    "    adds\tr4, r0, #0\n"
    "    adds\tr4, #44\t@ 0x2c\n"
    "    adds\tr6, r0, #0\n"
    "    adds\tr6, #67\t@ 0x43\n"
    ".Lus_080389CC:\n"
    "    ldrb\tr1, [r5, #0]\n"
    "    cmp\tr1, #0\n"
    "    bne .Lus_08038A08\n"
    "    ldrb\tr0, [r4, #23]\n"
    "    cmp\tr0, #0\n"
    "    bne .Lus_080389F8\n"
    "    adds\tr0, r4, #0\n"
    "    str\tr2, [sp, #0]\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    adds\tr1, r0, #0\n"
    "    lsls\tr0, r1, #30\n"
    "    ldr\tr2, [sp, #0]\n"
    "    cmp\tr0, #0\n"
    "    bge .Lus_080389EE\n"
    "    movs\tr0, #1\n"
    "    strb\tr0, [r4, #20]\n"
    ".Lus_080389EE:\n"
    "    adds\tr0, r1, #0\n"
    "    b .Lus_080389FC\n"
    "    .align 2, 0\n"
    ".Lus_080389F4: .word 0xFFFF8000\n"
    ".Lus_080389F8:\n"
    "    strb\tr1, [r6, #0]\n"
    "    movs\tr0, #2\n"
    ".Lus_080389FC:\n"
    "    lsls\tr0, r0, #29\n"
    "    cmp\tr0, #0\n"
    "    bge .Lus_08038A0A\n"
    "    movs\tr0, #1\n"
    "    strb\tr0, [r5, #0]\n"
    "    b .Lus_08038A0A\n"
    ".Lus_08038A08:\n"
    "    adds\tr2, #1\n"
    ".Lus_08038A0A:\n"
    "    adds\tr5, #1\n"
    "    adds\tr4, #64\t@ 0x40\n"
    "    adds\tr6, #64\t@ 0x40\n"
    "    adds\tr7, #1\n"
    "    cmp\tr7, #4\n"
    "    bls .Lus_080389CC\n"
    "    movs\tr0, #0\n"
    "    cmp\tr2, #5\n"
    "    bne .Lus_08038A1E\n"
    "    movs\tr0, #1\n"
    ".Lus_08038A1E:\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038A60\n"
    "    mov\tr7, r8\n"
    "    adds\tr7, #16\n"
    "    movs\tr2, #0\n"
    "    mov\tr9, r2\n"
    "    mov\tr0, r8\n"
    "    ldr\tr6, [r0, #16]\n"
    "    cmp\tr9, r6\n"
    "    beq .Lus_08038A5C\n"
    "    cmp\tr6, #0\n"
    "    beq .Lus_08038A5C\n"
    "    ldr\tr0, [r6, #0]\n"
    "    lsls\tr0, r0, #6\n"
    "    adds\tr0, #4\n"
    "    adds\tr5, r6, r0\n"
    "    adds\tr4, r6, #4\n"
    "    cmp\tr4, r5\n"
    "    beq .Lus_08038A56\n"
    ".Lus_08038A44:\n"
    "    ldr\tr0, [r4, #36]\t@ 0x24\n"
    "    ldr\tr2, [r0, #8]\n"
    "    adds\tr0, r4, #0\n"
    "    movs\tr1, #2\n"
    "    bl _call_via_r2\n"
    "    adds\tr4, #64\t@ 0x40\n"
    "    cmp\tr4, r5\n"
    "    bne .Lus_08038A44\n"
    ".Lus_08038A56:\n"
    "    adds\tr0, r6, #0\n"
    "    bl __builtin_delete\n"
    ".Lus_08038A5C:\n"
    "    mov\tr1, r9\n"
    "    str\tr1, [r7, #0]\n"
    ".Lus_08038A60:\n"
    "    add\tsp, #4\n"
    "    pop\t{r3, r4}\n"
    "    mov\tr8, r3\n"
    "    mov\tr9, r4\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r0}\n"
    "    bx\tr0\n"
    "    .align 2, 0\n"
    "    thumb_func_start Draw__27EntityEventEffectControllerRC17EntityDrawContext\n"
    "Draw__27EntityEventEffectControllerRC17EntityDrawContext:\n"
    "    push\t{r4, r5, r6, r7, lr}\n"
    "    mov\tr7, sl\n"
    "    mov\tr6, r9\n"
    "    mov\tr5, r8\n"
    "    push\t{r5, r6, r7}\n"
    "    sub\tsp, #140\t@ 0x8c\n"
    "    str\tr0, [sp, #92]\t@ 0x5c\n"
    "    movs\tr2, #12\n"
    "    ldrsh\tr0, [r1, r2]\n"
    "    str\tr0, [sp, #96]\t@ 0x60\n"
    "    movs\tr2, #14\n"
    "    ldrsh\tr0, [r1, r2]\n"
    "    str\tr0, [sp, #100]\t@ 0x64\n"
    "    ldr\tr0, [r1, #0]\n"
    "    ldr\tr1, [r1, #8]\n"
    "    str\tr0, [sp, #52]\t@ 0x34\n"
    "    str\tr1, [sp, #56]\t@ 0x38\n"
    "    ldr\tr1, [sp, #92]\t@ 0x5c\n"
    "    ldr\tr0, [r1, #20]\n"
    "    cmp\tr0, #0\n"
    "    bne .Lus_08038A9C\n"
    "    b .Lus_08038BA2\n"
    ".Lus_08038A9C:\n"
    "    str\tr0, [sp, #104]\t@ 0x68\n"
    "    ldr\tr0, [sp, #52]\t@ 0x34\n"
    "    ldr\tr1, [sp, #56]\t@ 0x38\n"
    "    str\tr0, [sp, #108]\t@ 0x6c\n"
    "    str\tr1, [sp, #112]\t@ 0x70\n"
    "    movs\tr1, #0\n"
    "    str\tr1, [sp, #116]\t@ 0x74\n"
    "    ldr\tr2, [sp, #104]\t@ 0x68\n"
    "    ldr\tr0, [r2, #0]\n"
    "    cmp\tr1, r0\n"
    "    bcs .Lus_08038BA2\n"
    "    adds\tr5, r2, #0\n"
    "    adds\tr5, #64\t@ 0x40\n"
    "    adds\tr2, #20\n"
    "    str\tr2, [sp, #136]\t@ 0x88\n"
    "    ldr\tr6, [sp, #104]\t@ 0x68\n"
    "    adds\tr6, #4\n"
    ".Lus_08038ABE:\n"
    "    ldr\tr0, [sp, #108]\t@ 0x6c\n"
    "    ldr\tr1, [sp, #112]\t@ 0x70\n"
    "    str\tr0, [sp, #60]\t@ 0x3c\n"
    "    str\tr1, [sp, #64]\t@ 0x40\n"
    "    ldrb\tr0, [r5, #17]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038B86\n"
    "    movs\tr1, #6\n"
    "    ldrsh\tr0, [r5, r1]\n"
    "    ldr\tr2, [sp, #96]\t@ 0x60\n"
    "    subs\tr2, r0, r2\n"
    "    mov\tr9, r2\n"
    "    movs\tr1, #8\n"
    "    ldrsh\tr0, [r5, r1]\n"
    "    ldr\tr2, [sp, #100]\t@ 0x64\n"
    "    subs\tr4, r0, r2\n"
    "    ldr r0, .Lus_08038B30\n"
    "    mov\tsl, r0\n"
    "    add\tr1, sp, #60\t@ 0x3c\n"
    "    mov\tr8, r1\n"
    "    ldr\tr1, [r6, #40]\t@ 0x28\n"
    "    ldr\tr3, [r1, #0]\n"
    "    ldrh\tr2, [r6, #52]\t@ 0x34\n"
    "    lsls\tr2, r2, #2\n"
    "    ldr\tr0, [r6, #44]\t@ 0x2c\n"
    "    adds\tr0, r0, r2\n"
    "    ldrh\tr2, [r0, #0]\n"
    "    add\tr0, sp, #20\n"
    "    ldr\tr3, [r3, #16]\n"
    "    bl _call_via_r3\n"
    "    add\tr7, sp, #20\n"
    "    mov\tr2, r8\n"
    "    ldr\tr3, [r2, #4]\n"
    "    ldr\tr2, [r6, #0]\n"
    "    ldr\tr1, [r6, #8]\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    cmp\tr0, #0\n"
    "    bge .Lus_08038B38\n"
    "    ldrh\tr0, [r6, #12]\n"
    "    mov\tr1, sl\n"
    "    str\tr1, [sp, #0]\n"
    "    adds\tr1, r7, #0\n"
    "    str\tr1, [sp, #4]\n"
    "    str\tr2, [sp, #8]\n"
    "    str\tr0, [sp, #12]\n"
    "    ldr\tr2, [sp, #136]\t@ 0x88\n"
    "    str\tr2, [sp, #16]\n"
    "    adds\tr0, r3, #0\n"
    "    mov\tr1, r9\n"
    "    adds\tr2, r4, #0\n"
    "    movs\tr3, #255\t@ 0xff\n"
    "    ldr r4, .Lus_08038B34\n"
    "    bl _call_via_r4\n"
    "    b .Lus_08038B3A\n"
    ".Lus_08038B30: .word 0x00007FFF\n"
    ".Lus_08038B34: .word SubmitWorldSpriteRecords\n"
    ".Lus_08038B38:\n"
    "    movs\tr0, #0\n"
    ".Lus_08038B3A:\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038B82\n"
    "    ldrb\tr0, [r5, #0]\n"
    "    adds\tr4, r5, #0\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038B82\n"
    "    mov\tr0, r8\n"
    "    ldr\tr1, [r0, #0]\n"
    "    adds\tr2, r7, #0\n"
    "    adds\tr2, #8\n"
    "    adds\tr0, r6, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    ldrb\tr0, [r5, #1]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038B68\n"
    "    adds\tr1, r7, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r6, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .Lus_08038B7E\n"
    ".Lus_08038B68:\n"
    "    ldrb\tr0, [r5, #2]\n"
    "    cmp\tr0, #0\n"
    "    bne .Lus_08038B7E\n"
    "    adds\tr1, r7, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r6, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs\tr0, #1\n"
    "    strb\tr0, [r5, #2]\n"
    ".Lus_08038B7E:\n"
    "    movs\tr0, #0\n"
    "    strb\tr0, [r4, #0]\n"
    ".Lus_08038B82:\n"
    "    movs\tr0, #0\n"
    "    b .Lus_08038B88\n"
    ".Lus_08038B86:\n"
    "    movs\tr0, #1\n"
    ".Lus_08038B88:\n"
    "    strb\tr0, [r5, #17]\n"
    "    adds\tr5, #80\t@ 0x50\n"
    "    ldr\tr1, [sp, #136]\t@ 0x88\n"
    "    adds\tr1, #80\t@ 0x50\n"
    "    str\tr1, [sp, #136]\t@ 0x88\n"
    "    adds\tr6, #80\t@ 0x50\n"
    "    ldr\tr2, [sp, #116]\t@ 0x74\n"
    "    adds\tr2, #1\n"
    "    str\tr2, [sp, #116]\t@ 0x74\n"
    "    ldr\tr1, [sp, #104]\t@ 0x68\n"
    "    ldr\tr0, [r1, #0]\n"
    "    cmp\tr2, r0\n"
    "    bcc .Lus_08038ABE\n"
    ".Lus_08038BA2:\n"
    "    ldr\tr2, [sp, #92]\t@ 0x5c\n"
    "    ldr\tr0, [r2, #8]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038C30\n"
    "    adds\tr5, r0, #0\n"
    "    ldr\tr0, [sp, #52]\t@ 0x34\n"
    "    ldr\tr1, [sp, #56]\t@ 0x38\n"
    "    str\tr0, [sp, #68]\t@ 0x44\n"
    "    str\tr1, [sp, #72]\t@ 0x48\n"
    "    movs\tr0, #150\t@ 0x96\n"
    "    lsls\tr0, r0, #1\n"
    "    ldr\tr1, [sp, #96]\t@ 0x60\n"
    "    subs\tr1, r0, r1\n"
    "    mov\tr9, r1\n"
    "    movs\tr0, #100\t@ 0x64\n"
    "    ldr\tr2, [sp, #100]\t@ 0x64\n"
    "    subs\tr2, r0, r2\n"
    "    mov\tr8, r2\n"
    "    add\tr7, sp, #68\t@ 0x44\n"
    "    adds\tr6, r5, #0\n"
    "    adds\tr6, #40\t@ 0x28\n"
    "    ldr\tr4, [r7, #4]\n"
    "    adds\tr0, r5, #0\n"
    "    ldmia\tr0!, {r3}\n"
    "    ldr\tr1, [r0, #4]\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    cmp\tr0, #0\n"
    "    bge .Lus_08038C04\n"
    "    ldrh\tr1, [r5, #12]\n"
    "    adds\tr2, r5, #0\n"
    "    adds\tr2, #16\n"
    "    movs\tr0, #128\t@ 0x80\n"
    "    lsls\tr0, r0, #8\n"
    "    str\tr0, [sp, #0]\n"
    "    str\tr6, [sp, #4]\n"
    "    str\tr3, [sp, #8]\n"
    "    str\tr1, [sp, #12]\n"
    "    str\tr2, [sp, #16]\n"
    "    adds\tr0, r4, #0\n"
    "    mov\tr1, r9\n"
    "    mov\tr2, r8\n"
    "    movs\tr3, #255\t@ 0xff\n"
    "    ldr r4, .Lus_08038C00\n"
    "    bl _call_via_r4\n"
    "    b .Lus_08038C06\n"
    ".Lus_08038C00: .word SubmitWorldSpriteRecords\n"
    ".Lus_08038C04:\n"
    "    movs\tr0, #0\n"
    ".Lus_08038C06:\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038C30\n"
    "    adds\tr4, r5, #0\n"
    "    adds\tr4, #72\t@ 0x48\n"
    "    ldrb\tr0, [r4, #0]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038C30\n"
    "    ldr\tr1, [r7, #0]\n"
    "    adds\tr2, r6, #0\n"
    "    adds\tr2, #8\n"
    "    adds\tr0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds\tr1, r6, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r5, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs\tr0, #0\n"
    "    strb\tr0, [r4, #0]\n"
    ".Lus_08038C30:\n"
    "    ldr\tr1, [sp, #92]\t@ 0x5c\n"
    "    ldr\tr0, [r1, #12]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038CC8\n"
    "    adds\tr5, r0, #0\n"
    "    ldr\tr0, [sp, #52]\t@ 0x34\n"
    "    ldr\tr1, [sp, #56]\t@ 0x38\n"
    "    str\tr0, [sp, #76]\t@ 0x4c\n"
    "    str\tr1, [sp, #80]\t@ 0x50\n"
    "    adds\tr0, r5, #0\n"
    "    adds\tr0, #81\t@ 0x51\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    lsls\tr0, r0, #3\n"
    "    ldr\tr1, [sp, #96]\t@ 0x60\n"
    "    subs\tr1, #240\t@ 0xf0\n"
    "    subs\tr0, r0, r1\n"
    "    mov\tr9, r0\n"
    "    ldr\tr0, [r5, #76]\t@ 0x4c\n"
    "    asrs\tr0, r0, #16\n"
    "    ldr\tr2, [sp, #100]\t@ 0x64\n"
    "    subs\tr2, r0, r2\n"
    "    mov\tr8, r2\n"
    "    add\tr7, sp, #76\t@ 0x4c\n"
    "    adds\tr6, r5, #0\n"
    "    adds\tr6, #40\t@ 0x28\n"
    "    ldr\tr4, [r7, #4]\n"
    "    adds\tr0, r5, #0\n"
    "    ldmia\tr0!, {r3}\n"
    "    ldr\tr1, [r0, #4]\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    cmp\tr0, #0\n"
    "    bge .Lus_08038C9C\n"
    "    ldrh\tr1, [r5, #12]\n"
    "    adds\tr2, r5, #0\n"
    "    adds\tr2, #16\n"
    "    movs\tr0, #128\t@ 0x80\n"
    "    lsls\tr0, r0, #8\n"
    "    str\tr0, [sp, #0]\n"
    "    str\tr6, [sp, #4]\n"
    "    str\tr3, [sp, #8]\n"
    "    str\tr1, [sp, #12]\n"
    "    str\tr2, [sp, #16]\n"
    "    adds\tr0, r4, #0\n"
    "    mov\tr1, r9\n"
    "    mov\tr2, r8\n"
    "    movs\tr3, #255\t@ 0xff\n"
    "    ldr r4, .Lus_08038C98\n"
    "    bl _call_via_r4\n"
    "    b .Lus_08038C9E\n"
    "    .align 2, 0\n"
    ".Lus_08038C98: .word SubmitWorldSpriteRecords\n"
    ".Lus_08038C9C:\n"
    "    movs\tr0, #0\n"
    ".Lus_08038C9E:\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038CC8\n"
    "    adds\tr4, r5, #0\n"
    "    adds\tr4, #72\t@ 0x48\n"
    "    ldrb\tr0, [r4, #0]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038CC8\n"
    "    ldr\tr1, [r7, #0]\n"
    "    adds\tr2, r6, #0\n"
    "    adds\tr2, #8\n"
    "    adds\tr0, r5, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds\tr1, r6, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r5, #0\n"
    "    movs\tr2, #0\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs\tr0, #0\n"
    "    strb\tr0, [r4, #0]\n"
    ".Lus_08038CC8:\n"
    "    ldr\tr1, [sp, #92]\t@ 0x5c\n"
    "    ldr\tr0, [r1, #16]\n"
    "    cmp\tr0, #0\n"
    "    bne .Lus_08038CD2\n"
    "    b .Lus_08038DE0\n"
    ".Lus_08038CD2:\n"
    "    str\tr0, [sp, #120]\t@ 0x78\n"
    "    ldr\tr0, [sp, #52]\t@ 0x34\n"
    "    ldr\tr1, [sp, #56]\t@ 0x38\n"
    "    str\tr0, [sp, #84]\t@ 0x54\n"
    "    str\tr1, [sp, #88]\t@ 0x58\n"
    "    movs\tr2, #0\n"
    "    str\tr2, [sp, #124]\t@ 0x7c\n"
    "    ldr\tr0, [sp, #120]\t@ 0x78\n"
    "    adds\tr0, #20\n"
    "    str\tr0, [sp, #128]\t@ 0x80\n"
    "    ldr r1, .Lus_08038D68\n"
    "    str\tr1, [sp, #132]\t@ 0x84\n"
    "    ldr\tr5, [sp, #120]\t@ 0x78\n"
    "    adds\tr5, #4\n"
    ".Lus_08038CEE:\n"
    "    ldr\tr2, [sp, #120]\t@ 0x78\n"
    "    movs\tr1, #162\t@ 0xa2\n"
    "    lsls\tr1, r1, #1\n"
    "    adds\tr0, r2, r1\n"
    "    ldr\tr2, [sp, #124]\t@ 0x7c\n"
    "    adds\tr0, r0, r2\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    cmp\tr0, #0\n"
    "    bne .Lus_08038DC8\n"
    "    ldr\tr1, [sp, #132]\t@ 0x84\n"
    "    ldrh\tr0, [r1, #0]\n"
    "    ldr\tr2, [sp, #96]\t@ 0x60\n"
    "    subs\tr2, r0, r2\n"
    "    mov\tr9, r2\n"
    "    ldrh\tr0, [r1, #2]\n"
    "    ldr\tr1, [sp, #100]\t@ 0x64\n"
    "    subs\tr4, r0, r1\n"
    "    adds\tr6, r5, #0\n"
    "    movs\tr2, #128\t@ 0x80\n"
    "    lsls\tr2, r2, #8\n"
    "    mov\tsl, r2\n"
    "    add\tr0, sp, #84\t@ 0x54\n"
    "    mov\tr8, r0\n"
    "    ldr\tr1, [r5, #40]\t@ 0x28\n"
    "    ldr\tr3, [r1, #0]\n"
    "    ldrh\tr2, [r5, #52]\t@ 0x34\n"
    "    lsls\tr2, r2, #2\n"
    "    ldr\tr0, [r5, #44]\t@ 0x2c\n"
    "    adds\tr0, r0, r2\n"
    "    ldrh\tr2, [r0, #0]\n"
    "    add\tr0, sp, #20\n"
    "    ldr\tr3, [r3, #16]\n"
    "    bl _call_via_r3\n"
    "    add\tr7, sp, #20\n"
    "    mov\tr1, r8\n"
    "    ldr\tr3, [r1, #4]\n"
    "    ldr\tr2, [r5, #0]\n"
    "    ldr\tr1, [r5, #8]\n"
    "    negs\tr0, r1\n"
    "    orrs\tr0, r1\n"
    "    cmp\tr0, #0\n"
    "    bge .Lus_08038D70\n"
    "    ldrh\tr0, [r5, #12]\n"
    "    mov\tr1, sl\n"
    "    str\tr1, [sp, #0]\n"
    "    adds\tr1, r7, #0\n"
    "    str\tr1, [sp, #4]\n"
    "    str\tr2, [sp, #8]\n"
    "    str\tr0, [sp, #12]\n"
    "    ldr\tr2, [sp, #128]\t@ 0x80\n"
    "    str\tr2, [sp, #16]\n"
    "    adds\tr0, r3, #0\n"
    "    mov\tr1, r9\n"
    "    adds\tr2, r4, #0\n"
    "    movs\tr3, #255\t@ 0xff\n"
    "    ldr r4, .Lus_08038D6C\n"
    "    bl _call_via_r4\n"
    "    b .Lus_08038D72\n"
    "    .align 2, 0\n"
    ".Lus_08038D68: .word gEntityEventSparklePositions\n"
    ".Lus_08038D6C: .word SubmitWorldSpriteRecords\n"
    ".Lus_08038D70:\n"
    "    movs\tr0, #0\n"
    ".Lus_08038D72:\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038DC8\n"
    "    adds\tr0, r6, #0\n"
    "    adds\tr0, #60\t@ 0x3c\n"
    "    ldrb\tr1, [r0, #0]\n"
    "    mov\tr9, r0\n"
    "    cmp\tr1, #0\n"
    "    beq .Lus_08038DC8\n"
    "    mov\tr0, r8\n"
    "    ldr\tr1, [r0, #0]\n"
    "    adds\tr2, r7, #0\n"
    "    adds\tr2, #8\n"
    "    adds\tr0, r6, #0\n"
    "    bl QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange\n"
    "    adds\tr0, r6, #0\n"
    "    adds\tr0, #61\t@ 0x3d\n"
    "    ldrb\tr0, [r0, #0]\n"
    "    cmp\tr0, #0\n"
    "    beq .Lus_08038DA8\n"
    "    adds\tr1, r7, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r6, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    b .Lus_08038DC2\n"
    ".Lus_08038DA8:\n"
    "    adds\tr4, r6, #0\n"
    "    adds\tr4, #62\t@ 0x3e\n"
    "    ldrb\tr0, [r4, #0]\n"
    "    cmp\tr0, #0\n"
    "    bne .Lus_08038DC2\n"
    "    adds\tr1, r7, #0\n"
    "    adds\tr1, #16\n"
    "    adds\tr0, r6, #0\n"
    "    movs\tr2, #1\n"
    "    bl UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc\n"
    "    movs\tr0, #1\n"
    "    strb\tr0, [r4, #0]\n"
    ".Lus_08038DC2:\n"
    "    movs\tr0, #0\n"
    "    mov\tr1, r9\n"
    "    strb\tr0, [r1, #0]\n"
    ".Lus_08038DC8:\n"
    "    ldr\tr2, [sp, #128]\t@ 0x80\n"
    "    adds\tr2, #64\t@ 0x40\n"
    "    str\tr2, [sp, #128]\t@ 0x80\n"
    "    ldr\tr0, [sp, #132]\t@ 0x84\n"
    "    adds\tr0, #4\n"
    "    str\tr0, [sp, #132]\t@ 0x84\n"
    "    adds\tr5, #64\t@ 0x40\n"
    "    ldr\tr1, [sp, #124]\t@ 0x7c\n"
    "    adds\tr1, #1\n"
    "    str\tr1, [sp, #124]\t@ 0x7c\n"
    "    cmp\tr1, #4\n"
    "    bls .Lus_08038CEE\n"
    ".Lus_08038DE0:\n"
    "    add\tsp, #140\t@ 0x8c\n"
    "    pop\t{r3, r4, r5}\n"
    "    mov\tr8, r3\n"
    "    mov\tr9, r4\n"
    "    mov\tsl, r5\n"
    "    pop\t{r4, r5, r6, r7}\n"
    "    pop\t{r0}\n"
    "    bx\tr0\n"
);


extern "C" void CreateControllerNewYearSunriseEffect(EntityEventEffectController & controller)
{
    controller.sunrise = new NewYearSunriseEffectState(GetGameWorld(*controller.entity));
}

extern "C" void PlayControllerNewYearSunriseEffect(EntityEventEffectController & controller)
{
    NewYearSunriseEffectState * effect = controller.sunrise.Get();
    effect->y_q16 = 288 << 16;
    effect->active = 1;
}

extern "C" bool IsControllerNewYearSunriseEffectComplete(EntityEventEffectController & controller)
{
    NewYearSunriseEffectState * effect = controller.sunrise.Get();
    return effect->active == 0;
}

extern "C" void DestroyControllerNewYearSunriseEffect(EntityEventEffectController & controller)
{
    controller.sunrise = nullptr;
}

inline void EntityStarSparkles::Push(GameSceneIndexedSprite const & sprite)
{
    if (count < CAPACITY) {
        new (End()) GameSceneIndexedSprite(sprite);
        ++count;
    }
}

inline EntityStarSparkles::EntityStarSparkles(GameObject * world) : count(0)
{
    for (u32 index = 0; index < EntityStarSparkles::CAPACITY; ++index) {
        switch (index) {
        case 0:
            Push(GameSceneIndexedSprite(world->vfunc_78(), 2, world, 4, 28, false));
            break;
        case 1:
        case 2:
            Push(GameSceneIndexedSprite(world->vfunc_78(), 1, world, 4, 28, false));
            break;
        case 3:
        case 4:
            Push(GameSceneIndexedSprite(world->vfunc_78(), 0, world, 4, 28, false));
            break;
        }
        complete[index] = false;
    }
}

extern "C" void PlayControllerStarSparkleEffect(EntityEventEffectController * controller)
{
    controller->sparkles = new EntityStarSparkles(GetGameWorld(*controller->entity));
}


extern "C" bool HasControllerStarSparkleEffect(EntityEventEffectController * controller)
{
    return controller->sparkles.Get() != nullptr;
}

void DogBallVisualController::SetAnimation(u32 index)
{
    sprite.SetAnimation(index);
}

bool DogBallEntity::IsCarried() const
{
    return carried;
}

Box ShippingBasketEntity::GetBoxAt(i32 x, i32 y)
{
    return Box(x, y, 14, 9);
}

bool ShippingBasketEntity::IsFull() const
{
    bool full;
    if (contents->GetSize() == ARRAY_COUNT(contents->data))
        full = true;
    else
        full = false;
    return full;
}
