// src/f4staging/f4blk_140390000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include "BSSimpleList.h"
#include <emmintrin.h>

// @f4 0x140396010
namespace f4m_140396010 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140396010
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140394290(HashMap_140396010* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1403958f0(HashMap_140396010* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140396010(HashMap_140396010* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140394290(map, map->entries, hash, key, value, &existed))
    {
        FUN_1403958f0(map);
    }
}
}   // namespace f4m_140396010

// @f4 0x140396250
namespace f4m_140396250 {
struct QueueRecord
{
    void* payload;
};

struct QueuePage
{
    QueueRecord records[64];
    QueuePage* next;
};

struct QueueIterator
{
    QueueRecord* record;
    QueuePage* page;

    QueueIterator(QueueRecord* position, QueuePage* owner)
        : record(owner ? position : 0), page(owner) {}

    explicit QueueIterator(QueueRecord* finish) : record(finish), page(0) {}
};

struct PagedQueue
{
    QueuePage** appendLink;
    QueuePage* firstPage;
    QueuePage* freePages;
    QueuePage* lastPage;
    QueuePage* recycledPages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;

    QueueRecord* EndPosition(QueueRecord* finish) const
    {
        if (lastPage && finish >= lastPage->records + 64 && lastPage->next)
        {
            finish = lastPage->next->records;
        }
        return finish;
    }

    QueueIterator FUN_140396250() const;
};

QueueIterator PagedQueue::FUN_140396250() const
{
    QueueRecord* position = readCursor;
    QueueRecord* finish = writeCursor;
    const QueueIterator& iterator = position == finish
        ? QueueIterator(EndPosition(finish))
        : QueueIterator(position, firstPage);
    return iterator;
}
}   // namespace f4m_140396250

// @f4 0x140396300
namespace f4m_140396300 {
extern float DAT_145b5b6d0;
extern float DAT_145b5b6d4;

uint32_t FUN_140396300(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x24);
    if (!((static_cast<uint8_t>((value1 >> 3)) & 1) == 0)) {
        const float value2 = DAT_145b5b6d4;
        const float value3 = *reinterpret_cast<const float*>(arg1 + 0x20);
        *reinterpret_cast<float*>(arg1 + 0x20) = (value2 + value3);
        return (value1 >> 3);
    }
    const float value2 = DAT_145b5b6d0;
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x20);
    *reinterpret_cast<float*>(arg1 + 0x20) = (value2 + value3);
    return (value1 >> 3);
}
}   // namespace f4m_140396300

