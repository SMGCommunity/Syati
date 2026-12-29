#pragma once

#include "Game/NameObj/NameObj.h"

class DemoCastGroupHolder;
class DemoExecutor;
class DemoSimpleCastHolder;
class DemoStartRequestHolder;
class LayoutActor;
class LiveActor;
class ResourceHolder;

class DemoDirector : public NameObj {
public:
    /// @brief Creates a new `DemoDirector`.
    /// @param pName A pointer to the null-terminated name of the object.
    DemoDirector(const char* pName);

    virtual void movement();

    void startDemoProgrammable(NameObj*, const char*, bool, s32);
    void startDemoTimeKeep(NameObj*, const char*, s32, bool, const char*);
    void startDemoExecutor(NameObj*, const char*, s32, const char*);
    const char* getCurrentDemoName() const;
    void endDemo(NameObj*, const char*, bool);
    bool isExistTimeKeepDemo(const char*) const;
    bool registerDemoCast(LiveActor*, const JMapInfoIter&);
    bool registerDemoCast(LiveActor*, const char*, const JMapInfoIter&);
    void registerDemoSimpleCast(LiveActor*);
    void registerDemoSimpleCast(LayoutActor*);
    void registerDemoSimpleCast(NameObj*);
    bool tryStartDemoRequested();
    void startDemo(NameObj*, const char*, bool, s32);
    void startDemoRequested();
    void doDemoEndRequest();

    bool mIsActive; // 0x12
    bool _13;
    DemoExecutor* mExecutor; // 0x14
    bool _14; // 0x18
    DemoCastGroupHolder* _1C;
    DemoCastGroupHolder* mCastSubGroupHolder; // 0x20
    DemoSimpleCastHolder* _24;
    ResourceHolder* mResourceHolder; // 0x28
    DemoStartRequestHolder* mStartRequestHolder; // 0x2C
    NameObj* _30;
    const char* _34;
    s32 _38;
    bool _3C;
};
