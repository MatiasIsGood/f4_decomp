// src/f4staging/f4blk_1408b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x1408b1480
namespace f4m_1408b1480 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1408b1480;

struct Flags_FUN_1408b1480
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1408b1480
{
	void* slots[21];
	void (*Setup)(Made_FUN_1408b1480* self, Flags_FUN_1408b1480 flags); // 0xA8
};

struct Made_FUN_1408b1480
{
	MadeVtbl_FUN_1408b1480* vtbl;
};

struct Counted_FUN_1408b1480
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1408b1480
{
	uint8_t pad00[0x40];
	Counted_FUN_1408b1480* counted; // 0x40
};

struct Source_FUN_1408b1480
{
	uint8_t pad00[0x328];
	Holder_FUN_1408b1480* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1408b1480* source, Flags_FUN_1408b1480 flags);
bool FUN_1411f96f0(Source_FUN_1408b1480* source, Flags_FUN_1408b1480 flags);
bool FUN_1403f4d70(Source_FUN_1408b1480* source);
Made_FUN_1408b1480* FUN_1408b2b40(void* memory, Source_FUN_1408b1480* source, void* target, void* extra, Flags_FUN_1408b1480 flags);
Made_FUN_1408b1480* FUN_1408b2ca0(void* memory, Source_FUN_1408b1480* source, void* target, void* extra, Flags_FUN_1408b1480 flags);
Made_FUN_1408b1480* FUN_1408b2bf0(void* memory, Source_FUN_1408b1480* source, void* target, void* extra, Flags_FUN_1408b1480 flags);
Made_FUN_1408b1480* FUN_1408b2d70(void* memory, Source_FUN_1408b1480* source, void* target, void* extra, Flags_FUN_1408b1480 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1408b1480* FUN_1408b1480(Source_FUN_1408b1480* source, void* target, void* extra, Flags_FUN_1408b1480 flags)
{
	Made_FUN_1408b1480* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? FUN_1408b2b40(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA0);
			made = memory ? FUN_1408b2ca0(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? FUN_1408b2bf0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x68);
			made = memory ? FUN_1408b2d70(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1408b1480

// @f4 0x1408b1660
namespace f4m_1408b1660 {
// FUN_1408b1660: a sort entry point: passes the range and the (empty) comparison object on to FUN_1408b1480. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1408b1660 {
};

void FUN_1408b1480(void* a_first, void* a_last, Less_1408b1660 a_pred);

void FUN_1408b1660(void* a_first, void* a_last, Less_1408b1660 a_pred)
{
    FUN_1408b1480(a_first, a_last, a_pred);
}
}   // namespace f4m_1408b1660

// @f4 0x1408b1670
namespace f4m_1408b1670 {
void FUN_1409b3be0(void*);
void FUN_1408b16a0(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* FUN_1408b1670(void* apArg1)
{
    FUN_1409b3be0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &FUN_1408b16a0;
    return apArg1;
}
}   // namespace f4m_1408b1670

// @f4 0x1408b16a0
namespace f4m_1408b16a0 {
void FUN_1408ab9a0(void*, void*);
void* FUN_1409b3c20(void*, void*);

void FUN_1408b16a0(void* apArg1, void* apArg2)
{
    void* result = FUN_1409b3c20(apArg1, apArg2);
    FUN_1408ab9a0(result, apArg2);
}
}   // namespace f4m_1408b16a0

// @f4 0x1408b16c0
namespace f4m_1408b16c0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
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
}   // namespace f4m_1408b16c0

// @f4 0x1408b1710
namespace f4m_1408b1710 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_1408b1710(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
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
}   // namespace f4m_1408b1710

// @f4 0x1408b1760
namespace f4m_1408b1760 {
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

// _lambda_2ebd2f63b1c7271fe17ca25e97e682e0_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest2ebd2f63b1c7271fe17ca25e97e682e0 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_2ebd2f63b1c7271fe17ca25e97e682e0_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_1408b1760(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_1408b1760<ShapeTest2ebd2f63b1c7271fe17ca25e97e682e0>(ShapeTest2ebd2f63b1c7271fe17ca25e97e682e0& functor)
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
}   // namespace f4m_1408b1760

// @f4 0x1408b1920
namespace f4m_1408b1920 {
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

// _lambda_ceabc43e3b0a583d6c94361bd08ff505_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTestceabc43e3b0a583d6c94361bd08ff505 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_ceabc43e3b0a583d6c94361bd08ff505_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_1408b1920(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_1408b1920<ShapeTestceabc43e3b0a583d6c94361bd08ff505>(ShapeTestceabc43e3b0a583d6c94361bd08ff505& functor)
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
}   // namespace f4m_1408b1920

// @f4 0x1408b19f0
namespace f4m_1408b19f0 {
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Entry {
    void* ptr;
    uint16_t id;
    uint16_t pad0a;
    uint32_t pad0c;
    Vec3 pos;
};

struct Arg1 {
    void* a;
    Vec3* b;
};

struct Arg3 {
    Entry* a2;
    bool* result;
    Entry* a1;
    void* a4;
    uint32_t* a3;
};

struct Arg4 {
    void* ptr;
    uint16_t id;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t val;
    uint32_t pad14;
    Vec3 pos;
};

void FUN_1408b0210(Arg1*, void*, Arg3*, Arg4*);

bool FUN_1408b19f0(Entry* a1, Entry* a2, uint32_t* a3, void* a4)
{
    bool result = false;
    if (a1->id == a2->id && a1->ptr == a2->ptr)
    {
        return true;
    }

    Arg3 arg3;
    arg3.a2 = a2;
    arg3.result = &result;
    arg3.a1 = a1;
    arg3.a4 = a4;
    arg3.a3 = a3;

    Arg4 arg4;
    arg4.ptr = a1->ptr;
    arg4.id = a1->id;
    arg4.val = *a3;
    arg4.pos.x = a1->pos.x;
    arg4.pos.y = a1->pos.y;
    arg4.pos.z = a1->pos.z;

    Arg1 arg1;
    arg1.a = &arg4;
    arg1.b = &a2->pos;

    void* out;
    FUN_1408b0210(&arg1, &out, &arg3, &arg4);
    return result;
}
}   // namespace f4m_1408b19f0

// @f4 0x1408b1ac0
namespace f4m_1408b1ac0 {
class QuerySubject;
class QueryKey;
class QueryResult;

// Looks the key up for the subject; writes the found index (or -1) through index.
QueryResult* FUN_1408b19f0(QuerySubject* subject, QueryKey* key, int32_t* index, void* extra);

// src: reasoned name. The same lookup when the caller does not need the index.
QueryResult* FUN_1408b1ac0(QuerySubject* subject, QueryKey* key, void* extra)
{
    int32_t index = -1;
    return FUN_1408b19f0(subject, key, &index, extra);
}
}   // namespace f4m_1408b1ac0

// @f4 0x1408b1b20
namespace f4m_1408b1b20 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5ce64;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5ce60;  // the cached type id

// src: reasoned name. A combat pathing goal policy (virtual slot 8 takes its type id).
class CombatPathingGoalPolicyBase {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void SetTypeId(uint32_t id);  // 08 (reasoned name)
};

// src: STRING "CombatPathingGoalPolicyCovered" (the type name looked up once and cached); reasoned name for the rest. Gives the policy the
// id of its type.
void FUN_1408b1b20(CombatPathingGoalPolicyBase* policy)
{
    uint32_t id;
    if (!(DAT_145a5ce64 & 1)) {
        DAT_145a5ce64 |= 1;
        id = 0;
        FUN_141b10470(&id, "CombatPathingGoalPolicyCovered", 0, 0);
        DAT_145a5ce60 = id;
    }
    policy->SetTypeId(DAT_145a5ce60);
}
}   // namespace f4m_1408b1b20

// @f4 0x1408b1b90
namespace f4m_1408b1b90 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_1408b1b90(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408b1b90

// @f4 0x1408b1bd0
namespace f4m_1408b1bd0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_1408b1bd0(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408b1bd0

// @f4 0x1408b1c10
namespace f4m_1408b1c10 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_1408b1c10(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408b1c10

// @f4 0x1408b1c50
namespace f4m_1408b1c50 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_1408b1c50(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408b1c50

// @f4 0x1408b1c90
namespace f4m_1408b1c90 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b310(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_1408b1c90(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b310(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1408b1c90

// @f4 0x1408b1cd0
namespace f4m_1408b1cd0 {
class BSNavmesh;

// src: reasoned layout (BSFastNavmeshTriHandle, named in the map: the navmesh and a triangle index; copied member by
// member, as the kept CombatNavmeshCoverEdge constructor 0x1410082f0 and this function show)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), usTriangle(arHandle.usTriangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arHandle)
    {
        pNavmesh = arHandle.pNavmesh;
        usTriangle = arHandle.usTriangle;
        return *this;
    }

    BSNavmesh* pNavmesh;          // 0x00
    unsigned short usTriangle;    // 0x08
};

// src: reasoned layout (BSFastNavmeshEdgeHandle, 0x18 bytes: a triangle handle and the edge index; the edge is the
// int BSNavmesh::GetEdgeVertices takes)
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshTriHandle kTriangle;   // 0x00
    int iEdge;                          // 0x10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

        const T* pItem;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }

    bool FUN_1408beae0(uint32_t auiCount);   // reasoned: SetSize of <BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> (no name in the map)

    // Puts the items in front of arDestArray's items. The result is never set (the game returns false on both paths).
    template <class T2, class Allocator2>
    bool PrependTo(BSTArray<T2, Allocator2>& arDestArray) const
    {
        bool bResult = false;
        const uint32_t uiDestSize = arDestArray.size;
        if (arDestArray.FUN_1408beae0(uiDestSize + size))
        {
            arDestArray.MoveItems(arDestArray.GetData(), size, 0, uiDestSize, sizeof(T2));
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
                arDestArray.GetData()[uiIndex++] = *it;
        }
        return bResult;
    }
};

// src: PC_PDB_2019 0x1408b1cd0
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::PrependTo<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>&) const;
}   // namespace f4m_1408b1cd0

// @f4 0x1408b1d90
namespace f4m_1408b1d90 {
// Gamebryo point; its assignment copies the three coordinates.
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

// A 40-byte array element. Assignment copies the named members and leaves the words at +0x0C and +0x1C alone.
struct Entry {
    void* unk00;
    uint16_t unk08;
    uint32_t unk0C;
    NiPoint3 unk10;
    uint32_t unk1C;
    uint32_t unk20;
    uint16_t unk24;
    uint8_t unk26;
    uint8_t unk27;

    Entry& operator=(const Entry& other) {
        unk00 = other.unk00;
        unk08 = other.unk08;
        unk10 = other.unk10;
        unk20 = other.unk20;
        unk24 = other.unk24;
        unk26 = other.unk26;
        unk27 = other.unk27;
        return *this;
    }
};

// BSTArray of entries; FUN_1408beb70 resizes it to newSize elements.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool FUN_1408beb70(uint32_t newSize);

    Entry* begin() {
        return size == 0 ? 0 : static_cast<Entry*>(data);
    }
    Entry* end() {
        return size == 0 ? 0 : static_cast<Entry*>(data) + size;
    }
};

struct EntryOwner {
    void* unk00;
    EntryArray entries;

    bool FUN_1408b1d90(EntryArray& out);
};

// Grows out by this object's entries, shifts out's old entries up and copies this object's entries in front.
bool EntryOwner::FUN_1408b1d90(EntryArray& out) {
    uint32_t count = out.size;
    if (out.FUN_1408beb70(entries.size + count)) {
        out.MoveItems(out.data, entries.size, 0, count, sizeof(Entry));
        uint32_t index = 0;
        for (Entry& entry : entries) {
            static_cast<Entry*>(out.data)[index++] = entry;
        }
    }
    return false;
}
}   // namespace f4m_1408b1d90

// @f4 0x1408b1ea0
namespace f4m_1408b1ea0 {
extern char DAT_142d0ec98;
extern char DAT_142d0ecd8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1408b8ff0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1408b1ea0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1408b8ff0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d0ec98;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d0ecd8;
    return object;
}
}   // namespace f4m_1408b1ea0

// @f4 0x1408b1f60
namespace f4m_1408b1f60 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d0ed18;
extern char DAT_142d0ed58;
extern unsigned int DAT_145a5ce48;
extern unsigned int DAT_145a5ce4c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1408b1f60(Registrant* object)
{
    if ((DAT_145a5ce4c & 1) == 0) {
        DAT_145a5ce4c |= 1;
        DAT_145a5ce48 = FUN_14108a550("CombatCoveredPathDebugData");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5ce48;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d0ed18;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d0ed58;
    return object;
}
}   // namespace f4m_1408b1f60
