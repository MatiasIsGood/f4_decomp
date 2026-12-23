// src/f4staging/f4blk_142330000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423370b0
namespace f4m_1423370b0 {
struct Vtable_1423370b0 {
    void* pad00;
    void* pad08;
    void (*method)(void* self);
};

struct Object_1423370b0 {
    const Vtable_1423370b0* vtable;
    char unk08[0x38];
    void* unk40;
};

extern const char DAT_142eeb5a0;

void FUN_1423370b0(Object_1423370b0* self)
{
    if (self->unk40 != 0) {
        Vtable_1423370b0* vt = *(Vtable_1423370b0**)self->unk40;
        vt->method(self->unk40);
    }

    self->vtable = (const Vtable_1423370b0*)&DAT_142eeb5a0;
}
}   // namespace f4m_1423370b0

// @f4 0x1423370e0
namespace f4m_1423370e0 {
struct Vtable_1423370e0 {
    void* pad00;
    void* pad08;
    void (*method)(void* self);
};

struct Object_1423370e0 {
    const Vtable_1423370e0* vtable;
    char unk08[0x38];
    void* unk40;
};

extern const char DAT_142eeb5a0;

void FUN_1423370e0(Object_1423370e0* self)
{
    if (self->unk40 != 0) {
        Vtable_1423370e0* vt = *(Vtable_1423370e0**)self->unk40;
        vt->method(self->unk40);
    }

    self->vtable = (const Vtable_1423370e0*)&DAT_142eeb5a0;
}
}   // namespace f4m_1423370e0

// @f4 0x142337110
namespace f4m_142337110 {
extern "C" void FUN_14243e4e0(void* self);
extern "C" void* DAT_142eeb5d0;
extern "C" void* DAT_146577eb0;

extern "C" void FUN_142337110(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142eeb5d0;
    FUN_14243e4e0(p + 0x20);
    void* obj = DAT_146577eb0;
    void** vtable = *reinterpret_cast<void***>(obj);
    void* arg = *reinterpret_cast<void**>(p + 8);
    reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(obj, arg);
}
}   // namespace f4m_142337110

// @f4 0x142337150
namespace f4m_142337150 {
// The global service that owns the registered payloads. Its vtable slot at
// 0x60 removes one payload; the remaining slots belong to other operations.
struct Service {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slotA() = 0;
    virtual void slotB() = 0;
    virtual void unregister(void* payload) = 0;
};

// A registered entry: a vptr-like header, the payload handed to the service,
// and a trailing sub-object released before the entry is unregistered.
struct Entry {
    unsigned char* header;
    void* payload;
    unsigned char reserved[0x10];
    unsigned char subObject[0x20];
};

extern "C" {
extern unsigned char DAT_142eeb5d0[];
extern Service* DAT_146577eb0;
void FUN_14243e4e0(void* object);
}

void FUN_142337150(Entry* entry)
{
    entry->header = DAT_142eeb5d0;
    FUN_14243e4e0(entry->subObject);
    DAT_146577eb0->unregister(entry->payload);
}
}   // namespace f4m_142337150

// @f4 0x1423371b0
namespace f4m_1423371b0 {
struct Vtable_1423371b0 {
    void* pad00;
    void* pad08;
    void (*method)(void* self);
};

struct Object_1423371b0 {
    const Vtable_1423371b0* vtable;
    char unk08[0x38];
    void* unk40;
};

extern const char DAT_142eeb5a0;

void FUN_1423371b0(Object_1423371b0* self)
{
    if (self->unk40 != 0) {
        Vtable_1423371b0* vt = *(Vtable_1423371b0**)self->unk40;
        vt->method(self->unk40);
    }

    self->vtable = (const Vtable_1423371b0*)&DAT_142eeb5a0;
}
}   // namespace f4m_1423371b0

// @f4 0x142337200
namespace f4m_142337200 {
extern "C" void FUN_14243e4e0(void* self);
extern "C" void* DAT_142eeb5d0;
extern "C" void* DAT_146577eb0;

extern "C" void FUN_142337200(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142eeb5d0;
    FUN_14243e4e0(p + 0x20);
    void* obj = DAT_146577eb0;
    void** vtable = *reinterpret_cast<void***>(obj);
    void* arg = *reinterpret_cast<void**>(p + 8);
    reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(obj, arg);
}
}   // namespace f4m_142337200

