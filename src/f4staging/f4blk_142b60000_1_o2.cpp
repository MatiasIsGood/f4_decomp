// src/f4staging/f4blk_142b60000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142b61000
namespace f4m_142b61000 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_1458e1238;
void FUN_14026a8b0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142b61000()
{
    if (DAT_1458e1238.heap.data) {
        FUN_14026a8b0(&DAT_1458e1238, 0, DAT_1458e1238.base.size);
        DAT_1458e1238.heap.Deallocate();
        DAT_1458e1238.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1458e1238.base);
    FUN_141b11250(&DAT_1458e1238.heap);
}
}   // namespace f4m_142b61000

// @f4 0x142b61060
namespace f4m_142b61060 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_1458e12c0;

void FUN_142b61060()
{
    DeleteCriticalSection(&DAT_1458e12c0);
}
}   // namespace f4m_142b61060

// @f4 0x142b61070
namespace f4m_142b61070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61070()
{
}
}   // namespace f4m_142b61070

// @f4 0x142b61080
namespace f4m_142b61080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61080()
{
}
}   // namespace f4m_142b61080

// @f4 0x142b61090
namespace f4m_142b61090 {
class BSHandleRefObject142b61090 {
public:
    virtual ~BSHandleRefObject142b61090();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61090 {
    BSHandleRefObject142b61090* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61090 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61090()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61090* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61090* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61090

// @f4 0x142b610f0
namespace f4m_142b610f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b610f0()
{
}
}   // namespace f4m_142b610f0

// @f4 0x142b61100
namespace f4m_142b61100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61100()
{
}
}   // namespace f4m_142b61100

// @f4 0x142b61110
namespace f4m_142b61110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61110()
{
}
}   // namespace f4m_142b61110

// @f4 0x142b61120
namespace f4m_142b61120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61120()
{
}
}   // namespace f4m_142b61120

// @f4 0x142b61130
namespace f4m_142b61130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61130()
{
}
}   // namespace f4m_142b61130

// @f4 0x142b61140
namespace f4m_142b61140 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "fKillRadius0:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436de3f8;

void SettingDestructor_fKillRadius0_NVFlex()
{
    DAT_1436de3f8 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436de3f8);

    FUN_141c91ef0(&DAT_1436de3f8);
}
}   // namespace f4m_142b61140

// @f4 0x142b61180
namespace f4m_142b61180 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "fKillRadius1:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436de410;

void SettingDestructor_fKillRadius1_NVFlex()
{
    DAT_1436de410 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436de410);

    FUN_141c91ef0(&DAT_1436de410);
}
}   // namespace f4m_142b61180

// @f4 0x142b611c0
namespace f4m_142b611c0 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "fKillRadius2:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436de428;

void SettingDestructor_fKillRadius2_NVFlex()
{
    DAT_1436de428 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436de428);

    FUN_141c91ef0(&DAT_1436de428);
}
}   // namespace f4m_142b611c0

// @f4 0x142b61200
namespace f4m_142b61200 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "iMaxNeighbors0:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436de488;

void SettingDestructor_iMaxNeighbors0_NVFlex()
{
    DAT_1436de488 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436de488);

    FUN_141c91ef0(&DAT_1436de488);
}
}   // namespace f4m_142b61200

// @f4 0x142b61240
namespace f4m_142b61240 {
struct PreferenceSettingStorage
{
    const void* vtable;
};

struct PreferenceCollectionStorage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Register(PreferenceSettingStorage* setting);
};

extern const void* DAT_142c556f0[];
extern PreferenceSettingStorage DAT_1436de4a0;
extern PreferenceCollectionStorage* DAT_145b5be58;
extern void FUN_14010a0a0();
extern void FUN_141c91ef0(PreferenceSettingStorage* setting);

// src: reasoned name; registers the static preference setting located in this unit.
void RegisterStaticPreferenceSetting()
{
    DAT_1436de4a0.vtable = DAT_142c556f0;
    FUN_14010a0a0();
    DAT_145b5be58->Register(&DAT_1436de4a0);
    FUN_141c91ef0(&DAT_1436de4a0);
}
}   // namespace f4m_142b61240

