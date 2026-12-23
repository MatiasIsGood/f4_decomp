// src/f4staging/f4blk_1411f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>

// @f4 0x1411f7060
namespace f4m_1411f7060 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1411f7060 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1411f7060(PointerArray_1411f7060* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1411f7060

// @f4 0x1411f70f0
namespace f4m_1411f70f0 {
struct Array
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

bool FUN_141b10ff0(Array* array, uint32_t capacity, uint32_t entrySize);
bool FUN_141b11070(Array* array, uint32_t capacity, uint32_t size,
                  uint32_t start, uint32_t offset, uint32_t entrySize);

bool FUN_1411f70f0(Array* array, uint32_t requestedSize)
{
    const uint32_t entrySize = 0x48;
    bool success = true;
    if (!requestedSize)
    {
        if (array->entries)
            array->size = requestedSize;
    }
    else
    {
        const uint32_t size = array->size;
        if (requestedSize == size)
        {
            success = requestedSize == size;
        }
        else if (requestedSize > array->capacity)
        {
            if (!array->capacity)
                success = FUN_141b10ff0(array, requestedSize, entrySize);
            else
                success = FUN_141b11070(array, requestedSize, size, 0, 0, entrySize);
        }
    }
    if (success)
        array->size = requestedSize;
    return success;
}
}   // namespace f4m_1411f70f0

// @f4 0x1411f7180
namespace f4m_1411f7180 {
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocation;  // BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>, BSTArrayHeapAllocator>
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 64  /* sizeof(BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 64  /* sizeof(BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1411f7180

// @f4 0x1411f7210
namespace f4m_1411f7210 {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSFastNavmeshTriLocationArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 32  /* sizeof(BSFastNavmeshTriLocation) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 32  /* sizeof(BSFastNavmeshTriLocation) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1411f7210

// @f4 0x1411f72a0
namespace f4m_1411f72a0 {
struct BSNavmeshEdgeHandle;  // BSNavmeshEdgeHandle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshEdgeHandleArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 24  /* sizeof(BSNavmeshEdgeHandle) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 24  /* sizeof(BSNavmeshEdgeHandle) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1411f72a0

// @f4 0x1411f7330
namespace f4m_1411f7330 {
struct RecordArray;
bool FUN_141b10ff0(RecordArray* array, uint32_t capacity, uint32_t elementSize);
bool FUN_141b11070(RecordArray* array, uint32_t capacity, uint32_t usedCount, uint32_t first,
                   uint32_t last, uint32_t elementSize);

struct RecordArray
{
    void* data;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

    bool FUN_1411f7330(uint32_t newSize);
};

// Sets the element count, growing the allocation when it is too small.
bool RecordArray::FUN_1411f7330(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        if (data)
        {
            size = newSize;
        }
    }
    else if (newSize == size)
    {
        ok = true;
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            ok = FUN_141b10ff0(this, newSize, 0x20);
        else
            ok = FUN_141b11070(this, newSize, size, 0, 0, 0x20);
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_1411f7330

// @f4 0x1411f73c0
namespace f4m_1411f73c0 {
struct Element64 {
    char bytes[0x40];
};

struct ElementArray64;

void FUN_1424891c0(Element64* element);
void FUN_1411f47a0(ElementArray64* self, uint32_t index, uint32_t count);
void FUN_1411f54c0(ElementArray64* self, uint32_t index, uint32_t count);
bool FUN_141b10ff0(ElementArray64* self, uint32_t newCapacity, uint32_t itemSize);
bool FUN_141b11070(ElementArray64* self, uint32_t newCapacity, uint32_t front, uint32_t shift, uint32_t back, uint32_t itemSize);

struct ElementArray64 {
    Element64* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    bool Resize(uint32_t newSize);
};

bool ElementArray64::Resize(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        Element64* it = data;
        if (it) {
            uint32_t count = size;
            if (count != 0) {
                uint64_t remaining = count;
                do {
                    FUN_1424891c0(it);
                    ++it;
                    --remaining;
                } while (remaining != 0);
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else {
        if (newSize > capacity) {
            if (capacity == 0) {
                ok = FUN_141b10ff0(this, newSize, 0x40);
            } else {
                ok = FUN_141b11070(this, newSize, size, 0, 0, 0x40);
            }
            if (ok) {
                FUN_1411f47a0(this, size, newSize - size);
            }
        } else if (newSize < size) {
            FUN_1411f54c0(this, newSize, size - newSize);
        } else {
            FUN_1411f47a0(this, size, newSize - size);
        }
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1411f73c0

// @f4 0x1411f74b0
namespace f4m_1411f74b0 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_1411f74b0(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1411f74b0

// @f4 0x1411f7500
namespace f4m_1411f7500 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_1411f7500(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1411f7500

// @f4 0x1411f7550
namespace f4m_1411f7550 {
struct FUN_1411f1430_Self {
    void** vtable;
};

struct FUN_1411f1430_Arg {
    uint32_t* unk00;
    uint16_t unk08;
    uint16_t pad0a;
    uint32_t pad0c;
    float unk10;
    float unk14;
    float unk18;
};

extern "C" bool FUN_1411f7550(FUN_1411f1430_Self* self, FUN_1411f1430_Arg* arg)
{
    uint32_t* p = arg->unk00;
    uint32_t value = 0;
    if (p != nullptr) {
        value = *p;
    }
    typedef void (*VFunc58)(void*, uint32_t);
    typedef void (*VFunc30)(void*, uint16_t);
    typedef void (*VFunc08)(void*, float);
    void** vtable = self->vtable;
    reinterpret_cast<VFunc58>(vtable[0x58 / 8])(self, value);
    vtable = self->vtable;
    reinterpret_cast<VFunc30>(vtable[0x30 / 8])(self, arg->unk08);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk10);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk14);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk18);
    return true;
}
}   // namespace f4m_1411f7550

// @f4 0x1411f7700
namespace f4m_1411f7700 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1411f7700(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1411f7700

// @f4 0x1411f7750
namespace f4m_1411f7750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411f7750(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411f7750

// @f4 0x1411f77e0
namespace f4m_1411f77e0 {
struct Node_1411f77e0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411f77e0* a_node, Node_1411f77e0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1411f77e0
{
    Node_1411f77e0* node;
};

uint32_t FUN_1411f77e0(NodeRef_1411f77e0* a_this, Node_1411f77e0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411f77e0

// @f4 0x1411f7850
namespace f4m_1411f7850 {
struct Node_1411f7850
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411f7850* a_node, Node_1411f7850* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1411f7850
{
    Node_1411f7850* node;
};

uint32_t FUN_1411f7850(NodeRef_1411f7850* a_this, Node_1411f7850* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411f7850

// @f4 0x1411f78c0
namespace f4m_1411f78c0 {
struct Node_1411f78c0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_1411f78c0)(Node_1411f78c0*, Node_1411f78c0*);
extern PredFn_1411f78c0** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_1411f78c0(Node_1411f78c0** a, Node_1411f78c0* b) {
    if ((b->flags & 0x80) != 0) {
        Node_1411f78c0* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1411f78c0

// @f4 0x1411f7920
namespace f4m_1411f7920 {
class TESForm;
class CombatPath;

// src: PDB 1.10.155
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}

    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z)
    {
    }

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }
};

// src: PDB 1.10.155
template <class T>
struct CombatFlagsT
{
    T Flags;
};

// src: PDB 1.10.155
struct BGSWorldLocation
{
    NiPoint3 Point;
    TESForm* pSpace;
};

// src: PDB 1.10.155
struct CombatPathDestinationLocation
{
    BGSWorldLocation Destination;
    float fRadius;
};

// src: PDB 1.10.155
struct ActorState
{
    void* pVfTable;
    unsigned int uiMovementFlags;  // bit 14..16: nFlyState
};

// src: PDB 1.10.155
struct Actor
{
    char cBase[0x128];
    ActorState State;
};

// src: PDB 1.10.155
struct CombatPathUtilities
{
    static CombatPath* CreatePath(Actor* apActor, NiPoint3 const& arDestination, float afRadius,
                                  CombatFlagsT<__int64> aParameters);
};

TESForm* FUN_14040f1d0(Actor* apActor);
CombatPath* FUN_1411fe160(Actor* apActor, CombatPathDestinationLocation const& arDestination,
                          CombatFlagsT<__int64> aParameters);
CombatPath* FUN_1411ff730(Actor* apActor, CombatPathDestinationLocation const& arDestination,
                          CombatFlagsT<__int64> aParameters);

// src: PC_PDB_2019 0x1411f7920
CombatPath* CombatPathUtilities::CreatePath(Actor* apActor, NiPoint3 const& arDestination, float afRadius,
                                            CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation destination;
    destination.Destination.pSpace = FUN_14040f1d0(apActor);
    NiPoint3 point = arDestination;
    destination.Destination.Point = point;
    destination.fRadius = afRadius;

    unsigned int flyState = (apActor->State.uiMovementFlags >> 14) & 7;
    if (flyState == 0 || flyState == 5)
        return FUN_1411ff730(apActor, destination, aParameters);
    return FUN_1411fe160(apActor, destination, aParameters);
}
}   // namespace f4m_1411f7920

// @f4 0x1411f79d0
namespace f4m_1411f79d0 {
struct PosBlock {
    float x;
    float y;
    float z;
    uint64_t extra;
    float w;
};

struct KindHolder {
    char pad[0x130];
    uint32_t flags;
    void FUN_1411fe160(const PosBlock* v, void* p);
    void FUN_1411ff730(const PosBlock* v, void* p);
    void FUN_1411f79d0(const PosBlock* in, float w, void* p);
};

static inline bool KindIsSpecial(uint32_t f) {
    uint32_t k = (f >> 14) & 7;
    return k == 0 || k == 5;
}

void KindHolder::FUN_1411f79d0(const PosBlock* in, float w, void* p)
{
    PosBlock v;
    v.x = in->x;
    v.y = in->y;
    v.z = in->z;
    v.extra = in->extra;
    v.w = w;
    if (KindIsSpecial(flags)) {
        FUN_1411ff730(&v, p);
    } else {
        FUN_1411fe160(&v, p);
    }
}
}   // namespace f4m_1411f79d0

// @f4 0x1411f7a40
namespace f4m_1411f7a40 {
// Builds a request from the resolved location of a_target and a_value, then passes it to the handler that fits the
// object's current state (states 0 and 5 take FUN_1411ff730, the others FUN_1411fe160).

struct ResolvedLocation
{
	float x;         // 00
	float y;         // 04
	float z;         // 08
	uint32_t unk0C;  // 0C
	uint64_t unk10;  // 10
};

void FUN_140390c00(ResolvedLocation* a_out, void* a_target);

struct LocationRequest
{
	float x;         // 00
	float y;         // 04
	float z;         // 08
	uint32_t unk0C;  // 0C
	uint64_t unk10;  // 10
	float value;     // 18
};

struct RequestContext
{
	void* data;  // 00
};

struct StateOwner
{
	void FUN_1411fe160(LocationRequest* a_request, RequestContext a_context);
	void FUN_1411ff730(LocationRequest* a_request, RequestContext a_context);
	void FUN_1411f7a40(void* a_target, float a_value, RequestContext a_context);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint32_t flags;   // 130
};

void StateOwner::FUN_1411f7a40(void* a_target, float a_value, RequestContext a_context)
{
	ResolvedLocation location;
	FUN_140390c00(&location, a_target);
	LocationRequest request;
	request.x = location.x;
	request.y = location.y;
	request.z = location.z;
	request.unk10 = location.unk10;
	request.value = a_value;

	uint32_t state = (flags >> 14) & 7;
	if (state == 0 || state == 5)
		FUN_1411ff730(&request, a_context);
	else
		FUN_1411fe160(&request, a_context);
}
}   // namespace f4m_1411f7a40

// @f4 0x1411f7af0
namespace f4m_1411f7af0 {
struct MoveRequest {
    uint8_t unk00[0x40];
};

struct MoveTarget {
    void* object;
};

void FUN_1411dd830(MoveRequest* request, void* a, void* b, MoveTarget target);

struct MoveController {
    void FUN_1411f7af0(void* a, void* b, MoveTarget target);
    void FUN_1411fe370(MoveRequest* request, MoveTarget target);
    void FUN_1411ff940(MoveRequest* request, MoveTarget target);

    uint8_t unk000[0x130];
    uint32_t flags;
};

// Builds a request and starts it with the handler for the current state.
void MoveController::FUN_1411f7af0(void* a, void* b, MoveTarget target) {
    MoveRequest request;
    FUN_1411dd830(&request, a, b, target);
    uint32_t state = (flags >> 14) & 7;
    if (state == 0 || state == 5) {
        FUN_1411ff940(&request, target);
    } else {
        FUN_1411fe370(&request, target);
    }
}
}   // namespace f4m_1411f7af0

// @f4 0x1411f7b60
namespace f4m_1411f7b60 {
// src: PC_PDB_2019 0x1411f7b60
template <class T> class CombatFlagsT
{
public:
    T iFlags;
};

class ActorState
{
public:
    unsigned int GetFlyState() const { return (uFlags1 >> 14) & 7; }
    void* vtbl;
    unsigned int uFlags1; // 0x08
};

class Actor
{
public:
    bool IsFlying() const
    {
        unsigned int s = state.GetFlyState();
        return s != 0 && s != 5;
    }
    char pad[0x128];
    ActorState state; // 0x128
};

class CombatPath;

class CombatPathDestinationActor
{
public:
    CombatPathDestinationActor(Actor* apActor, float afRadius);
    char data[0x40];
};

class CombatPathRequestStandard;
class CombatPathRequestFlight;

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, Actor* apTarget, float afRadius, CombatFlagsT<__int64> aParameters);
protected:
    template <class REQUEST, class DESTINATION>
    static CombatPath* CreateCombatPath(Actor* apActor, const DESTINATION& arDestination, CombatFlagsT<__int64> aParameters);
};

CombatPath* CombatPathUtilities::CreatePath(Actor* apActor, Actor* apTarget, float afRadius, CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationActor actorDestination(apTarget, afRadius);
    if (apActor->IsFlying())
        return CreateCombatPath<CombatPathRequestFlight>(apActor, actorDestination, aParameters);
    return CreateCombatPath<CombatPathRequestStandard>(apActor, actorDestination, aParameters);
}
}   // namespace f4m_1411f7b60

// @f4 0x1411f7e40
namespace f4m_1411f7e40 {
class Actor;
class TESForm;
class CombatPath;

extern void FUN_141b10fc0(BSTArrayBase *self) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator *self) throw();

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

class BGSWorldLocation {
public:
  BGSWorldLocation() {}
  BGSWorldLocation(const BGSWorldLocation &aRhs) : pSpace(aRhs.pSpace) {
    Point.x = aRhs.Point.x;
    Point.y = aRhs.Point.y;
    Point.z = aRhs.Point.z;
  }
  NiPoint3 Point;
  TESForm *pSpace;
};

template <class T, class Allocator> class BSTArray;
extern void FUN_1411fcd60(void *self, const void *apRhs) throw();
template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                           public BSTArrayBase {
public:
  BSTArray(const BSTArray<T, BSScrapArrayAllocator> &aRhs) throw() {
    FUN_1411fcd60(this, &aRhs);
  }
  ~BSTArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
};
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator,
                                           public BSTArrayBase {
public:
  const T &operator[](unsigned int i) const { return ((const T *)data)[i]; }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class T> class CombatFlagsT {
public:
  void SetFlag(T aFlag) { Flags |= aFlag; }
  T Flags;
};

class CombatPathDestinationLocation {
public:
  CombatPathDestinationLocation(const BGSWorldLocation &arLocation, float afRadius)
      : Location(arLocation), fRadius(afRadius) {}
  CombatPathDestinationLocation(const BSTTuple<BGSWorldLocation, float> &arEntry) {
    Location.Point.x = arEntry.first.Point.x;
    Location.Point.y = arEntry.first.Point.y;
    Location.Point.z = arEntry.first.Point.z;
    Location.pSpace = arEntry.first.pSpace;
    fRadius = arEntry.second;
  }
  BGSWorldLocation Location;
  float fRadius;
};
class CombatPathDestinationLocations {
public:
  CombatPathDestinationLocations(
      const BSScrapArray<BSTTuple<BGSWorldLocation, float> > &arLocationArray)
      : LocationArray(arLocationArray) {}
  BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>
      LocationArray;
};

class CombatPath {
public:
  virtual ~CombatPath() throw();
  long refCount;
};
class CombatPathRequestFlight;
class CombatPathRequestStandard;
class CombatPathRequestMultiGoal {
public:
  ~CombatPathRequestMultiGoal() throw() {
    CombatPath *p = pPath;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  CombatPath *pPath;
};
class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal {
public:
  CombatPathRequestWeightedMultiGoal(const BSScrapArray<float> &arCostArray) throw();
  BSTArray<float, BSTArrayHeapAllocator> CostArray;
};

class CombatPathUtilities {
public:
  static CombatPath *
  CreatePath(Actor *apActor,
             const BSScrapArray<BSTTuple<BGSWorldLocation, float> > &arLocationArray,
             BSScrapArray<float> &arCostArray,
             CombatFlagsT<__int64> aParameters);

protected:
  static CombatPath *CreatePathToLocation(Actor *apActor, const BSTTuple<BGSWorldLocation, float> &arEntry, CombatFlagsT<__int64> aParameters);
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor, const Request &arRequest,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
};

class Actor {
public:
  char refData[0x130];
  unsigned moveMode : 14;
  unsigned flyState : 3;
};

__forceinline CombatPath *CombatPathUtilities::CreatePathToLocation(
    Actor *apActor, const BSTTuple<BGSWorldLocation, float> &arEntry,
    CombatFlagsT<__int64> aParameters) {
  aParameters.SetFlag(0x800000);
  CombatPathDestinationLocation Destination(arEntry);
  unsigned eFlyState = apActor->flyState;
  CombatPath *pPath;
  if (eFlyState != 0 && eFlyState != 5)
    pPath = CreateCombatPath<CombatPathRequestFlight>(apActor, Destination,
                                                     aParameters);
  else
    pPath = CreateCombatPath<CombatPathRequestStandard>(apActor, Destination,
                                                       aParameters);
  return pPath;
}

// src: PC_PDB_2019 0x1411f7e40
CombatPath *CombatPathUtilities::CreatePath(
    Actor *apActor,
    const BSScrapArray<BSTTuple<BGSWorldLocation, float> > &arLocationArray,
    BSScrapArray<float> &arCostArray, CombatFlagsT<__int64> aParameters) {
  CombatPath *pPath;
  if (arLocationArray.size == 1) {
    pPath = CreatePathToLocation(apActor, arLocationArray[0], aParameters);
  } else {
    CombatPathDestinationLocations Destination(arLocationArray);
    pPath = CreateCombatPath(apActor,
                             CombatPathRequestWeightedMultiGoal(arCostArray),
                             Destination, aParameters);
  }
  return pPath;
}
}   // namespace f4m_1411f7e40

// @f4 0x1411f7fb0
namespace f4m_1411f7fb0 {
class Actor;
class TESObjectREFR;
class CombatPath;

extern void FUN_141b10fc0(BSTArrayBase *self) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator *self) throw();

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class BSScrapArrayAllocator {
public:
  void *pAllocator;
  void *data;
  unsigned int capacity;
};

template <class T, class Allocator> class BSTArray;
extern void FUN_1411fcc70(void *self, const void *apRhs) throw();
template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                           public BSTArrayBase {
public:
  BSTArray(const BSTArray<T, BSScrapArrayAllocator> &aRhs) throw() {
    FUN_1411fcc70(this, &aRhs);
  }
  ~BSTArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
};
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator,
                                           public BSTArrayBase {
public:
  const T &operator[](unsigned int i) const { return ((const T *)data)[i]; }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class T> class CombatFlagsT {
public:
  void SetFlag(T aFlag) { Flags |= aFlag; }
  T Flags;
};

extern const NiPoint3 DAT_145c08da0;
extern const float DAT_142d79a04;

struct AITimer {
  AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
  float fStartTime;
  float fTargetTime;
};

class CombatPathLocation {
public:
  CombatPathLocation() : Location(DAT_145c08da0), pCell(0), fRadius(DAT_142d79a04) {}
  NiPoint3 Location;
  void *pCell;
  float fRadius;
};

class CombatPathDestinationRef {
public:
  CombatPathDestinationRef() : hRef(0) {}
  CombatPathDestinationRef(TESObjectREFR *apRef, float afRadius) throw();
  virtual void Update() throw();
  CombatPathLocation DestLocation;
  unsigned int hRef;
  AITimer UpdateRefTimer;
};
class CombatPathDestinationRefs : public CombatPathDestinationRef {
public:
  CombatPathDestinationRefs(
      const BSScrapArray<BSTTuple<ObjectRefHandle, float> > &arReferenceArray)
      : ReferenceArray(arReferenceArray) {}
  BSTArray<BSTTuple<ObjectRefHandle, float>, BSTArrayHeapAllocator>
      ReferenceArray;
};

class CombatPath {
public:
  virtual ~CombatPath() throw();
  long refCount;
};
class CombatPathRequestFlight;
class CombatPathRequestStandard;
class CombatPathRequestMultiGoal {
public:
  ~CombatPathRequestMultiGoal() throw() {
    CombatPath *p = pPath;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  CombatPath *pPath;
};
class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal {
public:
  CombatPathRequestWeightedMultiGoal(const BSScrapArray<float> &arCostArray) throw();
  BSTArray<float, BSTArrayHeapAllocator> CostArray;
};

class CombatPathUtilities {
public:
  static CombatPath *
  CreatePath(Actor *apActor,
             const BSScrapArray<BSTTuple<ObjectRefHandle, float> > &arReferenceArray,
             BSScrapArray<float> &arCostArray,
             CombatFlagsT<__int64> aParameters);

protected:
  static CombatPath *CreatePathToRef(Actor *apActor, const BSTTuple<ObjectRefHandle, float> &arEntry, CombatFlagsT<__int64> aParameters);
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor, const Request &arRequest,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
};

class Actor {
public:
  char refData[0x130];
  unsigned moveMode : 14;
  unsigned flyState : 3;
};

__forceinline CombatPath *
CombatPathUtilities::CreatePathToRef(Actor *apActor, const BSTTuple<ObjectRefHandle, float> &arEntry,
                CombatFlagsT<__int64> aParameters) {
  CombatFlagsT<__int64> &Parameters = aParameters;
  Parameters.SetFlag(0x800000);
  NiPointer<TESObjectREFR> spRef;
  RefManager::GetSmartPointer(arEntry.first, spRef);
  CombatPathDestinationRef Destination(spRef, arEntry.second);
  unsigned eFlyState = apActor->flyState;
  CombatPath *pPath;
  if (eFlyState != 0 && eFlyState != 5)
    pPath = CreateCombatPath<CombatPathRequestFlight>(apActor, Destination,
                                                     Parameters);
  else
    pPath = CreateCombatPath<CombatPathRequestStandard>(apActor, Destination,
                                                       Parameters);
  return pPath;
}

// src: PC_PDB_2019 0x1411f7fb0
CombatPath *CombatPathUtilities::CreatePath(
    Actor *apActor,
    const BSScrapArray<BSTTuple<ObjectRefHandle, float> > &arReferenceArray,
    BSScrapArray<float> &arCostArray, CombatFlagsT<__int64> aParameters) {
  CombatPath *pPath;
  if (arReferenceArray.size == 1) {
    pPath = CreatePathToRef(apActor, arReferenceArray[0], aParameters);
  } else {
    CombatPathDestinationRefs Destination(arReferenceArray);
    pPath = CreateCombatPath(apActor,
                             CombatPathRequestWeightedMultiGoal(arCostArray),
                             Destination, aParameters);
  }
  return pPath;
}
}   // namespace f4m_1411f7fb0
