// src/f4staging/f4blk_142540000_c_f5_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14254caa0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14254caa0 {
// src: PC_PDB_2019 0x14254caa0
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class NiPoint3A {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPt) {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
    }

    operator NiPoint3&() { return *reinterpret_cast<NiPoint3*>(&x); }
    operator const NiPoint3&() const { return *reinterpret_cast<const NiPoint3*>(&x); }

    inline bool operator!=(const NiPoint3A& arRhs) const {
        return !(x == arRhs.x && y == arRhs.y && z == arRhs.z);
    }

    inline NiPoint3A operator-(const NiPoint3A& arRhs) const {
        NiPoint3A kRes;
        _mm_store_ps(&kRes.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arRhs.x)));
        return kRes;
    }

    inline float Dot(const NiPoint3A& arRhs) const {
        __m128 kProd = _mm_mul_ps(arRhs.m, m);
        __m128 kShuf = _mm_shuffle_ps(kProd, kProd, _MM_SHUFFLE(2, 1, 2, 1));
        kProd = _mm_add_ss(kProd, kShuf);
        kShuf = _mm_shuffle_ps(kShuf, kShuf, _MM_SHUFFLE(1, 1, 1, 1));
        kProd = _mm_add_ss(kProd, kShuf);
        return _mm_cvtss_f32(kProd);
    }

    inline NiPoint3A& operator=(const NiPoint3A& arRhs) {
        m = arRhs.m;
        return *this;
    }

    union {
        __m128 m;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };
};

extern const NiPoint3A DAT_145c08da0;

struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    volatile long uiRefCount;
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* pObj = pObject;
        if (pObj) {
            if (_InterlockedDecrement(&pObj->uiRefCount) == 0) {
                delete pObj;
            }
        }
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

class BSPathingDoor : public BSIntrusiveRefCounted {};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    bool GetClosedDoorClosestToPoint(const NiPoint3A& arPoint, float afMaxDist, BSTSmartPointer<BSPathingDoor>& arDoor, NiPoint3& arDoorLocation);
};

class BSPathingLocation {
public:
    NiPoint3 kPosition;  // 0x00
    uint8_t kPad[0x24];  // 0x0c

    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& arNavMesh) const;
};

class BSPathingNode {
public:
    BSPathingLocation Location; // 0x00
    void* spActionAtNode;       // 0x30
    NiPoint3 Tangent;           // 0x38

    bool IsTeleportDoorNode() const;
};

namespace {
class IsClosedDoorOnPath {
public:
    virtual ~IsClosedDoorOnPath();
    virtual BSContainer::ForEachResult operator()(const BSPathingNode& arNode, float, float afDistance);

    static bool ValidateDoorBetweenPoints(const BSTSmartPointer<BSPathingDoor>& arDoor, const NiPoint3A& arPoint1, const NiPoint3A& arPoint2);

    float fMaxDistance;                      // 0x08
    NiPoint3A kPrevPoint;                    // 0x10
    BSTSmartPointer<BSPathingDoor>* pDoor;   // 0x20
    bool bFoundDoor;                         // 0x28
};

// src: PC_PDB_2019 0x14254caa0
BSContainer::ForEachResult IsClosedDoorOnPath::operator()(const BSPathingNode& arNode, float, float afDistance) {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (bFoundDoor) {
        bFoundDoor = ValidateDoorBetweenPoints(*pDoor, kPrevPoint, NiPoint3A(arNode.Location.kPosition));
    }
    if (bFoundDoor || afDistance > fMaxDistance || arNode.IsTeleportDoorNode()) {
        eResult = BSContainer::kStop;
    } else {
        BSTSmartPointer<BSNavmesh> spnavMesh;
        if (arNode.Location.GetNavMesh(spnavMesh)) {
            NiPoint3A kCurrPos(arNode.Location.kPosition);
            NiPoint3A doorLocation;
            if (spnavMesh->GetClosedDoorClosestToPoint(kCurrPos, fMaxDistance, *pDoor, doorLocation)) {
                bFoundDoor = true;
                if (DAT_145c08da0 != kPrevPoint) {
                    NiPoint3A prevNodeToDoorVec = doorLocation - kPrevPoint;
                    NiPoint3A currNodeToDoorVec = doorLocation - kCurrPos;
                    if (prevNodeToDoorVec.Dot(currNodeToDoorVec) < 0.0f) {
                        bFoundDoor = ValidateDoorBetweenPoints(*pDoor, kPrevPoint, NiPoint3A(arNode.Location.kPosition));
                        if (bFoundDoor) {
                            eResult = BSContainer::kStop;
                        }
                    }
                }
            }
            kPrevPoint = kCurrPos;
        }
    }
    return eResult;
}
}
}   // namespace f4m_14254caa0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
