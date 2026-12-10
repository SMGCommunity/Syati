#pragma once

#include "Game/LiveActor.h"

class MiniStarCheckPoint : public LiveActor {
public:
    MiniStarCheckPoint(const char *pModelName, s32 starCount, s32 index, s32, s32 worldId);
    virtual ~MiniStarCheckPoint();
    virtual void init(const JMapInfoIter &rIter);
    virtual void makeActorAppeared();
    virtual void makeActorDead();
    virtual void kill();
    virtual void calcAndSetBaseMtx();
};

// nerves