#pragma once

#include "JSystem/JGeometry/TVec.h"
#include "JSystem/JGeometry/TQuat.h"

namespace JGeometry {
    template<typename T>
    struct SMatrix34C {
    public:
        typedef f32 ArrType[4];
        void set(const ArrType*); // float (*)[4]
        void set(const SMatrix34C<T> &rSrc);
        void set(T rxx, T ryx, T rzx, T tx, T rxy, T ryy, T rzy, T ty, T rxz, T ryz, T rzz, T tz);

        void scale(T);

        inline Mtx* toMtx() {
            return (Mtx*)mMtx;
        }

        inline const Mtx* toCMtx() const {
            return (const Mtx*)mMtx;
        }

        inline MtxPtr toMtxPtr() {
            return (MtxPtr)mMtx;
        }

        operator ArrType* () {
            return mMtx;
        }

        operator const ArrType* () const {
            return mMtx;
        }

        // From Petari
        inline void setInline(const MtxPtr rSrc) {
#ifdef __MWERKS__
            register const MtxPtr pSrc = rSrc;
            register SMatrix34C< T >* pDest = this;
            register f32 rzztz;
            register f32 rxzyz;
            register f32 rzyty;
            register f32 rxyyy;
            register f32 rzxtx;
            register f32 rxxyx;

            __asm {
                psq_l     rxxyx, 0(pSrc), 0, 0
                psq_l     rzxtx, 8(pSrc), 0, 0
                psq_l     rxyyy, 0x10(pSrc), 0, 0
                psq_l     rzyty, 0x18(pSrc), 0, 0
                psq_l     rxzyz, 0x20(pSrc), 0, 0
                psq_l     rzztz, 0x28(pSrc), 0, 0
                psq_st    rxxyx, 0(pDest), 0, 0
                psq_st    rzxtx, 8(pDest), 0, 0
                psq_st    rxyyy, 0x10(pDest), 0, 0
                psq_st    rzyty, 0x18(pDest), 0, 0
                psq_st    rxzyz, 0x20(pDest), 0, 0
                psq_st    rzztz, 0x28(pDest), 0, 0
            }
            ;
#endif
        }

        inline f32 dot() const {
            return(
                (this->mMtx[1][0] * this->mMtx[1][0]) +
                (this->mMtx[0][0] * this->mMtx[0][0]) +
                (this->mMtx[2][0] * this->mMtx[2][0]) +
                (this->mMtx[0][1] * this->mMtx[0][1]) +
                (this->mMtx[1][1] * this->mMtx[1][1]) +
                (this->mMtx[2][1] * this->mMtx[2][1]) +
                (this->mMtx[0][2] * this->mMtx[0][2]) +
                (this->mMtx[1][2] * this->mMtx[1][2]) +
                (this->mMtx[2][2] * this->mMtx[2][2])
                );
        }

        inline f32 dotX() const {
            f32 _10 = this->mMtx[1][0] * this->mMtx[1][0];
            f32 _20 = this->mMtx[2][0] * this->mMtx[2][0];
            f32 _00 = this->mMtx[0][0] * this->mMtx[0][0];

            return _10 + _00 + _20;
        }

        inline f32 dotY() const {
            f32 _11 = this->mMtx[1][1] * this->mMtx[1][1];
            f32 _21 = this->mMtx[2][1] * this->mMtx[2][1];
            f32 _01 = this->mMtx[0][1] * this->mMtx[0][1];

            return _11 + _01 + _21;
        }

        inline f32 dotZ() const {
            f32 _12 = this->mMtx[1][2] * this->mMtx[1][2];
            f32 _22 = this->mMtx[2][2] * this->mMtx[2][2];
            f32 _02 = this->mMtx[0][2] * this->mMtx[0][2];

            return _12 + _02 + _22;
        }

        T mMtx[3][4];
    };

    template<typename T>
    struct TMatrix34 : public T {
    public:
        void identity();
        void concat(const T &rSrcA, const T &rSrcB);
        void concat(const T &rSrc);
        void invert(const TMatrix34<T> &rDest);

        void mult(const TVec3f &rSrc, TVec3f &rDest) const;

        void multTranspose(const TVec3f &a1, const TVec3f &a2) const;
        
        void scale(f32 scalar) {
            this->mMtx[0][0] *= scalar;
            this->mMtx[1][0] *= scalar;
            this->mMtx[2][0] *= scalar;
            this->mMtx[0][1] *= scalar;
            this->mMtx[1][1] *= scalar;
            this->mMtx[2][1] *= scalar;
            this->mMtx[0][2] *= scalar;
            this->mMtx[1][2] *= scalar;
            this->mMtx[2][2] *= scalar;
            this->mMtx[0][3] *= scalar;
            this->mMtx[1][3] *= scalar;
            this->mMtx[2][3] *= scalar;
        }
    };

    template<class T>
    struct TRotation3 : public T {
    public:
        void identity33();

        void getXDir(TVec3f &rDest) const  {
            rDest.set(mMtx[0][0], mMtx[1][0], mMtx[2][0]);
        };

        void getYDir(TVec3f &rDest) const  {
            rDest.set(mMtx[0][1], mMtx[1][1], mMtx[2][1]);
        };

        void getZDir(TVec3f &rDest) const  {
            rDest.set(mMtx[0][2], mMtx[1][2], mMtx[2][2]);
        };

