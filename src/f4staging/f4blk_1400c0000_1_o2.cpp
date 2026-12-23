// src/f4staging/f4blk_1400c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1400c1310
namespace f4m_1400c1310 {
typedef __int64 (*Callback)(__int64);
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__int64 FUN_140043110(__int64, int, __int64);
void FUN_140044040(__int64, __int64, int);
void FUN_1400cf8e0(__int64, __int64);
__int64 FUN_1400cfc50(__int64, __int64);
__int64 FUN_1401599b0(__int64);
void FUN_140575430(__int64, __int64, int);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
__int64 FUN_141b42900(__int64);

__int64 FUN_1400c1310(__int64 obj, __int64 obj2, __int64 value)
{
    struct Locals {
        __int64 first;
        int second;
        int unused;
    } locals;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 ptr;
    __int64 ptr2;
    __int64 value7;
    __int64 ptr3;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    __int64 result;
    __int64 value11;
    __int64 value12;
    value2 = *(__int64*)obj2;
    value3 = 1;
    if ((unsigned short)value3 > *(unsigned short*)((char*)obj2 + 0xa)) {
        value4 = FUN_140043110(obj2, (unsigned int)value3, obj2);
        value5 = 65535;
        value6 = (unsigned int)((unsigned __int64)value4 <= (unsigned __int64)value5 ? (unsigned short)value4 : (unsigned short)value5);
        *(unsigned short*)((char*)obj2 + 0xa) = (unsigned short)value6;
        value3 = (unsigned __int64)value6 < (unsigned __int64)value3 ? (unsigned int)value6 : (unsigned int)value3;
    }
    ptr = *(__int64*)obj2;
    if (ptr != 0) {
        if (value3 != 0) {
            *(unsigned char*)ptr = 0;
            *(unsigned short*)((char*)obj2 + 8) = 0;
        } else {
            *(__int64*)obj2 = 0;
            *(int*)((char*)obj2 + 8) = 0;
        }
        if (value2 != *(__int64*)obj2) {
            if (value2 != 0) {
                if (*(int*)DAT_1438cce00 != 2) {
                    FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                }
                FUN_141b0f2e0((__int64)DAT_1438cc980, value2, 0);
            }
        }
    }
    ptr2 = *(__int64*)((char*)obj + 0x20);
    if (ptr2 != 0) {
        value7 = ((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr2 + 0x20) + 0x40))(ptr2 + 32);
        FUN_140044040(obj2, value7, 0);
        if (value == 0) goto done2;
        ptr3 = FUN_1401599b0(value);
        locals.first = 0;
        locals.second = (unsigned int)0;
        if (ptr3 != 0) {
            if (*(unsigned char*)ptr3 != 0) {
                FUN_140044040((__int64)&locals, ptr3, 0);
            }
        }
        FUN_1400cf8e0(obj2, (__int64)&locals);
        value8 = locals.first;
        if (value8 == 0) goto done2;
        if (*(int*)DAT_1438cce00 != 2) {
            FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
        }
        FUN_141b0f2e0((__int64)DAT_1438cc980, value8, 0);
        goto done2;
    }
    if (*(__int64*)((char*)obj + 0x28) == 0) {
        if (*(int*)((char*)obj + 0x30) == -2) {
            value9 = FUN_141b42900(obj + 24);
            goto done;
        }
    }
    if (value == 0) goto done2;
    value9 = FUN_1401599b0(value);
    done:
    FUN_140044040(obj2, value9, 0);
    done2:
    value10 = *(__int64*)((char*)obj + 0x28);
    if (value10 != 0) {
        FUN_140575430(obj2, value10, (unsigned int)*(int*)((char*)obj + 0x30));
    }
    result = *(__int64*)((char*)obj + 0x38);
    if (result != 0) {
        value11 = (__int64)&value12;
        value12 = result;
        result = FUN_1400cfc50(obj2, value11);
    }
    return result;
}
}   // namespace f4m_1400c1310

// @f4 0x1400c14f0
namespace f4m_1400c14f0 {
class BGSMessage;
class TESQuest;
class TESForm;
class BSFixedString;
class BSTArrayHeapAllocator;
template <class T1, class T2> class BSTTuple;
template <class T, class Allocator> class BSTArray;

// Case-sensitive pooled string handle.
class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    const char* QString() const;
    BSFixedStringCS& operator<<(const char* apString);

