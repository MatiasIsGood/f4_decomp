// src/f4staging/f4blk_141de0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141def000
namespace f4m_141def000 {
// src: PC_PDB_2019 0x140060630 (twin 0x141def000)

struct hkMemoryAllocator_141def000 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141def000 {
    uint64_t f;
};

template <typename T>
struct hkArray_141def000 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141def000*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141def000<Elem_141def000>;
}   // namespace f4m_141def000

// @f4 0x141def090
namespace f4m_141def090 {
// Empty stub: returns immediately without touching any state.
void FUN_141def090() {
}
}   // namespace f4m_141def090

// @f4 0x141def0a0
namespace f4m_141def0a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141def0a0() {
}
}   // namespace f4m_141def0a0

// @f4 0x141def0b0
namespace f4m_141def0b0 {
void FUN_141def170();

void FUN_141def0b0(void)
{
    FUN_141def170();
    return;
}
}   // namespace f4m_141def0b0

// @f4 0x141def0c0
namespace f4m_141def0c0 {
// Empty stub: returns immediately without touching any state.
void FUN_141def0c0() {
}
}   // namespace f4m_141def0c0

// @f4 0x141def0d0
namespace f4m_141def0d0 {
// src: PC_PDB_2019 0x141def0d0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkcdStaticPvs {
public:
    hkcdStaticPvs(class hkFinishLoadedObjectFlag);
};

hkcdStaticPvs::hkcdStaticPvs(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141def0d0

// @f4 0x141def0e0
namespace f4m_141def0e0 {
struct Obj_141def0e0
{
    void* FUN_141def0e0();
};

void* Obj_141def0e0::FUN_141def0e0()
{
    return this;
}
}   // namespace f4m_141def0e0

// @f4 0x141def0f0
namespace f4m_141def0f0 {
struct Obj_141def0f0
{
    void* FUN_141def0f0();
};

void* Obj_141def0f0::FUN_141def0f0()
{
    return this;
}
}   // namespace f4m_141def0f0

// @f4 0x141def100
namespace f4m_141def100 {
// src: PC_PDB_2019 0x140060630 (twin 0x141def100)

struct hkMemoryAllocator_141def100 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141def100 {
    uint64_t f;
};

template <typename T>
struct hkArray_141def100 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141def100*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141def100<Elem_141def100>;
}   // namespace f4m_141def100

// @f4 0x141def270
namespace f4m_141def270 {
extern uint32_t DAT_145b02960;

struct ThreadContext
{
    uint8_t unk00[0x58];
    void* allocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*free)(void* allocator, void* object, uint32_t size);
};

void FUN_141def270(void* object)
{
    if (object != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(DAT_145b02960);
        void* allocator = context->allocator;
        AllocatorVtable* vtable = *(AllocatorVtable**)allocator;
        vtable->free(allocator, object, 0x70);
    }
}
}   // namespace f4m_141def270

// @f4 0x141def2b0
namespace f4m_141def2b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141def170(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141def2b0(void* self, uint32_t flags) {
    FUN_141def170(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x70);
    }
    return self;
}
}   // namespace f4m_141def2b0

