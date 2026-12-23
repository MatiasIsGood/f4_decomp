// src/f4staging/f4blk_140380000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1403824d0
namespace f4m_1403824d0 {
struct MemoryContextGuard {
    uint32_t previous;
    explicit MemoryContextGuard(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextGuard() { DAT_146a8c9c0 = previous; }
};

template <class T>
struct ArrayT : BSTArrayHeapAllocator, BSTArrayBase {
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BGSLoadFormBuffer {
public:
    uint8_t pad00[0x44];
    uint32_t uiFlags;
    bool IsResetting() const { return ((uiFlags >> 30) & 1) != 0; }
};

class TESForm {
public:
    virtual ~TESForm();
    void FUN_140152bb0(BGSLoadFormBuffer* apLoadGameBuffer);
    uint8_t pad08[0x18];
};

struct SpecialRefData;
struct UniqueNPCData;
struct KEYWORD_DATA;
struct RefTypeTuple;

class BGSLocation : public TESForm {
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
    uint8_t pad20[0xb8 - 0x20];
    ArrayT<uint32_t> NewUnloadedRefsA;
    ArrayT<RefTypeTuple> NewSpecialRefsA;
    uint8_t padE8[0x110 - 0xe8];
    ArrayT<KEYWORD_DATA> KeywordDataA;
    uint8_t pad128[0x134 - 0x128];
    bool bCleared;
    bool bEverCleared;
};

// src: PC_PDB_2019 0x1403824d0
void BGSLocation::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MemoryContextGuard guard(0x68);
    TESForm::FUN_140152bb0(apLoadGameBuffer);
    if (apLoadGameBuffer->uiFlags & 0x80000000) {
        bCleared = false;
        bEverCleared = false;
    }
    if (apLoadGameBuffer->IsResetting()) {
        KeywordDataA.clear();
    }
    NewUnloadedRefsA.clear();
    NewSpecialRefsA.clear();
}
}   // namespace f4m_1403824d0

// @f4 0x140382bb0
namespace f4m_140382bb0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    unsigned int DecRefCount()
    {
        unsigned int count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff))
            DeleteThis();
        return count;
    }

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator bool() const { return m_pObject != 0; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct SpecialRefMetaData {
    enum FLAG {
        FLAG_0 = 0
    };

    SpecialRefMetaData() : uiFlags(0), uiLastSeenTime(0) {}
    bool TestFlag(FLAG aeFlag) const { return (uiFlags & (1 << aeFlag)) != 0; }

    unsigned int uiFlags;
    unsigned int uiLastSeenTime;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetRefRespawns() const;
};

class Actor : public TESObjectREFR {
public:
    bool ShouldReset(unsigned int auiHours, bool abForce) const;
};

class TESObjectCELL {
public:
    static bool CheckShouldReset(unsigned int auiHours, unsigned int auiLastSeen, bool abForce);
};

class Calendar {
public:
    unsigned int GetHoursPassed() const;
};

extern Calendar* DAT_1458d0ac0;
TESForm* FUN_140152c90(unsigned int auiFormID);

inline Actor* ToActor(TESForm* apForm) { return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : 0; }

// src: PC_PDB_2019 0x140382bb0
bool IsRefMetaDataDead(unsigned int auiRefID, const SpecialRefMetaData& arMetaData)
{
    bool bdead = false;
    if (arMetaData.TestFlag(SpecialRefMetaData::FLAG_0)) {
        TESForm* pform = FUN_140152c90(auiRefID);
        if (pform) {
            NiPointer<TESObjectREFR> spref(pform->IsReference() ? static_cast<TESObjectREFR*>(pform) : 0);
            if (spref && ToActor(spref.m_pObject)) {
                if (!spref->GetRefRespawns() || !ToActor(spref.m_pObject)->ShouldReset(DAT_1458d0ac0->GetHoursPassed(), false))
                    bdead = true;
            }
        } else {
            if (arMetaData.uiLastSeenTime != 0xffffffff)
                bdead = !TESObjectCELL::CheckShouldReset(DAT_1458d0ac0->GetHoursPassed(), arMetaData.uiLastSeenTime, true);
            else
                bdead = true;
        }
    }
    return bdead;
}
}   // namespace f4m_140382bb0