    const char* pString;
};

// Base of every extra data node in an ExtraDataList.
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned char ucType;
};

class ExtraTextDisplayData : public BSExtraData
{
public:
    BSFixedStringCS DisplayName;
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
    unsigned int uiOwnerInstance;
    BSTArray<BSTTuple<BSFixedString, TESForm*>, BSTArrayHeapAllocator>* pTextPairA;
    unsigned short usCustomNameLength;

protected:
    void StripCustomNameSuffix();
};

// Cuts the display name back to its first usCustomNameLength characters (at most MAX_PATH - 1).
// src: PC_PDB_2019 0x1400c14f0
void ExtraTextDisplayData::StripCustomNameSuffix()
{
    if (pDisplayNameText == 0 && pOwnerQuest == 0 && uiOwnerInstance == 0xFFFFFFFE)
    {
        unsigned short customName = usCustomNameLength;
        if (DisplayName.QLength() > customName)
        {
            char acBuffer[260];
            size_t uiLength = (unsigned int)(customName >= sizeof(acBuffer) - 1 ? sizeof(acBuffer) - 1 : customName);
            strncpy_s(acBuffer, uiLength + 1, DisplayName.QString(), uiLength);
            acBuffer[uiLength] = '\0';
            DisplayName << acBuffer;
        }
    }
}
}   // namespace f4m_1400c14f0

// @f4 0x1400c1590
namespace f4m_1400c1590 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_1400c1590(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400c1590(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400c1590

// @f4 0x1400c15b0
namespace f4m_1400c15b0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class RefCounted_1400c15b0
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long count;
};

struct ArrowEntry_1400c15b0
{
    RefCounted_1400c15b0* object;
    char pad[0x10];
    ~ArrowEntry_1400c15b0() throw()
    {
        RefCounted_1400c15b0* p = object;
        if (p && AtomicDecrement(&p->count) == 0)
            p->DeleteThis();
    }
};

void FUN_1400dc560(ArrowEntry_1400c15b0* entry);

class ArrowArray_1400c15b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~ArrowArray_1400c15b0() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                ArrowEntry_1400c15b0* e = (ArrowEntry_1400c15b0*)data;
                uint64_t i = n;
                do {
                    e->~ArrowEntry_1400c15b0();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;        // 0x08
};

// src: RTTI (vtable ??_7ExtraAttachedArrows3D@@6B@)
class ExtraAttachedArrows3D : public BSExtraData
{
public:
    virtual ~ExtraAttachedArrows3D() throw();

    char pad10[8];
    ArrowArray_1400c15b0 arrows;    // 0x18
};

ExtraAttachedArrows3D::~ExtraAttachedArrows3D() throw()
{
    for (uint32_t i = 0; i < arrows.size; ++i)
        FUN_1400dc560(&((ArrowEntry_1400c15b0*)arrows.data)[i]);
}
}   // namespace f4m_1400c15b0

// @f4 0x1400c1670
namespace f4m_1400c1670 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x18];
    Element* unknown018;
    uint8_t unknown020[0x8];
    uint32_t unknown028;
    uint8_t unknown02c[0x4];
    uint16_t unknown030;
    uint16_t unknown032;
};

bool FUN_1400c1b10(Element* element, uint32_t flags, uint32_t source);

void FUN_1400c1670(Object* object, uint32_t flags, uint32_t source)
{
    Element* element = &object->unknown018[object->unknown030];
    if (FUN_1400c1b10(element, flags, source))
    {
        if (++object->unknown032 == object->unknown028)
            object->unknown032 = 0;
    }
    if (++object->unknown030 == object->unknown028)
        object->unknown030 = 0;
}
}   // namespace f4m_1400c1670

// @f4 0x1400c1930
namespace f4m_1400c1930 {
struct ExtraAttachedArrows3D;
struct Object2;
struct BGSSaveFormBuffer;

struct ExtraAttachedArrows3D
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    unsigned short usNextStorage; // +0x30
    unsigned short usOldestStorage; // +0x32
};