// @f4 0x141def300
namespace f4m_141def300 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141def300(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141def300

// @f4 0x141def370
namespace f4m_141def370 {
// src: PC_PDB_2019 0x140060630 (twin 0x141def370)

struct hkMemoryAllocator_141def370 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141def370 {
    uint64_t f;
};

template <typename T>
struct hkArray_141def370 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141def370*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141def370<Elem_141def370>;
}   // namespace f4m_141def370

// @f4 0x141def410
namespace f4m_141def410 {
// Empty stub: returns immediately without touching any state.
void FUN_141def410() {
}
}   // namespace f4m_141def410

// @f4 0x141def420
namespace f4m_141def420 {
// Empty stub: returns immediately without touching any state.
void FUN_141def420() {
}
}   // namespace f4m_141def420

// @f4 0x141def430
namespace f4m_141def430 {
void FUN_141f53fd0(void* object);

void FUN_141def430(void* object)
{
    if (object != 0)
        FUN_141f53fd0(object);
}
}   // namespace f4m_141def430

// @f4 0x141def450
namespace f4m_141def450 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141def450(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141def450

// @f4 0x141def460
namespace f4m_141def460 {
// src: REASONED 0x141def460
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbRadialSelectorGenerator
{
public:
	hkbRadialSelectorGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xb8];
};

void* getVtablehkbRadialSelectorGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbRadialSelectorGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141def460

// @f4 0x141def4a0
namespace f4m_141def4a0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f54c90(void* apThis);

void FUN_141def4a0(void* apThis)
{
	if (apThis)
		FUN_141f54c90(apThis);
}
}   // namespace f4m_141def4a0

// @f4 0x141def4c0
namespace f4m_141def4c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141def4c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141def4c0

// @f4 0x141def4d0
namespace f4m_141def4d0 {
// src: PC_PDB_2019 0x141def4d0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbStateDependentModifier
{
public:
    hkbStateDependentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x90];
};

void* getVtablehkbStateDependentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbStateDependentModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141def4d0

// @f4 0x141def510
namespace f4m_141def510 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141def510;

struct Object_141def510
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142e6fc60[];
void FUN_1414b01b0(void*);

void FUN_141def510(Object_141def510* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142e6fc60;
        FUN_1414b01b0(&apArg1->m18);
        return;
    }
}
}   // namespace f4m_141def510

// @f4 0x141def540
namespace f4m_141def540 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141def540(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141def540

// @f4 0x141def550
namespace f4m_141def550 {
class hkFinishLoadedObjectFlag
{
public:
    int m_dummy;
    hkFinishLoadedObjectFlag(int v) : m_dummy(v) {}
};

struct hkStringPtr
{
    hkStringPtr(hkFinishLoadedObjectFlag);
};

struct hkbTestIdSelector
{
    virtual void dummy() {}
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    hkStringPtr str;

    hkbTestIdSelector(hkFinishLoadedObjectFlag f) : str(f) {}
};

void * FUN_141def550()
{
    hkbTestIdSelector obj((hkFinishLoadedObjectFlag(0)));
    return *(void **)&obj;
}
}   // namespace f4m_141def550

// @f4 0x141def580
namespace f4m_141def580 {
// addr: 0x141a98a50
// src: RTTI (hkxVertexAnimation constructor)

class hkFinishLoadedObjectFlag_141a98a50 { public: int m_finishing; };

extern const void* const DAT_142e6fc60[];

extern "C" void FUN_1414b01b0(void* self, hkFinishLoadedObjectFlag_141a98a50 flag);

struct hkxVertexAnimation_141a98a50
{
    const void* m_vtable;
    uint8_t m_pad[0x10];
    uint8_t m_vertData[0x88];
};

void* FUN_141def580(hkxVertexAnimation_141a98a50* self, hkFinishLoadedObjectFlag_141a98a50 flag)
{
    self->m_vtable = DAT_142e6fc60;
    FUN_1414b01b0(&self->m_vertData, flag);
    return self;
}
}   // namespace f4m_141def580

// @f4 0x141def5b0
namespace f4m_141def5b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*);

void* FUN_141def5b0(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141def5b0

// @f4 0x141def5f0
namespace f4m_141def5f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141def5f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141def5f0

// @f4 0x141def6b0
namespace f4m_141def6b0 {
// src: PC_PDB_2019 0x141def6b0
// hkbTestIdSelector::canSelect

enum hkbNodeType
{
    HKB_NODE_TYPE_Const = 8,
    HKB_NODE_TYPE_First = 0x30,
    HKB_NODE_TYPE_Last = 0x3F
};

class hkbCustomIdSelector
{
public:
    virtual ~hkbCustomIdSelector();

private:
    unsigned char m_state[8];       // 0x08, state of the base selector
};

class hkbTestIdSelector : public hkbCustomIdSelector
{
public:
    virtual void reservedSlot();
    virtual bool canSelect(hkbNodeType nodeType);

private:
    int m_int;                      // 0x10
    float m_real;                   // 0x14
    void* m_string;                 // 0x18
};

bool hkbTestIdSelector::canSelect(hkbNodeType nodeType)
{
    return nodeType == HKB_NODE_TYPE_Const ||
           (nodeType >= HKB_NODE_TYPE_First && nodeType <= HKB_NODE_TYPE_Last);
}
}   // namespace f4m_141def6b0

// @f4 0x141def6d0
namespace f4m_141def6d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141def6d0();
};