// @f4 0x140396340
namespace f4m_140396340 {
extern uint64_t DAT_145aa4288;

void FUN_140396340(uint64_t arg1)
{
    const uint64_t value1 = DAT_145aa4288;
    if ((value1 + 0xa0) == 0) {
        return;
    } else {
        uint64_t loopValue1 = (value1 + 0xa0);
        for (;;) {
            const uint64_t value161 = *reinterpret_cast<const uint64_t*>(loopValue1);
            if (!(value161 != arg1)) {
                *reinterpret_cast<uint32_t*>(value161 + 0x24) = (*reinterpret_cast<const uint32_t*>(value161 + 0x24) | 16);
            }
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x8);
            loopValue1 = value281;
            if (loopValue1 != 0) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_140396340

// @f4 0x140396370
namespace f4m_140396370 {
extern "C" void FUN_141b94ee0(void* self);
extern "C" void* DAT_142c84978;

struct ImageSpaceModifierInstanceForm_140396370 {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
    void* unk40;
    uint32_t unk48;
    uint32_t unk4c;
};

extern "C" ImageSpaceModifierInstanceForm_140396370* FUN_140396370(ImageSpaceModifierInstanceForm_140396370* self)
{
    FUN_141b94ee0(self);
    self->unk10 = 0;
    self->unk18 = nullptr;
    self->vtable = &DAT_142c84978;
    self->unk20 = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk28 = nullptr;
    self->unk30 = nullptr;
    self->unk38 = 0;
    self->unk40 = nullptr;
    self->unk48 = 0;
    return self;
}
}   // namespace f4m_140396370

// @f4 0x1403963c0
namespace f4m_1403963c0 {
// src: PC_PDB_2019 0x1403963c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiAVObject;
class TESImageSpaceModifier;

extern char DAT_142c84808[];
extern char DAT_142c84978[];

void* FUN_141b94ee0(void* self);

class ImageSpaceModifierInstanceForm
{
public:
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier*, float, NiAVObject*);

    uint8_t base00[0x10];   // NiObject (constructor 0x141b94ee0)
    float unk10;   // 10
    uint8_t pad14[0x4];
    void* unk18;   // 18
    uint64_t unk20;   // 20
    TESImageSpaceModifier* pImageSpaceMod;   // 28
    TESImageSpaceModifier* pLastImageSpaceMod;   // 30
    float fLastStrength;   // 38
    struct { uint64_t unk00; } spLastTarget;   // 40 NiPointer<NiAVObject>
    float fTransitionTime;   // 48
};

ImageSpaceModifierInstanceForm::ImageSpaceModifierInstanceForm(TESImageSpaceModifier* apMod, float afStrength, NiAVObject* apTarget)
{
    FUN_141b94ee0(this);
    unk10 = afStrength;
    *(void**)this = (void*)DAT_142c84808;
    (&unk18)[0] = (void*)apTarget;
    if (apTarget) {
        _InterlockedIncrement((long*)((uint8_t*)apTarget + 0x8));
    }
    pImageSpaceMod = apMod;
    unk20 = 0;
    *(void**)this = (void*)DAT_142c84978;
    pLastImageSpaceMod = 0;
    fLastStrength = 0.0f;
    (&spLastTarget.unk00)[0] = 0;
    fTransitionTime = 0.0f;
}
}   // namespace f4m_1403963c0

// @f4 0x140396520
namespace f4m_140396520 {
struct FUN_140396520_Object
{
    uint8_t unk00[0x20];
    float unk20;
    void* unk28;
};

extern "C" void FUN_14039abc0(void* rcx, float xmm1);

extern "C" void FUN_140396520(FUN_140396520_Object* rcx)
{
    void* obj = rcx->unk28;

    if (obj != nullptr)
    {
        float val = rcx->unk20;
        FUN_14039abc0(obj, val);
    }
}
}   // namespace f4m_140396520

// @f4 0x140396580
namespace f4m_140396580 {
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);

struct Cls_140396580 {
    uint8_t unk00[0x10];
    float unk10;
    uint8_t unk14[0x14];
    void* unk28;
    void* unk30;
};

extern "C" int FUN_140396580(Cls_140396580* self, char* buffer)
{
    const char* rdi;
    if (self->unk30 != nullptr) {
        if (self->unk28 != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(self->unk28);
            rdi = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(self->unk28);
        } else {
            rdi = "(nullptr)";
        }
        void* p = self->unk30;
        void** vtbl2 = *reinterpret_cast<void***>(p);
        const char* r = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(p);
        return FUN_1400431d0(buffer, 0x800, "B %s %s", rdi, r);
    }
    if (self->unk28 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(self->unk28);
        rdi = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(self->unk28);
    } else {
        rdi = "(nullptr)";
    }
    double d = static_cast<double>(self->unk10);
    return FUN_1400431d0(buffer, 0x800, "%s Str: %1.3f ", rdi, d);
}
}   // namespace f4m_140396580

// @f4 0x140396630
namespace f4m_140396630 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    Object4* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    Object2* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    uint8_t pad3c[0x4];
    Object5* m40; // +0x40
    float m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1(Object3*);
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};