struct Object2
{
    void* m0; // +0x0
};

struct BGSSaveFormBuffer
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

void* FUN_1400c1da0(void*, void*);
void* FUN_140d09c70(void*, int);
void* FUN_140d0a110(void*, int);

void FUN_1400c1930(ExtraAttachedArrows3D* apThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    int value;
    if (&apThis->m18 != 0)
    {
        value = apThis->m28;
    }
    else
    {
        value = 0;
    }
    FUN_140d09c70(apSaveGameBuffer, value);
    __int64 value7 = 0;
    unsigned __int64 value8 = value;
    if (value != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)value;
        do
        {
            Object2* sub = (Object2*)&apThis->m18;
            FUN_1400c1da0((uint8_t*)sub->m0 + cur, apSaveGameBuffer);
            cur = cur + 0x18;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value7 = cur;
        value8 = cur2;
    }
    int value12 = apSaveGameBuffer->m14 + 2;
    int value13 = apThis->usNextStorage;
    if (((unsigned int)(apSaveGameBuffer->m14 + 2)) > apSaveGameBuffer->m10)
    {
        int value9 = apSaveGameBuffer->m14 + 2;
        int value10 = apThis->usNextStorage;
        FUN_140d0a110(apSaveGameBuffer, apSaveGameBuffer->m14 + 2);
        value12 = value9;
        value13 = value10;
    }
    void* value15 = apSaveGameBuffer->m8;
    (*(unsigned short*)((uint8_t*)apSaveGameBuffer->m8 + ((unsigned int)apSaveGameBuffer->m14))) = value13;
    apSaveGameBuffer->m14 = value12;
    int value18 = apThis->usOldestStorage;
    if (((unsigned int)(value12 + 2)) > apSaveGameBuffer->m10)
    {
        int value16 = apThis->usOldestStorage;
        FUN_140d0a110(apSaveGameBuffer, value12 + 2);
        value18 = value16;
    }
    (*(unsigned short*)((uint8_t*)apSaveGameBuffer->m8 + ((unsigned int)apSaveGameBuffer->m14))) = value18;
    apSaveGameBuffer->m14 = value12 + 2;
}
}   // namespace f4m_1400c1930

// @f4 0x1400c1a00
namespace f4m_1400c1a00 {
// One 0x18-byte serialized element.  src: reasoned name
struct Element {
    char data[0x18];
};

// The object rebuilt from the stream.  src: reasoned name
struct Object {
    char pad00[0x18];
    Element* elements;    // +0x18
    char pad20[0x10];
    uint16_t field30;     // +0x30
    uint16_t field32;     // +0x32
};

extern "C" int32_t FUN_140d06dc0(void* reader);
extern "C" void FUN_1400b6710(Element** elements, uint32_t count);
extern "C" void FUN_1400c1fb0(Element* element, void* reader);
extern "C" void FUN_140d06e20(void* reader, void* destination, uint32_t size, uint32_t size2);

// Reads the element array and the two trailing words from the stream.
// src: reasoned name
void FUN_1400c1a00(Object* self, void* reader)
{
    uint32_t count = (uint32_t)FUN_140d06dc0(reader);
    FUN_1400b6710(&self->elements, count);

    if (count != 0) {
        uint64_t offset = 0;
        uint64_t remaining = count;
        do {
            FUN_1400c1fb0((Element*)((char*)self->elements + offset), reader);
            offset += sizeof(Element);
        } while (--remaining != 0);
    }

    FUN_140d06e20(reader, &self->field30, 2, 2);
    FUN_140d06e20(reader, &self->field32, 2, 2);
}
}   // namespace f4m_1400c1a00

// @f4 0x1400c1ab0
namespace f4m_1400c1ab0 {
struct Elem_1400c1ab0 { char pad[0x18]; };

void FUN_1400c21f0(Elem_1400c1ab0* elem, void* arg);

struct Holder_1400c1ab0
{
    char pad00[0x18];
    Elem_1400c1ab0* data;             // 0x18
    char pad20[8];
    uint32_t size;                    // 0x28