int BGSActionData::FUN_141def6d0() {
    return 0;
}
}   // namespace f4m_141def6d0

// @f4 0x141def6e0
namespace f4m_141def6e0 {
extern unsigned char DAT_14656d250[];

void* FUN_141def6e0()
{
    return DAT_14656d250;
}
}   // namespace f4m_141def6e0

// @f4 0x141def6f0
namespace f4m_141def6f0 {
extern unsigned char DAT_14656d110[];

void* FUN_141def6f0()
{
    return DAT_14656d110;
}
}   // namespace f4m_141def6f0

// @f4 0x141def700
namespace f4m_141def700 {
extern unsigned char DAT_14656d160[];

void* FUN_141def700()
{
    return DAT_14656d160;
}
}   // namespace f4m_141def700

// @f4 0x141def710
namespace f4m_141def710 {
extern unsigned char DAT_14656d1b0[];

void* FUN_141def710()
{
    return DAT_14656d1b0;
}
}   // namespace f4m_141def710

// @f4 0x141def720
namespace f4m_141def720 {
extern unsigned char DAT_14656d200[];

void* FUN_141def720()
{
    return DAT_14656d200;
}
}   // namespace f4m_141def720

// @f4 0x141def730
namespace f4m_141def730 {
void FUN_1414b01b0(void* object);

void FUN_141def730(void* object)
{
    if (object != 0)
        FUN_1414b01b0(object);
}
}   // namespace f4m_141def730

// @f4 0x141def750
namespace f4m_141def750 {
void FUN_1414b01c0();

void FUN_141def750(void)
{
    FUN_1414b01c0();
    return;
}
}   // namespace f4m_141def750

// @f4 0x141def760
namespace f4m_141def760 {
void FUN_1414b01b0(void* object);

void FUN_141def760(void* object)
{
    if (object != 0)
        FUN_1414b01b0(object);
}
}   // namespace f4m_141def760

// @f4 0x141def780
namespace f4m_141def780 {
void FUN_1414b01c0();

void FUN_141def780(void)
{
    FUN_1414b01c0();
    return;
}
}   // namespace f4m_141def780

// @f4 0x141def790
namespace f4m_141def790 {
void FUN_1414b01b0(void* object);

void FUN_141def790(void* object)
{
    if (object != 0)
        FUN_1414b01b0(object);
}
}   // namespace f4m_141def790

// @f4 0x141def7b0
namespace f4m_141def7b0 {
void FUN_1414b01c0();

void FUN_141def7b0(void)
{
    FUN_1414b01c0();
    return;
}
}   // namespace f4m_141def7b0

// @f4 0x141def7c0
namespace f4m_141def7c0 {
void FUN_1414b01b0(void* object);

void FUN_141def7c0(void* object)
{
    if (object != 0)
        FUN_1414b01b0(object);
}
}   // namespace f4m_141def7c0

// @f4 0x141def7e0
namespace f4m_141def7e0 {
void FUN_1414b01c0();

void FUN_141def7e0(void)
{
    FUN_1414b01c0();
    return;
}
}   // namespace f4m_141def7e0

// @f4 0x141def7f0
namespace f4m_141def7f0 {
void FUN_141f556b0(void* object);

void FUN_141def7f0(void* object)
{
    if (object != 0)
        FUN_141f556b0(object);
}
}   // namespace f4m_141def7f0

// @f4 0x141def810
namespace f4m_141def810 {
void FUN_141f553f0();

void FUN_141def810(void)
{
    FUN_141f553f0();
    return;
}
}   // namespace f4m_141def810