unsigned char FUN_140396630(Object* apArg1, Object3* apArg2, float apArg3, float apArg4, Object6* apArg5)
{
    unsigned char value9;
    void* value3;
    Object5* value4;
    void* value;
    void* value2;
    void* result;
    Object4* value7;
    void* value6;
    void* result2;
    if (apArg1->m28 == 0 || apArg1->m28->m20 == 0)
    {
        if (!(apArg2 != 0 && apArg2->m20 != 0))
        {
            goto L_41;
        }
    }
    value9 = 0;
    goto L_c3;
    L_41: ;
    apArg1->m30 = apArg1->m28;
    apArg1->m38 = apArg1->m10;
    if ((void*)apArg1->m40 != (void*)apArg1->m18)
    {
        value3 = apArg1->m18;
        value4 = apArg1->m40;
        if (apArg1->m18 != 0)
        {
            value = apArg1->m18;
            value2 = apArg1->m40;
            _InterlockedIncrement((long*)&apArg1->m18->m8);
            value3 = value;
            value4 = (Object5*)value2;
        }
        apArg1->m40 = (Object5*)value3;
        if (value4 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value4->m8);
            if (count0 == 0)
            {
                result = value4->vf1(apArg2);
            }
        }
    }
    apArg1->m48 = apArg3;
    (*(float*)&apArg1->m10) = apArg4;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = (Object2*)apArg2;
    if ((void*)apArg1->m18 != (void*)apArg5)
    {
        value7 = apArg1->m18;
        if (apArg5 != 0)
        {
            value6 = apArg1->m18;
            _InterlockedIncrement((long*)&apArg5->m8);
            value7 = (Object4*)value6;
        }
        apArg1->m18 = (Object4*)apArg5;
        if (value7 != 0)
        {
            if (_InterlockedDecrement((long*)&value7->m8) == 0)
            {
                result2 = value7->vf1();
            }
        }
    }
    value9 = 1;
    L_c3: ;
    return value9;
}
}   // namespace f4m_140396630

// @f4 0x140396c50
namespace f4m_140396c50 {
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstance {
public:
  struct Methods {
    void *destructor;
    void (*DeleteThis)(ImageSpaceModifierInstance *);
    void *objectMethods[41];
    ImageSpaceModifierInstanceForm *(*GetInstanceForm)(
        ImageSpaceModifierInstance *);
  } *methods;
  long refCount;
  void Release() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      methods->DeleteThis(this);
  }
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
  char instanceState[24];
  TESImageSpaceModifier *pImageSpaceMod;

public:
  static void Stop(TESImageSpaceModifier *apMod);
};
template <class T> struct NiPointer {
  T *ptr;
};
typedef BSSimpleList<NiPointer<ImageSpaceModifierInstance>> InstanceList;
class TES {
public:
  char worldState[160];
  InstanceList modifiers;
};
extern TES *DAT_145aa4288;
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void *FUN_140106a20(void *, void *);
extern void FUN_140106170(InstanceList *);
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
// src: PC_PDB_2019 0x140396c50
void ImageSpaceModifierInstanceForm::Stop(TESImageSpaceModifier *apMod) {
  if (!apMod)
    return;
  InstanceList *head = &DAT_145aa4288->modifiers;
  while (head) {
    ImageSpaceModifierInstance *instance = head->m_item.ptr;
    if (instance && instance->methods->GetInstanceForm(instance) &&
        instance->methods->GetInstanceForm(instance)->pImageSpaceMod == apMod) {
      _InterlockedIncrement(&instance->refCount);
      InstanceList *next = head->m_pkNext;
      if (next || head->m_item.ptr) {
        InstanceList *node = head, *prev = head;
        while (node && node->m_item.ptr != instance) {
          prev = node;
          node = node->m_pkNext;
        }
        if (node) {
          if (node == head) {
            if (next) {
              head->m_pkNext = next->m_pkNext;
              FUN_140106a20(&head->m_item, &next->m_item);
              next->m_pkNext = 0;
              FUN_140106170(next);
              if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
              FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                            next, false);
            } else if (ImageSpaceModifierInstance *old = head->m_item.ptr) {
              head->m_item.ptr = 0;
              old->Release();
            }
          } else {
            prev->m_pkNext = node->m_pkNext;
            node->m_pkNext = 0;
            FUN_140106170(node);
            if (DAT_1438cce00 != 2)
              FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                          node, false);
          }
        }
      }
      instance->Release();
    } else
      head = head->m_pkNext;
  }
}
}   // namespace f4m_140396c50