// @f4 0x142337240
namespace f4m_142337240 {
struct Object;
class Type1_218;
class Type_146577eb0;
class Type3_a8;
class Type4_a0;

struct Member170_Object
{
	char data[0x28];
};

struct Member1b8_Object
{
	char data[0x60];
};

struct Object
{
	char* p0;
	char* p8;
	char pad10[0x90];
	Type4_a0* pa0;
	Type3_a8* pa8;
	char padb0[0xa0];
	char* p150;
	unsigned __int64 u158;
	char pad160[0x10];
	Member170_Object k170;
	char* p198;
	unsigned __int64 u1a0;
	char pad1a8[0x10];
	Member1b8_Object k1b8;
	Type1_218* p218;
};

class Type1_218
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

class Type3_a8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

class Type4_a0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

extern char DAT_142eeb6a0[];
extern char DAT_142eeb718[];
extern char DAT_142eeb5d0[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_142338fb0();
void FUN_14243e4e0(void*);
void FUN_14243c2c0(Object*);

void FUN_142337240(Object* apThis)
{
	apThis->p0 = DAT_142eeb6a0;
	apThis->p8 = DAT_142eeb718;
	FUN_142338fb0();
	Type1_218* v0 = (Type1_218*)apThis->p218;
	if (v0)
	{
	v0->V2();
	}
	apThis->p198 = DAT_142eeb5d0;
	FUN_14243e4e0(&apThis->k1b8);
	DAT_146577eb0->V12(apThis->u1a0);
	apThis->p150 = DAT_142eeb5d0;
	FUN_14243e4e0(&apThis->k170);
	DAT_146577eb0->V12(apThis->u158);
	Type3_a8* v1 = (Type3_a8*)apThis->pa8;
	if (v1)
	{
	v1->V2();
	}
	Type4_a0* v2 = (Type4_a0*)apThis->pa0;
	if (v2)
	{
	v2->V2();
	}
	FUN_14243c2c0(apThis);
}
}   // namespace f4m_142337240

// @f4 0x142337320
namespace f4m_142337320 {
struct Vtable_142337320 {
    void* pad00;
    void* pad08;
    void (*method)(void* self);
};

struct Object_142337320 {
    const Vtable_142337320* vtable;
    char unk08[0x38];
    void* unk40;
};

extern const char DAT_142eeb5a0;

void FUN_142337320(Object_142337320* self)
{
    if (self->unk40 != 0) {
        Vtable_142337320* vt = *(Vtable_142337320**)self->unk40;
        vt->method(self->unk40);
    }

    self->vtable = (const Vtable_142337320*)&DAT_142eeb5a0;
}
}   // namespace f4m_142337320

// @f4 0x1423373c0
namespace f4m_1423373c0 {
// The class's vtable, installed by the deleting destructor.  src: reasoned name
extern "C" uint8_t DAT_142eeb5a0[];

// The allocation manager singleton that frees the object.  src: reasoned name
extern "C" uint8_t* DAT_146577eb0;

// The manager whose twelfth virtual slot frees a block.  src: reasoned name
class AllocationManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Free(void* object);  // 0x60
};

// The reference-counted object owning the payload at 0x40.  src: reasoned name
class OwnedPayload {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void Release();  // 0x10
};

// The destroyed object: the vtable, padding and the owned payload pointer.  src: reasoned name
struct DestructedObject {
    void* vtable;        // 0x00
    uint8_t pad08[0x38];
    OwnedPayload* payload;  // 0x40
};

// Tears the object down, releases its payload and frees it when the delete flag is set.
// src: reasoned name
void* DestructedObject_Delete(DestructedObject* self, uint32_t flags)
{
    if (self->payload != NULL)
        self->payload->Release();

    *(void**)self = DAT_142eeb5a0;

    if (flags & 1)
        ((AllocationManager*)DAT_146577eb0)->Free(self);

    return self;
}
}   // namespace f4m_1423373c0

// @f4 0x142337410
namespace f4m_142337410 {
extern "C" void* DAT_146577eb0;
extern "C" void* DAT_142eeb5a0;

struct FUN_1423373c0_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" FUN_1423373c0_Struct* FUN_142337410(FUN_1423373c0_Struct* self, uint32_t flags)
{
    void* obj = self->unk40;
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*FUN_VTBL_10)(void*);
        reinterpret_cast<FUN_VTBL_10>(vtbl[2])(obj);
    }
    self->vtable = &DAT_142eeb5a0;
    if ((flags & 1) != 0) {
        void** mgr = *reinterpret_cast<void***>(DAT_146577eb0);
        typedef void (*FUN_VTBL_60)(void*, void*);
        reinterpret_cast<FUN_VTBL_60>(mgr[0xc])(DAT_146577eb0, self);
    }
    return self;
}
}   // namespace f4m_142337410

// @f4 0x142337460
namespace f4m_142337460 {
// The class's vtable, whose deleting-destructor slot is installed here.  src: reasoned name
extern "C" uint8_t DAT_142eeb5d0[];

// Destroys the sub-object embedded at 0x20.  src: reasoned name
extern "C" void FUN_14243e4e0(void* member);

// The allocation manager singleton that tracks the object's payload.  src: reasoned name
extern "C" uint8_t* DAT_146577eb0;

// Releases memory through the game's aligned allocator.  src: shared symbol map
void FreeDefaultAlignedAllocation(void* memory);

// The manager whose twelfth virtual slot detaches a tracked payload.  src: reasoned name
class AllocationManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Detach(void* payload);  // 0x60
};

// The destroyed object: the vtable, the tracked payload at 0x08 and a sub-object at 0x20.  src: reasoned name
struct TrackedObject {
    void* vtable;       // 0x00
    void* payload;      // 0x08
    char pad10[0x10];   // 0x10
    char subObject[1];  // 0x20
};

