// src/f4staging/f4blk_142bf0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bf1010
namespace f4m_142bf1010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb578;
void FUN_141b41e60(void *object);

void FUN_142bf1010() { FUN_141b41e60(&DAT_145adb578); }
}   // namespace f4m_142bf1010

// @f4 0x142bf1020
namespace f4m_142bf1020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb580;
void FUN_141b41e60(void *object);

void FUN_142bf1020() { FUN_141b41e60(&DAT_145adb580); }
}   // namespace f4m_142bf1020

// @f4 0x142bf1030
namespace f4m_142bf1030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb588;
void FUN_141b41e60(void *object);

void FUN_142bf1030() { FUN_141b41e60(&DAT_145adb588); }
}   // namespace f4m_142bf1030

// @f4 0x142bf1080
namespace f4m_142bf1080 {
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
void DestroyNiPtrArray_142bf1080() {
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
}   // namespace f4m_142bf1080

// @f4 0x142bf10e0
namespace f4m_142bf10e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf10e0()
{
}
}   // namespace f4m_142bf10e0

// @f4 0x142bf10f0
namespace f4m_142bf10f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf10f0()
{
}
}   // namespace f4m_142bf10f0

// @f4 0x142bf1140
namespace f4m_142bf1140 {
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
void DestroyNiPtrArray_142bf1140() {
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
}   // namespace f4m_142bf1140

// @f4 0x142bf11d0
namespace f4m_142bf11d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb610;
void FUN_141b41e60(void *object);

void FUN_142bf11d0() { FUN_141b41e60(&DAT_145adb610); }
}   // namespace f4m_142bf11d0

// @f4 0x142bf11e0
namespace f4m_142bf11e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb620;
void FUN_141b41e60(void *object);

void FUN_142bf11e0() { FUN_141b41e60(&DAT_145adb620); }
}   // namespace f4m_142bf11e0

// @f4 0x142bf11f0
namespace f4m_142bf11f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb630;
void FUN_141b41e60(void *object);

void FUN_142bf11f0() { FUN_141b41e60(&DAT_145adb630); }
}   // namespace f4m_142bf11f0

// @f4 0x142bf1200
namespace f4m_142bf1200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb640;
void FUN_141b41e60(void *object);

void FUN_142bf1200() { FUN_141b41e60(&DAT_145adb640); }
}   // namespace f4m_142bf1200

// @f4 0x142bf1790
namespace f4m_142bf1790 {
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
void DestroyNiPtrArray_142bf1790() {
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
}   // namespace f4m_142bf1790

// @f4 0x142bf17f0
namespace f4m_142bf17f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf17f0()
{
}
}   // namespace f4m_142bf17f0

// @f4 0x142bf1800
namespace f4m_142bf1800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf1800()
{
}
}   // namespace f4m_142bf1800

// @f4 0x142bf1850
namespace f4m_142bf1850 {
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
void DestroyNiPtrArray_142bf1850() {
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
}   // namespace f4m_142bf1850

// @f4 0x142bf18f0
namespace f4m_142bf18f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb790;
void FUN_141b41e60(void *object);

void FUN_142bf18f0() { FUN_141b41e60(&DAT_145adb790); }
}   // namespace f4m_142bf18f0

// @f4 0x142bf1900
namespace f4m_142bf1900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb7a0;
void FUN_141b41e60(void *object);

void FUN_142bf1900() { FUN_141b41e60(&DAT_145adb7a0); }
}   // namespace f4m_142bf1900

// @f4 0x142bf1910
namespace f4m_142bf1910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb7b0;
void FUN_141b41e60(void *object);

void FUN_142bf1910() { FUN_141b41e60(&DAT_145adb7b0); }
}   // namespace f4m_142bf1910

// @f4 0x142bf1920
namespace f4m_142bf1920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb700;
void FUN_141b41e60(void *object);

void FUN_142bf1920() { FUN_141b41e60(&DAT_145adb700); }
}   // namespace f4m_142bf1920

// @f4 0x142bf1930
namespace f4m_142bf1930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb710;
void FUN_141b41e60(void *object);

void FUN_142bf1930() { FUN_141b41e60(&DAT_145adb710); }
}   // namespace f4m_142bf1930

// @f4 0x142bf1940
namespace f4m_142bf1940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb720;
void FUN_141b41e60(void *object);

void FUN_142bf1940() { FUN_141b41e60(&DAT_145adb720); }
}   // namespace f4m_142bf1940

// @f4 0x142bf1950
namespace f4m_142bf1950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb730;
void FUN_141b41e60(void *object);

void FUN_142bf1950() { FUN_141b41e60(&DAT_145adb730); }
}   // namespace f4m_142bf1950

// @f4 0x142bf1960
namespace f4m_142bf1960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb740;
void FUN_141b41e60(void *object);

