// src/f4staging/f4blk_1427d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1427d4020
namespace f4m_1427d4020 {
struct TreeUpdateContext;

// Scene node of the tree system; the thirtieth virtual function applies an update.
class BSTreeNodeBase
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool Update(TreeUpdateContext* context);
};

// BSTArray<BSTreeNodeBase*>.
struct TreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    BSTreeNodeBase* operator[](uint32_t index) const { return static_cast<BSTreeNodeBase**>(data)[index]; }
};

// Tree node with two lists of child nodes.
class BSTreeNode : public BSTreeNodeBase
{
public:
    bool FUN_1427d4020(TreeUpdateContext* context);

    uint8_t pad008[0x1e8];
    TreeNodeArray branches;  // 0x1f0
    TreeNodeArray leaves;    // 0x208
};

bool FUN_1427d3970(BSTreeNode* node, TreeUpdateContext* context);

// Applies the update to this node, then to every branch and leaf.
bool BSTreeNode::FUN_1427d4020(TreeUpdateContext* context)
{
    if (!FUN_1427d3970(this, context))
        return false;
    for (uint32_t i = 0; i < branches.size; ++i)
        branches[i]->Update(context);
    for (uint32_t i = 0; i < leaves.size; ++i)
        leaves[i]->Update(context);
    return true;
}
}   // namespace f4m_1427d4020

// @f4 0x1427d40d0
namespace f4m_1427d40d0 {
struct NiAVObject;

// Binary output with a running byte position.
struct NiBinaryWriter
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual uint64_t Write(const void* data, uint32_t size);  // slot 6

    uint64_t position;  // 0x08
};

// Stream that objects save themselves into.
struct NiStream
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SaveLinkID(NiAVObject* object);  // slot 11

    uint8_t pad08[0x3a0 - 0x08];
    NiBinaryWriter* writer;  // 0x3a0
};

// BSTArray<NiAVObject*>.
struct NodeObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    NiAVObject* operator[](uint32_t index) const { return static_cast<NiAVObject**>(data)[index]; }
};

// Scene node of a tree, with its branch and leaf objects.
struct BSTreeNode
{
    void FUN_1427d40d0(NiStream* stream);

    uint8_t pad000[0x1f0];
    NodeObjectArray branches;  // 0x1f0
    NodeObjectArray leaves;    // 0x208
};

void FUN_1427d3990(BSTreeNode* node, NiStream* stream);

// Saves the base node, then the count and links of the branch objects and of the leaf objects.
void BSTreeNode::FUN_1427d40d0(NiStream* stream)
{
    FUN_1427d3990(this, stream);

    uint32_t count = branches.size;
    NiBinaryWriter* writer = stream->writer;
    writer->position += writer->Write(&count, 4);
    for (uint32_t i = 0; i < branches.size; ++i)
        stream->SaveLinkID(branches[i]);

    count = leaves.size;
    writer = stream->writer;
    writer->position += writer->Write(&count, 4);
    for (uint32_t i = 0; i < leaves.size; ++i)
        stream->SaveLinkID(leaves[i]);
}
}   // namespace f4m_1427d40d0

// @f4 0x1427d41c0
namespace f4m_1427d41c0 {
void FUN_1427d39a0();

void FUN_1427d41c0(void)
{
    FUN_1427d39a0();
    return;
}
}   // namespace f4m_1427d41c0

// @f4 0x1427d41d0
namespace f4m_1427d41d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0efd0(void*, int, int, bool);
void FUN_141b0f450(void*, void*);
void FUN_1427d4230(void*);

void FUN_1427d41d0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 544, 16, true);
    if (result != 0) {
        FUN_1427d4230(result);
    }
}
}   // namespace f4m_1427d41d0

// @f4 0x1427d4230
namespace f4m_1427d4230 {
extern "C" void FUN_1427d3a10(void* self);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t a, uint32_t b);
extern "C" uint8_t DAT_1430865c8[];
extern "C" uint8_t DAT_142c4a948[];

struct Cls_1427d4230 {
    uint8_t unk00[0x108];
    uint64_t unk108;
    uint8_t unk110[0xd0];
    uint64_t unk1e0;
    uint32_t unk1e8;
    uint8_t unk1ec[4];
    uint8_t unk1f0[0x18];
    uint8_t unk208[0x18];
};

