// src/f4staging/f4blk_140f50000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140f56030
namespace f4m_140f56030 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140f56030(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f56030

// @f4 0x140f56070
namespace f4m_140f56070 {
void FUN_1400115b0(void* apArg1);

int FUN_140f56070(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f56070

// @f4 0x140f560b0
namespace f4m_140f560b0 {
struct Form_140f560b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f560b0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f560b0** form);

struct Functor_140f560b0
{
    const uint8_t* formType;
    Collector_140f560b0** collector;

    uint32_t operator()(Form_140f560b0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f560b0(Functor_140f560b0* self, Form_140f560b0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f560b0

// @f4 0x140f560e0
namespace f4m_140f560e0 {
extern "C" int FUN_140f55a00(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_140f560e0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_140f560e0 {
    uint32_t* ptr;
    UInt32EndIter_140f560e0(const UInt32Array_140f560e0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_140f560e0() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_140f560e0::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_140f560e0(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_140f55a00(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140f560e0

// @f4 0x140f56250
namespace f4m_140f56250 {
extern "C" int FUN_140f55cc0(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_140f56250 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_140f56250 {
    uint32_t* ptr;
    UInt32EndIter_140f56250(const UInt32Array_140f56250* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_140f56250() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_140f56250::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_140f56250(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_140f55cc0(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140f56250

// @f4 0x140f563c0
namespace f4m_140f563c0 {
extern "C" int FUN_140f55b40(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_140f563c0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_140f563c0 {
    uint32_t* ptr;
    UInt32EndIter_140f563c0(const UInt32Array_140f563c0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_140f563c0() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_140f563c0::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_140f563c0(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_140f55b40(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140f563c0

// @f4 0x140f56530
namespace f4m_140f56530 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FleePackage;

void FUN_140f53e90(FleePackage* object);  // FleePackage's destructor

// src: RTTI (slot 0 of FleePackage's vtable, .?AVFleePackage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FleePackage* object, unsigned int flags)
{
    FUN_140f53e90(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f56530

// @f4 0x140f56600
namespace f4m_140f56600 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPathingAvoidNodeArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 36  /* sizeof(BSPathingAvoidNode) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 36  /* sizeof(BSPathingAvoidNode) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140f56600

// @f4 0x140f56700
namespace f4m_140f56700 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f56700(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f56700

// @f4 0x140f56750
namespace f4m_140f56750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f56750(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f56750

// @f4 0x140f567f0
namespace f4m_140f567f0 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Src_140f567f0 {
    uint8_t unk00[8];
    float unk08;
    uint32_t unk0c;
    uint8_t unk10;
};

struct Dst_140f567f0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_140f567f0(Src_140f567f0* src, Dst_140f567f0* dst)
{
    uint32_t idx = dst->size;
    float f = src->unk08;
    idx += 4;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint32_t v = src->unk0c;
    idx += 4;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v;
    dst->size = idx;

    uint8_t b = src->unk10;
    ++idx;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    dst->data[dst->size] = b;
    dst->size = idx;
}
}   // namespace f4m_140f567f0

// @f4 0x140f568a0
namespace f4m_140f568a0 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
};

void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_140f568a0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d06e20(auiArg1, &apThis->k8, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->kc, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k10, 1, 1);
}
}   // namespace f4m_140f568a0

// @f4 0x140f56900
namespace f4m_140f56900 {
extern "C" uint8_t DAT_142d4ac18;
extern "C" uint32_t DAT_1438cce04;
extern "C" float DAT_143719450;

struct GuardActorPackageData_140f56900 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    float unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
};

extern "C" GuardActorPackageData_140f56900* FUN_140f56900(GuardActorPackageData_140f56900* self)
{
    self->vtable = &DAT_142d4ac18;
    self->unk08 = 0;
    self->unk0c = DAT_1438cce04;
    self->unk10 = 0;
    GuardActorPackageData_140f56900* result = self;
    float f = DAT_143719450;
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk14 = f;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    return result;
}
}   // namespace f4m_140f56900

// @f4 0x140f56950
namespace f4m_140f56950 {
struct Object;
class Type1_20;
class Type2_18;
class Type3_28;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Type2_18* p18;
	Type1_20* p20;
	Type3_28* p28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

class Type1_20
{

public:
	virtual void V0(unsigned int);
};

class Type2_18
{

public:
	virtual void V0(unsigned int);
};

class Type3_28
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d4ac18[];
void FUN_1407293e0(unsigned __int64);
void FUN_141b0f450(void*, void*);
void FUN_140e228d0(Object*);

void FUN_140f56950(Object* apThis)
{
	unsigned __int64 v0 = apThis->u30;
	apThis->pVtable = DAT_142d4ac18;
	if (v0)
	{
	FUN_1407293e0(v0);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	Type1_20* v1 = apThis->p20;
	apThis->u30 = 0;
	if (v1)
	{
	v1->V0(1);
	}
	Type2_18* v2 = apThis->p18;
	apThis->u38 = 0;
	if (v2)
	{
	v2->V0(1);
	}
	Type3_28* v3 = apThis->p28;
	apThis->u38 = 0;
	if (v3)
	{
	v3->V0(1);
	}
	apThis->u38 = 0;
	FUN_140e228d0(apThis);
}
}   // namespace f4m_140f56950

// @f4 0x140f56a10
namespace f4m_140f56a10 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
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
public:
    uint8_t pad18[0x30 - 0x18];
};

class IAIWorldLocation;

// src: symbol map (IAIWorldLocationSaveLoadUtils::SaveGame)
namespace IAIWorldLocationSaveLoadUtils
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const IAIWorldLocation* apLocation);
}

// src: PC_PDB_2019
class PackageTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class GuardActorPackageData : public ActorPackageData
{
public:
    // src: PC_PDB_2019
    enum GUARD_STATE
    {
        GUARD_STATE_NONE = 0,
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    GUARD_STATE eState;                                 // 08
    ActorHandle hGuardWarnedActor;                      // 0c
    int32_t iWarningCount;                              // 10
    float fGuardTimer;                                  // 14
    const IAIWorldLocation* pWarnOnlyArea;              // 18
    const IAIWorldLocation* pWarnAndAttackArea;         // 20
    const IAIWorldLocation* pAttackImmediatelyArea;     // 28
    PackageTarget* pSuspiciousOf;                       // 30
    const IAIWorldLocation* pWarnFromLoc;               // 38
    bool bInterruptMode;                                // 40
    bool bWaitingForWarnAnimToFinish;                   // 41
};

// src: PC_PDB_2019 0x140f56a10
void GuardActorPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    const bool bspecificSuspicions = pSuspiciousOf != 0;
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    apSaveGameBuffer->Write(fGuardTimer);
    apSaveGameBuffer->Write(iWarningCount);
    HandlePointer<Actor> spwarnedActor = LookupHandle(hGuardWarnedActor);
    apSaveGameBuffer->SaveFormID(spwarnedActor.m_pointer, 0);
    if (spwarnedActor.m_pointer)
        spwarnedActor.m_pointer->DecRefCount();
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnAndAttackArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnOnlyArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pAttackImmediatelyArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnFromLoc);
    apSaveGameBuffer->Write(bInterruptMode);
    apSaveGameBuffer->Write(bWaitingForWarnAnimToFinish);
    apSaveGameBuffer->Write(bspecificSuspicions);
    if (bspecificSuspicions)
        pSuspiciousOf->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140f56a10

// @f4 0x140f56d00
namespace f4m_140f56d00 {
class GuardPackageBuffer;

// src: reasoned layout from this function: the package data's members (slot 26 takes the buffer)
class GuardPackageMember {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26(GuardPackageBuffer* buffer);
};

// src: reasoned layout from this function: the argument holds the buffer first
struct GuardPackageContext {
    GuardPackageBuffer* buffer;
};

// src: RTTI (.?AVGuardActorPackageData@@); fields from this function
struct GuardActorPackageDataView {
    uint8_t unk00[0x18];
    GuardPackageMember* unk18;   // 18
    GuardPackageMember* unk20;   // 20
    GuardPackageMember* unk28;   // 28
    void* unk30;
    GuardPackageMember* unk38;   // 38
};

// src: RTTI (slot 7 of GuardActorPackageData's vtable); the function's name is not known. Calls slot 26 with the
// context's buffer on each member that is set: +0x20, +0x18, +0x28, then +0x38.
void FUN_140f56d00(GuardActorPackageDataView* data, GuardPackageContext* context)
{
    GuardPackageBuffer* buffer = context->buffer;
    if (data->unk20) {
        data->unk20->v26(buffer);
    }
    if (data->unk18) {
        data->unk18->v26(buffer);
    }
    if (data->unk28) {
        data->unk28->v26(buffer);
    }
    if (data->unk38) {
        data->unk38->v26(buffer);
    }
}
}   // namespace f4m_140f56d00

// @f4 0x140f56df0
namespace f4m_140f56df0 {
// src: REASONED stores the three arguments in the observed fields.
void StoreQwordArgumentsAt18And20And28(uint64_t* fields, uint64_t first, uint64_t second, uint64_t third) {
    fields[3] = first;
    fields[4] = second;
    fields[5] = third;
}
}   // namespace f4m_140f56df0

// @f4 0x140f56ee0
namespace f4m_140f56ee0 {
class Cloneable_140f56ee0
{
public:
    virtual void* Destroy(uint32_t flags);      // 0x00: scalar deleting destructor
    virtual Cloneable_140f56ee0* Clone();       // 0x08
};

struct Owner_140f56ee0
{
    char pad00[0x38];
    Cloneable_140f56ee0* object;    // 0x38

    void FUN_140f56ee0(Cloneable_140f56ee0* source);
};

void Owner_140f56ee0::FUN_140f56ee0(Cloneable_140f56ee0* source)
{
    if (object)
    {
        object->Destroy(1);
        object = 0;
    }
    if (source)
        object = source->Clone();
}
}   // namespace f4m_140f56ee0

// @f4 0x140f56f40
namespace f4m_140f56f40 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f56f40(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140f56f40

// @f4 0x140f56f70
namespace f4m_140f56f70 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f56f70(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140f56f70

// @f4 0x140f56fa0
namespace f4m_140f56fa0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f56fa0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f56fa0