// @f4 0x141def820
namespace f4m_141def820 {
void FUN_1414b01b0(void*);

void* FUN_141def820(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141def820

// @f4 0x141def840
namespace f4m_141def840 {
void FUN_1414b01b0(void*);

void* FUN_141def840(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141def840

// @f4 0x141def860
namespace f4m_141def860 {
void FUN_1414b01b0(void*);

void* FUN_141def860(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141def860

// @f4 0x141def880
namespace f4m_141def880 {
void FUN_1414b01b0(void*);

void* FUN_141def880(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141def880

// @f4 0x141def930
namespace f4m_141def930 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141def930(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141def930

// @f4 0x141def970
namespace f4m_141def970 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141def970(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141def970

// @f4 0x141def9b0
namespace f4m_141def9b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141def9b0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141def9b0

// @f4 0x141def9f0
namespace f4m_141def9f0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141def9f0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_141def9f0

// @f4 0x141defa30
namespace f4m_141defa30 {
extern uint32_t DAT_145b02960;

struct TaskData_141defa30
{
    uint8_t unk00[0x58];
    void* dispatcher;
};

struct TaskDispatcher_141defa30
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* task, uint32_t size);
};

void FUN_141defa30(void* task)
{
    if (task == 0)
        return;

    TaskData_141defa30* data = (TaskData_141defa30*)TlsGetValue(DAT_145b02960);
    TaskDispatcher_141defa30* dispatcher = (TaskDispatcher_141defa30*)data->dispatcher;
    dispatcher->unk10(task, 0x88);
}
}   // namespace f4m_141defa30

// @f4 0x141defa70
namespace f4m_141defa70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414b01c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141defa70(void* self, uint32_t flags) {
    FUN_1414b01c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141defa70

// @f4 0x141defac0
namespace f4m_141defac0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414b01c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141defac0(void* self, uint32_t flags) {
    FUN_1414b01c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141defac0

// @f4 0x141defb10
namespace f4m_141defb10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414b01c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141defb10(void* self, uint32_t flags) {
    FUN_1414b01c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141defb10

// @f4 0x141defb60
namespace f4m_141defb60 {
extern uint32_t DAT_145b02960;

void FUN_1414b01c0(void* object);

struct TlsContext_141defb60
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_141defb60
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    TlsContext_141defb60* context;
};

void* FUN_141defb60(void* object, uint32_t flags)
{
    FUN_1414b01c0(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock_141defb60* tls = (TlsBlock_141defb60*)TlsGetValue(DAT_145b02960);
        tls->context->unk10(object, 0x20);
    }

    return object;
}
}   // namespace f4m_141defb60

// @f4 0x141defbb0
namespace f4m_141defbb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f553f0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141defbb0(void* self, uint32_t flags) {
    FUN_141f553f0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x88);
    }
    return self;
}
}   // namespace f4m_141defbb0

// @f4 0x141defc20
namespace f4m_141defc20 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1416e2ad0(void* apThis);

void FUN_141defc20(void* apThis)
{
	if (apThis)
		FUN_1416e2ad0(apThis);
}
}   // namespace f4m_141defc20

// @f4 0x141defc40
namespace f4m_141defc40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141defc40(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141defc40

// @f4 0x141defc50
namespace f4m_141defc50 {
// src: PC_PDB_2019 0x141defc50
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpScaledConvexShape
{
public:
	hknpScaledConvexShape(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtablehknpScaledConvexShape()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpScaledConvexShape obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141defc50

// @f4 0x141defc80
namespace f4m_141defc80 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1416df480(void* apThis);

void FUN_141defc80(void* apThis)
{
	if (apThis)
		FUN_1416df480(apThis);
}
}   // namespace f4m_141defc80

// @f4 0x141defca0
namespace f4m_141defca0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141defca0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141defca0

// @f4 0x141defcb0
namespace f4m_141defcb0 {
// src: PC_PDB_2019 0x141defcb0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hknpScaledConvexShapeBase
{
public:
    hknpScaledConvexShapeBase(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x60];
};

void* getVtablehknpScaledConvexShapeBase()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpScaledConvexShapeBase shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141defcb0

// @f4 0x141defd00
namespace f4m_141defd00 {
// Empty stub: returns immediately without touching any state.
void FUN_141defd00() {
}
}   // namespace f4m_141defd00

// @f4 0x141defd10
namespace f4m_141defd10 {
// Empty stub: returns immediately without touching any state.
void FUN_141defd10() {
}
}   // namespace f4m_141defd10

// @f4 0x141defd20
namespace f4m_141defd20 {
struct Obj_141defd20
{
    void* FUN_141defd20();
};

void* Obj_141defd20::FUN_141defd20()
{
    return this;
}
}   // namespace f4m_141defd20

// @f4 0x141defd30
namespace f4m_141defd30 {
// src: PC_PDB_2019 0x141defd30
namespace hkMeshTexture {
class RawBufferDescriptor {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hkMeshTexture::RawBufferDescriptor::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141defd30

// @f4 0x141defd40
namespace f4m_141defd40 {
extern unsigned char DAT_14656d530[];

void* FUN_141defd40()
{
    return DAT_14656d530;
}
}   // namespace f4m_141defd40

// @f4 0x141defd50
namespace f4m_141defd50 {
extern unsigned char DAT_14656d440[];

void* FUN_141defd50()
{
    return DAT_14656d440;
}
}   // namespace f4m_141defd50

// @f4 0x141defd60
namespace f4m_141defd60 {
extern unsigned char DAT_14656d490[];

void* FUN_141defd60()
{
    return DAT_14656d490;
}
}   // namespace f4m_141defd60

// @f4 0x141defd70
namespace f4m_141defd70 {
extern unsigned char DAT_14656d4e0[];

void* FUN_141defd70()
{
    return DAT_14656d4e0;
}
}   // namespace f4m_141defd70

// @f4 0x141defd80
namespace f4m_141defd80 {
extern unsigned char DAT_14656d580[];

void* FUN_141defd80()
{
    return DAT_14656d580;
}
}   // namespace f4m_141defd80

// @f4 0x141defd90
namespace f4m_141defd90 {
// Empty stub: returns immediately without touching any state.
void FUN_141defd90() {
}
}   // namespace f4m_141defd90

// @f4 0x141defda0
namespace f4m_141defda0 {
void FUN_141f56e00(void* object);

void FUN_141defda0(void* object)
{
    if (object != 0)
        FUN_141f56e00(object);
}
}   // namespace f4m_141defda0

// @f4 0x141defdc0
namespace f4m_141defdc0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141defdc0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141defdc0();
};

hkRefPtr_141defdc0::~hkRefPtr_141defdc0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141defdc0

// @f4 0x141defe30
namespace f4m_141defe30 {
// Empty stub: returns immediately without touching any state.
void FUN_141defe30() {
}
}   // namespace f4m_141defe30

// @f4 0x141defe40
namespace f4m_141defe40 {
void FUN_141f57e40(void* object);

void FUN_141defe40(void* object)
{
    if (object != 0)
        FUN_141f57e40(object);
}
}   // namespace f4m_141defe40

// @f4 0x141defe60
namespace f4m_141defe60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141defe60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141defe60

// @f4 0x141defe70
namespace f4m_141defe70 {
// src: PC_PDB_2019 0x141defe70

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkStorageSkinnedMeshShape
{
public:
    hkStorageSkinnedMeshShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x60];
};

void* getVtablehkStorageSkinnedMeshShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkStorageSkinnedMeshShape shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141defe70

// @f4 0x141defe90
namespace f4m_141defe90 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141defe90 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141defe90();
};

hkRefPtr_141defe90::~hkRefPtr_141defe90() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141defe90

// @f4 0x141defef0
namespace f4m_141defef0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141defef0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141defef0();
};

hkRefPtr_141defef0::~hkRefPtr_141defef0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141defef0

// @f4 0x141deff70
namespace f4m_141deff70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141deff70(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141deff70

// @f4 0x141deffb0
namespace f4m_141deffb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int DAT_145b02960;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* FUN_141deffb0(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = 0;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(DAT_145b02960)->m58->vf2(apArg1, 0x10);
    }
    return apArg1;
}
}   // namespace f4m_141deffb0
