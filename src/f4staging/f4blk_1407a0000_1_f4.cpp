// src/f4staging/f4blk_1407a0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1407a10c0
namespace f4m_1407a10c0 {
struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* p) { _InterlockedIncrement(&p->uiRefCount); }
    template <class T> static void Release(T* p) { if (_InterlockedDecrement(&p->uiRefCount) == 0) delete p; }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : pObject(rhs.pObject) { if (pObject) RefCountPolicy::Acquire(pObject); }
    ~BSTSmartPointer() { T* p = pObject; if (p) RefCountPolicy::Release(p); }
    T* operator->() const { return pObject; }
    T* pObject;
};

class IHeightQuery {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual bool GetHeight(const NiPoint3& arLocation, float afRadius, float* apHeight) const;
    virtual ~IHeightQuery();
    volatile long uiRefCount;   // 08
};

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void GetHeightQuery(BSTSmartPointer<IHeightQuery>& arspQuery) const;
    volatile long uiRefCount;   // 08
};

class BSPathingLocation {
public:
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
};

class PathingRequest {
public:
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation Start;    // 10
};

class PathingRequestFly : public PathingRequest {
};

extern float DAT_142c4b1f4;

namespace PathBuilderFlight {
bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius);
}

// src: PC_PDB_2019 0x1407a10c0
bool PathBuilderFlight::ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius) {
    float fnewHeight = DAT_142c4b1f4;
    {
        BSTSmartPointer<BSPathingCell> spCell(arRequest.Start.GetCell());
        BSTSmartPointer<IHeightQuery> spQuery;
        spCell->GetHeightQuery(spQuery);
        spQuery->GetHeight(arLocation, afRadius, &fnewHeight);
    }
    fnewHeight += afRadius;
    if (fnewHeight > arLocation.z) {
        arLocation.z = fnewHeight;
        return true;
    }
    return false;
}
}   // namespace f4m_1407a10c0