// Tears the object down, detaches its payload and frees it when the delete flag is set.  src: reasoned name
void* TrackedObject_ScalarDelete(TrackedObject* self, uint32_t flags)
{
    *(void**)self = DAT_142eeb5d0;
    FUN_14243e4e0(self->subObject);

    ((AllocationManager*)DAT_146577eb0)->Detach(self->payload);

    if (flags & 1)
        FreeDefaultAlignedAllocation(self);

    return self;
}
}   // namespace f4m_142337460

// @f4 0x1423374b0
namespace f4m_1423374b0 {
// The class's vtable, whose deleting-destructor slot is installed here.  src: reasoned name
extern "C" uint8_t DAT_142eeb5d0[];

// Destroys the sub-object embedded at 0x20.  src: reasoned name
extern "C" void FUN_14243e4e0(void* member);

// The allocation manager singleton that tracks the object's payload.  src: reasoned name
extern "C" uint8_t* DAT_146577eb0;

// Releases memory through the game's aligned allocator.  src: shared symbol map
void FreeDefaultAlignedAllocation(void* memory);

// The manager whose twelfth virtual slot detaches a tracked payload.  src: reasoned name
class AllocationManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Detach(void* payload);  // 0x60
};

// The destroyed object: the vtable, the tracked payload at 0x08 and a sub-object at 0x20.  src: reasoned name
struct TrackedObject {
    void* vtable;       // 0x00
    void* payload;      // 0x08
    char pad10[0x10];   // 0x10
    char subObject[1];  // 0x20
};

// Tears the object down, detaches its payload and frees it when the delete flag is set.  src: reasoned name
void* TrackedObject_Delete(TrackedObject* self, uint32_t flags)
{
    *(void**)self = DAT_142eeb5d0;
    FUN_14243e4e0(self->subObject);

    ((AllocationManager*)DAT_146577eb0)->Detach(self->payload);

    if (flags & 1)
        FreeDefaultAlignedAllocation(self);

    return self;
}
}   // namespace f4m_1423374b0

// @f4 0x142337500
namespace f4m_142337500 {
extern "C" void* DAT_146577eb0;
extern "C" void* DAT_142eeb5a0;

struct FUN_1423373c0_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" FUN_1423373c0_Struct* FUN_142337500(FUN_1423373c0_Struct* self, uint32_t flags)
{
    void* obj = self->unk40;
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*FUN_VTBL_10)(void*);
        reinterpret_cast<FUN_VTBL_10>(vtbl[2])(obj);
    }
    self->vtable = &DAT_142eeb5a0;
    if ((flags & 1) != 0) {
        void** mgr = *reinterpret_cast<void***>(DAT_146577eb0);
        typedef void (*FUN_VTBL_60)(void*, void*);
        reinterpret_cast<FUN_VTBL_60>(mgr[0xc])(DAT_146577eb0, self);
    }
    return self;
}
}   // namespace f4m_142337500

// @f4 0x142337550
namespace f4m_142337550 {
extern "C" void* DAT_142eeb5a0;
extern "C" void* DAT_146577eb0;

extern "C" void* FUN_142337550(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &DAT_142eeb5a0;
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}
}   // namespace f4m_142337550

// @f4 0x142337590
namespace f4m_142337590 {
extern "C" void* DAT_142eeb5a0;
extern "C" void* DAT_146577eb0;

extern "C" void* FUN_142337590(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &DAT_142eeb5a0;
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}
}   // namespace f4m_142337590

// @f4 0x1423375d0
namespace f4m_1423375d0 {
extern "C" void* DAT_142eeb5d0;
extern "C" void FUN_14243e4e0(void* self);
extern "C" void* DAT_146577eb0;
extern "C" void FUN_140003110(void* ptr);

struct Cls_1423375d0 {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];
    void* unk20;
};

