// src/f4staging/f4blk_1410f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1410fe000
namespace f4m_1410fe000 {
struct Object;
struct Result0;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* FUN_140879730();
void FUN_1410f72e0(unsigned __int64);

void FUN_1410fe000(Object* apThis)
{
	Result0* r0 = FUN_140879730();
	unsigned int v0 = ((r0->u18 + 3) & 0xfffffffc) + 0x10;
	FUN_1410f72e0((unsigned __int64)(apThis->uc - (v0)) + apThis->u0);
	apThis->uc = apThis->uc - ((v0 + 3) & 0xfffffffc);
}
}   // namespace f4m_1410fe000

// @f4 0x1410fe040
namespace f4m_1410fe040 {
// FUN_1410fe040: pops the top 16-byte entry off a byte stack, releasing the reference it holds.

struct StackRefObject
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

struct StackEntry
{
    ~StackEntry()
    {
        StackRefObject* held = ref;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    StackRefObject* ref;
    void* value;
};

struct EntryStack
{
    void FUN_1410fe040();

    char* data;
    unsigned int unk08;
    unsigned int top;
};

void EntryStack::FUN_1410fe040()
{
    StackEntry* entry = reinterpret_cast<StackEntry*>(data + (top - 0x10));
    entry->~StackEntry();
    top -= 0x10;
}
}   // namespace f4m_1410fe040

// @f4 0x1410fe080
namespace f4m_1410fe080 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_1410fe080(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1410fe080

// @f4 0x1410fe0d0
namespace f4m_1410fe0d0 {
// One 0x18-byte entry of the id-keyed table: a 32-bit id, a second word, and the
// 16-bit key this lookup compares.  src: reasoned name
struct IndexedEntry {
    uint32_t id;         // 0x00
    uint32_t unknown004; // 0x04
    uint16_t key;        // 0x08
    uint8_t unknown00A[0x0E];  // 0x0A
};

// The table searched here: the entry block and the live entry count.  src: reasoned name
struct IndexedTable {
    IndexedEntry* entries;  // 0x00
    uint8_t unknown008[0x08];  // 0x08
    uint32_t count;         // 0x10
};

// Returns the index of the first entry at or after start whose 16-bit key matches
// the one pointed to, or -1.  src: reasoned name
uint32_t FindEntryIndexFrom(const IndexedTable* table, const uint16_t* key, uint32_t start)
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = start; i < table->count && found == 0xFFFFFFFF; ++i) {
        if (table->entries[i].key == *key)
            found = i;
    }
    return found;
}
}   // namespace f4m_1410fe0d0