// @f4 0x142b61280
namespace f4m_142b61280 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "iMaxNeighbors2:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436de4b8;

void SettingDestructor_iMaxNeighbors2_NVFlex()
{
    DAT_1436de4b8 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436de4b8);

    FUN_141c91ef0(&DAT_1436de4b8);
}
}   // namespace f4m_142b61280

// @f4 0x142b612c0
namespace f4m_142b612c0 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "iMaxParticles0:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436de440;

void SettingDestructor_iMaxParticles0_NVFlex()
{
    DAT_1436de440 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436de440);

    FUN_141c91ef0(&DAT_1436de440);
}
}   // namespace f4m_142b612c0

// @f4 0x142b61300
namespace f4m_142b61300 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "iMaxParticles1:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436de458;

void SettingDestructor_iMaxParticles1_NVFlex()
{
    DAT_1436de458 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436de458);

    FUN_141c91ef0(&DAT_1436de458);
}
}   // namespace f4m_142b61300

// @f4 0x142b61340
namespace f4m_142b61340 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "iMaxParticles2:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436de470;

void SettingDestructor_iMaxParticles2_NVFlex()
{
    DAT_1436de470 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436de470);

    FUN_141c91ef0(&DAT_1436de470);
}
}   // namespace f4m_142b61340

// @f4 0x142b61380
namespace f4m_142b61380 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "iQuality:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436de3e0;

void SettingDestructor_iQuality_NVFlex()
{
    DAT_1436de3e0 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436de3e0);

    FUN_141c91ef0(&DAT_1436de3e0);
}
}   // namespace f4m_142b61380

// @f4 0x142b613c0
namespace f4m_142b613c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b613c0()
{
}
}   // namespace f4m_142b613c0

// @f4 0x142b613d0
namespace f4m_142b613d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b613d0()
{
}
}   // namespace f4m_142b613d0

// @f4 0x142b613e0
namespace f4m_142b613e0 {
struct NVFlexTimeNode {
    NVFlexTimeNode* next;
    NVFlexTimeNode* prev;
    double first;
    double second;
};

extern "C" {
    extern NVFlexTimeNode* DAT_1458e13c8;
    extern size_t DAT_1458e13d0;
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void FUN_140259f10(void* apAlloc);
    void FUN_140259800(void* apAlloc, NVFlexTimeNode** apPtr);
    void FUN_140259890(void* apAlloc, void* apPair);
}

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
    friend struct NVFlexWrapAlloc;
};

struct NVFlexWrapAlloc {
    NVFlexWrapAlloc() { FUN_140259f10(this); }
    void DestroyPtr(NVFlexTimeNode** apPtr) { FUN_140259800(this, apPtr); }
    void DestroyVal(void* apPair) { FUN_140259890(this, apPair); }
    void Deallocate(NVFlexTimeNode* apMem) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(apMem, false);
    }
};

inline NVFlexWrapAlloc GetNVFlexAlloc() {
    return NVFlexWrapAlloc();
}

inline void FreeNVFlexNode(NVFlexTimeNode* apNode) {
    GetNVFlexAlloc().DestroyPtr(&apNode->next);
    GetNVFlexAlloc().DestroyPtr(&apNode->prev);
    GetNVFlexAlloc().DestroyVal(&apNode->first);
    GetNVFlexAlloc().Deallocate(apNode);
}

// src: PC_PDB_2019 0x142b613e0
void FUN_142b613e0() {
    NVFlexTimeNode* head = DAT_1458e13c8;
    NVFlexTimeNode* cur = head->next;
    head->next = head;
    DAT_1458e13c8->prev = DAT_1458e13c8;
    head = DAT_1458e13c8;
    DAT_1458e13d0 = 0;

    while (cur != head) {
        NVFlexTimeNode* next = cur->next;
        FreeNVFlexNode(cur);
        head = DAT_1458e13c8;
        cur = next;
    }

    GetNVFlexAlloc().DestroyPtr(&head->next);
    GetNVFlexAlloc().DestroyPtr(&head->prev);
    GetNVFlexAlloc().Deallocate(head);
}
}   // namespace f4m_142b613e0