// @f4 0x140396df0
namespace f4m_140396df0 {
// addr: 0x140396df0
// src: PC_PDB_2019 0x140396df0
// src: public symbol name, PC_PDB_2019 0x140396df0

// BSFixedString
struct BSFixedString_140396df0
{
    const char* pData;
};

// TESImageSpaceModifier
class TESImageSpaceModifier_140396df0
{
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void unused15() = 0;
    virtual void unused16() = 0;
    virtual void unused17() = 0;
    virtual void unused18() = 0;
    virtual void unused19() = 0;
    virtual void unused20() = 0;
    virtual void unused21() = 0;
    virtual void unused22() = 0;
    virtual void unused23() = 0;
    virtual void unused24() = 0;
    virtual void unused25() = 0;
    virtual void unused26() = 0;
    virtual void unused27() = 0;
    virtual void unused28() = 0;
    virtual void unused29() = 0;
    virtual void unused30() = 0;
    virtual void unused31() = 0;
    virtual void unused32() = 0;
    virtual void unused33() = 0;
    virtual void unused34() = 0;
    virtual void unused35() = 0;
    virtual void unused36() = 0;
    virtual void unused37() = 0;
    virtual void unused38() = 0;
    virtual void unused39() = 0;
    virtual void unused40() = 0;
    virtual void unused41() = 0;
    virtual void unused42() = 0;
    virtual void unused43() = 0;
    virtual void unused44() = 0;
    virtual void unused45() = 0;
    virtual void unused46() = 0;
    virtual void unused47() = 0;
    virtual void unused48() = 0;
    virtual void unused49() = 0;
    virtual void unused50() = 0;
    virtual void unused51() = 0;
    virtual void unused52() = 0;
    virtual void unused53() = 0;
    virtual void unused54() = 0;
    virtual void unused55() = 0;
    virtual void unused56() = 0;
    virtual void unused57() = 0;
    // name accessor
    virtual const char* GetName() = 0;
};

// operator==(BSFixedString const&, char const*)
bool FUN_141b42020(BSFixedString_140396df0 const& arLeft, const char* apRight);

// ImageSpaceModifierInstanceForm::Stop(TESImageSpaceModifier*)
void FUN_140396c50(TESImageSpaceModifier_140396df0* apMod);

// BSTArray<TESImageSpaceModifier*>
struct ModArray_140396df0
{
    TESImageSpaceModifier_140396df0** pData;
    char pad[8];
    uint32_t uiCount;

    TESImageSpaceModifier_140396df0** begin() const
    {
        TESImageSpaceModifier_140396df0** p = nullptr;
        if (uiCount)
            p = pData;
        return p;
    }
    TESImageSpaceModifier_140396df0** end() const
    {
        if (!uiCount)
            return nullptr;
        return pData + uiCount;
    }
};

// TESDataHandler
struct TESDataHandler_140396df0
{
    char pad0[0x920];
    ModArray_140396df0 mods;
};

extern TESDataHandler_140396df0* DAT_1458cf080;

// ImageSpaceModifierInstanceForm
class ImageSpaceModifierInstanceForm_140396df0
{
public:
    // Stop(BSFixedString const&)
    static void FUN_140396df0(BSFixedString_140396df0 const& arIModName);
};

void ImageSpaceModifierInstanceForm_140396df0::FUN_140396df0(BSFixedString_140396df0 const& arIModName)
{
    TESDataHandler_140396df0* pData = DAT_1458cf080;
    TESImageSpaceModifier_140396df0* pFound = nullptr;
    ModArray_140396df0 const& mods = pData->mods;
    TESImageSpaceModifier_140396df0** pFirst = mods.begin();
    TESImageSpaceModifier_140396df0** pLast = mods.end();
    for (; pFirst != pLast; ++pFirst)
    {
        TESImageSpaceModifier_140396df0* pMod = *pFirst;
        if (pMod != nullptr)
        {
            const char* pName = pMod->GetName();
            if (FUN_141b42020(arIModName, pName))
            {
                pFound = pMod;
                break;
            }
        }
    }

    FUN_140396c50(pFound);
}
}   // namespace f4m_140396df0

