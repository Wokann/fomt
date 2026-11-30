#ifndef STATUS_SCREEN_TRANSITIONS_HH
#define STATUS_SCREEN_TRANSITIONS_HH

#include "scene.hh"

struct GameStateSaveImage;

#pragma interface "status_screen_transitions.hh"

// The three factories and their tables occupy consecutive native ranges.
// Construction definitions stay with callers; tables follow reverse declaration order.
struct FarmStatusScreenTransition : SceneTransition
{
    inline FarmStatusScreenTransition(SceneTransitionOwner next, GameStateSaveImage * image, u8 argument);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    u8 unk_0C;
};

struct RecordsScreenTransition : SceneTransition
{
    inline RecordsScreenTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~RecordsScreenTransition();
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct FarmMapScreenTransition : SceneTransition
{
    inline FarmMapScreenTransition(GameStateSaveImage * image, SceneTransitionOwner next);
    virtual ~FarmMapScreenTransition();
    virtual SceneOwner CreateScene();
    GameStateSaveImage * save;
    SceneTransitionOwner continuation;
};



#endif // STATUS_SCREEN_TRANSITIONS_HH
