// src/f4staging/f4blk_140670000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140678020
namespace f4m_140678020 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_140678020(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140678020

// @f4 0x140678090
namespace f4m_140678090 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_140678090(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140678090

// @f4 0x140678100
namespace f4m_140678100 {
extern "C" void FUN_1406709f0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

struct Cls_140678100 {
    void* begin;
    void* end;
    void* cap;
};

extern "C" void FUN_140678100(Cls_140678100* self)
{
    if (self->begin == nullptr) {
        return;
    }
    reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
    void* rsi = self->end;
    void* rbx = self->begin;
    while (rbx != rsi) {
        FUN_1406709f0(rbx);
        rbx = reinterpret_cast<uint8_t*>(rbx) + 0x88;
    }
    rbx = self->begin;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, rbx, false);
    self->begin = nullptr;
    self->end = nullptr;
    self->cap = nullptr;
}
}   // namespace f4m_140678100

// @f4 0x1406781a0
namespace f4m_1406781a0 {
// FUN_1406781a0
//
// Empties a range of elements.  Everything the range has handed out is cut loose
// from it first, so no iterator is left pointing into storage that is about to be
// reused; then the end of the range is moved back onto its start, which is all it
// takes to make the range hold nothing.  No element is destroyed and no storage is
// released here, so what the elements are does not show in this: the two ends are
// addresses, and only their addresses matter.

namespace std
{

// The runtime's iterator bookkeeping for a container built without iterator
// debugging.  It carries no data of its own; the work of detaching the iterators
// lives in the runtime rather than in each container that uses it.
struct __declspec(dllimport) _Container_base0
{
    void _Orphan_all();
};

}

// A range of elements, given by its first element and by one past its last.
struct ElementRange : std::_Container_base0
{
    uintptr_t first;
    uintptr_t last;
};

void FUN_1406781a0(ElementRange* range)
{
    range->_Orphan_all();
    range->last = range->first;
}
}   // namespace f4m_1406781a0

// @f4 0x1406781c0
namespace f4m_1406781c0 {
void FUN_141b111f0(void* allocator) throw();   // frees an array's heap buffer
void FUN_141b10fc0(uint32_t* size) throw();    // the array base's destructor
void FUN_141b11250(void* allocator) throw();   // the heap allocator's destructor
void FUN_141b41e60(void* string) throw();      // destroys a string

// A heap array as the three cleared lists hold it: data, capacity and size.
struct ClearedListArray {
    void* data;           // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    ~ClearedListArray()
    {
        if (data) {
            FUN_141b111f0(this);
            size = 0;
        }
        FUN_141b10fc0(&size);
        FUN_141b11250(this);
    }
};

// A string as the entries hold it.
struct ClearedListString {
    void* data;   // 00

    ~ClearedListString()
    {
        FUN_141b41e60(this);
    }
};

// An entry of the first list (0x38 bytes): its name and an array.
struct ClearedListEntry38 {
    ClearedListString name;    // 00
    char unk08[0x08];          // 08
    ClearedListArray items;    // 10
    char unk28[0x10];          // 28
};

// An entry of the second list (0x30 bytes): its name and an array.
struct ClearedListEntry30 {
    ClearedListString name;    // 00
    char unk08[0x10];          // 08
    ClearedListArray items;    // 18
};

// A list header: data, capacity and size.
template <class T>
struct ClearedListOf {
    T* data;              // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    // Destroys every element, frees the buffer and resets the size.
    __forceinline void Clear()
    {
        T* element = data;
        if (element) {
            const uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                element->~T();
                ++element;
            }
            FUN_141b111f0(this);
            size = 0;
        }
    }
};

// The owner of the three lists.
struct ClearedListsOwner {
    ClearedListOf<ClearedListEntry38> first;    // 00
    ClearedListOf<ClearedListEntry30> second;   // 18
    ClearedListOf<uint32_t> third;              // 30
};

// src: reasoned name (clears three lists; the real name is not known yet).
// Clears the owner's three lists: the entries of the first two are destroyed (name and array), then every list's
// buffer is freed and its size reset.
void FUN_1406781c0(ClearedListsOwner* owner)
{
    owner->first.Clear();
    owner->second.Clear();
    owner->third.Clear();
}
}   // namespace f4m_1406781c0

