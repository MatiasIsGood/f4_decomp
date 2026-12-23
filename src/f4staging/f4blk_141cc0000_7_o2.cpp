// src/f4staging/f4blk_141cc0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x141cc7040
namespace f4m_141cc7040 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_141cc7040 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_141cc7040() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

// Stand-in for the base class of BSFurnitureMarkerNode; its destructor is FUN_141b96670.
class NodeBase_FUN_141b96670
{
public:
    virtual ~NodeBase_FUN_141b96670() throw();

    char pad08[0x18 - 0x8];
};

// src: RTTI (class name)
class BSFurnitureMarkerNode : public NodeBase_FUN_141b96670
{
public:
    virtual ~BSFurnitureMarkerNode() throw() {}
    void* FUN_141cc7040(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    BSTArray_141cc7040<void*> markers;   // 0x18
};

void* BSFurnitureMarkerNode::FUN_141cc7040(uint32_t flags)
{
    this->BSFurnitureMarkerNode::~BSFurnitureMarkerNode();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141cc7040

// @f4 0x141cc70e0
namespace f4m_141cc70e0 {
// BSFurnitureMarker
struct BSFurnitureMarker {
    BSFurnitureMarker(const BSFurnitureMarker& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
        value5 = other.value5;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint64_t value3;
    uint32_t value4;
    uint32_t value5;
};

// BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>
struct BSFurnitureMarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSFurnitureMarker& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSFurnitureMarkerArray::Add(const BSFurnitureMarker& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSFurnitureMarker));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSFurnitureMarker*>(data)[index]) BSFurnitureMarker(item);
    }
    return index;
}
}   // namespace f4m_141cc70e0

// @f4 0x141cc7160
namespace f4m_141cc7160 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_141cc7160();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141cc7160()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace f4m_141cc7160

// @f4 0x141cc71a0
namespace f4m_141cc71a0 {
struct NiRTTI;
extern const NiRTTI DAT_146098d78;

class BSFurnitureMarkerNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFurnitureMarkerNode::GetRTTI() const
{
    return &DAT_146098d78;
}
}   // namespace f4m_141cc71a0

// @f4 0x141cc71b0
namespace f4m_141cc71b0 {
extern char DAT_146098d88;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cc71b0() const;
};

const void* BGSProcedureRangeExecState::FUN_141cc71b0() const
{
    return &DAT_146098d88;
}
}   // namespace f4m_141cc71b0

// @f4 0x141cc71c0
namespace f4m_141cc71c0 {
class BSFurnitureMarkerNode;

bool FUN_141cc71c0(const BSFurnitureMarkerNode*)
{
    return true;
}
}   // namespace f4m_141cc71c0

// @f4 0x141cc71d0
namespace f4m_141cc71d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141cc71d0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141cc71d0

// @f4 0x141cc71e0
namespace f4m_141cc71e0 {
struct Object_141cc71e0
{
    uint8_t unk00[0x28];
    uint32_t value; // 0x28
};

// Returns the 32-bit field at offset 0x28.
uint32_t FUN_141cc71e0(const Object_141cc71e0* object)
{
    return object->value;
}
}   // namespace f4m_141cc71e0

// @f4 0x141cc71f0
namespace f4m_141cc71f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141cc71f0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_141cc71f0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_141cc71f0

// @f4 0x141cc7320
namespace f4m_141cc7320 {
class Arg1;
struct Object;

class Arg1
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
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48(void*);
	char pad08[0x1c];
	unsigned int u24;
};

struct Member18_Object
{
	char data[0xc];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	unsigned int u24;
};

void FUN_141cc2c20();

void FUN_141cc7320(Object* apThis, Arg1* apArg1)
{
	FUN_141cc2c20();
	apArg1->V48(&apThis->k18);
	unsigned int v0 = apThis->u24;
	apArg1->u24 = v0;
}
}   // namespace f4m_141cc7320

// @f4 0x141cc7360
namespace f4m_141cc7360 {
extern "C" void FUN_141cc2bb0(void* self);
extern "C" void FUN_141b8f960(void* self, void* arg);

struct VTable_141cc7360 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint64_t (*unk28)(void* self, void* out, uint32_t size);
};