// @f4 0x142b61530
namespace f4m_142b61530 {
extern "C" void FUN_140273b50(void* a, void* b, void* c, void* d);
extern "C" void FUN_140259f20(void* self);
extern "C" void FUN_140259830(void* self, void* ptr);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_1458e13a8;
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void FUN_142b61530()
{
    uint8_t local[8];
    void* r8 = DAT_1458e13a8;
    void* r9 = r8;
    r8 = *reinterpret_cast<void**>(r8);
    FUN_140273b50(&DAT_1458e13a8, local, r8, r9);
    void* rbx = DAT_1458e13a8;
    FUN_140259f20(local);
    FUN_140259830(local, rbx);
    FUN_140259f20(local);
    FUN_140259830(local, reinterpret_cast<uint8_t*>(rbx) + 8);
    FUN_140259f20(local);
    FUN_140259830(local, reinterpret_cast<uint8_t*>(rbx) + 0x10);
    FUN_140259f20(local);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_142b61530

// @f4 0x142b615e0
namespace f4m_142b615e0 {
extern "C" void FUN_140273fc0(void* a, void* b, void* c, void* d);
extern "C" void FUN_140259f30(void* self);
extern "C" void FUN_140259860(void* self, void* ptr);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_1458e13b8;
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void FUN_142b615e0()
{
    uint8_t local[8];
    void* r8 = DAT_1458e13b8;
    void* r9 = r8;
    r8 = *reinterpret_cast<void**>(r8);
    FUN_140273fc0(&DAT_1458e13b8, local, r8, r9);
    void* rbx = DAT_1458e13b8;
    FUN_140259f30(local);
    FUN_140259860(local, rbx);
    FUN_140259f30(local);
    FUN_140259860(local, reinterpret_cast<uint8_t*>(rbx) + 8);
    FUN_140259f30(local);
    FUN_140259860(local, reinterpret_cast<uint8_t*>(rbx) + 0x10);
    FUN_140259f30(local);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_142b615e0

// @f4 0x142b61690
namespace f4m_142b61690 {
class BSHandleRefObject142b61690 {
public:
    virtual ~BSHandleRefObject142b61690();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61690 {
    BSHandleRefObject142b61690* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61690 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61690()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61690* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61690* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61690

// @f4 0x142b61750
namespace f4m_142b61750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1428;
void FUN_14027e350(void *object);

void FUN_142b61750() { FUN_14027e350(&DAT_1458e1428); }
}   // namespace f4m_142b61750

// @f4 0x142b61760
namespace f4m_142b61760 {
class BSHandleRefObject142b61760 {
public:
    virtual ~BSHandleRefObject142b61760();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61760 {
    BSHandleRefObject142b61760* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61760 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61760()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61760* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61760* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61760

// @f4 0x142b617c0
namespace f4m_142b617c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b617c0()
{
}
}   // namespace f4m_142b617c0

// @f4 0x142b617d0
namespace f4m_142b617d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b617d0()
{
}
}   // namespace f4m_142b617d0

// @f4 0x142b617e0
namespace f4m_142b617e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_1458e1478;

void FUN_142b617e0()
{
    DAT_1458e1478 = &DAT_142c69048;
}
}   // namespace f4m_142b617e0

// @f4 0x142b617f0
namespace f4m_142b617f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1498;
void FUN_140281de0(void *object);

void FUN_142b617f0() { FUN_140281de0(&DAT_1458e1498); }
}   // namespace f4m_142b617f0

// @f4 0x142b61800
namespace f4m_142b61800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1480;
void FUN_141b41e60(void *object);

void FUN_142b61800() { FUN_141b41e60(&DAT_1458e1480); }
}   // namespace f4m_142b61800

// @f4 0x142b61810
namespace f4m_142b61810 {
class BSHandleRefObject142b61810 {
public:
    virtual ~BSHandleRefObject142b61810();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61810 {
    BSHandleRefObject142b61810* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61810 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61810()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61810* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61810* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61810

// @f4 0x142b61870
namespace f4m_142b61870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61870()
{
}
}   // namespace f4m_142b61870

// @f4 0x142b61880
namespace f4m_142b61880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61880()
{
}
}   // namespace f4m_142b61880

// @f4 0x142b61890
namespace f4m_142b61890 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_1458e1ae0;

void FUN_142b61890()
{
    DAT_1458e1ae0 = &DAT_142c69048;
}
}   // namespace f4m_142b61890

// @f4 0x142b618a0
namespace f4m_142b618a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1ae8;
void FUN_141b41e60(void *object);

void FUN_142b618a0() { FUN_141b41e60(&DAT_1458e1ae8); }
}   // namespace f4m_142b618a0

// @f4 0x142b618b0
namespace f4m_142b618b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1b10;
void FUN_141b41e60(void *object);

void FUN_142b618b0() { FUN_141b41e60(&DAT_1458e1b10); }
}   // namespace f4m_142b618b0

// @f4 0x142b618c0
namespace f4m_142b618c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1b18;
void FUN_141b41e60(void *object);

void FUN_142b618c0() { FUN_141b41e60(&DAT_1458e1b18); }
}   // namespace f4m_142b618c0

// @f4 0x142b618d0
namespace f4m_142b618d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1b20;
void FUN_141b41e60(void *object);

void FUN_142b618d0() { FUN_141b41e60(&DAT_1458e1b20); }
}   // namespace f4m_142b618d0