extern "C" void* FUN_1427d4230(Cls_1427d4230* self)
{
    FUN_1427d3a10(self);
    *reinterpret_cast<void**>(self) = DAT_1430865c8;
    self->unk1e0 = 0;
    self->unk1e8 = 0;
    uint8_t* rbx = self->unk1f0;
    FUN_141b10fd0(rbx);
    FUN_141b10d00(rbx + 0x10);
    void* rbp = DAT_142c4a948;
    void* functor[2];
    functor[0] = rbp;
    functor[1] = rbx;
    FUN_141b10d50(rbx + 0x10, functor, 0, 8);
    uint8_t* rbx2 = self->unk208;
    FUN_141b10fd0(rbx2);
    FUN_141b10d00(rbx2 + 0x10);
    functor[0] = rbp;
    functor[1] = rbx2;
    FUN_141b10d50(rbx2 + 0x10, functor, 0, 8);
    self->unk108 &= 0xfffffffeffffffffULL;
    return self;
}
}   // namespace f4m_1427d4230

// @f4 0x1427d4310
namespace f4m_1427d4310 {
void FUN_141b10fd0(BSTArrayHeapAllocator*) throw();
void FUN_141b10d00(BSTArrayBase*) throw();
void FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t capacity, uint32_t itemSize) throw();

template <class T>
struct PtrArray_1427d4310
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    explicit PtrArray_1427d4310(uint32_t capacity) throw()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, capacity, sizeof(T));
    }
};

struct ArrayPair_1427d4310
{
    void* first;
    void* second;
    ArrayPair_1427d4310(void* a, void* b) throw() : first(a), second(b) {}
};

struct Field1e4_1427d4310
{
    uint32_t value[2];
    Field1e4_1427d4310() throw() { value[0] = value[1] = 0; }
};

#pragma pack(push, 1)
class BSTreeNodeBase_FUN_1427d3a80
{
public:
    BSTreeNodeBase_FUN_1427d3a80() throw();
    virtual ~BSTreeNodeBase_FUN_1427d3a80();
    uint8_t pad08[0x100];
    uint64_t flags108;      // 0x108
    uint8_t pad110[0x1e4 - 0x110];
};

// src: RTTI (vtable ??_7BSTreeNode@@6B@)
class BSTreeNode : public BSTreeNodeBase_FUN_1427d3a80
{
public:
    BSTreeNode() throw();
    virtual ~BSTreeNode();

    Field1e4_1427d4310 field1e4;        // 0x1e4
    uint32_t pad1ec;
    PtrArray_1427d4310<void*> first;    // 0x1f0
    PtrArray_1427d4310<void*> second;   // 0x208
};
#pragma pack(pop)

void FUN_1427d4970(BSTreeNode* self, const ArrayPair_1427d4310& pair) throw();

BSTreeNode::BSTreeNode() throw() : first(0), second(0)
{
    FUN_1427d4970(this, ArrayPair_1427d4310(&first, &second));
    flags108 &= 0xfffffffeffffffffULL;
}
}   // namespace f4m_1427d4310

// @f4 0x1427d44b0
namespace f4m_1427d44b0 {
void FUN_1427d3b10();

void FUN_1427d44b0(void)
{
    FUN_1427d3b10();
    return;
}
}   // namespace f4m_1427d44b0

// @f4 0x1427d44c0
namespace f4m_1427d44c0 {
struct Object;

struct Object
{
	char pad00[0x1e8];
	unsigned int u1e8;
	char pad1ec[0x4];
	unsigned __int64 u1f0;
	char pad1f8[0x8];
	unsigned int u200;
	char pad204[0x14];
	unsigned int u218;
};



unsigned int FUN_1427d44c0(Object* apThis)
{
	apThis->u1e8 = 0;
	if (apThis->u1f0)
	{
	apThis->u200 = 0;
	}
	apThis->u200 = 0;
	apThis->u218 = 0;
	return 0;
}
}   // namespace f4m_1427d44c0

// @f4 0x1427d44f0
namespace f4m_1427d44f0 {
class FUN_1427d44f0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();    virtual void* Get(); // 0x38
};

// Reasoned: Get of the object behind the handle at 0x128, or NULL.
struct FUN_1427d44f0_Owner
{
    void* FUN_1427d44f0();

    uint8_t                 unk000[0x128];
    FUN_1427d44f0_Object** handle; // 0x128
};