// @f4 0x1406782d0
namespace f4m_1406782d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1406782d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1406782d0

// @f4 0x140678310
namespace f4m_140678310 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140678310(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140678310

// @f4 0x140678350
namespace f4m_140678350 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140678350(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140678350

// @f4 0x140678390
namespace f4m_140678390 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140678390(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140678390

// @f4 0x1406783d0
namespace f4m_1406783d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1406783d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1406783d0

// @f4 0x140678410
namespace f4m_140678410 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140678410(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140678410

// @f4 0x1406784e0
namespace f4m_1406784e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406784e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406784e0

// @f4 0x140678530
namespace f4m_140678530 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140678530(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140678530

// @f4 0x140678780
namespace f4m_140678780 {
struct BSFaceGenManager;
struct Object2;

struct BSFaceGenManager
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
    uint8_t pad88[0x3078];
    void* m3100; // +0x3100
    uint8_t pad3108[0x78];
    unsigned char m3180; // +0x3180
    uint8_t pad3181[0x37];
    unsigned char m31b8; // +0x31b8
    uint8_t pad31b9[0x37];
    unsigned char m31f0; // +0x31f0
    uint8_t pad31f1[0x3f];
    void* pCustomizationBuffer; // +0x3230
    int m3238; // +0x3238
    uint8_t pad323c[0x23c];
    Object2* m3478; // +0x3478
    void* m3480; // +0x3480
    uint8_t pad3488[0x8];
    int m3490; // +0x3490
    uint8_t pad3494[0x1c];
    unsigned char m34b0; // +0x34b0
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_142cea7f8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0880;
void* FUN_14067a3d0(void*);
void* FUN_14067cf10(void*);
void* FUN_14067d160(void*);
void* FUN_14067ff00(void*);
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void* FUN_140678780(BSFaceGenManager* apThis)
{
    void* value5 = apThis->pCustomizationBuffer;
    if (apThis->pCustomizationBuffer != 0)
    {
        void* value3 = apThis->pCustomizationBuffer;
        if (DAT_1438cce00 != 2)
        {
            void* value = apThis->pCustomizationBuffer;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value3 = value;
        }
        FUN_141b0f2e0(DAT_1438cc980, value3, 1);
        value5 = value3;
    }
    _InterlockedDecrement((long*)&apThis->m3238);
    FUN_14067ff00(&apThis->m34b0);
    if (apThis->m3480 != 0)
    {
        FUN_141b111f0(&apThis->m3480);
        apThis->m3490 = 0;
    }
    FUN_141b10fc0(&apThis->m3490);
    FUN_141b11250(&apThis->m3480);
    void* value14 = apThis->m3478;
    if (apThis->m3478 != 0)
    {
        void* value10 = apThis->m3478;
        if (_InterlockedDecrement((long*)&apThis->m3478->m0) == 0)
        {
            FUN_14067d160(value10);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value10, 0);
        }
        value14 = value10;
    }
    FUN_14067d160(&apThis->m3238);
    FUN_14067a3d0(&apThis->m31f0);
    FUN_14067a3d0(&apThis->m31b8);
    FUN_14067cf10(&apThis->m3180);
    apThis->m3100 = 0;
    apThis->m80 = DAT_142cea7f8;
    DAT_1458d0880 = 0;
    return DAT_142cea7f8;
}
}   // namespace f4m_140678780

// @f4 0x140678a70
namespace f4m_140678a70 {
struct CellPool;
struct CellSlots;
void FUN_14067c310(CellSlots* slots, CellPool** pool);

struct CellPoolBlock {
    uint8_t unk00[0x11600];
    CellSlots* slots;
};

struct CellManager {
    uint8_t unk00[0x100];
    CellPoolBlock block;
};

extern CellManager* DAT_1458d08a0;

struct CellQueue {
    void FUN_1406803d0();
};

struct CellLoader {
    void FUN_140678a70();

    uint8_t unk00[0x34b0];
    CellQueue queue;
};

// Resets the queue and fills 32 slots from the global pool.
void CellLoader::FUN_140678a70() {
    queue.FUN_1406803d0();
    CellPoolBlock* block = &DAT_1458d08a0->block;
    CellPool* pool = reinterpret_cast<CellPool*>(block);
    CellSlots* slots = reinterpret_cast<CellSlots*>(&block->slots);
    for (int32_t i = 0; i < 0x20; ++i) {
        FUN_14067c310(slots, &pool);
    }
}
}   // namespace f4m_140678a70

// @f4 0x140678ae0
namespace f4m_140678ae0 {
extern void FUN_14066c770(bool flag);
void FUN_140678ae0()
{
    FUN_14066c770(true);
}
}   // namespace f4m_140678ae0

// @f4 0x140678af0
namespace f4m_140678af0 {
extern "C" void FUN_1406806a0(void* arg1);
extern "C" void FUN_14066c770(uint8_t arg1);

extern "C" void FUN_140678af0(void* self)
{
    FUN_1406806a0((uint8_t*)self + 0x34b0);
    FUN_14066c770(1);
}
}   // namespace f4m_140678af0

// @f4 0x140678db0
namespace f4m_140678db0 {
// addr: 0x140678db0
// src: reasoned; PC_PDB_2019 0x140678db0 (BSFaceGenManager::UnloadPresetsTextures)

extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* mgr, int* state);
extern "C" void FUN_141b0f2e0(void* mgr, void* p, bool a);

struct FaceGenData_140678db0 {
    long refCount;
};

extern "C" void FUN_14067d160(FaceGenData_140678db0* self);

struct FaceGenDataPtr_140678db0 {
    FaceGenData_140678db0* ptr;
};

struct BSFaceGenManager_140678db0 {
    char pad[0x3470];
    void* presetTextures;
    FaceGenDataPtr_140678db0 presetData;
    void* presetArrayData;
    unsigned int presetArrayCapacity;
    unsigned int pad348c;
    unsigned int presetArraySize;
    unsigned int pad3494;
    unsigned int presetIndex;
};

void FUN_140678db0(BSFaceGenManager_140678db0* self) {
    if (self->presetArrayData) {
        self->presetArraySize = 0;
    }
    self->presetIndex = 0xFFFFFFFF;
    self->presetTextures = 0;

    FaceGenDataPtr_140678db0* holder = &self->presetData;
    FaceGenData_140678db0* p = holder->ptr;
    if (p) {
        holder->ptr = 0;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            FUN_14067d160(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, p, false);
        }
    }
}
}   // namespace f4m_140678db0

// @f4 0x140678fa0
namespace f4m_140678fa0 {
struct Obj_140678fa0;
struct Handler_140678fa0;

Handler_140678fa0* FUN_140687e10(Obj_140678fa0* obj);
void FUN_140678e40(void* self, Obj_140678fa0* obj);
void FUN_140684130(Handler_140678fa0* h, Obj_140678fa0* obj, float t);

struct Owner_140678fa0
{
    void FUN_140678fa0(Obj_140678fa0* obj, float t);
};

void Owner_140678fa0::FUN_140678fa0(Obj_140678fa0* obj, float t)
{
    if (obj && t >= 0.0f)
    {
        Handler_140678fa0* h = FUN_140687e10(obj);
        if (h)
        {
            FUN_140678e40(this, obj);
            FUN_140684130(h, obj, t);
        }
    }
}
}   // namespace f4m_140678fa0