// @f4 0x142b618e0
namespace f4m_142b618e0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "fThirdPersonAngularAccelerationMult:Controls".
extern SettingT<INISettingCollection> DAT_1436decf8;

// Exit-time destructor of the INI setting "fThirdPersonAngularAccelerationMult:Controls".  src: STRING "fThirdPersonAngularAccelerationMult:Controls" (the setting's key)
void DestroyINISetting_fThirdPersonAngularAccelerationMult_Controls()
{
    DAT_1436decf8.~SettingT();
}
}   // namespace f4m_142b618e0

// @f4 0x142b61920
namespace f4m_142b61920 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "fThirdPersonTransitionExtraAngularSpeed".
extern SettingT<INISettingCollection> DAT_1436ded10;

// Exit-time destructor of the INI setting "fThirdPersonTransitionExtraAngularSpeed".  src: STRING "fThirdPersonTransitionExtraAngularSpeed" (the setting's key)
void DestroyINISetting_fThirdPersonTransitionExtraAngularSpeed()
{
    DAT_1436ded10.~SettingT();
}
}   // namespace f4m_142b61920

// @f4 0x142b61960
namespace f4m_142b61960 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_1458e1b28;

void FUN_142b61960()
{
    DAT_1458e1b28 = &DAT_142c69048;
}
}   // namespace f4m_142b61960

// @f4 0x142b61970
namespace f4m_142b61970 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "bDoPlayerControlsPickIdle:Controls".
extern SettingT<INISettingCollection> DAT_1436dec68;

// Exit-time destructor of the INI setting "bDoPlayerControlsPickIdle:Controls".  src: STRING "bDoPlayerControlsPickIdle:Controls" (the setting's key)
void DestroyINISetting_bDoPlayerControlsPickIdle_Controls()
{
    DAT_1436dec68.~SettingT();
}
}   // namespace f4m_142b61970

// @f4 0x142b619b0
namespace f4m_142b619b0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "fDefaultAngleThreshold:Controls".
extern SettingT<INISettingCollection> DAT_1436dec80;

// Exit-time destructor of the INI setting "fDefaultAngleThreshold:Controls".  src: STRING "fDefaultAngleThreshold:Controls" (the setting's key)
void DestroyINISetting_fDefaultAngleThreshold_Controls()
{
    DAT_1436dec80.~SettingT();
}
}   // namespace f4m_142b619b0