// @f4 0x1410fe120
namespace f4m_1410fe120 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_1410fe120(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1410fe120

// @f4 0x1410fe170
namespace f4m_1410fe170 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_1a8ca7603564679c458ba7faf79337ef_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest1a8ca7603564679c458ba7faf79337ef {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_1a8ca7603564679c458ba7faf79337ef_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_1410fe170(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_1410fe170<ShapeTest1a8ca7603564679c458ba7faf79337ef>(ShapeTest1a8ca7603564679c458ba7faf79337ef& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1410fe170

// @f4 0x1410fe240
namespace f4m_1410fe240 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_e4f36d399c32a3b81afe0e86663c585c_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTeste4f36d399c32a3b81afe0e86663c585c {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_e4f36d399c32a3b81afe0e86663c585c_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_1410fe240(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_1410fe240<ShapeTeste4f36d399c32a3b81afe0e86663c585c>(ShapeTeste4f36d399c32a3b81afe0e86663c585c& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1410fe240

// @f4 0x1410fe330
namespace f4m_1410fe330 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char DAT_142d090b8[];
extern uint32_t DAT_145a59518;
extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath1410fe330 {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId1410fe330()
{
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, DAT_142d090b8, 0, 0);
        DAT_145a59514 = hash;
    }
    return DAT_145a59514;
}

__forceinline uint32_t GetOpenBuilderTypeId1410fe330()
{
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
    }
    return DAT_145a5951c;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId_1410fe330(CombatPath1410fe330* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId1410fe330();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId1410fe330();
    return GetOpenBuilderTypeId1410fe330();
}
}   // namespace f4m_1410fe330

// @f4 0x1410fe3e0
namespace f4m_1410fe3e0 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_1410fe3e0()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_1410fe3e0

// @f4 0x1410fe480
namespace f4m_1410fe480 {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t DAT_145ad902c;
extern uint32_t DAT_145ad9028;
void FUN_141b10470(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyRetreat": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyRetreatType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145ad902c & 1)) {
        DAT_145ad902c |= 1;
        typeID = 0;
        FUN_141b10470(&typeID, "CombatPathingGoalPolicyRetreat", nullptr, nullptr);
        DAT_145ad9028 = typeID;
    }
    sink->WriteTypeID(DAT_145ad9028);
}
}   // namespace f4m_1410fe480

// @f4 0x1410fe5d0
namespace f4m_1410fe5d0 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* FUN_140879730();

unsigned int FUN_1410fe5d0()
{
	Result0* r0 = FUN_140879730();
	return ((r0->u18 + 3) & 0xfffffffc) + 0x10;
}
}   // namespace f4m_1410fe5d0

// @f4 0x1410fe5f0
namespace f4m_1410fe5f0 {
// The object the size is read from.  src: reasoned name
struct SizedObject {
    unsigned char unknown00[0x18];  // 0x00
    uint32_t field18;               // 0x18
};

extern "C" SizedObject* FUN_140879730();

// Rounds the stored size up to a multiple of four and adds the header size.
// src: reasoned name
uint32_t GetAlignedObjectSize()
{
    return ((FUN_140879730()->field18 + 3) & ~3u) + 0x10;
}
}   // namespace f4m_1410fe5f0

// @f4 0x1410fe650
namespace f4m_1410fe650 {
extern int DAT_145ad9020;   // cached interned index of the controller name
extern int DAT_145ad9024;   // once-init guard for that index (bit 0 = initialised)

extern int FUN_14108a550(const char* name);          // interns a name, returns its index
extern void* FUN_1411da5a0(void* self, int index);   // looks the index up in the table at self+0x30

void* FUN_1410fe650(void* self)
{
    int index;
    int flags = DAT_145ad9024;
    if ((flags & 1) == 0) {
        DAT_145ad9024 = flags | 1;
        index = FUN_14108a550("CombatApproachTargetPathController");
        DAT_145ad9020 = index;
    } else {
        index = DAT_145ad9020;
    }
    return FUN_1411da5a0(self, index);
}
}   // namespace f4m_1410fe650

// @f4 0x1410fe6b0
namespace f4m_1410fe6b0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* FUN_14108b190(void* apThis);

void FUN_1410fe6b0(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = FUN_14108b190(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_1410fe6b0

// @f4 0x1410fe710
namespace f4m_1410fe710 {
void FUN_1410ff430(void* apThis);

void* FUN_1410fe710(void* apThis)
{
	FUN_1410ff430(apThis);
	return apThis;
}
}   // namespace f4m_1410fe710

// @f4 0x1410fe750
namespace f4m_1410fe750 {
void FUN_1410ff430(void* apThis);

void* FUN_1410fe750(void* apThis)
{
	FUN_1410ff430(apThis);
	return apThis;
}
}   // namespace f4m_1410fe750

// @f4 0x1410fe770
namespace f4m_1410fe770 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* DAT_142d69f78[];
void FUN_1410cb900();

Object* FUN_1410fe770(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d69f78;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1410fe770

// @f4 0x1410fe7c0
namespace f4m_1410fe7c0 {
struct DispatchObject1410fe7c0 { const void* dispatch; };
extern const char DAT_142d69bb8[];
void FUN_1410cb900(DispatchObject1410fe7c0* self);

DispatchObject1410fe7c0* FUN_1410fe7c0(DispatchObject1410fe7c0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d69bb8;
    return self;
}
}   // namespace f4m_1410fe7c0

// @f4 0x1410fe7f0
namespace f4m_1410fe7f0 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d69eb8[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float(CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d69eb8;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_1410fe7f0

// @f4 0x1410fe830
namespace f4m_1410fe830 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69c78[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410fe830();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410fe830()
{
    FUN_1410cb900(this);
    vftable = DAT_142d69c78;
    return this;
}
}   // namespace f4m_1410fe830

// @f4 0x1410fe860
namespace f4m_1410fe860 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69df8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410fe860();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410fe860()
{
    FUN_1410cb900(this);
    vftable = DAT_142d69df8;
    return this;
}
}   // namespace f4m_1410fe860

// @f4 0x1410fe890
namespace f4m_1410fe890 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69d38[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410fe890();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410fe890()
{
    FUN_1410cb900(this);
    vftable = DAT_142d69d38;
    return this;
}
}   // namespace f4m_1410fe890

// @f4 0x1410fe8c0
namespace f4m_1410fe8c0 {
struct DispatchObject1410fe8c0 { const void* dispatch; };
extern const char DAT_142d69c18[];
void FUN_1410cb900(DispatchObject1410fe8c0* self);

DispatchObject1410fe8c0* FUN_1410fe8c0(DispatchObject1410fe8c0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d69c18;
    return self;
}
}   // namespace f4m_1410fe8c0

// @f4 0x1410fe8f0
namespace f4m_1410fe8f0 {
struct DispatchObject1410fe8f0 { const void* dispatch; };
extern const char DAT_142d69d98[];
void FUN_1410cb900(DispatchObject1410fe8f0* self);

DispatchObject1410fe8f0* FUN_1410fe8f0(DispatchObject1410fe8f0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d69d98;
    return self;
}
}   // namespace f4m_1410fe8f0

// @f4 0x1410fe920
namespace f4m_1410fe920 {
struct DispatchObject1410fe920 { const void* dispatch; };
extern const char DAT_142d69cd8[];
void FUN_1410cb900(DispatchObject1410fe920* self);

DispatchObject1410fe920* FUN_1410fe920(DispatchObject1410fe920* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d69cd8;
    return self;
}
}   // namespace f4m_1410fe920

// @f4 0x1410fe950
namespace f4m_1410fe950 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69e58[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410fe950();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410fe950()
{
    FUN_1410cb900(this);
    vftable = DAT_142d69e58;
    return this;
}
}   // namespace f4m_1410fe950

// @f4 0x1410fe980
namespace f4m_1410fe980 {
// FUN_1410fe980: CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<
// CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (...) const>>> constructor:
// builds the base node, stores the value and the expression.

class CombatBehaviorContextCloseMovement;

template <class Context, class Func>
class CombatBehaviorMemberFunc;

template <class Func>
class CombatBehaviorExpression;

typedef bool (CombatBehaviorContextCloseMovement::*CloseMovementPredicate)() const;

struct CombatBehaviorExpressionData
{
    void* data;
};

template <class T, class Expression>
class CombatBehaviorTreeValueNodeT
{
public:
    virtual ~CombatBehaviorTreeValueNodeT() {}

    CombatBehaviorTreeValueNodeT* FUN_1410fe980(const CombatBehaviorExpressionData* a_expression, void* a_value);
    void FUN_1410cb900();

    unsigned char pad08[0x20];
    void* value;
    void* expression;
};

typedef CombatBehaviorTreeValueNodeT<
    unsigned int,
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, CloseMovementPredicate> > >
    CloseMovementValueNode;

template <>
CloseMovementValueNode* CloseMovementValueNode::FUN_1410fe980(const CombatBehaviorExpressionData* a_expression,
                                                              void* a_value)
{
    FUN_1410cb900();
    value = a_value;
    this->CloseMovementValueNode::~CombatBehaviorTreeValueNodeT();
    expression = a_expression->data;
    return this;
}
}   // namespace f4m_1410fe980

// @f4 0x1410fe9d0
namespace f4m_1410fe9d0 {
// FUN_1410fe9d0: CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT
// src: PDB 1.10.155

extern const unsigned char DAT_142d6a518[]; // vtable of the search
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

extern "C" void FUN_1411e6950(void* apThis, void* apBuilder, const void* arspRequest);
extern "C" void FUN_1411ecd60(void* apPolicy, void* apSearch);
extern "C" float FUN_1409b9eb0(void* apRequest);

struct Point3
{
    float x;
    float y;
    float z;

    void SetToZero()
    {
        x = DAT_145c08da0;
        y = DAT_145c08da4;
        z = DAT_145c08da8;
    }
};

struct RequestVtable
{
    char pad[0x40];
    bool (*SetupSearch)(void* apRequest, void* apSearch);
};

struct CombatPathingRequest
{
    const RequestVtable* vtable; // +0x00
};

struct CombatPathingGoalPolicy
{
    void* pSearch; // +0x00
};

struct CombatPathingGoalPolicyRetreat : CombatPathingGoalPolicy
{
    Point3 Location;    // +0x08
    float fMinDistance; // +0x14
};

struct CombatPathingSearchPolicyTunnel
{
    void* pSearch;              // +0x00
    void* pRequest;             // +0x08
    unsigned int nStandardFlags; // +0x10: packed bBackwardSearch/bLargeActor/bCanWalk/bCanSwim
    bool bCanFloat;             // +0x14
    float fTunnelCost;          // +0x18
    bool bTunneled;             // +0x1c
};

struct CombatNavmeshSearch
{
    const void* vftable;              // +0x000
    char pad0[0x168 - 0x08];
    void* pBuilder;                   // +0x168
    CombatPathingRequest* spRequest;  // +0x170
    char pad1[0x1c8 - 0x178];
    int eState;                       // +0x1c8
};

struct CombatNavmeshSearchT : CombatNavmeshSearch
{
    CombatPathingGoalPolicyRetreat GoalPolicy;     // +0x1d0
    CombatPathingSearchPolicyTunnel TunnelPolicy;  // +0x1e8
};

CombatNavmeshSearchT* FUN_1410fe9d0(CombatNavmeshSearchT* this_, void* apBuilder, const void* arspRequest)
{
    FUN_1411e6950(this_, apBuilder, arspRequest);

    this_->GoalPolicy.pSearch = nullptr;

    CombatPathingSearchPolicyTunnel* policy = &this_->TunnelPolicy;

    this_->GoalPolicy.Location.SetToZero();
    this_->GoalPolicy.fMinDistance = 0.0f;

    policy->pSearch = nullptr;
    policy->pRequest = nullptr;
    policy->bCanFloat = false;
    policy->fTunnelCost = 0.0f;
    policy->bTunneled = false;
    policy->nStandardFlags = 0x10000;

    CombatPathingRequest* pRequest = this_->spRequest;
    this_->vftable = (const void*)DAT_142d6a518;
    if (!pRequest->vtable->SetupSearch(pRequest, this_))
        this_->eState = 2;

    this_->GoalPolicy.pSearch = this_;

    FUN_1411ecd60(policy, this_);

    void* pTunnelSearch = policy->pSearch;
    CombatPathingRequest* pTunnelRequest = ((CombatNavmeshSearch*)pTunnelSearch)->spRequest;
    float fTunnelCost = FUN_1409b9eb0(pTunnelRequest);

    policy->bTunneled = false;
    policy->fTunnelCost = fTunnelCost;

    return this_;
}
}   // namespace f4m_1410fe9d0

// @f4 0x1410feb60
namespace f4m_1410feb60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6a578[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410feb60();
};
// Base class constructor.
void FUN_1410fe9d0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410feb60()
{
    FUN_1410fe9d0(this);
    vftable = DAT_142d6a578;
    return this;
}
}   // namespace f4m_1410feb60

// @f4 0x1410feb90
namespace f4m_1410feb90 {
struct DispatchObject1410feb90 { const void* dispatch; };
extern const char DAT_142d6a478[];
void FUN_1411e6330(DispatchObject1410feb90* self);

DispatchObject1410feb90* FUN_1410feb90(DispatchObject1410feb90* self)
{
    FUN_1411e6330(self);
    self->dispatch = DAT_142d6a478;
    return self;
}
}   // namespace f4m_1410feb90

// @f4 0x1410fec10
namespace f4m_1410fec10 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_1410fec10(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value61 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value);
    }
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value181;
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value261;
    const uint16_t value341 = *reinterpret_cast<const uint16_t*>(arg2 + 0x18);
    *reinterpret_cast<uint16_t*>(arg1 + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(value341));
    const uint32_t value421 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value421;
    const uint32_t value481 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value481;
    const uint32_t value541 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value541;
    const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value601;
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value681 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value681)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value681;
    const uint64_t value851 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value851;
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg2 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = value931;
    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = value1011;
    return arg1;
}
}   // namespace f4m_1410fec10

// @f4 0x1410fec90
namespace f4m_1410fec90 {
// Reference-counted object (NiRefObject): count at 0x08.
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 0x08
};

// Where the target is and the object standing there.
struct TargetLocation
{
    float x;              // 0x00
    float y;              // 0x04
    float z;              // 0x08
    NiRefObject* object;  // 0x10
};

// Description of a combat target: two words, a kind and a location.
struct TargetInfo
{
    uint64_t first;           // 0x00
    uint64_t second;          // 0x08
    uint16_t kind;            // 0x10
    TargetLocation location;  // 0x18
};

// Three words of request parameters.
struct RequestParams
{
    uint64_t values[3];
};

// A queued request: link, target and parameters.
struct TargetRequest
{
    TargetRequest* next;   // 0x00
    TargetInfo target;     // 0x08
    RequestParams params;  // 0x38

    TargetRequest* FUN_1410fec90(const TargetInfo& target, const RequestParams& params);
};

// Constructor: unlinked, with copies of the target (taking a reference on its object) and the parameters.
TargetRequest* TargetRequest::FUN_1410fec90(const TargetInfo& newTarget, const RequestParams& newParams)
{
    next = 0;
    target.first = newTarget.first;
    target.second = newTarget.second;
    target.kind = newTarget.kind;
    target.location.x = newTarget.location.x;
    target.location.y = newTarget.location.y;
    target.location.z = newTarget.location.z;
    target.location.object = newTarget.location.object;
    NiRefObject* object = newTarget.location.object;
    if (object)
        _InterlockedIncrement(&object->refCount);
    target.location.object = object;
    params = newParams;
    return this;
}
}   // namespace f4m_1410fec90

// @f4 0x1410fed00
namespace f4m_1410fed00 {
struct SharedResource
{
    const void* vtable;
    volatile long referenceCount;
};

struct ResourceHandle
{
    SharedResource* resource;

    void CopyFrom(const ResourceHandle& source)
    {
        resource = source.resource;
        if (source.resource)
            _InterlockedIncrement(&source.resource->referenceCount);
    }
};

struct CombatRecord
{
    ResourceHandle resource;
    void* context;
    uint32_t state;
    uint32_t flags;
    uint32_t firstIndex;
    uint32_t lastIndex;
    void* owner;
    void* target;
    void* callbackContext;
};

CombatRecord* FUN_1410fed00(CombatRecord* record, const CombatRecord& source)
{
    record->resource.CopyFrom(source.resource);
    record->context = source.context;
    record->state = source.state;
    record->flags = source.flags;
    record->firstIndex = source.firstIndex;
    record->lastIndex = source.lastIndex;
    record->owner = source.owner;
    record->target = source.target;
    record->callbackContext = source.callbackContext;
    return record;
}
}   // namespace f4m_1410fed00

// @f4 0x1410fed50
namespace f4m_1410fed50 {
// src: PDB 1.10.155
struct CombatPathingGoalPolicyRetreat {
    uint64_t field_0;
    uint32_t field_8;
    uint32_t field_c;
    uint32_t field_10;
    uint32_t field_14;
};

// src: PDB 1.10.155
struct CombatPathingSearchPolicyStandard {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};

// src: PDB 1.10.155
struct SPRequest {
    void* pPtr;
};

// src: PDB 1.10.155
struct CombatPathRequestGeneric_Retreat_Standard {
    SPRequest spRequest;          // +0x00
    CombatPathingGoalPolicyRetreat GoalData;  // +0x08
    CombatPathingSearchPolicyStandard SearchData;  // +0x20
};

// src: PDB 1.10.155
CombatPathRequestGeneric_Retreat_Standard* FUN_1410fed50(
    CombatPathRequestGeneric_Retreat_Standard* thisPtr,
    const CombatPathingGoalPolicyRetreat* arGoalPolicy,
    const CombatPathingSearchPolicyStandard* arSearchPolicy)
{
    thisPtr->spRequest.pPtr = nullptr;
    thisPtr->GoalData.field_0 = arGoalPolicy->field_0;
    thisPtr->GoalData.field_8 = arGoalPolicy->field_8;
    thisPtr->GoalData.field_c = arGoalPolicy->field_c;
    thisPtr->GoalData.field_10 = arGoalPolicy->field_10;
    thisPtr->GoalData.field_14 = arGoalPolicy->field_14;
    thisPtr->SearchData = *arSearchPolicy;
    return thisPtr;
}
}   // namespace f4m_1410fed50

// @f4 0x1410feda0
namespace f4m_1410feda0 {
extern "C" {
    extern void* DAT_142d08f80[];
    extern void* DAT_142d08f98[];
    extern void* DAT_142d64b88[];
    extern void* DAT_142d64c80[];
    void __fastcall FUN_140860220(void* p, void* a1, void* a4);
    void __fastcall FUN_1410fec10(void* p, void* a2);
}

struct _1410feda0_Pair {
    uint32_t x;
    uint32_t y;
};

struct _1410feda0_SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct _1410feda0_SrcBase {
    void* vtbl;
    _1410feda0_SrcSub inner;
    uint32_t f;
    _1410feda0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _1410feda0_Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    _1410feda0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _1410feda0_Tail {
    uint8_t data[0x10];
    _1410feda0_Tail(void* a2) { FUN_1410fec10(this, a2); }
};

struct _1410feda0_Base {
    void* vtbl;
    uint8_t baseData[0xc8];
    _1410feda0_Ifc ifc;
    _1410feda0_Base(void* a1, void* a4) { FUN_140860220(this, a1, a4); }
};

struct _1410feda0_Obj : public _1410feda0_Base {
    _1410feda0_Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    _1410feda0_Obj(void* a1, void* a2, const _1410feda0_SrcBase* a3, void* a4);
};

_1410feda0_Obj::_1410feda0_Obj(void* a1, void* a2, const _1410feda0_SrcBase* a3, void* a4)
    : _1410feda0_Base(a1, a4)
    , tail(a2)
{
    const _1410feda0_SrcSub* src = a3 ? &a3->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = DAT_142d08f80;
    ifc.f = a3->f;
    ifc.g = a3->g;
    ifc.vtbl = DAT_142d08f98;
    ifc.h = a3->h;
    vtbl = DAT_142d64b88;
    ifc.vtbl = DAT_142d64c80;
}
}   // namespace f4m_1410feda0

// @f4 0x1410fee70
namespace f4m_1410fee70 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { FUN_1411dcb80(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { FUN_1411a3c10(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1410fee70

// @f4 0x1410fef10
namespace f4m_1410fef10 {
extern "C" {
    extern void* DAT_142d08f80[];
    extern void* DAT_142d08f98[];
    extern void* DAT_142d64a78[];
    extern void* DAT_142d64b70[];
    void __fastcall FUN_140860350(void* p, void* a1, void* a4);
    void __fastcall FUN_1410fec10(void* p, void* a2);
}

struct _1410fef10_Pair {
    uint32_t x;
    uint32_t y;
};

struct _1410fef10_SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct _1410fef10_SrcBase {
    void* vtbl;
    _1410fef10_SrcSub inner;
    uint32_t f;
    _1410fef10_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _1410fef10_Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    _1410fef10_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _1410fef10_Tail {
    uint8_t data[0x10];
    _1410fef10_Tail(void* a2) { FUN_1410fec10(this, a2); }
};

struct _1410fef10_Base {
    void* vtbl;
    uint8_t baseData[0x90];
    _1410fef10_Ifc ifc;
    _1410fef10_Base(void* a1, void* a4) { FUN_140860350(this, a1, a4); }
};

struct _1410fef10_Obj : public _1410fef10_Base {
    _1410fef10_Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    _1410fef10_Obj(void* a1, void* a2, const _1410fef10_SrcBase* a3, void* a4);
};

_1410fef10_Obj::_1410fef10_Obj(void* a1, void* a2, const _1410fef10_SrcBase* a3, void* a4)
    : _1410fef10_Base(a1, a4)
    , tail(a2)
{
    const _1410fef10_SrcSub* src = a3 ? &a3->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = DAT_142d08f80;
    ifc.f = a3->f;
    ifc.g = a3->g;
    ifc.vtbl = DAT_142d08f98;
    ifc.h = a3->h;
    vtbl = DAT_142d64a78;
    ifc.vtbl = DAT_142d64b70;
}
}   // namespace f4m_1410fef10

// @f4 0x1410fefe0
namespace f4m_1410fefe0 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { FUN_1411dcb80(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { FUN_1411a3c10(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1410fefe0
