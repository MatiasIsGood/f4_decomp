// src/f4staging/f4blk_1412a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <vector>
#include <functional>
#include <string.h>

// @f4 0x1412a5070
namespace f4m_1412a5070 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412a5070(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412a5070

// @f4 0x1412a5090
namespace f4m_1412a5090 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412a5090(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412a5090

// @f4 0x1412a50e0
namespace f4m_1412a50e0 {
struct Object_1412a50e0
{
    char pad00[0xC];
    volatile uint32_t flags;        // 0x0C
};

struct Manager_1412a50e0
{
    char pad00[0x100];
    char queue[1];                  // 0x100
};

extern Manager_1412a50e0* DAT_1438ccfd0;

void FUN_1400041b0(void* queue, Object_1412a50e0* object);

bool FUN_1412a50e0(void* unused, Object_1412a50e0** object)
{
    Object_1412a50e0* obj = *object;
    Manager_1412a50e0* manager = DAT_1438ccfd0;
uint32_t s = obj->flags & 0x70000000; if (s == 0x10000000 || s == 0x20000000)
    {
        FUN_1400041b0(manager->queue, obj);
        obj->flags;
    }
    return true;
}
}   // namespace f4m_1412a50e0

// @f4 0x1412a5130
namespace f4m_1412a5130 {
struct QueuedEntryState
{
    char pad00[0xc];
    volatile unsigned int flags;
};

struct EntryQueueOwner
{
    char pad000[0x100];
    char queue[8];
};

extern EntryQueueOwner* DAT_1438ccfd0;
void FUN_1400041b0(void* queue, QueuedEntryState* entry);

// Queues the entry when it is in state 1 or 2.
bool FUN_1412a5130(QueuedEntryState** entryRef)
{
    EntryQueueOwner* owner = DAT_1438ccfd0;
    QueuedEntryState* entry = *entryRef;
    unsigned int state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(owner->queue, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412a5130

// @f4 0x1412a51e0
namespace f4m_1412a51e0 {
// The callable as the source holds it: the flags and two pointers.  src: reasoned name
struct SourceCallable {
    volatile uint32_t flags;  // 0x00
    void* field10;   // 0x08
    void* field18;   // 0x10
};

// The source the implementation object is built from.  src: reasoned name
struct SourceBundle {
    void* field00;          // 0x00
    SourceCallable callable;  // 0x08
};

// The callable as the implementation object holds it.  src: reasoned name
struct ImplCallable {
    void* slot;      // 0x00
    uint32_t flags;  // 0x08
    void* field18;   // 0x10
    void* field20;   // 0x18
};

// The implementation object: its vtable and the callable.  src: reasoned name
struct ImplObject {
    void* vtbl;          // 0x00
    ImplCallable callable;  // 0x08
};

extern "C" void* DAT_142d8b718;  // ??_7_Func_impl<_Callable_obj<lambda_...>, ...>
extern "C" void FUN_1420b9c30(void* value, void** slot, void* extra);

// Builds the implementation object: installs the vtable, copies the callable and,
// when its move flag is set, moves the stored pointer and notifies it.
// src: reasoned name
ImplObject* MakeImplObject(ImplObject* self, const SourceBundle* src)
{
    ImplCallable* callable = &self->callable;
    self->vtbl = &DAT_142d8b718;
    callable->slot = 0;
    callable->flags = src->callable.flags;
    callable->field18 = src->callable.field10;
    callable->field20 = src->callable.field18;
    uint32_t bits = src->callable.flags >> 6;
    if (bits & 1) {
        void* value = src->field00;
        callable->slot = value;
        FUN_1420b9c30(value, &callable->slot, callable->field18);
    }
    return self;
}
}   // namespace f4m_1412a51e0

// @f4 0x1412a5280
namespace f4m_1412a5280 {
extern "C" void __fastcall FUN_1420b9c30(void* p, void* dst, uint64_t f10);

struct _1412a5280_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a5280_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a5280_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a5280_Obj(const _1412a5280_Obj& o);
};

_1412a5280_Obj::_1412a5280_Obj(const _1412a5280_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        FUN_1420b9c30(p, this, a3);
    }
}
}   // namespace f4m_1412a5280

// @f4 0x1412a5350
namespace f4m_1412a5350 {
extern "C" uint8_t DAT_142d8b718;
extern "C" void FUN_1420b9c30(void* boundObject, void* closure, void* extra);

struct Closure_1412a5350
{
    void* boundObject;                  
    uint32_t flags;                     
    uint32_t unk0c;                     
    void* unk10;                        
    void* unk18;                        
};

struct Source_1412a5350
{
    void* boundObject;                  
    uint32_t flags;                     
    uint32_t unk0c;                     
    void* unk10;                        
    void* unk18;                        
};

struct FunctionObject_1412a5350
{
    void* vtable;                        
    Closure_1412a5350 closure;           
};

FunctionObject_1412a5350* FUN_1412a5350(FunctionObject_1412a5350* function, Source_1412a5350* source)
{
    Closure_1412a5350* closure = &function->closure;
    function->vtable = &DAT_142d8b718;
    closure->boundObject = 0;
    closure->flags = source->flags;
    (&closure->unk10)[0] = source->unk10;
    closure->unk18 = source->unk18;

    bool enabled = (source->flags >> 6) & 1;
    if (enabled)
    {
        void* obj = source->boundObject;
        closure->boundObject = obj;
        FUN_1420b9c30(obj, closure, closure->unk10);
    }

    return function;
}
}   // namespace f4m_1412a5350

// @f4 0x1412a53f0
namespace f4m_1412a53f0 {
extern "C" void __fastcall FUN_1420b9c30(void* p, void* dst, uint64_t f10);

struct _1412a53f0_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a53f0_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a53f0_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a53f0_Obj(const _1412a53f0_Obj& o);
};

_1412a53f0_Obj::_1412a53f0_Obj(const _1412a53f0_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        FUN_1420b9c30(p, this, a3);
    }
}
}   // namespace f4m_1412a53f0

// @f4 0x1412a5440
namespace f4m_1412a5440 {
extern "C" void __fastcall FUN_1420b9c30(void* p, void* dst, uint64_t f10);

struct _1412a5440_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a5440_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a5440_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a5440_Obj(const _1412a5440_Obj& o);
};

_1412a5440_Obj::_1412a5440_Obj(const _1412a5440_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        FUN_1420b9c30(p, this, a3);
    }
}
}   // namespace f4m_1412a5440