    Elem_1400c1ab0* begin() const { return size == 0 ? 0 : data; }
    Elem_1400c1ab0* end() const { return size == 0 ? 0 : data + size; }

    void FUN_1400c1ab0(void* arg);
};

void Holder_1400c1ab0::FUN_1400c1ab0(void* arg)
{
    Elem_1400c1ab0* it = begin();
    Elem_1400c1ab0* last = end();
    for (; it != last; ++it)
        FUN_1400c21f0(it, arg);
}
}   // namespace f4m_1400c1ab0

// @f4 0x1400c1b10
namespace f4m_1400c1b10 {
// src: PC_PDB_2019 0x1400c1b10
// bool ExtraAttachedArrows3D::DataItem::ReplaceWith(NiAVObject* apNew3D, BGSProjectile* apSource)
// (Shared/ExtraData/ExtraDataObjects.cpp): in the extra-data memory context, detaches the arrow's old 3D from
// its parent (if it is attached), then stores the new 3D, the time and the source projectile, or clears the
// item when either is missing. Returns whether the item held an arrow before.

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    long m_uiRefCount;   // 08
};

class NiNode;

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject : public NiRefObject
{
public:
    char unk10[0x28 - 0x10];
    NiNode* m_pkParent;   // 28
};

// src: modding community (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* old = m_pObject;
        if (old != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSProjectile;

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueNodeDetach(NiAVObject* __restrict apObject);
};

extern TaskQueueInterface* DAT_145ac64f0;   // TaskQueueInterface singleton

// src: PC_PDB_2019 (ExtraAttachedArrows3D::DataItem)
class ExtraAttachedArrows3D
{
public:
    class DataItem
    {
    public:
        bool ReplaceWith(NiAVObject* apNew3D, BGSProjectile* apSource) throw();

        NiPointer<NiAVObject> spArrow3D;    // 00
        unsigned __int64 uiTimeStamp;       // 08
        BGSProjectile* pSource;             // 10
    };
};

bool ExtraAttachedArrows3D::DataItem::ReplaceWith(NiAVObject* apNew3D, BGSProjectile* apSource) throw()
{
    MemoryContextScope scope(0x5e);
    bool bReplaced = false;
    if (spArrow3D) {
        bReplaced = true;
        if (spArrow3D->m_pkParent)
            DAT_145ac64f0->QueueNodeDetach(spArrow3D);
    }

    if (apNew3D && apSource) {
        spArrow3D = apNew3D;
        uiTimeStamp = GetTickCount64();
        pSource = apSource;
    } else {
        spArrow3D = 0;
        uiTimeStamp = 0;
        pSource = 0;
    }
    return bReplaced;
}
}   // namespace f4m_1400c1b10

// @f4 0x1400c1c00
namespace f4m_1400c1c00 {
// src: timed latch — reports whether an accumulated interval has reached its limit.
extern "C" __declspec(dllimport) unsigned __int64 GetTickCount64(void);

extern float DAT_142c4b1ec;
extern float DAT_1436d2e88;
extern float DAT_142c54438;

struct TimeoutTracker {
    void* unk00;
    unsigned __int64 lastTick;   // offset 8
};

bool FUN_1400c1c00(TimeoutTracker* tracker)
{
    __int64 delta = (__int64)(GetTickCount64() - tracker->lastTick);
    float elapsed = (float)delta;
    if (delta < 0)
        elapsed += DAT_142c4b1ec;
    return elapsed >= DAT_142c54438 * DAT_1436d2e88;
}
}   // namespace f4m_1400c1c00

// @f4 0x1400c1d50
namespace f4m_1400c1d50 {
// The flag word of a scene object. Individual bits are read through Flags,
// while fade transitions update the whole word through Flags64.
union NiFlags
{
    unsigned int Flags;
    unsigned __int64 Flags64;
};

struct NiAVObject
{
    virtual void Reserved0() {}
    virtual void Reserved1() {}
    virtual void Reserved2() {}
    virtual void Reserved3() {}
    virtual void Reserved4() {}
    virtual void Reserved5() {}
    virtual NiAVObject* IsFadeNode() { return nullptr; }

