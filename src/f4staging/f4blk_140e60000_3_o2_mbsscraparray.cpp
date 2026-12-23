// src/f4staging/f4blk_140e60000_3_o2_mbsscraparray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"

// @f4 0x140e63a00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace f4m_140e63a00 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

void FUN_141b114b0(BSScrapArrayAllocator* apAllocator) throw();   // BSScrapArrayAllocator::Deallocate; Q14: nothrow
bool FUN_141b10d50(BSTArrayBase* apThis, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount, uint32_t auiItemSize) throw();   // BSTArrayBase::InitialReserve; Q14: nothrow
void FUN_141b10d00(BSTArrayBase* apThis) throw();   // BSTArrayBase::BSTArrayBase; Q14: nothrow
void FUN_141b10fc0(BSTArrayBase* apThis) throw();   // BSTArrayBase::~BSTArrayBase; Q14: nothrow
void FUN_141b41e60(BSFixedString* apThis) throw();   // BSFixedString::~BSFixedString; Q14: nothrow

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { FUN_141b10d00(this); }
    __forceinline ~BSScrapArray()
    {
        if (data)
        {
            T* p = (T*)data;
            uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i, ++p)
                p->~T();
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        FUN_141b10d50(this, kFunctor, auiCount, sizeof(T));
    }
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

class Actor;
class TESObjectREFR;
class HandleManager;
class ClipGeneratorData;
class BoundAnimationData;

template <class T, class M>
class BSPointerHandleManagerInterface {};

template <class T>
class NiPointer
{
public:
    T* get() const { return pObject; }
    T* pObject;
};

template <class M>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {};

struct EnterEventFunctor
{
    Actor& rActor;
};

void FUN_140e679c0(ClipGeneratorData* apThis, EnterEventFunctor& arFunctor) throw();    // ClipGeneratorData::ForEachEvent<lambda>; Q14: nothrow
void FUN_140e67880(BoundAnimationData* apThis, EnterEventFunctor& arFunctor) throw();   // BoundAnimationData::ForEachEvent<lambda>; Q14: nothrow

namespace AnimationSystemUtils {
struct UtilsClipData
{
    ~UtilsClipData() throw();
    ClipGeneratorData* pClipGenerator;    // 00
    BoundAnimationData* pBoundAnimation;  // 08
    uint64_t unk10;
    uint64_t unk18;
};
}

namespace InteractionUtils {
struct InteractionData
{
    ~InteractionData() { FUN_141b41e60(&kName); }
    BSScrapArray<AnimationSystemUtils::UtilsClipData> kClipsA;   // 00
    uint64_t unk20;
    BSFixedString kName;   // 28
    uint64_t unk30;
};
bool CollectActionIdlesAndInteractionData(const TESObjectREFR& arRef, const TESObjectREFR* apFurniture, uint32_t auiAction, bool abFlag, BSScrapArray<InteractionData>& arDataA) throw();   // Q14: nothrow
}

// src: PC_PDB_2019 0x140e63a00
void SendAnimObjectEnterEvents(Actor& arActor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& arspFurniture)
{
    BSScrapArray<InteractionUtils::InteractionData> actionIdlesA;
    actionIdlesA.Reserve(9);
    InteractionUtils::CollectActionIdlesAndInteractionData((const TESObjectREFR&)arActor, arspFurniture.get(), 0x8a, false, actionIdlesA);
    if (actionIdlesA.size)
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData>& kClipsA = actionIdlesA[0].kClipsA;
        AnimationSystemUtils::UtilsClipData* p = kClipsA.begin();
        AnimationSystemUtils::UtilsClipData* pEnd = kClipsA.size == 0 ? 0 : p + kClipsA.size;
        if (p != pEnd)
        {
            EnterEventFunctor kFunctor = { arActor };
            do
            {
                if (p->pClipGenerator)
                    FUN_140e679c0(p->pClipGenerator, kFunctor);
                if (p->pBoundAnimation)
                    FUN_140e67880(p->pBoundAnimation, kFunctor);
                ++p;
            } while (p != pEnd);
        }
    }
}
}   // namespace f4m_140e63a00
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