void* FUN_1427d44f0_Owner::FUN_1427d44f0()
{
    if (FUN_1427d44f0_Object* o = *handle)
        return o->Get();
    return NULL;
}
}   // namespace f4m_1427d44f0

// @f4 0x1427d4510
namespace f4m_1427d4510 {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        auto uiKeyBits = reinterpret_cast<unsigned __int64>(akKey);
        BSCRC32::GenerateCRC(uiHash, uiKeyBits, 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class NiAVObject : public NiObject {
};

// src: PC_PDB_2019 (class name)
class NiNode : public NiAVObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (class and member names)
template <class T>
class BSTArrayOfPointers {
public:
    T* data;
    unsigned int capacity;
    uint32_t pad0C;
    unsigned int size;
    uint32_t pad14;
};

// src: PC_PDB_2019 (class and member names)
class BSTreeNode : public NiNode {
public:
    void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk10[0x1e0 - 0x10];
    float fDistanceBetweenLODTrees;
    unsigned int uiBranchAnimationRangeStart;
    unsigned int uiNumBranchesToAnimate;
    BSTArrayOfPointers<NiAVObject*> kTrunkBones;
    BSTArrayOfPointers<NiAVObject*> kBranchBones;
};

// src: PC_PDB_2019 0x1427d4510
void BSTreeNode::ProcessClone(NiCloningProcess& kCloning)
{
    NiNode::ProcessClone(kCloning);

    NiObject* pkClone = nullptr;
    if (kCloning.m_kCloneMap.GetAt(this, pkClone)) {
        BSTreeNode* pkDest = static_cast<BSTreeNode*>(pkClone);
        for (unsigned int i = 0; i < kTrunkBones.size; ++i) {
            if (kCloning.m_kCloneMap.GetAt(kTrunkBones.data[i], pkClone)) {
                pkDest->kTrunkBones.data[i] = static_cast<NiAVObject*>(pkClone);
            }
        }
        for (unsigned int i = 0; i < kBranchBones.size; ++i) {
            if (kCloning.m_kCloneMap.GetAt(kBranchBones.data[i], pkClone)) {
                pkDest->kBranchBones.data[i] = static_cast<NiAVObject*>(pkClone);
            }
        }
    }
}
}   // namespace f4m_1427d4510

// @f4 0x1427d4710
namespace f4m_1427d4710 {
struct Object_1427d4710 {
    char pad00[0x1f0];
    char first[0x18];   // 1F0
    char second[1];     // 208
};
struct Pair_1427d4710 {
    void* first;
    void* second;
};
void* FUN_1427d4970(void* target, Pair_1427d4710* pair);

// Calls FUN_1427d4970 for the target with the object's two members at +0x1f0 and +0x208.
void* FUN_1427d4710(Object_1427d4710* object, void* target)
{
    Pair_1427d4710 pair;
    pair.first = object->first;
    pair.second = object->second;
    return FUN_1427d4970(target, &pair);
}
}   // namespace f4m_1427d4710

// @f4 0x1427d4750
namespace f4m_1427d4750 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0efd0(void*, int, int, bool);
void FUN_141b0f450(void*, void*);
void FUN_1427d4230(void*);

void FUN_1427d4750()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 544, 16, true);
    if (result != 0) {
        FUN_1427d4230(result);
    }
}
}   // namespace f4m_1427d4750

// @f4 0x1427d47b0
namespace f4m_1427d47b0 {
void FUN_1427d4a40(void* object, void*** slot);

// Asks FUN_1427d4a40 for a pointer through a pointer to it, starting from null.
void* FUN_1427d47b0(void* object)
{
    void* value = 0;
    void** slot = &value;
    FUN_1427d4a40(object, &slot);
    return value;
}
}   // namespace f4m_1427d47b0

// @f4 0x1427d47e0
namespace f4m_1427d47e0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1427d47e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown1427d47e0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown1427d47e0Iterator {
public:
    explicit Unknown1427d47e0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown1427d47e0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1427d47e0Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown1427d47e0Item;

// A BSTArray of pointers on the heap allocator.
class Unknown1427d47e0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown1427d47e0Item* T;