extern "C" Cls_1423375d0* FUN_1423375d0(Cls_1423375d0* self, uint32_t flags)
{
    self->vtable = &DAT_142eeb5d0;
    FUN_14243e4e0(reinterpret_cast<uint8_t*>(self) + 0x20);
    void* obj = DAT_146577eb0;
    void* arg = self->unk08;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(obj, arg);
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1423375d0

// @f4 0x142337620
namespace f4m_142337620 {
void FUN_142337240(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142337620(void* apArg1, int apArg2)
{
    FUN_142337240(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142337620

// @f4 0x142337650
namespace f4m_142337650 {
extern "C" void* DAT_146577eb0;
extern "C" void* DAT_142eeb5a0;

struct FUN_1423373c0_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" FUN_1423373c0_Struct* FUN_142337650(FUN_1423373c0_Struct* self, uint32_t flags)
{
    void* obj = self->unk40;
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*FUN_VTBL_10)(void*);
        reinterpret_cast<FUN_VTBL_10>(vtbl[2])(obj);
    }
    self->vtable = &DAT_142eeb5a0;
    if ((flags & 1) != 0) {
        void** mgr = *reinterpret_cast<void***>(DAT_146577eb0);
        typedef void (*FUN_VTBL_60)(void*, void*);
        reinterpret_cast<FUN_VTBL_60>(mgr[0xc])(DAT_146577eb0, self);
    }
    return self;
}
}   // namespace f4m_142337650

// @f4 0x1423376b0
namespace f4m_1423376b0 {
uint64_t FUN_14243e670(uint64_t, uint64_t);

uint8_t FUN_1423376b0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = FUN_14243e670((arg1 + 0x20), ((arg2 + 15) >> 4));
    if (!(callResult1 != 0xffffffffffffffffULL)) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + ((callResult1 >> 0x18) * 8));
    *reinterpret_cast<uint64_t*>(arg3) = value3;
    *reinterpret_cast<uint64_t*>(arg4) = (static_cast<uint64_t>((static_cast<uint32_t>(callResult1) & 0xffffff)) << 4);
    return 1;
}
}   // namespace f4m_1423376b0

// @f4 0x142337730
namespace f4m_142337730 {
// src: PC_PDB_2019 0x142337730 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enum and member names of the stand-in types; layouts, vtable slot order)
// Written after the Scaleform GFx 4.3 source (MeshCache::AllocCacheItem and allocBuffer), in our own words.
struct ID3D11Device;
struct ID3D11DeviceContext;

namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (class: the allocator of address ranges; only the release is used)
    class AllocAddr
    {
    public:
        unsigned __int64 Alloc(unsigned __int64 size);
        unsigned __int64 Free(unsigned __int64 addr, unsigned __int64 size);

        unsigned char unknownField000[0x18];
    };

    // src: PDB 1.10.155 (the intrusive list of the library: nodes carry their own links)
    template <class NodeT>
    struct ListNode
    {
        NodeT* pPrev;
        NodeT* pNext;
    };

    template <class NodeT>
    struct List
    {
        NodeT* GetNull() { return static_cast<NodeT*>(&Root); }
        NodeT* GetFirst() { return Root.pNext; }
        bool IsNull(const NodeT* pnode) { return pnode == GetNull(); }

        void PushBack(NodeT* pnode)
        {
            pnode->pPrev = Root.pPrev;
            pnode->pNext = GetNull();
            Root.pPrev->pNext = pnode;
            Root.pPrev = pnode;
        }

        ListNode<NodeT> Root;
    };

    namespace Render
    {
        class MeshBase;

        struct VertexFormat
        {
            unsigned Size;
            void* pElements;
            void* pSysFormat;
        };

        // src: PDB 1.10.155 (enum)
        enum FenceType
        {
            FenceType_Vertex = 0,
            FenceType_Fragment = 1
        };

        // src: PDB 1.10.155 (class; the two members of the fence this code calls)
        class FenceImpl
        {
        public:
            bool IsPending(FenceType waitType) const;
            void WaitFence(FenceType waitType) const;

            unsigned char unknownField000[0x20];
        };

        // src: PDB 1.10.155 (class)
        class Fence
        {
        public:
            bool IsPending(FenceType waitType) const { return (HasData && Data) ? Data->IsPending(waitType) : false; }
            void WaitFence(FenceType waitType) const
            {
                if (HasData && Data)
                    Data->WaitFence(waitType);
            }

            FenceImpl* Data;                            // +0x0
            unsigned short RefCount;                    // +0x8
            unsigned char HasData;                      // +0xa
        };

        // src: PDB 1.10.155 (enum)
        enum MeshCacheListType
        {
            MCL_Uncached = 0,
            MCL_InFlight = 1,
            MCL_ThisFrame = 2,
            MCL_PrevFrame = 3,
            MCL_LRUTail = 4,
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        // src: PDB 1.10.155 (class; the batch of cache items stays in the library)
        class MeshCacheItem : public ListNode<MeshCacheItem>
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum MeshType
            {
                Mesh_Regular = 0,
                Mesh_Complex = 1,
                Mesh_Destroyed = 2
            };

            // src: PDB 1.10.155 (struct)
            struct MeshBaseContent
            {
                void* pData;
                unsigned __int64 Size;
                unsigned __int64 StrideSize;
                unsigned HashKey;
            };

            unsigned char unknownField010[0x40];
            Fence* GPUFence;                            // +0x50
        };

        // src: PDB 1.10.155 (class: the lists of cache items)
        class MeshCacheListSet
        {
        public:
            // src: PDB 1.10.155 (struct)
            struct ListSlot : public List<MeshCacheItem>
            {
                unsigned __int64 Size;
            };

            bool EvictPendingFree(AllocAddr& a, bool force = false);
            bool EvictLRU(ListSlot& list, AllocAddr& a, unsigned __int64 size);
            bool EvictLRUTillLimit(ListSlot& list, AllocAddr& a, unsigned __int64 size, unsigned __int64 limit);

            ListSlot& GetSlot(MeshCacheListType type) { return Slots[type]; }

            void* pCache;                               // +0x0
            ListSlot Slots[MCL_ItemCount];              // +0x8
        };

        // src: PDB 1.10.155 (class: a buffer of the cache; the links and the allocation type are the library's)
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum AllocType
            {
                AT_None = 0,
                AT_Reserve = 1,
                AT_Chunk = 2,
                AT_Direct = 3
            };

            virtual ~MeshBuffer();

            unsigned Arena;                             // +0x18
            AllocType Type;                             // +0x1c
            unsigned __int64 Size;                      // +0x20
            void* pData;                                // +0x28
        };

        // src: PDB 1.10.155 (struct: the limits the cache runs with)
        struct MeshCacheParams
        {
            unsigned __int64 MemReserve;
            unsigned __int64 MemLimit;
            unsigned __int64 MemGranularity;
            unsigned __int64 LRUTailSize;
            unsigned __int64 StagingBufferSize;
            unsigned __int64 VBLockEvictSizeLimit;
            unsigned MaxBatchInstances;
            unsigned InstancingThreshold;
            unsigned NoBatchVerticesSizeThreshold;
            unsigned MaxVerticesSizeInBatch;
            unsigned MaxIndicesInBatch;
        };

        namespace D3D1x
        {
            class VertexBuffer;
            class IndexBuffer;
            class MeshBuffer;

            // src: PDB 1.10.155 (struct: the singly linked list of buffers locked this frame)
            struct LockList
            {
                inline void Add(MeshBuffer* pbuffer);

                MeshBuffer* pFirst;
            };

            // src: PDB 1.10.155 (class: a mappable vertex or index buffer; the slots are named by offset except the lock)
            class MeshBuffer : public Render::MeshBuffer
            {
            public:
                virtual bool unknown008(void* pdevice);
                virtual bool DoLock(ID3D11DeviceContext* pcontext) = 0;

                unsigned char* Lock(LockList& list, ID3D11DeviceContext* pcontext)
                {
                    if (!pData)
                    {
                        if (!DoLock(pcontext))
                            return 0;
                        list.Add(this);
                    }
                    return (unsigned char*)pData;
                }

                unsigned __int64 Index;                 // +0x30
                MeshBuffer* pNextLock;                  // +0x38
            };

            void LockList::Add(MeshBuffer* pbuffer)
            {
                pbuffer->pNextLock = pFirst;
                pFirst = pbuffer;
            }

            // src: PDB 1.10.155 (class: the cache item of this renderer)
            class MeshCacheItem : public Render::MeshCacheItem
            {
            public:
                static MeshCacheItem* Create(MeshType type, MeshCacheListSet* plist, MeshBaseContent& content,
                                             VertexBuffer* pvb, IndexBuffer* pib, unsigned __int64 vbOffset,
                                             unsigned __int64 vbSize, unsigned vertexCount, unsigned __int64 ibOffset,
                                             unsigned __int64 ibSize, unsigned indexCount);
            };

            // src: PDB 1.10.155 (class: a set of buffers with one address allocator)
            class MeshBufferSet
            {
            public:
                virtual ~MeshBufferSet();
                virtual MeshBuffer* CreateBuffer(unsigned __int64 size, Render::MeshBuffer::AllocType type,
                                                 unsigned arena, MemoryHeap* pheap, ID3D11Device* pdevice);

                bool Alloc(unsigned __int64 size, MeshBuffer** pbuffer, unsigned __int64* poffset);

                // src: PDB 1.10.155 (static: bytes to allocator units of 16 bytes)
                static unsigned __int64 SizeToAllocatorUnit(unsigned __int64 size) { return (size + 15) >> 4; }

                MeshBuffer** pBufferData;               // +0x8 (the data pointer of the buffer array)
                unsigned char unknownField010[0x10];
                AllocAddr Allocator;                    // +0x20
                unsigned __int64 Granularity;           // +0x38
                unsigned __int64 TotalSize;             // +0x40
            };
        }

        // src: PDB 1.10.155 (class; the virtual slots not called here are named by offset)
        class MeshCache
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum AllocResult
            {
                Alloc_Fail = 0,
                Alloc_Fail_TooBig = 1,
                Alloc_Fail_ThisFrame = 2,
                Alloc_Success = 3,
                Alloc_StateError = 4
            };

            virtual ~MeshCache();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual bool LockBuffers();
            virtual bool AreBuffersLocked() const;
            virtual void unknown038();
            // src: PDB 1.10.155 (slot name)
            virtual unsigned __int64 Evict(Render::MeshCacheItem* pitem, AllocAddr* pallocator = 0, MeshBase* pskipMesh = 0);
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual AllocResult AllocCacheItem(MeshCacheItem** pdata, unsigned char** pvertexDataStart,
                                               unsigned short** pindexDataStart, MeshCacheItem::MeshType meshType,
                                               MeshCacheItem::MeshBaseContent& mc, unsigned __int64 vertexBufferSize,
                                               unsigned vertexCount, unsigned indexCount, bool waitForCache,
                                               const VertexFormat* pformat);

            unsigned char unknownField008[0x8];
            MemoryHeap* pHeap;                          // +0x10
            void* pRQCaches;                            // +0x18
            MeshCacheParams Params;                     // +0x20
            unsigned char unknownField068[0xa0 - 0x68];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class MeshCache : public Render::MeshCache
            {
            public:
                virtual AllocResult AllocCacheItem(Render::MeshCacheItem** pdata, unsigned char** pvertexDataStart,
                                                   unsigned short** pindexDataStart, Render::MeshCacheItem::MeshType meshType,
                                                   Render::MeshCacheItem::MeshBaseContent& mc,
                                                   unsigned __int64 vertexBufferSize, unsigned vertexCount,
                                                   unsigned indexCount, bool waitForCache, const VertexFormat* pformat);

            private:
                // src: PDB 1.10.155 (smallest buffer granularity the library supports)
                enum
                {
                    MinSupportedGranularity = 0x4000
                };

                bool allocBuffer(unsigned __int64* poffset, Render::D3D1x::MeshBuffer** pbuffer, MeshBufferSet& mbs,
                                 unsigned __int64 size, bool waitForCache);

                unsigned __int64 getTotalSize() const { return VertexBuffers.TotalSize + IndexBuffers.TotalSize; }

                ID3D11Device* pDevice;                  // +0xa0
                ID3D11DeviceContext* pDeviceContext;    // +0xa8
                void* pShaderManager;                   // +0xb0
                MeshCacheListSet CacheList;             // +0xb8
                MeshBufferSet VertexBuffers;            // +0x150
                MeshBufferSet IndexBuffers;             // +0x198
                bool Locked;                            // +0x1e0
                unsigned __int64 VBSizeEvictedInLock;   // +0x1e8
                LockList LockedBuffers;                 // +0x1f0
                List<Render::MeshBuffer> ChunkBuffers;  // +0x1f8
                List<Render::MeshBuffer> PendingDestructionBuffers; // +0x208
                void* pMaskEraseBatchVertexBuffer;      // +0x218
            };

            // @f4-second-body 0x1423376b0
            // src: PC_PDB_2019 0x1423376b0 (function name, parameter names; written after the Scaleform GFx 4.3 source)
            bool MeshBufferSet::Alloc(unsigned __int64 size, MeshBuffer** pbuffer, unsigned __int64* poffset)
            {
                unsigned __int64 addr = Allocator.Alloc(SizeToAllocatorUnit(size));
                if (addr == (unsigned __int64)-1)
                    return false;

                *pbuffer = pBufferData[addr >> 24];
                *poffset = (addr & 0xffffff) << 4;
                return true;
            }

            // @f4-second-body 0x1423395f0
            // src: PC_PDB_2019 0x1423395f0 (function name, parameter names; written after the Scaleform GFx 4.3 source)
            bool MeshCache::allocBuffer(unsigned __int64* poffset, Render::D3D1x::MeshBuffer** pbuffer, MeshBufferSet& mbs,
                                        unsigned __int64 size, bool waitForCache)
            {
                if (mbs.Alloc(size, pbuffer, poffset))
                    return true;

                // Make room: first from items already destroyed but not freed, then by LRU swapping, growth,
                // MRU swapping of the previous frame and finally by waiting for the current frame's items.
                if (CacheList.EvictPendingFree(mbs.Allocator))
                    goto roomFound;

                if (getTotalSize() + MinSupportedGranularity <= Params.MemLimit)
                {
                    if (CacheList.EvictLRUTillLimit(CacheList.GetSlot(MCL_LRUTail), mbs.Allocator, size,
                                                    Params.LRUTailSize))
                        goto roomFound;

                    if (size > mbs.Granularity)
                        return false;

                    unsigned __int64 room = Params.MemLimit - getTotalSize();
                    unsigned __int64 growSize = room < mbs.Granularity ? room : mbs.Granularity;
                    if (size <= growSize)
                    {
                        Render::D3D1x::MeshBuffer* pnew =
                            mbs.CreateBuffer(growSize, Render::MeshBuffer::AT_Chunk, 0, pHeap, pDevice);
                        if (pnew)
                        {
                            ChunkBuffers.PushBack(pnew);
                            goto roomFound;
                        }
                    }
                }

                if (CacheList.EvictLRU(CacheList.GetSlot(MCL_LRUTail), mbs.Allocator, size))
                    goto roomFound;

                if (VBSizeEvictedInLock > Params.VBLockEvictSizeLimit)
                    return false;

                {
                    MeshCacheListSet::ListSlot& prevFrameList = CacheList.GetSlot(MCL_PrevFrame);
                    Render::MeshCacheItem* pitem = prevFrameList.GetFirst();
                    while (!prevFrameList.IsNull(pitem))
                    {
                        if (!pitem->GPUFence || !pitem->GPUFence->IsPending(FenceType_Vertex))
                        {
                            if (Evict(pitem, &mbs.Allocator) >= size)
                                goto roomFound;
                            pitem = prevFrameList.GetFirst();
                        }
                        else
                        {
                            pitem = pitem->pNext;
                        }
                    }

                    MeshCacheListSet::ListSlot& thisFrameList = CacheList.GetSlot(MCL_ThisFrame);
                    pitem = thisFrameList.GetFirst();
                    while (waitForCache && !thisFrameList.IsNull(pitem))
                    {
                        if (pitem->GPUFence)
                            pitem->GPUFence->WaitFence(FenceType_Vertex);
                        if (Evict(pitem, &mbs.Allocator) >= size)
                            goto roomFound;
                        pitem = thisFrameList.GetFirst();
                    }
                }
                return false;

            roomFound:
                return mbs.Alloc(size, pbuffer, poffset) != 0;
            }

            MeshCache::AllocResult MeshCache::AllocCacheItem(Render::MeshCacheItem** pdata, unsigned char** pvertexDataStart,
                                                             unsigned short** pindexDataStart,
                                                             Render::MeshCacheItem::MeshType meshType,
                                                             Render::MeshCacheItem::MeshBaseContent& mc,
                                                             unsigned __int64 vertexBufferSize, unsigned vertexCount,
                                                             unsigned indexCount, bool waitForCache,
                                                             const VertexFormat* pformat)
            {
                if (!AreBuffersLocked() && !LockBuffers())
                    return Alloc_StateError;

                unsigned __int64 vbOffset = 0;
                unsigned __int64 ibOffset = 0;
                MeshBuffer* pvb = 0;
                MeshBuffer* pib = 0;
                AllocResult failType = Alloc_Fail;

                if (!allocBuffer(&vbOffset, &pvb, VertexBuffers, vertexBufferSize, waitForCache))
                    goto handleAllocFail;
                if (!allocBuffer(&ibOffset, &pib, IndexBuffers, indexCount * sizeof(unsigned short), waitForCache))
                    goto handleAllocFail;

                {
                    unsigned char* pvbData = pvb->Lock(LockedBuffers, pDeviceContext);
                    unsigned char* pibData = pib->Lock(LockedBuffers, pDeviceContext);
                    if (!pvbData || !pibData)
                        goto handleAllocFail;

                    *pdata = MeshCacheItem::Create(meshType, &CacheList, mc, (VertexBuffer*)pvb, (IndexBuffer*)pib,
                                                   (unsigned)vbOffset, vertexBufferSize, vertexCount,
                                                   (unsigned)ibOffset, indexCount * sizeof(unsigned short), indexCount);
                    if (!*pdata)
                    {
                        failType = Alloc_StateError;
                        goto handleAllocFail;
                    }

                    *pvertexDataStart = pvbData + vbOffset;
                    *pindexDataStart = (unsigned short*)(pibData + ibOffset);
                    return Alloc_Success;
                }

            handleAllocFail:
                if (pvb)
                    VertexBuffers.Allocator.Free((pvb->Index << 24) | (vbOffset >> 4), (vertexBufferSize + 15) >> 4);
                if (pib)
                    IndexBuffers.Allocator.Free((pib->Index << 24) | (ibOffset >> 4),
                                                (indexCount * sizeof(unsigned short) + 15) >> 4);
                return failType;
            }
        }
    }
}
}   // namespace f4m_142337730