void FUN_142bf1960() { FUN_141b41e60(&DAT_145adb740); }
}   // namespace f4m_142bf1960

// @f4 0x142bf1970
namespace f4m_142bf1970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb750;
void FUN_141b41e60(void *object);

void FUN_142bf1970() { FUN_141b41e60(&DAT_145adb750); }
}   // namespace f4m_142bf1970

// @f4 0x142bf1980
namespace f4m_142bf1980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb760;
void FUN_141b41e60(void *object);

void FUN_142bf1980() { FUN_141b41e60(&DAT_145adb760); }
}   // namespace f4m_142bf1980

// @f4 0x142bf1990
namespace f4m_142bf1990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb770;
void FUN_141b41e60(void *object);

void FUN_142bf1990() { FUN_141b41e60(&DAT_145adb770); }
}   // namespace f4m_142bf1990

// @f4 0x142bf19a0
namespace f4m_142bf19a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb780;
void FUN_141b41e60(void *object);

void FUN_142bf19a0() { FUN_141b41e60(&DAT_145adb780); }
}   // namespace f4m_142bf19a0

// @f4 0x142bf19b0
namespace f4m_142bf19b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb6d0;
void FUN_141b41e60(void *object);

void FUN_142bf19b0() { FUN_141b41e60(&DAT_145adb6d0); }
}   // namespace f4m_142bf19b0

// @f4 0x142bf19c0
namespace f4m_142bf19c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb6e0;
void FUN_141b41e60(void *object);

void FUN_142bf19c0() { FUN_141b41e60(&DAT_145adb6e0); }
}   // namespace f4m_142bf19c0

// @f4 0x142bf19d0
namespace f4m_142bf19d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb6f0;
void FUN_141b41e60(void *object);

void FUN_142bf19d0() { FUN_141b41e60(&DAT_145adb6f0); }
}   // namespace f4m_142bf19d0

// @f4 0x142bf19e0
namespace f4m_142bf19e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb6c0;
void FUN_141b41e60(void *object);

void FUN_142bf19e0() { FUN_141b41e60(&DAT_145adb6c0); }
}   // namespace f4m_142bf19e0

// @f4 0x142bf19f0
namespace f4m_142bf19f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb6b0;
void FUN_141b41e60(void *object);

void FUN_142bf19f0() { FUN_141b41e60(&DAT_145adb6b0); }
}   // namespace f4m_142bf19f0

// @f4 0x142bf1a00
namespace f4m_142bf1a00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_145adb688;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
uint32_t FUN_141b22460(void*);

void FUN_142bf1a00()
{
    void* value = DAT_145adb688;
    if (value != 0) {
        if (FUN_141b22460(value) == 0) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
    }
}
}   // namespace f4m_142bf1a00

// @f4 0x142bf1a60
namespace f4m_142bf1a60 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bf1a60()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf1a60

// @f4 0x142bf1ac0
namespace f4m_142bf1ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf1ac0()
{
}
}   // namespace f4m_142bf1ac0

// @f4 0x142bf1ad0
namespace f4m_142bf1ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf1ad0()
{
}
}   // namespace f4m_142bf1ad0

// @f4 0x142bf1ae0
namespace f4m_142bf1ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf1ae0()
{
}
}   // namespace f4m_142bf1ae0

// @f4 0x142bf1af0
namespace f4m_142bf1af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf1af0()
{
}
}   // namespace f4m_142bf1af0

// @f4 0x142bf1b00
namespace f4m_142bf1b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adba00;
void FUN_141b41e60(void *object);

void FUN_142bf1b00() { FUN_141b41e60(&DAT_145adba00); }
}   // namespace f4m_142bf1b00

// @f4 0x142bf1b10
namespace f4m_142bf1b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb7f0;
void FUN_141b41e60(void *object);

void FUN_142bf1b10() { FUN_141b41e60(&DAT_145adb7f0); }
}   // namespace f4m_142bf1b10

// @f4 0x142bf1b20
namespace f4m_142bf1b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb808;
void FUN_141b41e60(void *object);

void FUN_142bf1b20() { FUN_141b41e60(&DAT_145adb808); }
}   // namespace f4m_142bf1b20

// @f4 0x142bf1b30
namespace f4m_142bf1b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb7f8;
void FUN_141b41e60(void *object);

void FUN_142bf1b30() { FUN_141b41e60(&DAT_145adb7f8); }
}   // namespace f4m_142bf1b30

// @f4 0x142bf1b40
namespace f4m_142bf1b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb9f0;
void FUN_141b41e60(void *object);

void FUN_142bf1b40() { FUN_141b41e60(&DAT_145adb9f0); }
}   // namespace f4m_142bf1b40

// @f4 0x142bf1b50
namespace f4m_142bf1b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb810;
void FUN_141b41e60(void *object);

