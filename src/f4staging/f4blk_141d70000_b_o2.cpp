// src/f4staging/f4blk_141d70000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x141d7b0d0
namespace f4m_141d7b0d0 {
struct ArraySlot24_141d7b0d0 { char bytes[0x18]; };
void FUN_141b10fd0(void* p); void FUN_141b10d00(void* p);
struct ArraySlotArray_141d7b0d0 { ArraySlot24_141d7b0d0* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray_141d7b0d0::ConstructRange(uint32_t index, uint32_t count) { ArraySlot24_141d7b0d0* p = data + index; for (uint32_t i = 0; i < count; i++) { ArraySlot24_141d7b0d0* e = &p[i]; if (e) { FUN_141b10fd0(e); FUN_141b10d00(e->bytes + 0x10); } } }
}   // namespace f4m_141d7b0d0

// @f4 0x141d7b1f0
namespace f4m_141d7b1f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d7b1f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d7b1f0

// @f4 0x141d7b230
namespace f4m_141d7b230 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d7b230(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d7b230

// @f4 0x141d7b270
namespace f4m_141d7b270 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d7b270(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d7b270

// @f4 0x141d7b370
namespace f4m_141d7b370 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T>; its destructor releases and clears the pointer.  src: reasoned (Havok hkRefPtr)
struct hkRefPtr_141d7b370 {
    // Drops the reference.
    ~hkRefPtr_141d7b370()
    {
        if (object)
            object->removeReference();
        object = 0;
    }
    hkReferencedObject* object;
};

// An array element holding a reference-counted Havok object.  src: reasoned (size and offset from the loop)
struct HavokReferenceElement_141d7b370 {
    uint8_t unk00[0x20];
    hkRefPtr_141d7b370 object;
    uint8_t unk28[0x18];
};

// An hkArray of those elements: only its data pointer is used here.  src: reasoned
struct HavokReferenceElementArray_141d7b370 {
    HavokReferenceElement_141d7b370* data;
};

// src: reasoned name (destroys count elements from start)
void DestructHavokElements_141d7b370(HavokReferenceElementArray_141d7b370* array, unsigned int start, unsigned int count)
{
    HavokReferenceElement_141d7b370* elements = array->data + start;
    for (unsigned int i = 0; i < count; i++)
        elements[i].~HavokReferenceElement_141d7b370();
}
}   // namespace f4m_141d7b370

// @f4 0x141d7b450
namespace f4m_141d7b450 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct Item48 { char data[0x30]; };

struct Entry18
{
    uint64_t id;
    Item48* data;
    int size;
    uint32_t capacityAndFlags;

    void ClearAndDeallocate()
    {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(data, (capacityAndFlags & 0x3fffffff) * sizeof(Item48));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct Holder_141d7b450
{
    Entry18* entries;
    void FUN_141d7b450(uint32_t start, uint32_t count);
};

void Holder_141d7b450::FUN_141d7b450(uint32_t start, uint32_t count)
{
    Entry18* e = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        e[i].ClearAndDeallocate();
}
}   // namespace f4m_141d7b450

// @f4 0x141d7b510
namespace f4m_141d7b510 {
struct Element96_141d7b510 { char bytes[0x60]; };
void FUN_141d787c0(Element96_141d7b510* e);
struct Element96Array_141d7b510 { Element96_141d7b510* data; void DestroyRange(uint32_t index, uint32_t count); };
void Element96Array_141d7b510::DestroyRange(uint32_t index, uint32_t count) { Element96_141d7b510* p = data + index; for (uint32_t i = 0; i < count; i++) FUN_141d787c0(&p[i]); }
}   // namespace f4m_141d7b510

// @f4 0x141d7b550
namespace f4m_141d7b550 {
// The same machine code as BSTArray<BSPathingNode,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x1407a4250); the declarations below are named after that copy's types.

// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::~BSPathingNode  // src: modding community (Buffout 4 PDB)
    void FUN_141d78870();

    uint8_t bytes[72];
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141d7b550(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingNodeArray::FUN_141d7b550(uint32_t start, uint32_t count)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_141d78870();
        ++item;
    }
}
}   // namespace f4m_141d7b550

// @f4 0x141d7b590
namespace f4m_141d7b590 {
void FUN_141d78900(void* element);

struct ElementArrayOwner_141d7b590
{
    uint8_t* elements;
};

void FUN_141d7b590(ElementArrayOwner_141d7b590* owner, uint32_t index, uint32_t count)
{
    uint8_t* element = owner->elements + (uint64_t)index * 0xa8;
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141d78900(element);
        element += 0xa8;
    }
}
}   // namespace f4m_141d7b590

// @f4 0x141d7b5e0
namespace f4m_141d7b5e0 {
struct bhkNPCollisionObject;

// src: PDB 1.10.155
template <class T>
struct NiPointer { T* ptr; };

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

struct bhkNPCollisionObject {
    virtual void unknownVirtual();
    virtual void decRef();
    volatile long refCount;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x141d7b5e0
void BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> ItemArray;
    ItemArray* item = reinterpret_cast<ItemArray*>((char*)this->data + (size_t)aiStartIndex * 24);
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            NiPointer<bhkNPCollisionObject>* items = (NiPointer<bhkNPCollisionObject>*)item->data;
            if (items != nullptr)
            {
                unsigned int count = item->size;
                if (count != 0)
                {
                    unsigned __int64 n = count;
                    do
                    {
                        bhkNPCollisionObject* object = items->ptr;
                        if (object != nullptr)
                        {
                            uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
                            if (newRefCount == 0)
                                object->decRef();
                        }
                        ++items;
                    } while (--n != 0);
                }
                item->Deallocate();
                item->size = 0;
            }
            FUN_141b10fc0(static_cast<BSTArrayBase*>(item));
            FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(item));
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_141d7b5e0

// @f4 0x141d7b690
namespace f4m_141d7b690 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray_141d7b690 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_141d7b690(hkRefPtrArray_141d7b690* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_141d7b690

// @f4 0x141d7b760
namespace f4m_141d7b760 {
struct hknpBSWorld; // src: PDB 1.10.155

// Scatter-table entry: the stored world pointer plus the link to the next
// entry in its bucket. src: PDB 1.10.155
// (BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy>)
struct BSTScatterTableEntry
{
    hknpBSWorld* Item;              // offset 0
    BSTScatterTableEntry* pNext;    // offset 8
};

// Scatter-table kernel: free-list state of the table.
// src: PDB 1.10.155
// (BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,...>,8>)
struct BSTScatterTableKernel
{
    char reserved;                  // offset 0
    unsigned int uiSize;            // offset 4
    unsigned int uiFree;            // offset 8
    unsigned int uiLastFree;        // offset 0xC
    BSTScatterTableEntry* pTerminator; // offset 0x10

    BSTScatterTableEntry* FUN_141d7b760(BSTScatterTableEntry* apTable);
};

// Returns an unused entry from the table's free list, or null when none is
// free. src: PDB 1.10.155 (BSTScatterTableKernel<...>::GetNewEntry)
BSTScatterTableEntry* BSTScatterTableKernel::FUN_141d7b760(BSTScatterTableEntry* apTable)
{
    unsigned int freeCount = uiFree;
    BSTScatterTableEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = mask & (uiLastFree - 1);
            BSTScatterTableEntry* entry = &apTable[uiLastFree];
            if (entry->pNext == nullptr)
                result = entry;
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_141d7b760

// @f4 0x141d7b7b0
namespace f4m_141d7b7b0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100_141d7b7b0(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace f4m_141d7b7b0

// @f4 0x141d7b7e0
namespace f4m_141d7b7e0 {
// FUN_141d7b7e0: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141d7b7e0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141d7b7e0(const Entry_141d7b7e0* a_it, const Entry_141d7b7e0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141d7b7e0* FUN_141d7b7e0(Entry_141d7b7e0* a_begin, Entry_141d7b7e0* a_end)
{
    while (IsEmpty_141d7b7e0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141d7b7e0

// @f4 0x141d7b800
namespace f4m_141d7b800 {
class NiRTTI;
class bhkWorld;
extern const NiRTTI DAT_146542c58;

// src: RTTI identifies the receiver of FUN_141d7b800. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkWorld_GetRTTI(const bhkWorld*)
{
    return &DAT_146542c58;
}
}   // namespace f4m_141d7b800

// @f4 0x141d7b810
namespace f4m_141d7b810 {
extern void* DAT_143851e90[];

void* FUN_141d7b810(int32_t index)
{
    return DAT_143851e90[index];
}
}   // namespace f4m_141d7b810

// @f4 0x141d7b820
namespace f4m_141d7b820 {
// lea rax, [rcx + 0x50]. // src: reasoned name

void* FUN_141d7b820(void* self)
{
    return (char*)self + 0x50;
}
}   // namespace f4m_141d7b820

// @f4 0x141d7b830
namespace f4m_141d7b830 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_141d7b830(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141d7b830

// @f4 0x141d7b880
namespace f4m_141d7b880 {
extern unsigned char DAT_146543c70[];
extern void* DAT_1465434b0;
void* FUN_141dd5d30(void*);

void FUN_141d7b880()
{
    if (DAT_1465434b0 == 0)
    {
        DAT_1465434b0 = FUN_141dd5d30(DAT_146543c70);
    }
}
}   // namespace f4m_141d7b880

// @f4 0x141d7b8b0
namespace f4m_141d7b8b0 {
extern unsigned char DAT_1465434c0[];
extern void* DAT_1458e0ad8;
void* FUN_141d88d10(void*);

void FUN_141d7b8b0()
{
    if (DAT_1458e0ad8 == 0)
    {
        DAT_1458e0ad8 = FUN_141d88d10(DAT_1465434c0);
    }
}
}   // namespace f4m_141d7b8b0

// @f4 0x141d7b8e0
namespace f4m_141d7b8e0 {
// Looks up and caches the shared entry from the registry the first time it is needed.

struct Registry
{
	void* FUN_141db8f30();
};

extern Registry DAT_146543c80;
extern void* DAT_1459db6b0;  // cached entry

void FUN_141d7b8e0()
{
	if (!DAT_1459db6b0)
		DAT_1459db6b0 = DAT_146543c80.FUN_141db8f30();
}
}   // namespace f4m_141d7b8e0

// @f4 0x141d7b980
namespace f4m_141d7b980 {
extern unsigned char DAT_146543c70[];
extern void* DAT_1465434b0;
void* FUN_141dd5d30(void*);

void FUN_141d7b980()
{
    if (DAT_1465434b0 == 0)
    {
        DAT_1465434b0 = FUN_141dd5d30(DAT_146543c70);
    }
}
}   // namespace f4m_141d7b980

// @f4 0x141d7b9b0
namespace f4m_141d7b9b0 {
extern unsigned char DAT_1465434c0[];
extern void* DAT_1458e0ad8;
void* FUN_141d88d10(void*);

void FUN_141d7b9b0()
{
    if (DAT_1458e0ad8 == 0)
    {
        DAT_1458e0ad8 = FUN_141d88d10(DAT_1465434c0);
    }
}
}   // namespace f4m_141d7b9b0

// @f4 0x141d7b9e0
namespace f4m_141d7b9e0 {
extern void* DAT_1459db6b0;
extern uint8_t DAT_146543c80[];
void* FUN_141db8f30(void* source);

// src: reasoned name (creates the cached global object on first use)
void FUN_141d7b9e0()
{
    if (!DAT_1459db6b0)
        DAT_1459db6b0 = FUN_141db8f30(DAT_146543c80);
}
}   // namespace f4m_141d7b9e0

// @f4 0x141d7baa0
namespace f4m_141d7baa0 {
// Object held by the global pointer DAT_1465434b0; its first virtual slot releases it.
class ReleasableObject
{
public:
    virtual void Release(bool freeMemory);
};

extern ReleasableObject* DAT_1465434b0;

void FUN_141d7baa0(void)
{
    ReleasableObject* object = DAT_1465434b0;
    if (object != NULL) {
        object->Release(false);
        DAT_1465434b0 = NULL;
    }
}
}   // namespace f4m_141d7baa0

// @f4 0x141d7bad0
namespace f4m_141d7bad0 {
// bhkCollisionFilter: the singleton object (destroyed through its virtual destructor).
class BhkCollisionFilter {
public:
    virtual ~BhkCollisionFilter();
};

extern BhkCollisionFilter* g_1458e0ad8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>
struct BhkCollisionFilterSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkCollisionFilterSDM::KillSDM()
{
    if (g_1458e0ad8) {
        g_1458e0ad8->~BhkCollisionFilter();
        g_1458e0ad8 = nullptr;
    }
}
}   // namespace f4m_141d7bad0

// @f4 0x141d7bb00
namespace f4m_141d7bb00 {
extern void* DAT_1459db6b0;
void FUN_141db8ff0(void*);

void FUN_141d7bb00()
{
    if (DAT_1459db6b0 != 0)
    {
        FUN_141db8ff0(DAT_1459db6b0);
        DAT_1459db6b0 = 0;
    }
}
}   // namespace f4m_141d7bb00

// @f4 0x141d7bb30
namespace f4m_141d7bb30 {
// hknpBSShapeCodec: the singleton object (destroyed through its virtual destructor).
class HknpBSShapeCodec {
public:
    virtual ~HknpBSShapeCodec();
};

extern HknpBSShapeCodec* g_1465434b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer>
struct HknpBSShapeCodecSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBSShapeCodecSDM::KillSDM()
{
    if (g_1465434b8) {
        g_1465434b8->~HknpBSShapeCodec();
        g_1465434b8 = nullptr;
    }
}
}   // namespace f4m_141d7bb30

// @f4 0x141d7bb60
namespace f4m_141d7bb60 {
// hknpBackfaceCollisionModifier: the singleton object (destroyed through its virtual destructor).
class HknpBackfaceCollisionModifier {
public:
    virtual ~HknpBackfaceCollisionModifier();
};

extern HknpBackfaceCollisionModifier* g_1459d6e00;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer>
struct HknpBackfaceCollisionModifierSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBackfaceCollisionModifierSDM::KillSDM()
{
    if (g_1459d6e00) {
        g_1459d6e00->~HknpBackfaceCollisionModifier();
        g_1459d6e00 = nullptr;
    }
}
}   // namespace f4m_141d7bb60

// @f4 0x141d7bb90
namespace f4m_141d7bb90 {
// bhkBipedOrientationController: the singleton object (destroyed through its virtual destructor).
class BhkBipedOrientationController {
public:
    virtual ~BhkBipedOrientationController();
};

extern BhkBipedOrientationController* g_1465434b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>
struct BhkBipedOrientationControllerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkBipedOrientationControllerSDMBase::KillSDM()
{
    if (g_1465434b0) {
        g_1465434b0->~BhkBipedOrientationController();
        g_1465434b0 = nullptr;
    }
}
}   // namespace f4m_141d7bb90

// @f4 0x141d7bbc0
namespace f4m_141d7bbc0 {
// bhkCollisionFilter: the singleton object (destroyed through its virtual destructor).
class BhkCollisionFilter {
public:
    virtual ~BhkCollisionFilter();
};

extern BhkCollisionFilter* g_1458e0ad8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>>>
struct BhkCollisionFilterSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkCollisionFilterSDMBase::KillSDM()
{
    if (g_1458e0ad8) {
        g_1458e0ad8->~BhkCollisionFilter();
        g_1458e0ad8 = nullptr;
    }
}
}   // namespace f4m_141d7bbc0

// @f4 0x141d7bbf0
namespace f4m_141d7bbf0 {
extern void* DAT_1459db6b0;
void FUN_141db8ff0(void*);

void FUN_141d7bbf0()
{
    if (DAT_1459db6b0 != 0)
    {
        FUN_141db8ff0(DAT_1459db6b0);
        DAT_1459db6b0 = 0;
    }
}
}   // namespace f4m_141d7bbf0

// @f4 0x141d7bc20
namespace f4m_141d7bc20 {
// hknpBSShapeCodec: the singleton object (destroyed through its virtual destructor).
class HknpBSShapeCodec {
public:
    virtual ~HknpBSShapeCodec();
};

extern HknpBSShapeCodec* g_1465434b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>>>
struct HknpBSShapeCodecSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBSShapeCodecSDMBase::KillSDM()
{
    if (g_1465434b8) {
        g_1465434b8->~HknpBSShapeCodec();
        g_1465434b8 = nullptr;
    }
}
}   // namespace f4m_141d7bc20

// @f4 0x141d7bc50
namespace f4m_141d7bc50 {
// hknpBackfaceCollisionModifier: the singleton object (destroyed through its virtual destructor).
class HknpBackfaceCollisionModifier {
public:
    virtual ~HknpBackfaceCollisionModifier();
};

extern HknpBackfaceCollisionModifier* g_1459d6e00;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>
struct HknpBackfaceCollisionModifierSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBackfaceCollisionModifierSDMBase::KillSDM()
{
    if (g_1459d6e00) {
        g_1459d6e00->~HknpBackfaceCollisionModifier();
        g_1459d6e00 = nullptr;
    }
}
}   // namespace f4m_141d7bc50

// @f4 0x141d7bc80
namespace f4m_141d7bc80 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BhkIWorldStepListenerPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BhkIWorldStepListener*));
}
}   // namespace f4m_141d7bc80

// @f4 0x141d7bcb0
namespace f4m_141d7bcb0 {
struct LockFreeQueue_141d7bcb0 {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* FUN_141d7bcb0();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_141d7bcb0::FUN_141d7bcb0() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_141d7bcb0

// @f4 0x141d7bd70
namespace f4m_141d7bd70 {
// Does nothing (an empty override or callback).
void FUN_141d7bd70()
{
}
}   // namespace f4m_141d7bd70

// @f4 0x141d7bd80
namespace f4m_141d7bd80 {
// Does nothing (an empty override or callback).
void FUN_141d7bd80()
{
}
}   // namespace f4m_141d7bd80

// @f4 0x141d7bd90
namespace f4m_141d7bd90 {
// Does nothing (an empty override or callback).
void FUN_141d7bd90()
{
}
}   // namespace f4m_141d7bd90

// @f4 0x141d7bda0
namespace f4m_141d7bda0 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

extern void* DAT_146542cb0;     // bhkTaskSchedule::TasksAvailSema

namespace {

class bhkTaskSchedule
{
public:
    struct TaskDesc
    {
        char pad00[0x14];
        uint16_t firstLink;     // 0x14
    };

    struct Node
    {
        char pad00[0xc];
        long pendingCount;              // 0x0c
        uint32_t readyCount;            // 0x10
        char pad14[0x18 - 0x14];
    };

    struct Link
    {
        uint16_t node;
        uint16_t next;
    };

    void OnTaskFinish(const TaskDesc& arTask);

    char pad00[8];
    Node* nodes;                // 0x08
    Link* links;                // 0x10
    char pad18[0x24 - 0x18];
    uint32_t workerCount;       // 0x24
};

// src: PC_PDB_2019 0x141d7bda0
void bhkTaskSchedule::OnTaskFinish(const TaskDesc& arTask)
{
    uint32_t released = 0;
    for (uint16_t link = arTask.firstLink; link != 0xffff; link = links[link].next)
    {
        Node& node = nodes[links[link].node];
        if (_InterlockedDecrement((long*)&node.pendingCount) == 0)
            released += node.readyCount;
    }
    if (workerCount != 0 && released != 0)
        ReleaseSemaphore(DAT_146542cb0, released, 0);
}

}
}   // namespace f4m_141d7bda0

// @f4 0x141d7be20
namespace f4m_141d7be20 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long releaseCount, long* previousCount);

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_146542cb0;

struct JobTask
{
    virtual ~JobTask();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Run();
};

struct JobNode
{
    JobTask* task;
    volatile long remaining;
    volatile long dependencies;
    uint32_t unk10;
    uint16_t firstLink;
};

struct SavedContext
{
    uint32_t value;
};

struct JobGraph
{
    uint64_t unk00;
    JobNode* nodes;
    void* links;
    uint32_t count;
    volatile long pending;
    uint32_t unk20;
    uint32_t workers;

    void FUN_141d7bda0(JobNode* node);
    void FUN_141d7be20();
};

// Runs ready nodes until every node has finished or nothing is pending.
void JobGraph::FUN_141d7be20()
{
    uint32_t done = 0;
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x33;
    while (done < count)
    {
        if (pending == 0)
            break;
        WaitForSingleObject(DAT_146542cb0, 0xFFFFFFFF);
        for (uint32_t i = done; i < count && pending != 0; ++i)
        {
            JobNode* node = &nodes[i];
            if (node->remaining > 0)
            {
                if (node->dependencies == 0)
                {
                    long left = _InterlockedDecrement(&node->remaining);
                    if (left >= 0)
                    {
                        _mm_mfence();
                        node->task->Run();
                        if (left == 0)
                        {
                            if (_InterlockedDecrement(&pending) != 0)
                            {
                                FUN_141d7bda0(node);
                                if (i == done)
                                    ++done;
                            }
                            else
                            {
                                done = count;
                                if (workers)
                                    ReleaseSemaphore(DAT_146542cb0, workers - 1, 0);
                            }
                        }
                        i = count;
                    }
                    else if (i == done)
                        ++done;
                }
            }
            else if (i == done)
                ++done;
        }
    }
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_141d7be20