// @f4 0x142337a30
namespace f4m_142337a30 {
// src: REASONED reads an unsigned field at a fixed offset.
uint8_t ReadByteAt1E0(const uint8_t* fields) {
    return fields[480];
}
}   // namespace f4m_142337a30

// @f4 0x142337a40
namespace f4m_142337a40 {
// Does nothing (an empty override or callback).
void FUN_142337a40()
{
}
}   // namespace f4m_142337a40

// @f4 0x142337a50
namespace f4m_142337a50 {
struct FUN_142337a50_Outer;

// Reasoned: the link part (at 0x08 of its record) of an empty circular list: both links point at the record.
struct FUN_142337a50_Link
{
    FUN_142337a50_Outer* next; // 0x00
    FUN_142337a50_Outer* prev; // 0x08
};

void FUN_142337a50(FUN_142337a50_Link* link)
{
    FUN_142337a50_Outer* record = link ? reinterpret_cast<FUN_142337a50_Outer*>(reinterpret_cast<char*>(link) - 8) : NULL;
    link->next = record;
    link->prev = record;
}
}   // namespace f4m_142337a50

// @f4 0x142337a70
namespace f4m_142337a70 {
// FUN_142337a70: tells the object it holds to release itself (virtual function 2) and clears the pointer.
// src: reasoned (name unknown)
class Inner_142337a70 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_142337a70 {
    Inner_142337a70* object;  // 00