void FUN_142bf1b50() { FUN_141b41e60(&DAT_145adb810); }
}   // namespace f4m_142bf1b50

// @f4 0x142bf1b60
namespace f4m_142bf1b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb818;
void FUN_141b41e60(void *object);

void FUN_142bf1b60() { FUN_141b41e60(&DAT_145adb818); }
}   // namespace f4m_142bf1b60

// @f4 0x142bf1b70
namespace f4m_142bf1b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb800;
void FUN_141b41e60(void *object);

void FUN_142bf1b70() { FUN_141b41e60(&DAT_145adb800); }
}   // namespace f4m_142bf1b70

// @f4 0x142bf1b80
namespace f4m_142bf1b80 {
template <class Event>
class BSTEventSource;

// Receiver of events of one type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Main status events.  src: RTTI
namespace MainStatus
{
struct StageEvent;
}

namespace PowerArmorHUDUtils
{
class MainStatusHandler;
}

void FUN_140d3e590(PowerArmorHUDUtils::MainStatusHandler* handler) throw();

namespace PowerArmorHUDUtils
{
// Listens for main status stage changes for the power armor HUD.  src: RTTI
class MainStatusHandler : public BSTEventSink<MainStatus::StageEvent>
{
public:
    virtual ~MainStatusHandler() { FUN_140d3e590(this); }
    virtual int ProcessEvent(const MainStatus::StageEvent& event, BSTEventSource<MainStatus::StageEvent>* source);
};
}

extern PowerArmorHUDUtils::MainStatusHandler DAT_1438069a0;

// At-exit destructor of the HUD's main status handler.
void FUN_142bf1b80()
{
    DAT_1438069a0.PowerArmorHUDUtils::MainStatusHandler::~MainStatusHandler();
}
}   // namespace f4m_142bf1b80

// @f4 0x142bf1c00
namespace f4m_142bf1c00 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141285100(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145adbaa8;
extern ElementArray DAT_145adba90;
extern ElementArray DAT_145adba78;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_141285100(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bf1c00() {
    DestroyArray(&DAT_145adbaa8);
    DestroyArray(&DAT_145adba90);
    DestroyArray(&DAT_145adba78);
}
}   // namespace f4m_142bf1c00

// @f4 0x142bf1cf0
namespace f4m_142bf1cf0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141285110(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145adba48;
extern ElementArray DAT_145adba30;
extern ElementArray DAT_145adba18;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_141285110(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bf1cf0() {
    DestroyArray(&DAT_145adba48);
    DestroyArray(&DAT_145adba30);
    DestroyArray(&DAT_145adba18);
}
}   // namespace f4m_142bf1cf0

// @f4 0x142bf1de0
namespace f4m_142bf1de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb8e0;
void FUN_141b41e60(void *object);

void FUN_142bf1de0() { FUN_141b41e60(&DAT_145adb8e0); }
}   // namespace f4m_142bf1de0

// @f4 0x142bf1df0
namespace f4m_142bf1df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb900;
void FUN_141b41e60(void *object);

void FUN_142bf1df0() { FUN_141b41e60(&DAT_145adb900); }
}   // namespace f4m_142bf1df0

// @f4 0x142bf1e00
namespace f4m_142bf1e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb8f0;
void FUN_141b41e60(void *object);

void FUN_142bf1e00() { FUN_141b41e60(&DAT_145adb8f0); }
}   // namespace f4m_142bf1e00

// @f4 0x142bf1e10
namespace f4m_142bf1e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb8b0;
void FUN_141b41e60(void *object);

void FUN_142bf1e10() { FUN_141b41e60(&DAT_145adb8b0); }
}   // namespace f4m_142bf1e10

// @f4 0x142bf1e20
namespace f4m_142bf1e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb8d0;
void FUN_141b41e60(void *object);

void FUN_142bf1e20() { FUN_141b41e60(&DAT_145adb8d0); }
}   // namespace f4m_142bf1e20

// @f4 0x142bf1e30
namespace f4m_142bf1e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb8c0;
void FUN_141b41e60(void *object);

void FUN_142bf1e30() { FUN_141b41e60(&DAT_145adb8c0); }
}   // namespace f4m_142bf1e30

// @f4 0x142bf1e40
namespace f4m_142bf1e40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb880;
void FUN_141b41e60(void *object);

void FUN_142bf1e40() { FUN_141b41e60(&DAT_145adb880); }
}   // namespace f4m_142bf1e40

// @f4 0x142bf1e50
namespace f4m_142bf1e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb8a0;
void FUN_141b41e60(void *object);

void FUN_142bf1e50() { FUN_141b41e60(&DAT_145adb8a0); }
}   // namespace f4m_142bf1e50