    char pad[0x100];
    NiFlags m_uFlags;
};

struct DataItem
{
    NiAVObject* m_pObject;
};

// ExtraAttachedArrows3D::DataItem::FadeOut  // src: PDB 1.10.155
void FUN_1400c1d50(DataItem* item)
{
    NiAVObject* pObject = item->m_pObject;
    if (pObject != nullptr)
    {
        unsigned __int64 flags = pObject->m_uFlags.Flags64;
        if ((unsigned char)(flags >> 0xE) & 1)
        {
            NiAVObject* fadeNode = pObject->IsFadeNode();
            if (fadeNode != nullptr)
            {
                fadeNode->m_uFlags.Flags64 &= ~0x8000ULL;
                fadeNode->m_uFlags.Flags64 |= 0x4000000000ULL;
            }
        }
    }
}
}   // namespace f4m_1400c1d50

// @f4 0x1400c1da0
namespace f4m_1400c1da0 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

// src: PC_PDB_2019 (NiPoint4)
class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};

// src: PC_PDB_2019 (NiMatrix3: three NiPoint4 rows)
class NiMatrix3
{
public:
    NiPoint4 entry[3];
};

// src: PC_PDB_2019
class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};

class NiNode;

// src: PC_PDB_2019 (vtable slots from the code)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    volatile long m_uiRefCount;     // 08
    uint8_t pad0c[0x28 - 0x0c];
    NiNode* m_pkParent;             // 28
    NiTransform m_kLocal;           // 30
};

// src: PC_PDB_2019
class bhkNPCollisionObject;

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

int GetCollisionObjectIndexInSceneGraph(NiAVObject* apRoot, bhkNPCollisionObject* apCollisionObject, bool abArg3,
                                        bool abArg4, bool abArg5);

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PC_PDB_2019 (vtable slots from the code)
class TESObjectREFR : public TESForm
{
public:
    virtual void vr01();
    virtual void vr02();
    virtual void vr03();
    virtual void vr04();
    virtual void vr05();
    virtual void vr06();
    virtual void vr07();
    virtual void vr08();
    virtual void vr09();
    virtual void vr0a();
    virtual void vr0b();
    virtual void vr0c();
    virtual void vr0d();
    virtual void vr0e();
    virtual void vr0f();
    virtual void vr10();
    virtual void vr11();
    virtual void vr12();
    virtual void vr13();
    virtual void vr14();
    virtual void vr15();
    virtual void vr16();
    virtual void vr17();
    virtual void vr18();
    virtual void vr19();
    virtual void vr1a();
    virtual void vr1b();
    virtual void vr1c();
    virtual void vr1d();
    virtual void vr1e();
    virtual void vr1f();
    virtual void vr20();
    virtual void vr21();
    virtual void vr22();
    virtual void vr23();
    virtual void vr24();
    virtual void vr25();
    virtual void vr26();
    virtual void vr27();
    virtual void vr28();
    virtual void vr29();
    virtual void vr2a();
    virtual void vr2b();
    virtual void vr2c();
    virtual void vr2d();
    virtual void vr2e();
    virtual void vr2f();
    virtual void vr30();
    virtual void vr31();
    virtual void vr32();
    virtual void vr33();
    virtual void vr34();
    virtual void vr35();
    virtual void vr36();
    virtual void vr37();
    virtual void vr38();
    virtual void vr39();
    virtual void vr3a();
    virtual void vr3b();
    virtual void vr3c();
    virtual void vr3d();
    virtual void vr3e();
    virtual void vr3f();
    virtual void vr40();
    virtual void vr41();
    virtual void vr42();
    virtual void vr43();
    virtual void vr44();
    virtual void vr45();
    virtual void vr46();
    virtual void vr47();
    virtual void vr48();
    virtual void vr49();
    virtual void vr4a();
    virtual void vr4b();
    virtual void vr4c();
    virtual void vr4d();
    virtual void vr4e();
    virtual void vr4f();
    virtual void vr50();
    virtual void vr51();
    virtual void vr52();
    virtual void vr53();
    virtual void vr54();
    virtual void vr55();
    virtual void vr56();
    virtual void vr57();
    virtual void vr58();
    virtual void vr59();
    virtual void vr5a();
    virtual void vr5b();
    virtual void vr5c();
    virtual void vr5d();
    virtual void vr5e();
    virtual void vr5f();
    virtual void vr60();
    virtual void vr61();
    virtual void vr62();
    virtual void vr63();
    virtual void vr64();
    virtual void vr65();
    virtual void vr66();
    virtual void vr67();
    virtual void vr68();
    virtual void vr69();
    virtual void vr6a();
    virtual void vr6b();
    virtual void vr6c();
    virtual void vr6d();
    virtual void vr6e();
    virtual void vr6f();
    virtual void vr70();
    virtual void vr71();
    virtual void vr72();
    virtual void vr73();
    virtual void vr74();
    virtual void vr75();
    virtual void vr76();
    virtual void vr77();
    virtual void vr78();
    virtual void vr79();
    virtual void vr7a();
    virtual void vr7b();
    virtual void vr7c();
    virtual void vr7d();
    virtual void vr7e();
    virtual void vr7f();
    virtual void vr80();
    virtual void vr81();
    virtual void vr82();
    virtual void vr83();
    virtual void vr84();
    virtual void vr85();
    virtual void vr86();
    virtual void vr87();
    virtual void vr88();
    virtual void vr89();
    virtual void vr8a();
    virtual NiAVObject* Get3D() const;                     // slot 0x8c (MSVC orders overloads in reverse)
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 0x8b
};

