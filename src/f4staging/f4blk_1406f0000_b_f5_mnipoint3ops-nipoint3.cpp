// src/f4staging/f4blk_1406f0000_b_f5_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include <float.h>
#include <math.h>
#include <intrin.h>

// @f4 0x1406fb0b0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1406fb0b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSPathingSpline {
public:
    BSPathingSpline();
    void SetKeys(const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&, bool);
    void Interpolate(float, NiPoint3&);
    NiPoint3 c3, c2, c1, c0, SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

template<class T, class Alloc>
class PathArray : public BSTArray<T, Alloc> {
public:
    T& operator[](unsigned i) const { return static_cast<T*>(this->data)[i]; }
    __forceinline T* front() const { return !this->size ? 0 : &(*this)[0]; }
    __forceinline T* back() const { return !this->size ? 0 : &(*this)[this->size - 1]; }
};

class BSPathingNode {
public:
    BSPathingLocation Location;
    class MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    ~BSPathingSolution();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    float ComputeDetailedPathLength() const;
    char virtualNodes[0x90 - sizeof(BSIntrusiveRefCounted)];
    PathArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

class BSPathingStart {
public:
    BSPathingLocation Location;
    float Tangent;

    __forceinline void CheckStart(BSPathingSolution* path, float& angle, bool& hasStart) const {
        if ((Location.uiClientData & 3) == 1) {
            const NiPoint3& first = path->CurrentPathingNodes.front()->Location.Location;
            if (fabsf(Location.Location.x - first.x) < 1.0f && fabsf(Location.Location.y - first.y) < 1.0f)
                angle = Tangent;
            hasStart = true;
        }
    }
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    char goalAndSettings[0x120 - 0x48];
    PathArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
};

template<class T, template<class> class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer(const BSTSmartPointer&);
    T* operator->() const { return pPtr; }
    ~BSTSmartPointer() {
        T* ptr = pPtr;
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0)
            delete ptr;
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
// The member returns its handle through the second argument.
extern RefHandle* FUN_140e753a0(const AIProcess* self, RefHandle* result);
extern float GetAngleDelta(float afStartAngle, float afTargetAngle);
extern const float DAT_143795140;
extern const float DAT_143795158;

namespace {
// src: PC_PDB_2019 0x1406fb0b0
bool PathIsSmooth(Actor* apActor, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest,
                  BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath, float fTargetEntryAngle) {
    bool smooth = true;
    if (apActor && spPath.pPtr && spPath->CurrentPathingNodes.size > 1) {
        BSPathingSpline spline;
        unsigned segment = spPath->CurrentPathingNodes.size - 2;
        const BSPathingNode& penultimate = spPath->CurrentPathingNodes[segment];
        const BSPathingNode& last = spPath->CurrentPathingNodes[segment + 1];
        spline.SetKeys(penultimate.Location.Location, penultimate.Tangent, last.Location.Location, last.Tangent, false);

        const float t = 0.95f;
        NiPoint3 sample = ((spline.c3 * t + spline.c2) * t + spline.c1) * t;
        if (spline.fOneOverDeltaSqrXYLength != FLT_MAX)
            sample.z = (sample.x * spline.SplineDelta.x + sample.y * spline.SplineDelta.y)
                * spline.SplineDelta.z * spline.fOneOverDeltaSqrXYLength;
        sample += spline.c0;
        NiPoint3 vpathEndDir;
        vpathEndDir = spPath->CurrentPathingNodes.back()->Location.Location - sample;
        if (vpathEndDir.x != 0 || vpathEndDir.y != 0) {
            if (fabsf(GetAngleDelta(fTargetEntryAngle, vpathEndDir.GetZAngleFromVector())) >= 0.18f)
                smooth = false;
            bool hasStart = false;
            RefHandle furniture;
            if (smooth && apActor->pCurrentProcess && FUN_140e753a0(apActor->pCurrentProcess, &furniture)->iBits) {
                float angle = FLT_MAX;
                spRequest->Start.CheckStart(spPath.pPtr, angle, hasStart);
                for (unsigned i = 0; i < spRequest->OptionalStartArray.size && angle == FLT_MAX; ++i) {
                    if ((spRequest->OptionalStartArray[i].Location.uiClientData & 3) == 1) {
                        const NiPoint3& first = spPath->CurrentPathingNodes.front()->Location.Location;
                        if (fabsf(spRequest->OptionalStartArray[i].Location.Location.x - first.x) < 1.0f &&
                            fabsf(spRequest->OptionalStartArray[i].Location.Location.y - first.y) < 1.0f)
                            angle = spRequest->OptionalStartArray[i].Tangent;
                        hasStart = true;
                    }
                }
                if (angle == FLT_MAX) {
                    if (hasStart)
                        smooth = false;
                } else {
                    const BSPathingNode& first = spPath->CurrentPathingNodes[0];
                    const BSPathingNode& second = spPath->CurrentPathingNodes[1];
                    spline.SetKeys(first.Location.Location, first.Tangent, second.Location.Location, second.Tangent, false);
                    spline.Interpolate(0.1f, vpathEndDir);
                    vpathEndDir = vpathEndDir - spPath->CurrentPathingNodes.front()->Location.Location;
                    if ((vpathEndDir.x != 0 || vpathEndDir.y != 0) &&
                        fabsf(GetAngleDelta(angle, vpathEndDir.GetZAngleFromVector())) >= 0.7f)
                        smooth = false;
                }
            }
            if (smooth) {
                float minLength = DAT_143795140;
                if (!hasStart)
                    minLength += DAT_143795158;
                if (spPath->ComputeDetailedPathLength() < minLength)
                    smooth = false;
            }
        }
    }
    return smooth;
}
}
}   // namespace f4m_1406fb0b0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