    void FUN_142337a70();
};

void Object_142337a70::FUN_142337a70()
{
    if (object) {
        object->Unk02();
    }
    object = 0;
}
}   // namespace f4m_142337a70

// @f4 0x142337aa0
namespace f4m_142337aa0 {
// FUN_142337aa0: tells the object it holds to release itself (virtual function 2) and clears the pointer.
// src: reasoned (name unknown)
class Inner_142337aa0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_142337aa0 {
    Inner_142337aa0* object;  // 00

    void FUN_142337aa0();
};

void Object_142337aa0::FUN_142337aa0()
{
    if (object) {
        object->Unk02();
    }
    object = 0;
}
}   // namespace f4m_142337aa0

// @f4 0x142337ad0
namespace f4m_142337ad0 {
// FUN_142337ad0: tells the object it holds to release itself (virtual function 2) and clears the pointer.
// src: reasoned (name unknown)
class Inner_142337ad0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_142337ad0 {
    Inner_142337ad0* object;  // 00

    void FUN_142337ad0();
};

void Object_142337ad0::FUN_142337ad0()
{
    if (object) {
        object->Unk02();
    }
    object = 0;
}
}   // namespace f4m_142337ad0

// @f4 0x142337b00
namespace f4m_142337b00 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    template <class T>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    class AllocAddr
    {
    public:
        void RemoveSegment(UPInt addr, UPInt size);

        void* pNodes[4];
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        void Clear()
        {
            Root.pNext = Root.pPrev = static_cast<T*>(&Root);
        }

        ListNode<B> Root;
    };

    namespace Render
    {
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            enum AllocType
            {
                AT_None,
                AT_Reserve,
                AT_Chunk
            };

            virtual ~MeshBuffer();

            AllocType GetType() const { return Type; }
            UPInt GetSize() const { return Size; }
            UPInt GetIndex() const { return Index; }

            unsigned Arena;
            AllocType Type;
            UPInt Size;
            void* pData;
            UPInt Index;
        };

        class MeshCacheListSet
        {
        public:
            void EvictAll();

            char pad[0x98];
        };

        class MeshStagingBuffer
        {
        public:
            bool Initialize(MemoryHeap* pheap, UPInt size);
            void Reset();

            char pad[0x50];
        };

        namespace D3D1x
        {
            template <class Buffer>
            class MeshBufferSetImpl
            {
            public:
                virtual ~MeshBufferSetImpl();

                __forceinline void DestroyBuffer(MeshBuffer* pbuffer)
                {
                    Allocator.RemoveSegment(pbuffer->GetIndex() << 24, (pbuffer->GetSize() + 15) >> 4);
                    TotalSize -= pbuffer->GetSize();
                    Buffers[pbuffer->GetIndex()] = 0;
                    delete pbuffer;
                }
                __forceinline void DestroyBuffers(MeshBuffer::AllocType type)
                {
                    for (UPInt i = 0; i < Buffers.GetSize(); i++)
                    {
                        if (Buffers[i] && Buffers[i]->GetType() == type)
                            DestroyBuffer(Buffers[i]);
                    }
                }

                ArrayLH<MeshBuffer*> Buffers;
                AllocAddr Allocator;
                UPInt TotalSize;
            };

            class VertexBuffer : public MeshBuffer
            {
            };

            class IndexBuffer : public MeshBuffer
            {
            };

            class MeshCache
            {
            public:
                virtual ~MeshCache();
                virtual void ClearCache();

                __forceinline void destroyBuffers(MeshBuffer::AllocType type)
                {
                    VertexBuffers.DestroyBuffers(type);
                    IndexBuffers.DestroyBuffers(type);
                }

                MemoryHeap* pHeap;
                char pad10[0x38 - 0x10];
                UPInt StagingBufferSize;
                char pad40[0x60 - 0x40];
                MeshStagingBuffer StagingBuffer;
                MeshCacheListSet CacheList;
                MeshBufferSetImpl<VertexBuffer> VertexBuffers;
                MeshBufferSetImpl<IndexBuffer> IndexBuffers;
                bool Locked;
                UPInt VBSizeEvictedInLock;
                void* LockedBuffers;
                List<MeshBuffer> ChunkBuffers;
            };

            // src: PC_PDB_2019 0x142337b00
            void MeshCache::ClearCache()
            {
                CacheList.EvictAll();
                destroyBuffers(MeshBuffer::AT_Chunk);
                ChunkBuffers.Clear();
                StagingBuffer.Reset();
                StagingBuffer.Initialize(pHeap, StagingBufferSize);
            }
        }
    }
}
}   // namespace f4m_142337b00