// @f4 0x142b619f0
namespace f4m_142b619f0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "fDefaultWalkSpeedPercentageThreshold:Controls".
extern SettingT<INISettingCollection> DAT_1436dec98;

// Exit-time destructor of the INI setting "fDefaultWalkSpeedPercentageThreshold:Controls".  src: STRING "fDefaultWalkSpeedPercentageThreshold:Controls" (the setting's key)
void DestroyINISetting_fDefaultWalkSpeedPercentageThreshold_Controls()
{
    DAT_1436dec98.~SettingT();
}
}   // namespace f4m_142b619f0

// @f4 0x142b61a30
namespace f4m_142b61a30 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "fLockCooldownFromRunTime:Controls".
extern SettingT<INISettingCollection> DAT_1436decc8;

// Exit-time destructor of the INI setting "fLockCooldownFromRunTime:Controls".  src: STRING "fLockCooldownFromRunTime:Controls" (the setting's key)
void DestroyINISetting_fLockCooldownFromRunTime_Controls()
{
    DAT_1436decc8.~SettingT();
}
}   // namespace f4m_142b61a30

// @f4 0x142b61a70
namespace f4m_142b61a70 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "fLockToWalkTime:Controls".
extern SettingT<INISettingCollection> DAT_1436decb0;

// Exit-time destructor of the INI setting "fLockToWalkTime:Controls".  src: STRING "fLockToWalkTime:Controls" (the setting's key)
void DestroyINISetting_fLockToWalkTime_Controls()
{
    DAT_1436decb0.~SettingT();
}
}   // namespace f4m_142b61a70

// @f4 0x142b61ab0
namespace f4m_142b61ab0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "fAccelerationDampeningMult:Controls".
extern SettingT<INISettingCollection> DAT_1436dece0;

// Exit-time destructor of the INI setting "fAccelerationDampeningMult:Controls".  src: STRING "fAccelerationDampeningMult:Controls" (the setting's key)
void DestroyINISetting_fAccelerationDampeningMult_Controls()
{
    DAT_1436dece0.~SettingT();
}
}   // namespace f4m_142b61ab0

// @f4 0x142b61af0
namespace f4m_142b61af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1b30;
void FUN_141b41e60(void *object);

void FUN_142b61af0() { FUN_141b41e60(&DAT_1458e1b30); }
}   // namespace f4m_142b61af0

// @f4 0x142b61b00
namespace f4m_142b61b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61b00()
{
}
}   // namespace f4m_142b61b00

// @f4 0x142b61b10
namespace f4m_142b61b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61b10()
{
}
}   // namespace f4m_142b61b10

// @f4 0x142b61b20
namespace f4m_142b61b20 {
class BSHandleRefObject142b61b20 {
public:
    virtual ~BSHandleRefObject142b61b20();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61b20 {
    BSHandleRefObject142b61b20* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61b20 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61b20()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61b20* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61b20* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61b20

// @f4 0x142b61b80
namespace f4m_142b61b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61b80()
{
}
}   // namespace f4m_142b61b80

// @f4 0x142b61b90
namespace f4m_142b61b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61b90()
{
}
}   // namespace f4m_142b61b90

// @f4 0x142b61ba0
namespace f4m_142b61ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61ba0()
{
}
}   // namespace f4m_142b61ba0

// @f4 0x142b61bb0
namespace f4m_142b61bb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61bb0()
{
}
}   // namespace f4m_142b61bb0

// @f4 0x142b61bc0
namespace f4m_142b61bc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61bc0()
{
}
}   // namespace f4m_142b61bc0

// @f4 0x142b61bd0
namespace f4m_142b61bd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61bd0()
{
}
}   // namespace f4m_142b61bd0

// @f4 0x142b61be0
namespace f4m_142b61be0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61be0()
{
}
}   // namespace f4m_142b61be0

// @f4 0x142b61bf0
namespace f4m_142b61bf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61bf0()
{
}
}   // namespace f4m_142b61bf0

// @f4 0x142b61c00
namespace f4m_142b61c00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_1458e1bf0;