// @f4 0x142bf1e60
namespace f4m_142bf1e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb840;
void FUN_141b41e60(void *object);

void FUN_142bf1e60() { FUN_141b41e60(&DAT_145adb840); }
}   // namespace f4m_142bf1e60

// @f4 0x142bf1e70
namespace f4m_142bf1e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb890;
void FUN_141b41e60(void *object);

void FUN_142bf1e70() { FUN_141b41e60(&DAT_145adb890); }
}   // namespace f4m_142bf1e70

// @f4 0x142bf1e80
namespace f4m_142bf1e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb850;
void FUN_141b41e60(void *object);

void FUN_142bf1e80() { FUN_141b41e60(&DAT_145adb850); }
}   // namespace f4m_142bf1e80

// @f4 0x142bf1e90
namespace f4m_142bf1e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb860;
void FUN_141b41e60(void *object);

void FUN_142bf1e90() { FUN_141b41e60(&DAT_145adb860); }
}   // namespace f4m_142bf1e90

// @f4 0x142bf1ea0
namespace f4m_142bf1ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb920;
void FUN_141b41e60(void *object);

void FUN_142bf1ea0() { FUN_141b41e60(&DAT_145adb920); }
}   // namespace f4m_142bf1ea0

// @f4 0x142bf1eb0
namespace f4m_142bf1eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb910;
void FUN_141b41e60(void *object);

void FUN_142bf1eb0() { FUN_141b41e60(&DAT_145adb910); }
}   // namespace f4m_142bf1eb0

// @f4 0x142bf1ec0
namespace f4m_142bf1ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb870;
void FUN_141b41e60(void *object);

void FUN_142bf1ec0() { FUN_141b41e60(&DAT_145adb870); }
}   // namespace f4m_142bf1ec0

// @f4 0x142bf1ed0
namespace f4m_142bf1ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb930;
void FUN_141b41e60(void *object);

void FUN_142bf1ed0() { FUN_141b41e60(&DAT_145adb930); }
}   // namespace f4m_142bf1ed0

// @f4 0x142bf1ee0
namespace f4m_142bf1ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb940;
void FUN_141b41e60(void *object);

void FUN_142bf1ee0() { FUN_141b41e60(&DAT_145adb940); }
}   // namespace f4m_142bf1ee0

// @f4 0x142bf1ef0
namespace f4m_142bf1ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb950;
void FUN_141b41e60(void *object);

void FUN_142bf1ef0() { FUN_141b41e60(&DAT_145adb950); }
}   // namespace f4m_142bf1ef0

// @f4 0x142bf1f00
namespace f4m_142bf1f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb960;
void FUN_141b41e60(void *object);

void FUN_142bf1f00() { FUN_141b41e60(&DAT_145adb960); }
}   // namespace f4m_142bf1f00

// @f4 0x142bf1f10
namespace f4m_142bf1f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb970;
void FUN_141b41e60(void *object);

void FUN_142bf1f10() { FUN_141b41e60(&DAT_145adb970); }
}   // namespace f4m_142bf1f10

// @f4 0x142bf1f20
namespace f4m_142bf1f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb980;
void FUN_141b41e60(void *object);

void FUN_142bf1f20() { FUN_141b41e60(&DAT_145adb980); }
}   // namespace f4m_142bf1f20

// @f4 0x142bf1f30
namespace f4m_142bf1f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb990;
void FUN_141b41e60(void *object);

void FUN_142bf1f30() { FUN_141b41e60(&DAT_145adb990); }
}   // namespace f4m_142bf1f30

// @f4 0x142bf1f40
namespace f4m_142bf1f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb9a0;
void FUN_141b41e60(void *object);

void FUN_142bf1f40() { FUN_141b41e60(&DAT_145adb9a0); }
}   // namespace f4m_142bf1f40

// @f4 0x142bf1f50
namespace f4m_142bf1f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb9b0;
void FUN_141b41e60(void *object);

void FUN_142bf1f50() { FUN_141b41e60(&DAT_145adb9b0); }
}   // namespace f4m_142bf1f50

// @f4 0x142bf1f60
namespace f4m_142bf1f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb9c0;
void FUN_141b41e60(void *object);

void FUN_142bf1f60() { FUN_141b41e60(&DAT_145adb9c0); }
}   // namespace f4m_142bf1f60

// @f4 0x142bf1f70
namespace f4m_142bf1f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb9d0;
void FUN_141b41e60(void *object);

void FUN_142bf1f70() { FUN_141b41e60(&DAT_145adb9d0); }
}   // namespace f4m_142bf1f70

// @f4 0x142bf1f80
namespace f4m_142bf1f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb9e0;
void FUN_141b41e60(void *object);

void FUN_142bf1f80() { FUN_141b41e60(&DAT_145adb9e0); }
}   // namespace f4m_142bf1f80