// @f4 0x142337f70
namespace f4m_142337f70 {
struct Context;
struct ChildList;

struct CompositeShape
{
    void* dispatch;
    uint64_t referenceState;
    Context* context;
    uint32_t flags;
    uint32_t kind;
    void* links[2];
    uint32_t childFlags;
    uint32_t childCount;
    void** children;
    size_t storageSize;
    uint32_t storageFlags;
    uint32_t storageGroup;
    void* userData;
    void* primaryData;
    void* indexData;
    void* boundsData;
    size_t primarySize;
    void* secondaryData;
    size_t secondarySize;
};

CompositeShape* FUN_14243cbe0(uint32_t kind, Context* context, size_t headerSize,
                            const ChildList* children, size_t storageSize,
                            uint32_t storageFlags, uint32_t storageGroup);

CompositeShape* FUN_142337f70(uint32_t kind, Context* context, const ChildList* children,
                            void* primaryData, void* indexData, void* boundsData,
                            size_t primarySize, uint32_t storageFlags, void* secondaryData,
                            size_t secondarySize, uint32_t storageGroup)
{
    CompositeShape* shape = FUN_14243cbe0(kind, context, sizeof(CompositeShape), children,
                                        primarySize + secondarySize, storageFlags, storageGroup);
    if (shape)
    {
        shape->primaryData = primaryData;
        shape->indexData = indexData;
        shape->boundsData = boundsData;
        shape->primarySize = primarySize;
        shape->secondaryData = secondaryData;
        shape->secondarySize = secondarySize;
    }
    return shape;
}
}   // namespace f4m_142337f70