struct Obj_141cc7360 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void FUN_141cc7360(Obj_141cc7360* self, void* arg)
{
    FUN_141cc2bb0(self);
    FUN_141b8f960(reinterpret_cast<uint8_t*>(self) + 0x18, arg);
    void* stream = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x398);
    VTable_141cc7360* vtbl = *reinterpret_cast<VTable_141cc7360**>(stream);
    uint64_t written = vtbl->unk28(stream, reinterpret_cast<uint8_t*>(self) + 0x24, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(stream) + 8) += written;
}
}   // namespace f4m_141cc7360

// @f4 0x141cc73b0
namespace f4m_141cc73b0 {
void FUN_141cc2bc0();

void FUN_141cc73b0(void)
{
    FUN_141cc2bc0();
    return;
}
}   // namespace f4m_141cc73b0

// @f4 0x141cc73c0
namespace f4m_141cc73c0 {
unsigned char FUN_141cc2bd0();

bool FUN_141cc73c0()
{
    unsigned char result = FUN_141cc2bd0();
    return result != 0;
}
}   // namespace f4m_141cc73c0

// @f4 0x141cc73e0
namespace f4m_141cc73e0 {
// Real name: BSMultiBoundSphere::SaveBinary  // src: PDB 1.10.155

struct NiBinaryStream;

struct NiBinaryStreamVtbl
{
    char pad0[0x30];
    uint64_t (*DoWrite)(NiBinaryStream* this_, void* buffer, uint32_t byteCount);
};

struct NiBinaryStream
{
    NiBinaryStreamVtbl* vtbl;
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    char pad0[0x3a0];
    NiBinaryStream* m_pkOstr;
};

struct BSMultiBoundSphere
{
    char pad0[0x18];
    NiPoint3 Center;
    float Radius;
};

void FUN_141cc2bf0(BSMultiBoundSphere* this_, NiStream* stream);
void FUN_141b8f9f0(NiPoint3* this_, NiStream* stream);

void FUN_141cc73e0(BSMultiBoundSphere* this_, NiStream* stream)
{
    FUN_141cc2bf0(this_, stream);
    FUN_141b8f9f0(&this_->Center, stream);
    NiBinaryStream* output = stream->m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->vtbl->DoWrite(output, &this_->Radius, 4u);
}
}   // namespace f4m_141cc73e0

// @f4 0x141cc74b0
namespace f4m_141cc74b0 {
// src: RTTI (??_7BSMultiBoundSphere@@6B@ in the executable) and the
// BSMultiBoundSphere/BSMultiBoundShape class pair exposed by the shared symbols.
//
// Create a BSMultiBoundSphere from the engine's small-object heap. The heap is
// lazily initialised on first use, then a 0x28-byte block is allocated, the
// BSMultiBoundShape base is constructed in place, and the derived vtable is
// installed by the placement construction.

extern "C" {
    void FUN_141b0f450(void* heap, void* state);       // lazy heap initialiser
    void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, uint32_t flags); // heap allocate
    void FUN_141cc2c50(void* object);                  // BSMultiBoundShape ctor
}

extern int32_t DAT_1438cce00;      // heap initialisation state
extern uint8_t DAT_1438cc980[];    // the heap descriptor

struct BSMultiBoundSphere {
    virtual void GetRTTI() const;  // declared in the game; only the vtable is needed here
    BSMultiBoundSphere() {}        // installs the BSMultiBoundSphere vtable
};

// src: RTTI / reasoned name - factory that allocates and constructs a BSMultiBoundSphere
BSMultiBoundSphere* CreateBSMultiBoundSphere()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* block = FUN_141b0efd0(&DAT_1438cc980, 0x28u, 0u, 0u);
    if (block) {
        FUN_141cc2c50(block);
        new (block) BSMultiBoundSphere();
        return static_cast<BSMultiBoundSphere*>(block);
    }
    return nullptr;
}
}   // namespace f4m_141cc74b0

