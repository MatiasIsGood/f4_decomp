// src/f4staging/f4blk_1400c0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <new>

// @f4 0x1400cd040
namespace f4m_1400cd040 {
extern unsigned DAT_1438cce04;
extern float DAT_145ac7a08;

struct ActorHandle {
    unsigned value;
    ActorHandle() : value(DAT_1438cce04) {}
    ActorHandle(const ActorHandle& other) : value(other.value) {}
};
class Actor {
public:
    ActorHandle FUN_140d89690();
};

struct AITimeStamp {
    float time;
    AITimeStamp() : time(-FLT_MAX) {}
};

struct MarkerUsedData {
    ActorHandle hActorinMarker;
    unsigned uiMarkerId;
    AITimeStamp Expiration;

    MarkerUsedData(unsigned auiMarkerIndex, Actor* apActor, float afSeconds)
        : hActorinMarker(apActor ? ActorHandle(apActor->FUN_140d89690()) : ActorHandle()), uiMarkerId(auiMarkerIndex)
    {
        Expiration.time = DAT_145ac7a08 + afSeconds;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned, unsigned, P0, P1, P2);
};

template<>
template<>
// src: PC_PDB_2019 0x1400cd040
void BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::ConstructItems<unsigned, Actor*, float>(
    unsigned aiStartIndex, unsigned aiCount, unsigned aP0, Actor* aP1, float aP2)
{
    MarkerUsedData* next = static_cast<MarkerUsedData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MarkerUsedData(aP0, aP1, aP2);
}
}   // namespace f4m_1400cd040
