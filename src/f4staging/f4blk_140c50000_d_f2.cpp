// src/f4staging/f4blk_140c50000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c5da70
namespace f4m_140c5da70 {
// src: TeleportPath::ComputeLength and TESQuestTarget::REF_DATA::GetTrackingRef
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {};
template<class T, class Base> class BSPointerHandle {
public:
    unsigned id;
    BSPointerHandle() : id(0) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > TrackingHandle;
class TESQuestTarget {
public:
    struct REF_DATA { TrackingHandle GetTrackingRef() const; };
};
class TeleportPath : public TESQuestTarget::REF_DATA {
public:
    float ComputeLength();
};
struct PathChoice {
    void* origin;
    void* destination;
    TrackingHandle tracking;
    float length;
};
struct ShortestPathVisitor {
    PathChoice& best;
    void* const& origin;
    void* const& destination;
    unsigned FUN_140c5da70(TeleportPath& path);
};
unsigned ShortestPathVisitor::FUN_140c5da70(TeleportPath& path) {
    float length = path.ComputeLength();
    if (length < best.length) {
        best.origin = origin;
        best.destination = destination;
        best.tracking = path.GetTrackingRef();
        best.length = length;
    }
    return 1;
}
}   // namespace f4m_140c5da70

// @f4 0x140c5dfb0
namespace f4m_140c5dfb0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct REF_DATA;

struct Handle {
    uint32_t uiHandle;
};

struct BestTarget {
    void* pField00;
    void* pField08;
    Handle kHandle;
    float fBestLength;
};

struct TargetFunctor {
    BestTarget* pBest;
    void** ppField08;
    void** ppField10;
};

float FUN_140780160(REF_DATA* apRefData);
Handle* FUN_1405fb040(const REF_DATA* apRefData, Handle* apOut);

struct RefDataArray {
    REF_DATA** pData;
    uint32_t uiAlloc;
    uint32_t uiPad0C;
    uint32_t uiSize;

    REF_DATA* const* begin() const { return !uiSize ? 0 : pData; }
    REF_DATA* const* end() const { return !uiSize ? 0 : pData + uiSize; }
};

BSContainer::ForEachResult FUN_140c5dfb0(const RefDataArray* apArray, const TargetFunctor& arFunctor)
{
    REF_DATA* const* pIt = apArray->begin();
    REF_DATA* const* pEnd = apArray->end();
    for (; pIt != pEnd; ++pIt) {
        REF_DATA* pRefData = *pIt;
        float fLength = FUN_140780160(pRefData);
        if (fLength < arFunctor.pBest->fBestLength) {
            arFunctor.pBest->pField00 = *arFunctor.ppField08;
            arFunctor.pBest->pField08 = *arFunctor.ppField10;
            Handle kTemp;
            arFunctor.pBest->kHandle = *FUN_1405fb040(pRefData, &kTemp);
            arFunctor.pBest->fBestLength = fLength;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c5dfb0