// src: PC_PDB_2019
class PlayerCharacter : public TESObjectREFR
{
};

extern TESObjectREFR* DAT_1459d6fd0;   // the player reference
extern PlayerCharacter* DAT_145aa4388; // the player

// src: PC_PDB_2019 (vtable slots from the code)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual void vb01();
    virtual void vb02();
    virtual TESObjectREFR* GetReference() const;   // slot 3 (src: reasoned name)

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);
    void SaveData(const NiMatrix3* apMatrix, uint32_t auiSize, uint32_t auiFlags);

    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PC_PDB_2019
class BGSProjectile : public TESForm
{
};

// src: PC_PDB_2019
class ExtraAttachedArrows3D
{
public:
    // src: PC_PDB_2019
    class DataItem
    {
    public:
        void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

        // Index of the arrow's collision object in the root's scene graph.  src: reasoned name
        bool GetArrowIndex(NiAVObject* apRoot3D, uint16_t& arIndex) const
        {
            bool bfound = false;
            if (spArrow3D.m_pObject && apRoot3D) {
                const int iindex = GetCollisionObjectIndexInSceneGraph(
                    apRoot3D, bhkUtilFunctions::FindFirstCollisionObject((NiAVObject*)spArrow3D->m_pkParent), true,
                    true, true);
                arIndex = (uint16_t)iindex;
                bfound = iindex >= 0;
            }
            return bfound;
        }

        NiPointer<NiAVObject> spArrow3D;    // 00
        uint64_t uiTimeStamp;               // 08
        BGSProjectile* pSource;             // 10
    };
};

// The reference's current 3D (the player's third-person 3D).  src: reasoned name
inline NiAVObject* GetCurrent3D(const TESObjectREFR* apRef)
{
    NiAVObject* p3D;
    if (apRef) {
        if (apRef == DAT_1459d6fd0)
            p3D = DAT_145aa4388->Get3D(false);
        else
            p3D = apRef->Get3D();
    } else {
        p3D = 0;
    }
    return p3D;
}

// src: PC_PDB_2019 0x1400c1da0
void ExtraAttachedArrows3D::DataItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(pSource, 0);
    if (pSource) {
        uint16_t usindex;
        bool bvalid = false;
        if (spArrow3D.m_pObject) {
            NiAVObject* proot3D = GetCurrent3D(apSaveGameBuffer->GetReference());
            bvalid = GetArrowIndex(proot3D, usindex);
        }
        if (!bvalid)
            usindex = 0xffff;
        apSaveGameBuffer->Write(usindex);
        if (bvalid) {
            const uint64_t ielapsed = GetTickCount64() - uiTimeStamp;
            apSaveGameBuffer->Write(ielapsed);
            apSaveGameBuffer->Write(spArrow3D->m_kLocal.m_Translate);
            apSaveGameBuffer->SaveData(&spArrow3D->m_kLocal.m_Rotate, sizeof(NiMatrix3), 0);
            const float fscale = spArrow3D->m_kLocal.m_fScale;
            apSaveGameBuffer->Write(fscale);
        }
    }
}
}   // namespace f4m_1400c1da0