// @f4 0x140396ea0
namespace f4m_140396ea0 {
extern "C" {
void FUN_1400244d0(void* lock, int id);
extern void* DAT_1459d66c0;
extern uint32_t DAT_1459d66d8;
extern long DAT_1459d66dc;
}

void FUN_140396ea0(void* object)
{
    FUN_1400244d0(&DAT_1459d66d8, 0);
    long count = DAT_1459d66dc;
    DAT_1459d66c0 = object;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_1459d66d8 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1459d66dc, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_1459d66dc);
    }
}
}   // namespace f4m_140396ea0

// @f4 0x140396f00
namespace f4m_140396f00 {
extern "C" {
void FUN_1400244d0(void* lock, int id);
extern void* DAT_1459d66c8;
extern uint32_t DAT_1459d66d8;
extern long DAT_1459d66dc;
}

void FUN_140396f00(void* object)
{
    FUN_1400244d0(&DAT_1459d66d8, 0);
    long count = DAT_1459d66dc;
    DAT_1459d66c8 = object;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_1459d66d8 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1459d66dc, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_1459d66dc);
    }
}
}   // namespace f4m_140396f00

// @f4 0x140396f60
namespace f4m_140396f60 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern __int64 DAT_1459d66c0;
extern __int64 DAT_1459d66c8;
extern unsigned char DAT_1459d66d0[];
extern int DAT_1459d66d4;
extern unsigned char DAT_1459d66d8[];
extern unsigned char DAT_1459d66dc[];
extern __int64 DAT_145aa4288;
void FUN_1400244d0(__int64, int);
__int64 FUN_140396840(__int64, float, int);
void FUN_1403986c0(__int64, __int64, int, int);

__int64 FUN_140396f60(__int64 value, float x, __int64 unused)
{
    __int64 ptr2;
    __int64 ptr3;
    FUN_1400244d0((__int64)DAT_1459d66d8, 0);
    __int64 ptr = DAT_1459d66c8;
    if (ptr != 0) {
        ptr2 = ptr;
        _InterlockedIncrement((long*)((char*)ptr + 8));
        FUN_1403986c0(DAT_145aa4288 + 160, (__int64)&ptr2, 0, 0);
        if (ptr2 != 0) {
            if (_InterlockedDecrement((long*)((char*)ptr + 8)) == 0) {
                ptr3 = ptr2;
                *(__int64*)ptr3;
                ((VObject*)ptr3)->Unk_01();
            }
        }
    }
    __int64 ptr4 = DAT_1459d66c0;
    if (ptr4 != 0) {
        DAT_1459d66c8 = ptr4;
        *(int*)((char*)ptr4 + 0x24) &= -3;
        *(int*)((char*)DAT_1459d66c8 + 0x24) |= 4;
    } else {
        DAT_1459d66c8 = 0;
    }
    __int64 ptr5 = FUN_140396840(value, (float)0, 0);
    __int64 result = ptr5;
    DAT_1459d66c0 = ptr5;
    if (ptr5 != 0) {
        *(int*)((char*)ptr5 + 0x24) |= 2;
        result = DAT_1459d66c0;
        *(float*)DAT_1459d66d0 = x;
    } else {
        *(int*)DAT_1459d66d0 = 0;
    }
    unsigned int value2 = *(int*)DAT_1459d66dc;
    DAT_1459d66d4 = 0;
    if (value2 + -1 == 0) {
        *(int*)DAT_1459d66d8 = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)(__int64)DAT_1459d66dc, (long)0, (long)(int)value2);
        return result;
    }
    _InterlockedDecrement((long*)(__int64)DAT_1459d66dc);
    return result;
}
}   // namespace f4m_140396f60
