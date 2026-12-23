// src/f4staging/f4blk_1412c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1412c1220
namespace f4m_1412c1220 {
// Does nothing (an empty override or callback).
void FUN_1412c1220()
{
}
}   // namespace f4m_1412c1220

// @f4 0x1412c14a0
namespace f4m_1412c14a0 {
extern void* DAT_145adc6d0[]; // a global table of pointers

// Reasoned: entry i of the global table.
void* FUN_1412c14a0(uint32_t index)
{
    return DAT_145adc6d0[index];
}
}   // namespace f4m_1412c14a0

// @f4 0x1412c14c0
namespace f4m_1412c14c0 {
extern "C" {
    extern void* DAT_145adc6d0[];
}

struct FUN_1412c14c0_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void* FUN_1412c14c0(uint32_t ecx)
{
    void** array = DAT_145adc6d0;
    uint32_t idx = 0xFFFFFFFFU;
    uint32_t i = 0;

    do {
        if (idx != 0xFFFFFFFFU) {
            break;
        }

        FUN_1412c14c0_Struct* item = reinterpret_cast<FUN_1412c14c0_Struct*>(array[i]);
        if (item->unk14 == ecx) {
            idx = i;
        }

        ++i;
    } while (i < 7);

    return array[idx];
}
}   // namespace f4m_1412c14c0

// @f4 0x1412c1500
namespace f4m_1412c1500 {
extern void* DAT_145adc6d0[];

int FUN_1412c1500(void* object)
{
    int result = -1;
    void** array = DAT_145adc6d0;
    uint32_t i = 0;
    do
    {
        if (result != -1)
            break;
        if (*array == object)
            result = i;
        ++i;
        ++array;
    } while (i < 7);
    return result;
}
}   // namespace f4m_1412c1500

// @f4 0x1412c1680
namespace f4m_1412c1680 {
// UIUtils::GetPlayerHPGain: the health the player's active effects will still restore, summed over the effects whose
// conditions hold.

class Actor;
class MagicItem;

class TESObjectREFR;

class TESCondition
{
public:
    bool IsTrue(TESObjectREFR* apSubject, TESObjectREFR* apTarget) const;
};

class EffectSetting
{
public:
    bool CheckConditions(TESObjectREFR* apSubject, TESObjectREFR* apTarget);

    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x70); }
    bool QHideInUI() const { return ((QFlags() >> 15) & 1) != 0; }
};

class EffectItem
{
public:
    EffectSetting* QEffectSetting() const { return *reinterpret_cast<EffectSetting* const*>(reinterpret_cast<const char*>(this) + 0x10); }
    const TESCondition& QConditions() const { return *reinterpret_cast<const TESCondition*>(reinterpret_cast<const char*>(this) + 0x20); }
};

class ActiveEffect
{
public:

    MagicItem* QSpell() const { return *reinterpret_cast<MagicItem* const*>(reinterpret_cast<const char*>(this) + 0x48); }
    EffectItem* QEffect() const { return *reinterpret_cast<EffectItem* const*>(reinterpret_cast<const char*>(this) + 0x50); }
    float QMagnitude() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x78); }
    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x84); }
    bool QDispelled() const { return ((QFlags() >> 18) & 1) != 0; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    struct iterator
    {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& r) const { return p != r.p; }
    };
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;   // 00
    unsigned char ucIterating;                                               // 18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

};

class PlayerCharacter
{
public:
    MagicTarget& QMagicTarget() { return *reinterpret_cast<MagicTarget*>(reinterpret_cast<char*>(this) + 0x110); }
    TESObjectREFR* QRef() { return reinterpret_cast<TESObjectREFR*>(this); }
};

extern PlayerCharacter* DAT_145aa4388;   // the player

namespace UIUtils
{
    float GetEffectHPGain(MagicItem* apSpell, EffectItem* apEffect, float afMagnitude);
    float GetPlayerHPGain();
}

// src: PC_PDB_2019 0x1412c1680
float UIUtils::GetPlayerHPGain()
{
    float fTotal = 0.0f;
    ActiveEffectList* pList = DAT_145aa4388->QMagicTarget().GetActiveEffectList();
    if (pList)
    {
        ++pList->ucIterating;
        typedef BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::iterator It;
        for (It it = pList->DataA.ibegin(), itEnd = pList->DataA.iend(); it != itEnd; ++it)
        {
            EffectItem* pItem = it->get() ? it->get()->QEffect() : 0;
            if (pItem && !pItem->QEffectSetting()->QHideInUI()
                && pItem->QConditions().IsTrue(DAT_145aa4388->QRef(), DAT_145aa4388->QRef())
                && pItem->QEffectSetting()->CheckConditions(DAT_145aa4388->QRef(), DAT_145aa4388->QRef()))
            {
                fTotal += GetEffectHPGain(it->get()->QSpell(), pItem, it->get()->QMagnitude());
            }
        }
        --pList->ucIterating;
    }
    return fTotal;
}
}   // namespace f4m_1412c1680