// @f4 0x1412a5490
namespace f4m_1412a5490 {
void FUN_1412a5d50(char*, char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412a5490(char* arg0, char* arg1)
{
    uint64_t out1;
    FUN_1412a5d50(arg0, arg1, &out1);
    return arg0;
}
}   // namespace f4m_1412a5490

// @f4 0x1412a5a70
namespace f4m_1412a5a70 {
// FUN_1412a5a70: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a5a70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a5a70(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1412a5a70* FUN_1412a5a70(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a5a70) < a_count ||
               (block = HeapAllocate_1412a5a70(a_count * sizeof(Item_1412a5a70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a5a70*>(block);
}
}   // namespace f4m_1412a5a70

// @f4 0x1412a5ae0
namespace f4m_1412a5ae0 {
// FUN_1412a5ae0: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a5ae0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a5ae0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1412a5ae0* FUN_1412a5ae0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a5ae0) < a_count ||
               (block = HeapAllocate_1412a5ae0(a_count * sizeof(Item_1412a5ae0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a5ae0*>(block);
}
}   // namespace f4m_1412a5ae0

// @f4 0x1412a5b50
namespace f4m_1412a5b50 {
// FUN_1412a5b50: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a5b50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a5b50(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1412a5b50* FUN_1412a5b50(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a5b50) < a_count ||
               (block = HeapAllocate_1412a5b50(a_count * sizeof(Item_1412a5b50))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a5b50*>(block);
}
}   // namespace f4m_1412a5b50

// @f4 0x1412a5bc0
namespace f4m_1412a5bc0 {
extern unsigned char DAT_1438cc980[];  // MemoryManager instance  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;         // MemoryManager init fence  // src: PDB 1.10.155

void FUN_141b0f450(void* manager, unsigned* initFence);                                       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(void* manager, unsigned __int64 size, unsigned alignment, bool aligned); // MemoryManager::Allocate  // src: PDB 1.10.155

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// std::_Allocate  // src: PDB 1.10.155
// Allocates room for count stored callables from the game heap; throws bad_alloc on overflow or failure.
static void* GameAllocate(unsigned __int64 size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

void* FUN_1412a5bc0(unsigned __int64 count, void*)
{
    void* block = 0;
    if (count != 0) {
        if (count > (unsigned __int64)-1 / 16
            || (block = GameAllocate(count * 16)) == 0)
            std::_Xbad_alloc();
    }
    return block;
}
}   // namespace f4m_1412a5bc0

// @f4 0x1412a5c30
namespace f4m_1412a5c30 {
// FUN_1412a5c30: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a5c30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a5c30(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1412a5c30* FUN_1412a5c30(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a5c30) < a_count ||
               (block = HeapAllocate_1412a5c30(a_count * sizeof(Item_1412a5c30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a5c30*>(block);
}
}   // namespace f4m_1412a5c30

// @f4 0x1412a5cf0
namespace f4m_1412a5cf0 {
float FUN_140b58330(char*, char*);
float FUN_1412a3700(float);
extern char DAT_145adc148[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_1412a5cf0(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    float result2 = FUN_140b58330(arg3, DAT_145adc148);
    if (value1 == 0) {
        return FUN_1412a3700(result2);
    }
    return result2;
}
}   // namespace f4m_1412a5cf0

// @f4 0x1412a5d50
namespace f4m_1412a5d50 {
// src: PC_PDB_2019 0x1412a5d50
extern "C" {
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern char DAT_142d8b718[];
    void FUN_141b0f450(void* cbuffer, unsigned int* fence);
    void* FUN_141b0efd0(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
    void FUN_1420b9c30(void* object, void* value, void* arg);
}
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }
struct BindObj { void* f0; unsigned int f8; char pad[4]; void* f10; void* f18; };
struct Callable { void* f0; unsigned int f8; char pad[4]; void* f10; void* f18; };
struct FuncImpl { const void* vtbl; Callable callable; };
struct ImplRef { FuncImpl* p; };
struct FuncClass { char pad[0x18]; FuncImpl* impl; };

void FUN_1412a5d50(FuncClass* self, BindObj* src) {
    ImplRef ir; 
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ir.p = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false);
    if (!ir.p) std::_Xbad_alloc();
    Callable* c = &ir.p->callable;
    ir.p->vtbl = &DAT_142d8b718;
    Callable* d = &ir.p->callable; c = d; c->f0 = 0; c->f8 = src->f8; c->f10 = src->f10; c->f18 = src->f18;
    unsigned int hi = src->f8 >> 6; bool b = (hi & 1) != 0;
    if (b) { void* fn = src->f0; void* a3; c->f0 = fn; memcpy(&a3, (char*)c+0x10, 8); FUN_1420b9c30(fn, c, a3); }
    self->impl = ir.p;
}
}   // namespace f4m_1412a5d50