// @f4 0x141cc7520
namespace f4m_141cc7520 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142c5d3c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141cc7520();
};
// Base class constructor.
void FUN_141cc2c50(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141cc7520()
{
    FUN_141cc2c50(this);
    vftable = DAT_142c5d3c8;
    return this;
}
}   // namespace f4m_141cc7520

// @f4 0x141cc7550
namespace f4m_141cc7550 {
class BSMultiBoundSphere;

unsigned int FUN_141cc7550(const BSMultiBoundSphere*)
{
    return 0x3u;
}
}   // namespace f4m_141cc7550

// @f4 0x141cc7560
namespace f4m_141cc7560 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void FUN_141cc7560(TargetStruct* dest, SourceStruct* src)
{
    dest->unk18 = src->unk00;
    dest->unk1c = src->unk04;
    dest->unk20 = src->unk08;
}
}   // namespace f4m_141cc7560

// @f4 0x141cc78e0
namespace f4m_141cc78e0 {
struct Src_141cc78e0 {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    float unk24;
};

struct Dest_141cc78e0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    float unk0c;
};

extern "C" void FUN_141cc78e0(Src_141cc78e0* self, Dest_141cc78e0* dest)
{
    float a = self->unk24;
    dest->unk00 = self->unk18;
    dest->unk04 = self->unk1c;
    dest->unk08 = self->unk20;
    dest->unk0c = a;
}
}   // namespace f4m_141cc78e0

// @f4 0x141cc7a60
namespace f4m_141cc7a60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of the behaviour-tree node class.
extern char DAT_142c5d3c8;

// A behaviour-tree node; only its vtable pointer is touched here.
struct BehaviorTreeNode {
    const void* vtable;
};

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void FUN_141cc2c50(BehaviorTreeNode* node);

// Allocates a 0x28-byte node, runs the base initialiser on it and installs the node's vtable.
BehaviorTreeNode* FUN_141cc7a60()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    BehaviorTreeNode* node = static_cast<BehaviorTreeNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, false));
    if (node != 0)
    {
        FUN_141cc2c50(node);
        node->vtable = &DAT_142c5d3c8;
        return node;
    }

    return 0;
}
}   // namespace f4m_141cc7a60

// @f4 0x141cc7af0
namespace f4m_141cc7af0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void* FUN_141b0efd0(MemoryManager*, size_t, uint32_t, bool);

struct CloneContext;

struct OcclusionShape
{
    uint8_t shapeState[0x54];
    bool boundsDirty;
    uint8_t shapeTail[0xb];
};

struct OcclusionBox : OcclusionShape
{
    float halfWidth;
    float halfHeight;
    float halfDepth;
    uint8_t cachedGeometry[0x1b4];

    OcclusionBox* FUN_141cc7af0(CloneContext& context) const;
};

OcclusionBox* FUN_141cc7bd0(void* storage);
void FUN_141cbee50(const OcclusionShape*, OcclusionShape*, CloneContext&);

inline void* AllocateOcclusionBox()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, sizeof(OcclusionBox), 16, true);
}

OcclusionBox* OcclusionBox::FUN_141cc7af0(CloneContext& context) const
{
    void* memory = AllocateOcclusionBox();
    OcclusionBox* copy = memory ? FUN_141cc7bd0(memory) : 0;
    FUN_141cbee50(this, copy, context);
    copy->halfWidth = halfWidth;
    copy->halfHeight = halfHeight;
    copy->halfDepth = halfDepth;
    bool& boundsDirty = copy->boundsDirty;
    boundsDirty = true;
    return copy;
}
}   // namespace f4m_141cc7af0

// @f4 0x141cc7b90
namespace f4m_141cc7b90 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x60];
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

struct Arg1
{
	char pad00[0x54];
	unsigned char u54;
	char pad55[0xb];
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

void FUN_141cbee50();

void FUN_141cc7b90(Object* apThis, Arg1* apArg1)
{
	FUN_141cbee50();
	apArg1->u60 = apThis->u60;
	apArg1->u64 = apThis->u64;
	unsigned int v0 = apThis->u68;
	apArg1->u68 = v0;
	apArg1->u54 = 1;
}
}   // namespace f4m_141cc7b90
