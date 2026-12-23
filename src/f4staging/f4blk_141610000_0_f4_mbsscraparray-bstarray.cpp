// src/f4staging/f4blk_141610000_0_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x141610410
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141610410 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};

class NiQuaternion {
public:
    float x, y, z, w;
};

template <class T, class U>
struct BSTTuple {
    T first;
    U second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Range { const T* first; const T* last; };
    Range GetRange() const {
        Range r; r.last = 0; r.first = 0;
        if (size) { r.first = static_cast<const T*>(data); r.last = r.first + size; }
        return r;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BoundAnimationData {
public:
    struct Event {
        Event(const BSFixedString& arName, float afTime)
            : Name(arName), Time(afTime), Flag(0)
        {
        }

        BSFixedString Name;
        float Time;
        bool Flag;
    };

    static BoundAnimationData* Create(
        const BSFixedString& arAnimationFilepathC,
        float aDurationC,
        const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataAC,
        const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataAC,
        const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventAC,
        bool abShouldBoundAnimationsAddToSingletonC);

private:
    BoundAnimationData(
        const BSFixedString& arAnimationFilepathC,
        float aDurationC,
        const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataAC,
        const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataAC,
        unsigned char aucEventCount,
        bool abShouldBoundAnimationsAddToSingletonC);

    uint8_t pad00[0x38];
};

// src: PC_PDB_2019 0x141610410
BoundAnimationData* BoundAnimationData::Create(
    const BSFixedString& arAnimationFilepathC,
    float aDurationC,
    const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataAC,
    const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataAC,
    const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventAC,
    bool abShouldBoundAnimationsAddToSingletonC)
{
    uint32_t uiEventCount = arEventAC.size;
    uint32_t uiAllocSize = uiEventCount * sizeof(Event) + sizeof(BoundAnimationData);
    void* pMem = MemoryManager::Instance().Allocate(uiAllocSize, 0, false);
    BoundAnimationData* pResult = 0;
    if (pMem) {
        pResult = new (pMem) BoundAnimationData(
            arAnimationFilepathC,
            aDurationC,
            arTranslationDataAC,
            arRotationDataAC,
            static_cast<unsigned char>(uiEventCount),
            abShouldBoundAnimationsAddToSingletonC);

        Event* pDest = reinterpret_cast<Event*>(pResult + 1);
        BSScrapArray<BSTTuple<float, BSFixedString> >::Range r = arEventAC.GetRange();
        for (const BSTTuple<float, BSFixedString>* pIt = r.first; pIt != r.last; ++pIt, ++pDest) {
            new (pDest) Event(pIt->second, pIt->first);
        }
    }
    return pResult;
}
}   // namespace f4m_141610410
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