    Unknown1427d47e0Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown1427d47e0Iterator<const T>(first);
    }
    Unknown1427d47e0Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown1427d47e0Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown1427d47e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown1427d47e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return FUN_141b10f40(this, functor, capacity, count, sizeof(T));
    }

    void FUN_1400b60b0(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool FUN_1427d47e0(const Unknown1427d47e0Array* source, Unknown1427d47e0Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->FUN_1400b60b0(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_1427d47e0

// @f4 0x1427d4970
namespace f4m_1427d4970 {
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

int FUN_1427d4bb0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1427d4970(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1427d4bb0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1427d4970(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427d4970

// @f4 0x1427d4a40
namespace f4m_1427d4a40 {
struct SceneNode;

struct SceneObject
{
    virtual void* GetType();
    virtual void* AsGeometry();
    virtual void* AsLight();
    virtual void* AsCamera();
    virtual SceneNode* AsNode();
};

struct SceneNode : SceneObject
{
    unsigned char objectState[0xf8];
    void* attachment;
    unsigned char nodeState[0x20];
    SceneObject** children;
    uint16_t childCapacity;
    uint16_t childSpan;
};

enum VisitResult
{
    ContinueVisit,
    StopVisit
};

struct AttachmentVisitor
{
    SceneNode** found;

    VisitResult Visit(SceneNode* node) const
    {
        if (node->attachment)
        {
            *found = node;
            return StopVisit;
        }
        return ContinueVisit;
    }
};

VisitResult FUN_1427d4a40(SceneObject* object, const AttachmentVisitor& visitor)
{
    VisitResult result = ContinueVisit;
    if (object)
    {
        SceneNode* node = object->AsNode();
        if (node)
        {
            result = visitor.Visit(node);
            const uint32_t count = node->childSpan;
            for (uint32_t index = 0; index < count; ++index)
            {
                if (result == StopVisit)
                    break;
                SceneObject* child = node->children[index];
                if (child)
                    result = FUN_1427d4a40(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1427d4a40

// @f4 0x1427d4b10
namespace f4m_1427d4b10 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_1427d4b10(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1427d4b10

// @f4 0x1427d4bb0
namespace f4m_1427d4bb0 {
class Name_FUN_141b41fe0
{
public:
    void* FUN_141b41fe0();
};

class Node_1427d4bb0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void* GetObject();      // 0x20

    char pad08[8];
    Name_FUN_141b41fe0 name;        // 0x10
};

void* FUN_140053f30(void* name, const char* key);
void FUN_1400b0960(void* target, Node_1427d4bb0** node);

class Owner_1427d4bb0
{
public:
    int FUN_1427d4bb0(Node_1427d4bb0* node);

    void* first;                    // 0x00
    void* second;                   // 0x08
};

int Owner_1427d4bb0::FUN_1427d4bb0(Node_1427d4bb0* node)
{
    Node_1427d4bb0* n = node;
    if (n && n->GetObject())
    {
        void* str = n->name.FUN_141b41fe0();
        bool trunk = FUN_140053f30(str, "trunk") != 0;
        bool branch = FUN_140053f30(str, "branch") != 0;
        bool bone = FUN_140053f30(str, "bone") != 0;
        if (trunk && bone)
            FUN_1400b0960(first, &node);
        else if (branch && bone)
            FUN_1400b0960(second, &node);
    }
    return 0;
}
}   // namespace f4m_1427d4bb0

// @f4 0x1427d4c80
namespace f4m_1427d4c80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_1427d4410(void*, int);

void* FUN_1427d4c80(void* apArg1, int apArg2)
{
    FUN_1427d4410(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1427d4c80

// @f4 0x1427d4ce0
namespace f4m_1427d4ce0 {
struct NiRTTI;
extern const NiRTTI DAT_146721a48;

class BSTreeNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTreeNode::GetRTTI() const
{
    return &DAT_146721a48;
}
}   // namespace f4m_1427d4ce0

// @f4 0x1427d4cf0
namespace f4m_1427d4cf0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1427d4cf0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1427d4cf0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_1427d4cf0

// @f4 0x1427d4d30
namespace f4m_1427d4d30 {
class BSTreeNode;

BSTreeNode* FUN_1427d4d30(BSTreeNode* self)
{
    return self;
}
}   // namespace f4m_1427d4d30

// @f4 0x1427d4d40
namespace f4m_1427d4d40 {
struct Object_1427d4d40 {
    void** entries;
};

// Stores *value into entry index.
void FUN_1427d4d40(Object_1427d4d40* object, uint32_t index, void* const* value)
{
    object->entries[index] = *value;
}
}   // namespace f4m_1427d4d40

// @f4 0x1427d4d50
namespace f4m_1427d4d50 {
struct Object_1427d4d50 {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Sets or clears bit 32 of the flags at +0x108.
void FUN_1427d4d50(Object_1427d4d50* object, bool set)
{
    if (set) {
        object->flags |= 0x100000000ull;
    } else {
        object->flags &= ~0x100000000ull;
    }
}
}   // namespace f4m_1427d4d50

// @f4 0x1427d4d80
namespace f4m_1427d4d80 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_1427d4d80 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_1427d4d80(Source_1427d4d80* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_1427d4d80

// @f4 0x1427d4da0
namespace f4m_1427d4da0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1427d4da0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1427d4da0

// @f4 0x1427d4dd0
namespace f4m_1427d4dd0 {
extern void* DAT_146721f60[];

void* FUN_1427d4dd0(int32_t index)
{
    return DAT_146721f60[index];
}
}   // namespace f4m_1427d4dd0

// @f4 0x1427d4df0
namespace f4m_1427d4df0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    unsigned int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object* __restrict DAT_146721bd8;
extern Object2* DAT_146721d28;
extern Object5* DAT_146721fc8;
extern uint32_t DAT_1438cce00;
extern int DAT_146721b68;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_146541ef0[];
extern unsigned char DAT_146721abc;
extern bool DAT_146721f60[];
extern void* DAT_146721ab0;
extern void* DAT_146721ae0;
extern void* DAT_146721b58;
extern void* DAT_1467220e8;
void* FUN_1400431d0(void*, int, const char*, int, int);
void* FUN_141b0f2e0(void*, void*, int32_t);
void* FUN_141b0f450(void*, void*);
void* FUN_141b111f0(void*);
void* FUN_141d22770(void*);
void* FUN_1427d9a10(void*);
void* FUN_14283b060();
void* FUN_14285bc30();
void* FUN_142860390();
void* FUN_142860540();
void* FUN_14286e100();

void FUN_1427d4df0(unsigned char apArg1)
{
    unsigned char tmp[256];
    if (apArg1 != 0)
    {
        FUN_141d22770(DAT_146541ef0);
        if (DAT_146721bd8 != 0)
        {
            Object* value2 = DAT_146721bd8;
            DAT_146721bd8 = 0;
            long count0 = _InterlockedDecrement((long*)&value2->m8);
            if (!count0)
            {
                value2->vf1();
            }
        }
        if (DAT_146721d28 != 0)
        {
            Object2* value4 = DAT_146721d28;
            DAT_146721d28 = 0;
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->vf1();
            }
        }
        DAT_146721ae0 = 0;
        void* value10 = DAT_1467220e8;
        if (DAT_1467220e8 != 0)
        {
            void* value6 = DAT_1467220e8;
            FUN_1427d9a10(DAT_1467220e8);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value6, 0);
            value10 = value6;
        }
        DAT_1467220e8 = 0;
        int cur2 = 0;
        Object3* cur = (Object3*)DAT_146721f60;
        do
        {
            if (cur->m0 != 0)
            {
                if (1 < cur->m0->m8)
                {
                    FUN_1400431d0(tmp, 0xff, "Shader %i is leaking.  There are %u references to it on shutdown.", cur2, cur->m0->m8);
                }
                if (cur->m0 != 0)
                {
                    Object4* value14 = cur->m0;
                    (&cur->m0)[0] = 0;
                    if (_InterlockedDecrement((long*)&value14->m8) == 0)
                    {
                        value14->vf1();
                    }
                }
            }
            auto t1 = (uint8_t*)cur;
            cur = (Object3*)(t1 + 0x8);
            cur2 = cur2 + 1;
        } while ((cur2) < 0xd);
        DAT_146721abc = 0;
        DAT_146721ab0 = 0;
        FUN_14285bc30();
        FUN_14283b060();
        FUN_142860390();
        FUN_14286e100();
        FUN_142860540();
    }
    if (DAT_146721fc8 != 0)
    {
        Object5* value21 = DAT_146721fc8;
        DAT_146721fc8 = 0;
        if (_InterlockedDecrement((long*)&value21->m8) == 0)
        {
            value21->vf1();
        }
    }
    if (DAT_146721b58 != 0)
    {
        FUN_141b111f0(&DAT_146721b58);
        DAT_146721b68 = 0;
    }
}
}   // namespace f4m_1427d4df0