// @f4 0x1412c1780
namespace f4m_1412c1780 {
extern void* DAT_145adc650;
extern void* DAT_145a67210;
extern uint8_t DAT_145adc648;
extern float DAT_14380ac00;
extern float DAT_14380ac04;

uint8_t FUN_1412c1780(uint32_t* a, uint32_t* b) {
    *b = 0;
    *a = 0;
    if (DAT_145adc650 == nullptr) {
        return 0;
    }
    void* host = DAT_145a67210;
    if (*(uint32_t*)((uint8_t*)host + 0x50) > 0) {
        *(float*)a = DAT_14380ac00;
        *(float*)b = DAT_14380ac04;
        return DAT_145adc648;
    }
    return 0;
}
}   // namespace f4m_1412c1780

// @f4 0x1412c17d0
namespace f4m_1412c17d0 {
extern void* DAT_145adc650;
extern void* DAT_145a67210;
extern uint8_t DAT_145adc648;
extern float DAT_145adc640;
extern float DAT_145adc644;

uint8_t FUN_1412c17d0(uint32_t* a, uint32_t* b) {
    *b = 0;
    *a = 0;
    if (DAT_145adc650 == nullptr) {
        return 0;
    }
    void* host = DAT_145a67210;
    if (*(uint32_t*)((uint8_t*)host + 0x50) > 0) {
        *(float*)a = DAT_145adc640;
        *(float*)b = DAT_145adc644;
        return DAT_145adc648;
    }
    return 0;
}
}   // namespace f4m_1412c17d0

// @f4 0x1412c1820
namespace f4m_1412c1820 {
extern void* DAT_145adc650;

void FUN_1412c1820(void* rcx)
{
    DAT_145adc650 = rcx;
}
}   // namespace f4m_1412c1820

// @f4 0x1412c1ce0
namespace f4m_1412c1ce0 {
extern "C" unsigned __int64 DAT_1458cf080;

// Operator() of the two capture objects used below.
extern "C" int FUN_1412c2580(void* captures, const void* element);
extern "C" int FUN_1412c26b0(void* captures, const void* form);

// Array of loose-mod container references: src: reasoned
struct LooseModArray {
    char pad0[8];
    const void** pBuffer;
    char pad10[8];
    uint32_t iSize;

    bool empty() const { return iSize == 0; }
    const void** begin() const { return empty() ? nullptr : pBuffer; }
    const void** end() const { return empty() ? nullptr : pBuffer + iSize; }
};

// One form array inside the data handler: src: reasoned
struct FormArray {
    void* pBuffer;
    uint32_t capacity;
    char padC[4];
    uint32_t iSize;

    bool empty() const { return iSize == 0; }
    const void** begin() const { return empty() ? nullptr : (const void**)pBuffer; }
    const void** end() const { return empty() ? nullptr : (const void**)pBuffer + iSize; }
};

struct DataHandler {
    char pad0[0xdd0];
    FormArray forms;
};

// References captured for the two scan helpers: src: reasoned
struct ModSlotCaptures {
    void* firstRef;
    void* secondRef;
    void* thirdRef;
    void* resultRef;
};

// UIUtils::ShouldShowModSlot  // src: PDB 1.10.155
bool FUN_1412c1ce0(const void* apKeyword, const void* apItem, const void* apStack,
                   const LooseModArray* arLooseModContainersA)
{
    bool result = false;
    bool bretVal = false;

    ModSlotCaptures captures;
    captures.firstRef = (void*)&apItem;
    captures.secondRef = (void*)&bretVal;
    captures.thirdRef = (void*)&apKeyword;

    const void** pMod = arLooseModContainersA->begin();
    const void** pModEnd = arLooseModContainersA->end();
    if (pMod != pModEnd) {
        do {
            if (FUN_1412c2580(&captures, pMod) != 1)
                break;
            ++pMod;
        } while (pMod != pModEnd);
        result = bretVal;
        if (result)
            goto done;
    }

    captures.firstRef = (void*)&apStack;
    captures.secondRef = (void*)&apKeyword;
    captures.thirdRef = (void*)&apItem;
    captures.resultRef = (void*)&bretVal;

    DataHandler* handler = (DataHandler*)DAT_1458cf080;
    const void** pForm = handler->forms.begin();
    const void** pFormEnd = handler->forms.end();
    if (pForm != pFormEnd) {
        do {
            if (*pForm != nullptr && FUN_1412c26b0(&captures, *pForm) == 0)
                break;
            ++pForm;
        } while (pForm != pFormEnd);
        return bretVal;
    }

done:
    return result;
}
}   // namespace f4m_1412c1ce0