// @f4 0x1400c1fb0
namespace f4m_1400c1fb0 {
// src: PC_PDB_2019
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization fence (2 = ready)


// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
};

// src: reasoned name (Gamebryo absolute value helper)
inline float NiAbs(float afValue)
{
    return afValue < 0.0f ? -afValue : afValue;
}

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

// src: PC_PDB_2019 (NiPoint4)
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }

    void Set(float afX, float afY, float afZ, float afW)
    {
        x = afX;
        y = afY;
        z = afZ;
        w = afW;
    }

    float x, y, z, w;
};

// src: PC_PDB_2019 (NiMatrix3: three NiPoint4 rows)
class NiMatrix3
{
public:
    NiPoint4 entry[3];
};

// src: PC_PDB_2019
class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    void LoadData(NiMatrix3* apMatrix, uint32_t auiSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: symbol map (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// src: RTTI (BGSProjectile)
class BGSProjectile : public TESForm
{
};

// Reads a form ID and looks the form up.  src: reasoned name
template <class T>
T* LoadFormPointer(BGSLoadGameBuffer* apBuffer)
{
    uint32_t uiformID = 0;
    apBuffer->LoadFormID(uiformID);
    return dynamic_cast<T*>(TESForm::GetFormByNumericID(uiformID));
}

// src: PC_PDB_2019 (NiRefObject; vtable slots from the code)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();      // slot 1

    volatile long m_uiRefCount;     // 08
    uint8_t pad0c[0x30 - 0x0c];
    NiTransform m_kLocal;           // 30
    uint8_t pad70[0x110 - 0x70];
    uint64_t uiUserIndex;           // 110 (src: reasoned name)
    uint8_t pad118[0x120 - 0x118];
};

// src: PC_PDB_2019
class NiNode : public NiAVObject
{
public:
    NiNode* FUN_141b98920(uint32_t auiChildArraySize);   // the NiNode(uint32_t) constructor

    uint8_t pad120[0x140 - 0x120];
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019
class ExtraAttachedArrows3D
{
public:
    // src: PC_PDB_2019
    class DataItem
    {
    public:
        void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

        NiPointer<NiAVObject> spArrow3D;    // 00
        uint64_t uiTimeStamp;               // 08
        BGSProjectile* pSource;             // 10
    };
};

// src: PC_PDB_2019 0x1400c1fb0
void ExtraAttachedArrows3D::DataItem::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    pSource = LoadFormPointer<BGSProjectile>(apLoadGameBuffer);
    if (pSource) {
        uint16_t usindex;
        apLoadGameBuffer->LoadDataEndian(&usindex, sizeof(usindex), sizeof(usindex));
        if (usindex < 0xffff) {
            apLoadGameBuffer->LoadDataEndian(&uiTimeStamp, sizeof(uiTimeStamp), sizeof(uiTimeStamp));
            void* pmemory = MemoryManagerAccess::Get().Allocate(sizeof(NiNode), 16, true);
            spArrow3D = pmemory ? ((NiNode*)pmemory)->FUN_141b98920(0) : 0;
            NiPoint3 translate;
            apLoadGameBuffer->LoadDataEndian(&translate, sizeof(translate), sizeof(float));
            NiMatrix3 rotate;
            apLoadGameBuffer->LoadData(&rotate, sizeof(rotate));
            float fscale;
            apLoadGameBuffer->LoadDataEndian(&fscale, sizeof(fscale), sizeof(fscale));
            spArrow3D->uiUserIndex = usindex;
            spArrow3D->m_kLocal.m_Translate = translate;
            spArrow3D->m_kLocal.m_Rotate = rotate;
            spArrow3D->m_kLocal.m_fScale = NiAbs(fscale);
            return;
        }
    }
    spArrow3D = 0;
    uiTimeStamp = 0;
    pSource = 0;
}
}   // namespace f4m_1400c1fb0
