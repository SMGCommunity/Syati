#pragma once

#include "revolution/types.h"

class LiveActor;
class WorldMapObjHolder;

class PointPartInfo {
public:
    PointPartInfo();

    const char* mPartsTypeName; // _0
    s32 mPointIndex;            // _4
    s32 mPartsIndex;            // _8
    s32 mParam00;               // _C
    s32 mParam01;               // _10
    s32 mParam02;               // _14
    LiveActor* mModel;          // _18
};

class PointPartsHolder {
public:
    PointPartsHolder(WorldMapObjHolder* pHolder);

    void init();

    /* 0x00 */ WorldMapObjHolder* mHolder;
    /* 0x04 */ PointPartInfo* mPointPartInfoArray;
    /* 0x08 */ s32 mPointPartInfoNum;
    /* 0x0C */ s32 mUnlockedWorldNum;
};