        void getXYZDir(TVec3f &rDestX, TVec3f &rDestY, TVec3f &rDestZ) const;
        void setXDir(const TVec3f &rSrc);
        //void setXDir(f32 x, f32 y, f32 z); // Not present in SMG2
        void setYDir(const TVec3f &rSrc);
        //void setYDir(f32 x, f32 y, f32 z);
        void setZDir(const TVec3f &rSrc);
        //void setZDir(f32 x, f32 y, f32 z);
        void setXYZDir(const TVec3f &rSrcX, const TVec3f &rSrcY, const TVec3f &rSrcZ);

        void getEulerDegree(TVec3f& rDest) const {
            TVec3f rot;
            getEulerXYZ(rot);
            rDest.set(rot.x * (180.0f / PI), rot.y * (180.0f / PI), rot.z * (180.0f / PI));
        }

        void getEuler(TVec3f &rDest) const;
        void getEulerXYZ(TVec3f &rDest) const;
        void setEulerY(f32 val);
        void setEulerZ(f32 angle) {
            f32 s = sin(angle);
            f32 c = cos(angle);

            this->mMtx[1][0] = s;
            this->mMtx[0][0] = c;
            this->mMtx[0][1] = -s;
            this->mMtx[1][1] = c;
            this->mMtx[2][2] = 1.0f;
            this->mMtx[2][1] = 0.0f;
            this->mMtx[1][2] = 0.0f;
            this->mMtx[2][0] = 0.0f;
            this->mMtx[0][2] = 0.0f;
        }

        void getQuat(TQuat4f &rDest) const;
        void setQuat(const TQuat4f &rSrc);

        void getScale(TVec3f &rDest) const;
        void setScale(const TVec3f &rSrc);

        void setRotate(const TVec3f &, const TVec3f &);
        void setRotate(const TVec3f &, f32);

        void mult33(TVec3f &) const;
        void mult33(const TVec3f &, TVec3f &) const;

        inline void getXDirInline(TVec3f &rDest) const {
            f32 z = mMtx[2][0];
            f32 y = mMtx[1][0];
            f32 x = mMtx[0][0];
            rDest.set(x, y, z);
        }

        inline void setRotate(f32 rx, f32 ry, f32 rz) {
            // NOTE: setEulerXYZ?
            f32 sinX, sinY, sinZ;
            f32 cosX, cosY, cosZ;

            cosZ = cos(rz);
            cosY = cos(ry);
            cosX = cos(rx);
            sinZ = sin(rz);
            sinY = sin(ry);
            sinX = sin(rx);

            f32 sXsY = sinX * sinY;
            f32 cXcZ = cosX * cosZ;
            f32 cXsZ = cosX * sinZ;

            mMtx[0][0] = cosY * cosZ;
            mMtx[1][0] = cosY * sinZ;
            mMtx[2][0] = -sinY;

            mMtx[0][1] = sXsY * cosZ - cosX * sinZ;
            mMtx[1][1] = cosX * cosZ + sXsY * sinZ;
            mMtx[2][1] = sinX * cosY;

            mMtx[0][2] = cXcZ * sinY + sinX * sinZ;
            mMtx[1][2] = cXsZ * sinY - sinX * cosZ;
            mMtx[2][2] = cosX * cosY;
        }
    };

    template<class T>
    struct TPosition3 : public TRotation3<T> {
    public:
        TPosition3() {};
        TPosition3(MtxPtr rSrc) {
            JMath::gekko_ps_copy12(this, rSrc);
        }

        void getTrans(TVec3f &rDest) const;
        void setTrans(const TVec3f &rSrc);
        //void setTrans(f32 x, f32 y, f32 z); // Doesn't exist in SMG2
        void zeroTrans();

        void makeRotate(const TVec3f &, f32);
        void makeQuat(const TQuat4f &rSrc);
        void setPositionFromLookAt(const TPosition3<T> &rLookAt);
        void setQT(const TQuat4f &rSrcQuat, const TVec3f &rSrcTrans) {
            TRotation3< T >::setQuat(rSrcQuat);
            setTrans(rSrcTrans);
        }

        inline void getTransInline(TVec3f &rDest) const {
            f32 z = mMtx[2][3];
            f32 y = mMtx[1][3];
            f32 x = mMtx[0][3];
            rDest.set(x, y, z);
        }

        inline void setVec(const TVec3f& a1, const TVec3f& a2, const TVec3f& a3) {
            this->mMtx[0][0] = a1.x;
            this->mMtx[1][0] = a1.y;
            this->mMtx[2][0] = a1.z;

            this->mMtx[0][1] = a2.x;
            this->mMtx[1][1] = a2.y;
            this->mMtx[2][1] = a2.z;

            this->mMtx[0][2] = a3.x;
            this->mMtx[1][2] = a3.y;
            this->mMtx[2][2] = a3.z;
        }
        inline void setVecAndTransInline(const TVec3f& a1, const TVec3f& a2, const TVec3f& a3, const TVec3f& a4) {
            this->mMtx[0][0] = a1.x;
            this->mMtx[1][0] = a1.y;
            this->mMtx[2][0] = a1.z;

            this->mMtx[0][1] = a2.x;
            this->mMtx[1][1] = a2.y;
            this->mMtx[2][1] = a2.z;

            this->mMtx[0][2] = a3.x;
            this->mMtx[1][2] = a3.y;
            this->mMtx[2][2] = a3.z;

            this->mMtx[0][3] = a4.x;
            this->mMtx[1][3] = a4.y;
            this->mMtx[2][3] = a4.z;
        }
    };
}

typedef JGeometry::SMatrix34C<f32> TSMtxf;
typedef JGeometry::TMatrix34<TSMtxf> TMtx34f;
typedef JGeometry::TRotation3<TMtx34f> TRot3f;
typedef JGeometry::TPosition3<TMtx34f> TPos3f;