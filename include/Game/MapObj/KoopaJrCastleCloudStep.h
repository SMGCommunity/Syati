#pragma once

#include "Game/LiveActor/LiveActor.h"
#include "Game/LiveActor/ModelObj.h"
#include "Game/Util/SpringValue.h"

class KoopaJrCastleCloudStep : public LiveActor {
  KoopaJrCastleCloudStep(const char *pName);
  virtual ~KoopaJrCastleCloudStep();

  virtual void init(const JMapInfoIter &rIter);
  virtual void makeActorAppeared();
  virtual void makeActorDead();
  virtual void calcAndSetBaseMtx();
  virtual bool receiveMsgPlayerAttack(u32 msg, HitSensor *pSender,
                                      HitSensor *pReceiver);
  virtual bool receiveMsgEnemyAttack(u32 msg, HitSensor *pSender,
                                     HitSensor *pReceiver);
  virtual bool receiveOtherMsg(u32 msg, HitSensor *pSender,
                               HitSensor *pReceiver);

  void requestDie();
  // void fn_802BEE50(); // related to KoopaJrCastleWindHolder
  // void fn_802BEF20(); // related to the alpha model

  void exeWait();
  void exeMove();
  void exeBorn();
  void exeDie();

  DemoObj *mAlphaModel;      // _90
  SpringValue *mSpringValue; // _94
  TVec3f mInitPosition;      // _98
  u32 _A4;
  u32 _A8;
  f32 mAlphaBrkFrame;   // _AC
  bool mValidateShadow; // _B0
};

namespace NrvKoopaJrCastleCloudStep {
NERVE(KoopaJrCastleCloudStepNrvWait);
NERVE(KoopaJrCastleCloudStepNrvMove);
NERVE(KoopaJrCastleCloudStepNrvBorn);
NERVE(KoopaJrCastleCloudStepNrvDie);
}; // namespace NrvKoopaJrCastleCloudStep
