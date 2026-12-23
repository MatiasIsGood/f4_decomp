// src/f4staging/f4blk_140e80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e8b050
namespace f4m_140e8b050 {
// src: RTTI
class TESAmmo : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a TESAmmo; returns whether the read worked.
bool FUN_140e8b050(Reader* reader, TESAmmo** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<TESAmmo*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140e8b050

// @f4 0x140e8b0b0
namespace f4m_140e8b0b0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140e87a90(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140e8b0b0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140e87a90(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140e8b0b0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140e8b0b0

// @f4 0x140e8b180
namespace f4m_140e8b180 {
class NiNode;
class NiExtraData;
class NiTimeController;
class NiCollisionObject;
class BSClothExtraData;
struct NiRTTI;

// src: RTTI and PC_PDB_2019 member names
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual NiNode* IsNode();
};

// src: PC_PDB_2019 GetExtraData declaration and reasoned layout
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtraData;
};

// src: Gamebryo transform and bound layouts
struct NiTransform
{
    float m_kRotate[3][4];
    NiPoint3 m_kTranslate;
    float m_fScale;
};

struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PC_PDB_2019 NiAVObject layout
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// src: Gamebryo NiTArray layout and NiNode child storage
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usEffectiveSize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiAVObject*> m_kChildren;
};

// src: PC_PDB_2019 Reserve declaration and BSTObjectArena Add symbols
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
public:
    void Add(const T& item)
    {
        if (void* storage = Reserve()) {
            new (storage) T(item);
        }
    }

private:
    void* Reserve();
};

extern const BSFixedString DAT_146544208;

namespace BSVisit
{
    // src: PC_PDB_2019 traversal declaration and reasoned control names
    enum BSVisitControl
    {
        Continue,
        Stop
    };

    // src: reasoned name for the visitor that collects cloth extra data
    struct CollectClothExtraData
    {
        const void* context;
        BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32>& clothData;

        BSVisitControl operator()(NiAVObject* object) const
        {
            BSClothExtraData* extraData = reinterpret_cast<BSClothExtraData*>(object->GetExtraData(DAT_146544208));
            if (extraData) {
                clothData.Add(extraData);
            }
            return Continue;
        }
    };

    // src: PC_PDB_2019 0x140e8b180
    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, const Visitor& visitor)
    {
        BSVisitControl result = Continue;
        if (apAVObject) {
            result = visitor(apAVObject);
            if (result == Continue) {
                if (NiNode* node = apAVObject->IsNode()) {
                    const unsigned int childCount = node->m_kChildren.m_usSize;
                    for (unsigned int child = 0; child < childCount; ++child) {
                        if (result == Stop) {
                            break;
                        }
                        NiAVObject* childObject = node->m_kChildren.m_pBase[child];
                        result = TraverseScenegraphAVObjects(childObject, visitor);
                    }
                }
            }
        }
        return result;
    }
    
    template BSVisitControl TraverseScenegraphAVObjects(NiAVObject*, const CollectClothExtraData&);
}
}   // namespace f4m_140e8b180