void FUN_142b61c00()
{
    DAT_1458e1bf0 = &DAT_142c69d00;
}
}   // namespace f4m_142b61c00

// @f4 0x142b61c10
namespace f4m_142b61c10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_1458e1be8;

void FUN_142b61c10()
{
    DAT_1458e1be8 = &DAT_142c69d18;
}
}   // namespace f4m_142b61c10

// @f4 0x142b61c20
namespace f4m_142b61c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2238;
void FUN_140289970(void *object);

void FUN_142b61c20() { FUN_140289970(&DAT_1458e2238); }
}   // namespace f4m_142b61c20

// @f4 0x142b61c30
namespace f4m_142b61c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1c08;
void FUN_140289a00(void *object);

void FUN_142b61c30() { FUN_140289a00(&DAT_1458e1c08); }
}   // namespace f4m_142b61c30

// @f4 0x142b61c40
namespace f4m_142b61c40 {
class BSHandleRefObject142b61c40 {
public:
    virtual ~BSHandleRefObject142b61c40();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61c40 {
    BSHandleRefObject142b61c40* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61c40 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61c40()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61c40* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61c40* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61c40

// @f4 0x142b61ca0
namespace f4m_142b61ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61ca0()
{
}
}   // namespace f4m_142b61ca0

// @f4 0x142b61cb0
namespace f4m_142b61cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61cb0()
{
}
}   // namespace f4m_142b61cb0

// @f4 0x142b61cc0
namespace f4m_142b61cc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61cc0()
{
}
}   // namespace f4m_142b61cc0

// @f4 0x142b61cd0
namespace f4m_142b61cd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61cd0()
{
}
}   // namespace f4m_142b61cd0

// @f4 0x142b61d40
namespace f4m_142b61d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2870;
void FUN_141b41e60(void *object);

void FUN_142b61d40() { FUN_141b41e60(&DAT_1458e2870); }
}   // namespace f4m_142b61d40

// @f4 0x142b61dd0
namespace f4m_142b61dd0 {
class BSHandleRefObject142b61dd0 {
public:
    virtual ~BSHandleRefObject142b61dd0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61dd0 {
    BSHandleRefObject142b61dd0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61dd0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61dd0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61dd0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61dd0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61dd0

// @f4 0x142b61e30
namespace f4m_142b61e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61e30()
{
}
}   // namespace f4m_142b61e30

// @f4 0x142b61e40
namespace f4m_142b61e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61e40()
{
}
}   // namespace f4m_142b61e40

// @f4 0x142b61e50
namespace f4m_142b61e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61e50()
{
}
}   // namespace f4m_142b61e50

// @f4 0x142b61eb0
namespace f4m_142b61eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e29a8;
void FUN_141b41e60(void *object);

void FUN_142b61eb0() { FUN_141b41e60(&DAT_1458e29a8); }
}   // namespace f4m_142b61eb0

// @f4 0x142b61ec0
namespace f4m_142b61ec0 {
class BSHandleRefObject142b61ec0 {
public:
    virtual ~BSHandleRefObject142b61ec0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61ec0 {
    BSHandleRefObject142b61ec0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61ec0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61ec0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61ec0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61ec0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61ec0

// @f4 0x142b61f40
namespace f4m_142b61f40 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b61f40() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b61f40

// @f4 0x142b61fa0
namespace f4m_142b61fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61fa0()
{
}
}   // namespace f4m_142b61fa0

// @f4 0x142b61fb0
namespace f4m_142b61fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61fb0()
{
}
}   // namespace f4m_142b61fb0

// @f4 0x142b61fc0
namespace f4m_142b61fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61fc0()
{
}
}   // namespace f4m_142b61fc0

// @f4 0x142b61fd0
namespace f4m_142b61fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61fd0()
{
}
}   // namespace f4m_142b61fd0

// @f4 0x142b61fe0
namespace f4m_142b61fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61fe0()
{
}
}   // namespace f4m_142b61fe0

// @f4 0x142b61ff0
namespace f4m_142b61ff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b61ff0()
{
}
}   // namespace f4m_142b61ff0
