#pragma once

#include "Game/Map/WaterInfo.h"
#include "Game/Player/MarioState.h"

class MarineSnow;
class AreaObj;
class HitSensor;
class MarioSwim;

// Note: these classes inherit from something, as they have a VTable. I haven't been able to locate the real "base" tho...
//       Also, the VTable only contains a Dtor and nothing else.
class UNK_BASE {
public:
    virtual ~UNK_BASE() {};

    MarioSwim* mMarioSwim; // 0x04;
};
class UNK_84 : public UNK_BASE {
public:
    u8 _8; // 0x08 | might be a bool
    u16 _A; // 0x0A
    u16 _C; // 0x0C
    u16 _E; // 0x0E
};
class UNK_88 : public UNK_BASE {
public:
    s32 _8; // 0x08
    u16 _C; // 0x0C
    u16 _E; // 0x0E
};
class UNK_8C : public UNK_BASE {
public:
    u16 _8; // 0x08
    u16 _A; // 0x0A
    u16 _C; // 0x0C
    f32 _10; // 0x10
    f32 _14; // 0x14
};
class UNK_90 : public UNK_BASE {
public:
    TVec3f _8; // 0x08
    u8 _14; // 0x14 | might be bool
    u8 _15; // 0x15 | might be bool
    u16 _16; // 0x16
};
class UNK_94 : public UNK_BASE {
public:
    f32 _8; // 0x08
    f32 _C; // 0x0C
    TPos3f _10; // 0x10
};

class MarioSwim : public MarioState {
public:
    MarioSwim(MarioActor *);

    virtual f32 getStickY() const;
    virtual void addVelocity(const TVec3f&);
    virtual void addVelocity(const TVec3f&, f32);
    virtual void init();
    virtual bool start();
    virtual bool close();
    virtual bool update();
    virtual bool notice();
    virtual void hitWall(const TVec3f&, HitSensor*);
    virtual void hitPoly(u8, const TVec3f&, HitSensor*);
    virtual bool passRing(const HitSensor*);
    virtual f32 getBlurOffset() const;
    virtual void draw3D() const;
    virtual TVec3f& getGravityVec() const;
    
    void jet();
    void resetJet();
    void dropJet(bool);
    void startJet(u32);
    void pushedByWaterWall();
    void incOxygen();
    void decOxygen(u16);

    void incLife();
    void updateTilt();
    f32 getWaterEdgeDist() const;

    void decideEffect(bool);


    MarineSnow* mMarineSnow; // 0x14
    u8 _18; // 0x18
    bool mIsOnSurface; // 0x19
    bool mEnteredWater; // 0x1A
    bool _1B; // 0x1B
    bool _1C; // 0x1C
    bool _1D; // 0x1D
    bool _1E; // 0x1E
    bool _1F; // 0x1F | Is on floor underwater?
    bool mIsSwimmingAtSurface; // 0x20
    bool mIsSinking; // 0x21
    bool _22; // 0x22
    u32 mStateTimer; // 0x24
    u32 mSurfacePaddleHoldTimer; // 0x28
    u16 mActionLockTimer; // 0x2C
    u16 mSinkTimer; // 0x2E
    u16 mSwimYAccTimer; // 0x30
    u16 mZSinkTimer; // 0x32
    u16 mJumpDiveTimer; // 0x34
    u16 mDashTimer; // 0x36
    u16 _38; // 0x38
    u16 mBuoyancyDelayTimer; // 0x3A
    u16 mIdleWaitTimer; // 0x3C
    u16 mWaveFlowTimer; // 0x3E
    u16 mJetCooldownTimer; // 0x40
    u16 mFloorContactTimer; // 0x42
    u32 _44; // 0x44 | Got promoted from sth to stw
    f32 mSurfaceOffset; // 0x48
    f32 mStickInputYInertia; // 0x4C
    f32 mStickInputXInertia; // 0x50
    f32 mForwardSpeed; // 0x54
    f32 mBuoyancySpeed; // 0x58
    f32 mVerticalAngle; // 0x5C
    TVec3f mFrontVec; // 0x60
    TVec3f mUpVec; // 0x6C
    TVec3f _78; // 0x78
    UNK_84* _84; // 0x84
    UNK_88* _88; // 0x88
    UNK_8C* _8C; // 0x8C
    UNK_90* _90; // 0x90
    UNK_94* _94; // 0x94
    u8 _98; // 0x98
    u8 _99; // 0x99
    u8 _9A; // 0x9A
    u8 _9B; // 0x9B
    u8 _9C; // 0x9C
    u16 mDrownTimer; // 0x9D
    u16 mOxygen; // 0xA0
    u16 mOxygenDecreaseDelay; // 0xA2
    u16 mColdWaterDamageInterval; // 0xA4
    WaterInfo mWaterInfo; // 0xA8
    s32 mSwimState; // 0xFC
    TVec3f _100; // 0x100
    TVec3f _10C; // 0x10C
    AreaObj* _118; // 0x118 | Water Area
    TVec3f _11C; // 0x11C
    TVec3f _128; // 0x128
    TVec3f _134; // 0x134
    TVec3f _140; // 0x140
    TVec3f _14C; // 0x14C
    f32 mWaterDepth; // 0x158
    f32 _15C; // 0x15C
    f32 mDistToFloor; // 0x160
    f32 _164; // 0x164
    f32 mDistanceToWaterSurface; // 0x168
    u16 mWallStickTimer; // 0x16C
    u8 _16E; // 0x16E
    f32 mWaterDistanceTarget; // 0x170
    f32 _174; // 0x174
    void* _178; // 0x178 | Array of unknown items
    s32 _17C; // 0x17C | number of items in the array above (20 in the assembly)
    s32 _180; // 0x180
    WaterInfo mWaterInfo2; // 0x184
    TVec3f _1D8; // 0x1D8
    TVec3f _1E4; // 0x1E4
    TVec3f _1F0; // 0x1F0
    f32 _1FC; // 0x1FC
    f32 _200; // 0x200
    s32 _204; // 0x204
};