// @f4 0x140e8b240
namespace f4m_140e8b240 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_140e86f60(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140e8b240(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140e86f60(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140e8b240(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140e8b240

// @f4 0x140e8b320
namespace f4m_140e8b320 {
// Resets the record.  src: reasoned name
extern "C" void FUN_1417225a0(void* aRecord);

// The record, 0x70 bytes.  src: reasoned name
struct Record
{
    char m_auData[0x70];
};

// Resets a run of records.
// src: reasoned name
void FUN_140e8b320(Record* record, int count)
{
    for (int i = 0; i < count; ++i)
    {
        if (record != NULL)
            FUN_1417225a0(record);
        record = (Record*)((char*)record + 0x70);
    }
}
}   // namespace f4m_140e8b320

// @f4 0x140e8b360
namespace f4m_140e8b360 {
struct BitArray_140e8b360 {
    void* data;          
    void* unk08;         
    uint32_t capacity;   
};

void FUN_1407cb820(BitArray_140e8b360* array);

BitArray_140e8b360* FUN_140e8b360(BitArray_140e8b360* array, uint32_t bitCount, uint8_t fill)
{
    uint32_t words = (bitCount + 0x1f) >> 5;
    array->data = 0;
    array->unk08 = 0;
    array->capacity = words;

    if (words > 1)
    {
        FUN_1407cb820(array);
        array->unk08 = array->data;
    }

    uint32_t capacity = array->capacity;
    int fillValue = fill ? -1 : 0;
    if (capacity > 1)
    {
        memset(array->unk08, fillValue, (size_t)capacity << 2);
    }
    else
    {
        *reinterpret_cast<int*>(&array->unk08) = fillValue;
    }

    return array;
}
}   // namespace f4m_140e8b360

// @f4 0x140e8b3e0
namespace f4m_140e8b3e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e8b3e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e8b3e0

// @f4 0x140e8b400
namespace f4m_140e8b400 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e8b400(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e8b400

// @f4 0x140e8b420
namespace f4m_140e8b420 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e8b420(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e8b420

// @f4 0x140e8b440
namespace f4m_140e8b440 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e8b440(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e8b440

// @f4 0x140e8b460
namespace f4m_140e8b460 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e8b460(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e8b460

// @f4 0x140e8b480
namespace f4m_140e8b480 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e8b480(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e8b480

// @f4 0x140e8b540
namespace f4m_140e8b540 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140E8B540 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E8B540();
};

// Starts unlocked with empty lists.
LockedLists140E8B540::LockedLists140E8B540() : flag(false)
{
}
}   // namespace f4m_140e8b540

// @f4 0x140e8b5b0
namespace f4m_140e8b5b0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140e8b5b0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140e8b5b0

// @f4 0x140e8b5f0
namespace f4m_140e8b5f0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140e8b5f0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140e8b5f0

// @f4 0x140e8b630
namespace f4m_140e8b630 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140e8b630(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140e8b630

// @f4 0x140e8b710
namespace f4m_140e8b710 {
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);

struct Cls_140e8b710 {
    uint8_t unk00[0x18];
};

extern "C" Cls_140e8b710* FUN_140e8b710(Cls_140e8b710* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    int32_t i = 0x9D;
    do {
        FUN_141b10fd0(p);
        FUN_141b10d00(p + 0x10);
        p += 0x18;
        --i;
    } while (i >= 0);
    return self;
}
}   // namespace f4m_140e8b710

// @f4 0x140e8b780
namespace f4m_140e8b780 {
// A handle to a reference.  src: modding community (BSPointerHandle)
class RefHandle {
public:
    RefHandle() : value(0) {}
    RefHandle(const RefHandle& other) : value(other.value) {}
    RefHandle& operator=(const RefHandle& other) {
        value = other.value;
        return *this;
    }

    uint32_t value;
};

extern RefHandle DAT_1438cce04;

class TESObjectREFR {
public:
    RefHandle FUN_140411410();
};

// A reference handle with attached data.
struct HandleBinding {
    HandleBinding(TESObjectREFR* ref, void* data);

    RefHandle handle;
    void* data;
};

HandleBinding::HandleBinding(TESObjectREFR* ref, void* data) : data(data) {
    handle = ref ? RefHandle(ref->FUN_140411410()) : DAT_1438cce04;
}
}   // namespace f4m_140e8b780

// @f4 0x140e8b800
namespace f4m_140e8b800 {
namespace BSStringPool { struct Entry; }
class BSFixedString { const BSStringPool::Entry* entry; };

class NiObject : public NiRefObject {};

class NiExtraData : public NiObject {
public:
    explicit NiExtraData(const BSFixedString& name);
    ~NiExtraData() override;

private:
    BSFixedString name;
};

extern "C" const BSFixedString DAT_145ac79d0; // CPA
extern "C" BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" BSTArrayBase* FUN_141b10d00(BSTArrayBase* storage);

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&storage);
    }

    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase storage;
};

namespace {
class Parent;

struct VtblStore {
    VtblStore(void* self, void* vt) { *(void**)self = vt; }
};

class __declspec(novtable) EditorDeadClothCacheExtraData : public NiExtraData, public VtblStore {
public:
    EditorDeadClothCacheExtraData();
    ~EditorDeadClothCacheExtraData() override;

private:
    BSTArray<BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> parents;
};
}

static_assert(sizeof(NiExtraData) == 0x18, "Named extra data layout");
static_assert(sizeof(EditorDeadClothCacheExtraData) == 0x30, "Dead cloth cache extra data layout");

// src: PC_PDB_2019 0x140e8b800
extern "C" char DAT_142d42948[];

EditorDeadClothCacheExtraData::EditorDeadClothCacheExtraData() : NiExtraData(DAT_145ac79d0), VtblStore(this, DAT_142d42948)
{
}
}   // namespace f4m_140e8b800

// @f4 0x140e8b9a0
namespace f4m_140e8b9a0 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	Member20_Object k20;
};

void FUN_141b10d00(void*);

Object* FUN_140e8b9a0(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	FUN_141b10d00(&apThis->k20);
	return apThis;
}
}   // namespace f4m_140e8b9a0

// @f4 0x140e8b9d0
namespace f4m_140e8b9d0 {
struct BSFixedString_FUN_141b41d70 {
    BSFixedString_FUN_141b41d70(const BSFixedString_FUN_141b41d70& source) throw();
    const char* value;
};

struct Entry_FUN_140e8b9d0 {
    Entry_FUN_140e8b9d0(void* const& object, const BSFixedString_FUN_141b41d70& name, uint8_t flags) throw();

    void* object;
    BSFixedString_FUN_141b41d70 name;
    uint8_t countLow;
    uint8_t countHigh;
    uint8_t flags;
};

Entry_FUN_140e8b9d0::Entry_FUN_140e8b9d0(void* const& object, const BSFixedString_FUN_141b41d70& name,
                                       uint8_t flags) throw()
    : object(object), name(name), countLow(0), countHigh(0), flags(flags)
{
}
}   // namespace f4m_140e8b9d0

// @f4 0x140e8ba50
namespace f4m_140e8ba50 {
struct BSTEventSinkActorInventoryEvent;  // BSTEventSink<ActorInventoryEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorInventoryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorInventoryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140e8ba50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorInventoryEventPtrArray::FUN_140e8ba50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140e8ba50

// @f4 0x140e8ba90
namespace f4m_140e8ba90 {
struct BSClothExtraData;  // BSClothExtraData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>
struct BSClothExtraDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140e8ba90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSClothExtraDataPtrArray::FUN_140e8ba90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140e8ba90

// @f4 0x140e8bad0
namespace f4m_140e8bad0 {
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);
void FUN_1416afe80(void*);

struct Element
{
    uint8_t pad0[0x30];
};

struct ArrayData
{
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
};

static void destroy_array(ArrayData* array)
{
    uint8_t* item = (uint8_t*)array->data;
    if (array->data != 0)
    {
        uint32_t count = array->size;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_1416afe80(item + 8);
                item += 0x30;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b111f0(array);
        array->size = 0;
    }
    FUN_141b10fc0(&array->size);
    FUN_141b11250(array);
}

void FUN_140e8bad0(void* apArg1)
{
    destroy_array((ArrayData*)apArg1);
}
}   // namespace f4m_140e8bad0

// @f4 0x140e8bb40
namespace f4m_140e8bb40 {
struct BufferOwner
{
    void* buffer;
    uint64_t capacity;
    uint32_t size;
};

void FUN_141b111f0(BufferOwner* owner);
void FUN_141b10fc0(uint32_t* size);
void FUN_141b11250(BufferOwner* owner);

void FUN_140e8bb40(BufferOwner* owner)
{
    if (owner->buffer)
    {
        FUN_141b111f0(owner);
        owner->size = 0;
    }

    FUN_141b10fc0(&owner->size);
    FUN_141b11250(owner);
}
}   // namespace f4m_140e8bb40

// @f4 0x140e8bb80
namespace f4m_140e8bb80 {
// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (not declared in BSTArray.h yet;
// called by placeholder).
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct SubgraphIdentifier {
    uint64_t identifier;
};

struct SubGraphIdleRootData {
    SubgraphIdentifier subgraph;
    BSFixedString idleRoot;
    bool isPerspective;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// src: PC_PDB_2019 0x140e8bb80
template class BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>;
}   // namespace f4m_140e8bb80

// @f4 0x140e8bbf0
namespace f4m_140e8bbf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x10];
    Object4* m18; // +0x18
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0(int);
    int m8; // +0x8
};


void FUN_141b10fc0(void*);
void FUN_141b111f0(Object*);
void FUN_141b11250(Object*);

void FUN_140e8bbf0(Object* apArg1)
{
    Object3* value11 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value9 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m18 != 0)
                {
                    Object4* value5 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value7 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value7->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value9 = cur;
        }
        FUN_141b111f0(apArg1);
        apArg1->m10 = 0;
        value11 = value9;
    }
    FUN_141b10fc0(&apArg1->m10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_140e8bbf0

// @f4 0x140e8bd00
namespace f4m_140e8bd00 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140e8bd00(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140e8bd00

// @f4 0x140e8bda0
namespace f4m_140e8bda0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_140e8bda0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_140e8bda0

// @f4 0x140e8bec0
namespace f4m_140e8bec0 {
void FUN_1400b1ec0(void*, unsigned char);
void FUN_141b13890(void*);

void FUN_140e8bec0(void* apArg1)
{
    FUN_1400b1ec0(apArg1, 1);
    FUN_141b13890(apArg1);
}
}   // namespace f4m_140e8bec0

// @f4 0x140e8bee0
namespace f4m_140e8bee0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_140e8bee0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_140e8bee0
