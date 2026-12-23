// src/f4staging/f4blk_1417d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "havok_base.h"

// @f4 0x1417d6000
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1417d6000 {
// FUN_1417d6000: 156 bytes.
// Real name (PC_PDB_2019): StructArrayImplementation::removeMember
// Declaration: void StructArrayImplementation::removeMember(`anonymous namespace'::InternedString s)
// Original source file: Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp
// Tag it: // src: PC_PDB_2019 0x1417d6000   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1417d6000` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


#define HK_FORCE_INLINE __forceinline

// src: Havok (hkMemUtil::memCpy<ELEMENT_SIZE>: copies whole aligned words, front to back)
namespace hkMemUtil {
template <int ELEMENT_SIZE, class T>
HK_FORCE_INLINE void memCpy(void* dst, const void* src, int nbytes)
{
    T* dstTyped = static_cast<T*>(dst);
    const T* srcTyped = static_cast<const T*>(src);
    for (int i = 0, j = 0; i < nbytes; i += ELEMENT_SIZE, j++)
    {
        dstTyped[j] = srcTyped[j];
    }
}
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    HK_FORCE_INLINE void removeAtAndCopy(int index)
    {
        m_size--;
        hkMemUtil::memCpy<8, unsigned __int64>(m_data + index, m_data + index + 1, (m_size - index) * sizeof(T));
    }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// src: Havok (hkDataRefCounted: reference counted, deleted through its virtual destructor)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    int m_externalCount;        // 08
    mutable int m_count;        // 0c
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

namespace {
// src: PC_PDB_2019 (`anonymous namespace'::InternedString: a pooled name, equal when the pointers are)
struct InternedString
{
    bool operator==(const InternedString& other) const { return m_string == other.m_string; }

    const char* m_string;
};
}

// src: PC_PDB_2019 0x1417d6000
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        InternedString m_name;              // 00
        hkDataArrayImpl* m_values;          // 08
    };

    void removeMember(InternedString s);

    hkArrayBase<MemberData> m_memberData;   // 10
};

void StructArrayImplementation::removeMember(InternedString s)
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        MemberData& member = m_memberData[i];
        if (member.m_name == s)
        {
            member.m_values->removeReference();
            m_memberData.removeAtAndCopy(i);
            return;
        }
    }
}
}   // namespace f4m_1417d6000
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1417d60a0
namespace f4m_1417d60a0 {
namespace {
typedef const char* InternedStringHandle;
struct InternedString { InternedStringHandle m_handle; };
}

class hkDataWorldDict;
class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    void removeReference() const;
    void addReference() const;
private:
    int m_externalCount;
    int m_count;
};

class hkDataClassDict : public hkDataClassImpl {
    struct Enum;
    struct MemberInfo {
        InternedStringHandle m_name;
        const hkDataClassDict* m_owner;
        const void* m_type;
        const void* m_valuePtr;
    };
    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    // Q14: Pass the array to the reverse lookup so its size is reused for removal.
    static int findDeclaredMemberIndex(const hkArrayBase<MemberInfo>& members, InternedString name) {
        for (int i = members.getSize() - 1; i >= 0; --i) {
            if (members[i].m_name == name.m_handle)
                return i;
        }
        return -1;
    }

    const MemberInfo* findMember(InternedString name) const {
        const hkDataClassDict* cls = this;
        do {
            for (int i = 0; i < cls->m_memberInfo.getSize(); ++i) {
                if (cls->m_memberInfo[i].m_name == name.m_handle)
                    return &cls->m_memberInfo[i];
            }
            cls = cls->m_parent;
        } while (cls);
        return 0;
    }
public:
    hkResult removeMember(InternedString name);
};

// src: PC_PDB_2019 0x1417d60a0
hkResult hkDataClassDict::removeMember(InternedString name)
{
    const int index = findDeclaredMemberIndex(m_memberInfo, name);
    m_memberInfo.removeAtAndCopy(index);
    return findMember(name) ? HK_FAILURE : HK_SUCCESS;
}
}   // namespace f4m_1417d60a0

// @f4 0x1417d6380
namespace f4m_1417d6380 {
struct Object;
struct Local10;
struct Result0;

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x90];
	Member90_Object k90;
};

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

Result0* FUN_1417c8e30(void*, unsigned __int64, unsigned int);
void FUN_1417c9130(void*, void*, unsigned __int64);
void FUN_1417c8ee0(void*, unsigned __int64, Result0*);

void FUN_1417d6380(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Local10 kLocal10;
	if (auiArg1 != auiArg2)
	{
	Result0* r0 = FUN_1417c8e30(&apThis->k90, auiArg1, 0);
	FUN_1417c9130(&apThis->k90, &kLocal10, auiArg1);
	r0->u10 = auiArg2;
	FUN_1417c8ee0(&apThis->k90, auiArg2, r0);
	}
}
}   // namespace f4m_1417d6380

// @f4 0x1417d63f0
namespace f4m_1417d63f0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h, Common/Base/Types/hkBaseTypes.h

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserve(hkMemoryAllocator& alloc, int n)
{
    const int capacity = getCapacity();
    if (capacity < n)
    {
        int cap2 = 2 * capacity;
        int newSize = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
    }

    return HK_SUCCESS;
}

struct Entry
{
    uint8_t unknown000[0x18];
    hkMemoryAllocator* unknown018;
};

// src: PDB 1.10.155 (member layout: the array's element type)
struct Object
{
    uint8_t unknown000[0x10];
    hkArrayBase<unsigned char> unknown010;
    Entry* unknown020;
};

void FUN_1417d63f0(Object* object, int value)
{
    object->unknown010._reserve(*object->unknown020->unknown018, value);
}
}   // namespace f4m_1417d63f0

// @f4 0x1417d6430
namespace f4m_1417d6430 {
struct hkArray_1417d6430
{
    float* data;                // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

struct Impl_1417d6430_Inner
{
    char pad[0x18];
    void* allocator;            // 0x18
};

void FUN_1414d7140(int* result, void* allocator, hkArray_1417d6430* array, int newCapacity, int elemSize);

class BasicArrayImplementation_1417d6430
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reserve(int n);

    char pad08[0x10 - 0x8];
    hkArray_1417d6430 array;    // 0x10
    Impl_1417d6430_Inner* owner;   // 0x20
};

void BasicArrayImplementation_1417d6430::Reserve(int n)
{
    hkArray_1417d6430* arr = &array;
    int cap = arr->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int result;
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        FUN_1414d7140(&result, owner->allocator, arr, newCap, 4);
    }
}
}   // namespace f4m_1417d6430

// @f4 0x1417d6470
namespace f4m_1417d6470 {
struct hkMemoryAllocator;
void FUN_1414d7140(void* result, hkMemoryAllocator* allocator, void* array, int32_t capacity, int32_t elementSize);

struct hkMemoryRouter {
    uint8_t unk00[0x18];
    hkMemoryAllocator* heap;
};

template <class T>
struct hkArray {
    __forceinline void reserve(hkMemoryAllocator* allocator, int32_t count) {
        int32_t capacity = capacityAndFlags & 0x3fffffff;
        if (capacity < count) {
            int32_t doubled = capacity * 2;
            int32_t result;
            FUN_1414d7140(&result, allocator, this, count < doubled ? doubled : count, sizeof(T));
        }
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct Container {
    void FUN_1417d6470(int32_t count);

    uint8_t unk00[0x10];
    hkArray<void*> items;
    hkMemoryRouter* router;
};

// Makes room for count items.
void Container::FUN_1417d6470(int32_t count) {
    items.reserve(router->heap, count);
}
}   // namespace f4m_1417d6470

// @f4 0x1417d64b0
namespace f4m_1417d64b0 {
class hkMemoryAllocator;

struct hkResult
{
	hkResult() {}

	int m_enum;
};

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template <class T>
class hkArray
{
public:
	int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

	void reserve(hkMemoryAllocator& alloc, int n)
	{
		const int capacity = getCapacity();
		if (capacity < n)
		{
			int doubled = capacity * 2;
			int newCapacity = n < doubled ? doubled : n;
			hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(T));
		}
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkDataWorldDict
{
public:
	hkMemoryAllocator& getAllocator() const { return *m_allocator; }

	const void* const* vtable;
	uint32_t m_memSizeAndFlags;
	uint32_t m_referenceCount;
	void* m_unk10;
	hkMemoryAllocator* m_allocator;
};

class hkDataArrayImpl
{
public:
	virtual ~hkDataArrayImpl();
	virtual void V01();
	virtual void V02();
	virtual void reserve(int n);

	uint32_t m_memSizeAndFlags;
	uint32_t m_referenceCount;
};

template <class T>
class BasicArrayImplementation : public hkDataArrayImpl
{
public:
	virtual void reserve(int n);

	hkArray<T> m_data;
	hkDataWorldDict* m_world;
};

// src: PC_PDB_2019 0x1417d64b0
template <>
void BasicArrayImplementation<hkDataArrayImpl*>::reserve(int n)
{
	m_data.reserve(m_world->getAllocator(), n);
}
}   // namespace f4m_1417d64b0

// @f4 0x1417d64f0
namespace f4m_1417d64f0 {
struct hkArray_1417d64f0
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

struct Impl_1417d64f0_Inner
{
    char pad[0x18];
    void* allocator;            // 0x18
};

void FUN_1414d7140(int* result, void* allocator, hkArray_1417d64f0* array, int newCapacity, int elemSize);

class BasicArrayImplementation_1417d64f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reserve(int n);

    char pad08[0x10 - 0x8];
    hkArray_1417d64f0 array;    // 0x10
    Impl_1417d64f0_Inner* owner;   // 0x20
};

void BasicArrayImplementation_1417d64f0::Reserve(int n)
{
    hkArray_1417d64f0* arr = &array;
    int cap = arr->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int result;
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        FUN_1414d7140(&result, owner->allocator, arr, newCap, 8);
    }
}
}   // namespace f4m_1417d64f0

// @f4 0x1417d6530
namespace f4m_1417d6530 {
extern "C" extern const void* DAT_14382a4c8[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_1417d6530(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4c8, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417d6530

// @f4 0x1417d6590
namespace f4m_1417d6590 {
struct ArrayAllocator;
extern ArrayAllocator DAT_14382a4d0;

struct ArrayResult
{
    enum Status { Success, Failure };
    Status status;
};

struct ArrayRecord
{
    uintptr_t key;
    void* value;
    void* context;
};

struct RecordArray
{
    ArrayRecord* entries;
    int32_t size;
    int32_t capacityAndFlags;
};

void FUN_1414d7140(ArrayResult* result, ArrayAllocator* allocator, RecordArray* array,
                   int32_t capacity, int32_t elementSize);

ArrayResult* FUN_1417d6590(RecordArray* array, ArrayResult* result, int32_t requestedCapacity)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < requestedCapacity)
    {
        const int32_t doubledCapacity = capacity * 2;
        FUN_1414d7140(result, &DAT_14382a4d0, array,
                       requestedCapacity < doubledCapacity ? doubledCapacity : requestedCapacity,
                       sizeof(ArrayRecord));
    }
    else
    {
        result->status = ArrayResult::Success;
    }
    return result;
}
}   // namespace f4m_1417d6590

// @f4 0x1417d65f0
namespace f4m_1417d65f0 {
class Target_1417d65f0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* Slot03(int offset);
};

struct View_1417d65f0 {
    char unk00[0x18];
    Target_1417d65f0* target;  // 18
    int stride;                // 20
};

// src: reasoned; slot 3 of the target with the index scaled by the stride. Name unknown.
void* FUN_1417d65f0(const View_1417d65f0* view, int index)
{
    return view->target->Slot03(view->stride * index);
}
}   // namespace f4m_1417d65f0

// @f4 0x1417d6610
namespace f4m_1417d6610 {
class RealArrayView;

void FUN_1417d6610(RealArrayView*)
{
}
}   // namespace f4m_1417d6610

// @f4 0x1417d6620
namespace f4m_1417d6620 {
struct Handler_1417d6620 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18(uint32_t arg);
};

struct HandlerEntry_1417d6620 {
    uint64_t unk00;
    Handler_1417d6620* handler;
};

struct HandlerList_1417d6620 {
    uint64_t unk00;
    uint64_t unk08;
    HandlerEntry_1417d6620* entries;
    uint32_t unk18;
};

void FUN_1417d6620(HandlerList_1417d6620* list, uint32_t arg)
{
    for (int32_t i = 0; i < (int32_t)list->unk18; ++i) {
        list->entries[i].handler->unk18(arg);
    }
}
}   // namespace f4m_1417d6620

// @f4 0x1417d6680
namespace f4m_1417d6680 {
class hkDataWorldDict {
public:
    hkMemoryAllocator& getAllocator() const
    {
        return **reinterpret_cast<hkMemoryAllocator* const*>(reinterpret_cast<const char*>(this) + 0x18);
    }
};

class hkDataArrayImpl : public hkReferencedObject {};

struct VariableIntArrayImplementation : public hkDataArrayImpl {
    virtual void reserve(int n);

    hkDataWorldDict* m_world;
    int m_arrayType;
    hkArrayBase<int> m_int32Array;
    hkArrayBase<hkInt64> m_int64Array;
    hkBool m_assigned;
};

// src: PC_PDB_2019 0x1417d6680
void VariableIntArrayImplementation::reserve(int n)
{
    switch (m_arrayType) {
    case 0:
        m_int32Array._reserve(m_world->getAllocator(), n);
        break;
    case 1:
        m_int64Array._reserve(m_world->getAllocator(), n);
        break;
    }
}
}   // namespace f4m_1417d6680

// @f4 0x1417d66f0
namespace f4m_1417d66f0 {
// src: PDB 1.10.155
class hkTypeManager
{
public:
    struct Type
    {
        // The type query gives the number of floats in each tuple.
        int FUN_141935b60() const;
    };
};

// src: RTTI. The two counts track internal and external references.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    mutable int m_count;
    mutable int m_externalCount;
};

// src: RTTI
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void reserve(int n) = 0;
};

// src: PDB 1.10.155
class hkDataWorldDict : public hkReferencedObject
{
public:
    class ObjectTracker;
    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;

    // src: reasoned. Access to the allocator shared by arrays in this world.
    hkMemoryAllocator& getAllocator() const
    {
        return *m_allocator;
    }
};

// src: PC_PDB_2019 0x1417d66f0
struct VecArrayImplementation : hkDataArrayImpl
{
    hkArrayBase<float> m_data;
    hkDataWorldDict* m_world;
    hkTypeManager::Type* m_type;

    virtual void reserve(int n);
};

// src: PC_PDB_2019 0x1417d66f0
void VecArrayImplementation::reserve(int n)
{
    const int tupleSize = m_type->FUN_141935b60();
    m_data._reserve(m_world->getAllocator(), n * tupleSize);
}
}   // namespace f4m_1417d66f0

// @f4 0x1417d6750
namespace f4m_1417d6750 {
// Does nothing (an empty override or callback).
void FUN_1417d6750()
{
}
}   // namespace f4m_1417d6750

// @f4 0x1417d6760
namespace f4m_1417d6760 {
struct hkDataClassDict
{
    virtual void unusedSlot0() = 0;
    virtual void unusedSlot1() = 0;
    virtual void unusedSlot2() = 0;
    virtual void unusedSlot3() = 0;
    virtual hkDataClassDict* getParent() = 0;
};

struct hkDataWorldDict;

struct hkPointerMapNode1417d6760
{
    hkDataClassDict* m_value;
    int m_next;
};

int FUN_1417d4140(void* map, hkDataClassDict* key);
__declspec(noalias) int FUN_1417d4ff0(void* map, hkDataClassDict* key, hkDataClassDict* const& value);
int FUN_1417d5900(void* map, hkDataClassDict* key, int index);

struct hkSerializeMultiMap1417d6760
{
    hkPointerMapNode1417d6760* m_data;
    int m_count;

    int getFirstIndex(hkDataClassDict* key)
    {
        return FUN_1417d4140(this, key);
    }

    void removeByIndex(hkDataClassDict* key, int index)
    {
        FUN_1417d5900(this, key, index);
    }

    void insert(hkDataClassDict* key, hkDataClassDict* const& value)
    {
        FUN_1417d4ff0(this, key, value);
    }
};

struct hkDataWorldDict
{
    struct ObjectTracker
    {
        hkMemoryAllocator* m_allocator;
        char pad08[24];
        hkSerializeMultiMap1417d6760 m_derivedFromParent;

        void retrackDerivedClass(hkDataClassDict* oldParent, hkDataClassDict* klass);
    };
};

// src: PC_PDB_2019 0x1417d6760
void hkDataWorldDict::ObjectTracker::retrackDerivedClass(hkDataClassDict* oldParent, hkDataClassDict* klass)
{
    if (oldParent)
    {
        int index = m_derivedFromParent.getFirstIndex(oldParent);
        if (index != -1)
        {
            hkPointerMapNode1417d6760* entries = m_derivedFromParent.m_data;
            do
            {
                if (entries[index].m_value == klass)
                {
                    m_derivedFromParent.removeByIndex(oldParent, index);
                    break;
                }
                index = entries[index].m_next;
            } while (index != -1);
        }
    }
    hkDataClassDict* parent = klass->getParent();
    if (parent)
        m_derivedFromParent.insert(parent, klass);
}
}   // namespace f4m_1417d6760

// @f4 0x1417d6800
namespace f4m_1417d6800 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    hkResult remove(const char* key) { return m_map.remove(hkUlong(key)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    int getFirstIndex(KeyType k) const;
    const ItemType& getValue(int i) const { return m_valueChain[i].value; }
    int getNextIndex(int i) const { return m_valueChain[i].next; }
    hkBool32 insert(KeyType k, const ItemType& v);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;

class hkDataObject
{
public:
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { ++m_count; }

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        inline const char* getString() const { return m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void FUN_1417d34b0(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    FUN_1417d34b0(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*> ObjectsFromClassMap;
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*> DerivedClassFromParentMap;

    inline hkDataClassDict* findTrackedClass(const char* name) const
    {
        return name ? m_classes.getWithDefault(name, 0) : 0;
    }
    void retrackRenamedClass(const char* oldName, const char* newName);
    inline InternedString intern(const char*);

private:
    inline void replaceClassNameInInternHandle(const char* oldName, const char* newName);

    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    DerivedClassFromParentMap m_derivedFromParent;
    hkDataObjectDict* m_topLevelObject;
    ObjectsFromClassMap m_objectsFromClass;
    hkStringMap<char*> m_interns;
    hkStringMap<InternedStringRefCounted*> m_internedClassNames;

    typedef hkPointerMap<hkDataArrayImpl*, int> ArrayMap;
    typedef hkPointerMap<hkDataClassDict*, ArrayMap*> ClassToArraysMap;

    ClassToArraysMap m_arraysFromClass;
};

// hkString::strDup (the shared map has no name at this address).
char* FUN_141654fb0(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = FUN_141654fb0(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

inline void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(const char* oldName, const char* newName)
{
    if (oldName != newName)
    {
        InternedStringRefCounted* interned = m_internedClassNames.getWithDefault(oldName, 0);
        m_internedClassNames.remove(oldName);
        interned->m_cachedString = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

void hkDataWorldDict::ObjectTracker::retrackRenamedClass(const char* oldName, const char* newName)
{
    hkDataClassDict* c = findTrackedClass(oldName);
    const char* newNameIntern = intern(newName).getString();
    replaceClassNameInInternHandle(oldName, newNameIntern);
    m_classes.remove(oldName);
    m_classes.insert(newNameIntern, c);
}
}   // namespace f4m_1417d6800

// @f4 0x1417d68f0
namespace f4m_1417d68f0 {
// src: RTTI
class hkDataClassDict;

// src: RTTI
class hkDataObjectDict {
public:
    virtual void unk00();
    virtual void unk08();
    virtual hkDataClassDict* unk10() const;
};

// src: symbol map
struct hkContainerHeapAllocator;

// src: symbol map
template <class K, class V, class A>
class hkPointerMap;

// src: symbol map
template <class K, class V, class M>
class hkSerializeMultiMap {
public:
    // src: symbol map
    struct Entry {
        V value;
        int next;
    };

    int getNextIndex(int index) const { return m_entries[index].next; }
    V getValue(int index) const { return m_entries[index].value; }
    int removeByIndex(K key, int index);
    unsigned int insert(K key, const V& value);

    Entry* m_entries;
};

// The map's getFirstIndex(key): the map is the first argument.
int FUN_1417d4150(void* map, hkDataClassDict* key);

// src: RTTI
class hkDataWorldDict {
public:
    // src: PC_PDB_2019 hkDataWorldDict::ObjectTracker
    class ObjectTracker {
    public:
        void retractCastedObject(hkDataObjectDict* obj, hkDataClassDict* newClass);

        char unk00[0x50];
        hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*,
                            hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
    };
};

// src: PC_PDB_2019 0x1417d68f0
void hkDataWorldDict::ObjectTracker::retractCastedObject(hkDataObjectDict* obj, hkDataClassDict* newClass)
{
    // The object being looked for; insert() below takes the parameter itself by reference.
    hkDataObjectDict* const target = obj;
    hkDataClassDict* oldClass = obj->unk10();
    for (int i = FUN_1417d4150(&m_objectsFromClass, oldClass); oldClass && i != -1;
         i = m_objectsFromClass.getNextIndex(i)) {
        if (target == m_objectsFromClass.getValue(i)) {
            m_objectsFromClass.removeByIndex(oldClass, i);
            m_objectsFromClass.insert(newClass, obj);
            oldClass = 0;
        }
    }
}
}   // namespace f4m_1417d68f0

// @f4 0x1417d6990
namespace f4m_1417d6990 {
// Does nothing (an empty override or callback).
void FUN_1417d6990()
{
}
}   // namespace f4m_1417d6990

// @f4 0x1417d69a0
namespace f4m_1417d69a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
    unsigned char m18;
    uint8_t pad19[0x17];
    void* m30;
    int m38;
    int m3c;
    void* m40;
    int m48;
    int m4c;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    int m14;
};

struct Object5
{
    uint8_t pad0[0x58];
    Object6* m58;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object4*, int);
};

extern int DAT_145b02960;
void FUN_1417d2f70(void*);
extern "C" __declspec(dllimport) Object5* __stdcall TlsGetValue(int);

void FUN_1417d69a0(Object* apArg1)
{
    int value2 = apArg1->m4c;
    Object3* value3 = apArg1->m10->m18;
    int value4 = 0;
    apArg1->m48 = value4;
    if (value2 >= 0)
    {
        value3->vf4(apArg1->m40, (value2 & 0x3fffffff) * 0x20);
    }
    apArg1->m40 = 0;
    apArg1->m4c = 0x80000000;
    int value13 = 0;
    if (apArg1->m38 > 0)
    {
        __int64 cur = 0;
        Object4* sub;
        do
        {
            sub = (Object4*)(*(void**)((uint8_t*)apArg1->m30 + cur));
            int value9 = sub->m14;
            sub->m10 = 0;
            if (value9 >= 0)
            {
                value3->vf4(sub->m8, (value9 & 0x3fffffff) * 0x10);
            }
            sub->m8 = 0;
            sub->m14 = 0x80000000;
            Object5* result3 = (Object5*)TlsGetValue(DAT_145b02960);
            result3->m58->vf2(sub, 0x18);
            cur = cur + 8;
            value13 = value13 + 1;
        } while (value13 < apArg1->m38);
    }
    int value14 = apArg1->m3c;
    apArg1->m38 = 0;
    if (value14 >= 0)
    {
        value3->vf4(apArg1->m30, (value14 & 0x3fffffff) * 8);
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    FUN_1417d2f70(&apArg1->m18);
}
}   // namespace f4m_1417d69a0

// @f4 0x1417d6ad0
namespace f4m_1417d6ad0 {
// Stand-ins for the Havok 2014 data-dictionary classes (hkDataObjectDict.cpp); layouts from PC_PDB_2019 and the
// game's field accesses.
namespace hkTypeManager
{
	struct Type;
}

class hkDataWorldDict : public hkReferencedObject
{
public:
	hkMemoryAllocator& getAllocator() const { return *m_allocator; }

	void* m_typeManager;               // 10
	hkMemoryAllocator* m_allocator;    // 18
};

class hkDataClassDict : public hkReferencedObject
{
public:
	struct MemberInfo
	{
		const char* m_name;            // 00
		const char* m_typeName;        // 08
		hkTypeManager::Type* m_type;   // 10
		const void* m_valuePtr;        // 18
	};

	hkDataWorldDict* getWorld() const { return m_world; }

	const MemberInfo* getMemberInfoByName(const char* name) const
	{
		for (const hkDataClassDict* c = this; c != 0; c = c->m_parent)
		{
			for (int i = 0; i < c->m_memberInfo.getSize(); i++)
			{
				if (c->m_memberInfo[i].m_name == name)
					return &c->m_memberInfo[i];
			}
		}
		return 0;
	}

	hkDataWorldDict* m_world;                   // 10
	const char* m_name;                         // 18
	int m_version;                              // 20
	hkRefPtr<hkDataClassDict> m_parent;         // 28
	hkArray<const char*> m_interfaces;          // 30
	hkArray<MemberInfo> m_memberInfo;           // 40
};

// Q14: hand-shaped. A by-value aggregate around the member name; it stands for the original's name handle/inline
// layer and makes MSVC colour the name first (rax), as the game's search loop does.
struct NameKey
{
	const char* m_name;
};

namespace
{
	class Union
	{
	public:
		void* m_p;
	};
}

// `anonymous namespace'::Union::clearArray(hkTypeManager::Type*, Union*, int, unsigned int)
void FUN_1417d34b0(hkTypeManager::Type* type, Union* values, int count, unsigned int stride);

class hkDataObjectImpl : public hkReferencedObject
{
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
	struct MemberData
	{
		const char* m_memberName;   // 00
		Union m_value;              // 08
	};

	void FUN_1417d6ad0();

	hkRefPtr<const hkDataClassDict> m_class;    // 10
	hkArrayBase<MemberData> m_memberData;       // 18
	hkUint32 m_createdDuringPatching;           // 28
};

// src: PC_PDB_2019 0x1417d6ad0
// hkDataObjectDict::selfDestruct
void hkDataObjectDict::FUN_1417d6ad0()
{
	for (int i = 0; i < m_memberData.getSize(); i++)
	{
		const NameKey key = { m_memberData[i].m_memberName };
		const hkDataClassDict::MemberInfo* minfo = m_class->getMemberInfoByName(key.m_name);
		if (minfo)
		{
			FUN_1417d34b0(minfo->m_type, &m_memberData[i].m_value, 1, 0);
		}
	}
	m_memberData._clearAndDeallocate(m_class->getWorld()->getAllocator());
}
}   // namespace f4m_1417d6ad0

// @f4 0x1417d6bc0
namespace f4m_1417d6bc0 {
class hkMemoryAllocator;

struct hkByteArray
{
    uint8_t* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void FUN_1414d7140(hkResult* result, hkMemoryAllocator* allocator, void* array, int32_t capacity, int32_t itemSize);

class ByteArrayImplementation
{
public:
    virtual ~ByteArrayImplementation();
    virtual void setAll(const uint8_t* vals, int n);

    uint8_t pad00[0x8];
    hkByteArray bytes;
    void* owner;
};

void FUN_1416550a0(void* destination, const void* source, int count);

// src: PC_PDB_2019 0x1417d6bc0
void ByteArrayImplementation::setAll(const uint8_t* vals, int n)
{
    hkByteArray& array = bytes;
    int32_t capacity = static_cast<int32_t>(array.capacityAndFlags & 0x3FFFFFFFu);
    if (capacity < n)
    {
        hkResult result;
        int32_t doubled = capacity + capacity;
        int32_t newCapacity = n < doubled ? doubled : n;
        FUN_1414d7140(&result, *reinterpret_cast<hkMemoryAllocator**>(reinterpret_cast<uint8_t*>(owner) + 0x18), &array, newCapacity, 1);
    }
    (&array.size)[0] = n;
    FUN_1416550a0(array.data, vals, n);
}
}   // namespace f4m_1417d6bc0

// @f4 0x1417d6c30
namespace f4m_1417d6c30 {
struct hkResult
{
	hkResult() {}
	int m_enum;
};

class hkMemoryAllocator;

struct hkContainerAllocator_1417d6c30
{
	char pad00[0x18];
	hkMemoryAllocator* m_allocator;   // 0x18
};

namespace hkArrayUtil
{
	hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);   // hkArrayUtil::_reserve
}

namespace hkString
{
	void FUN_1416550a0(void* dst, const void* src, int n);
}

template <class T>
struct hkArray_1417d6c30
{
	int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

	void _setSize(hkMemoryAllocator& alloc, int n)
	{
		int cap = getCapacity();
		if (cap < n)
		{
			int cap2 = 2 * cap;
			int newCap = (n < cap2) ? cap2 : n;
			hkArrayUtil::FUN_1414d7140(alloc, this, newCap, sizeof(T));
		}
		m_size = n;
	}

	T* m_data;                  // 0x00
	int m_size;                 // 0x08
	int m_capacityAndFlags;     // 0x0c
};

// src: RTTI (class name)
class RealArrayImplementation
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void setAll(const float* vals, int n);

	char pad08[8];
	hkArray_1417d6c30<float> m_data;            // 0x10
	hkContainerAllocator_1417d6c30* m_world;    // 0x20
};

// src: PC_PDB_2019 0x1417d6c30
void RealArrayImplementation::setAll(const float* vals, int n)
{
	m_data._setSize(*m_world->m_allocator, n);
	hkString::FUN_1416550a0(m_data.m_data, vals, n * sizeof(float));
}
}   // namespace f4m_1417d6c30

// @f4 0x1417d6cb0
namespace f4m_1417d6cb0 {
void* FUN_1416550a0(void* target, void* data, int bytes);

struct View_1417d6cb0 {
    char unk00[0x18];
    void* target;  // 18
};

// src: reasoned; FUN_1416550a0 on the target with the count scaled to bytes (4 per element). Name unknown.
void* FUN_1417d6cb0(const View_1417d6cb0* view, void* data, int count)
{
    return FUN_1416550a0(view->target, data, count * 4);
}
}   // namespace f4m_1417d6cb0

// @f4 0x1417d6cd0
namespace f4m_1417d6cd0 {
// Allocator interface used by the arrays below.
class IMemoryAllocator {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void* Allocate(uint32_t* size);
    virtual void Free(void* data, uint32_t size);
    virtual void* Reallocate(void* data, uint32_t oldSize, uint32_t* size);
};

struct AllocatorOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    IMemoryAllocator* allocator;
};

// Status returned by the array growth helper.
struct ArrayResult {
    ArrayResult() : failed(0) {}
    int32_t failed;
};

struct ArrayStorage;
ArrayResult FUN_1414d7140(IMemoryAllocator* allocator, ArrayStorage* array, int32_t capacity, int32_t itemSize);

// Array storage whose capacity carries flags in its top bits; a negative capacity means the buffer is not owned.
struct ArrayStorage {
    void* data;
    int32_t size;
    int32_t capacity;
};

template <class T>
struct FlaggedArray {
    int32_t GetCapacity() const { return storage.capacity & 0x3FFFFFFF; }
    T* GetData() const { return static_cast<T*>(storage.data); }

    void Free(IMemoryAllocator* allocator)
    {
        storage.size = 0;
        if (storage.capacity >= 0) {
            allocator->Free(storage.data, GetCapacity() * sizeof(T));
        }
        storage.data = nullptr;
        storage.capacity = (int32_t)0x80000000;
    }

    void Reserve(IMemoryAllocator* allocator, int32_t count)
    {
        int32_t current = GetCapacity();
        if (current < count) {
            int32_t grown = current * 2;
            FUN_1414d7140(allocator, &storage, count < grown ? grown : count, sizeof(T));
        }
    }

    ArrayStorage storage;
};

class ShortValueList {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void SetValue(int32_t index, int32_t value);

    void FUN_1417d6cd0(const int16_t* values, int32_t count);

    uint64_t unk08;
    AllocatorOwner* owner;
    int32_t pending;
    FlaggedArray<int32_t> values;
    FlaggedArray<uint64_t> extra;
};

void ShortValueList::FUN_1417d6cd0(const int16_t* source, int32_t count)
{
    if (pending != 0) {
        pending = 0;
        extra.Free(owner->allocator);
    }
    FlaggedArray<int32_t>& array = values;
    array.Reserve(owner->allocator, count);
    int32_t size = array.storage.size;
    int32_t n = count - size;
    int32_t* p = array.GetData() + size;
    for (int32_t i = 0; i < n; ++i) {
        p[i] = 0;
    }
    array.storage.size = count;
    for (int32_t i = 0; i < count; ++i) {
        SetValue(i, source[i]);
    }
}
}   // namespace f4m_1417d6cd0

// @f4 0x1417d6dd0
namespace f4m_1417d6dd0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill) {
        _reserve(alloc, n);
        const int numToFill = n - m_size;
        T* dst = m_data + m_size;
        for (int i = 0; i < numToFill; ++i)
            dst[i] = fill;
        m_size = n;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkDataWorldDict {
public:
    hkMemoryAllocator& getAllocator() const { return *m_allocator; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    hkMemoryAllocator* m_allocator;   // 18
};
class hkDataArrayImpl {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void setInt(int index, int val);

    uint64_t m_externalCount;   // 08
};
struct VariableIntArrayImplementation : public hkDataArrayImpl {
    virtual void setAll(const uint16_t* in, int size);
    hkDataWorldDict* m_world;            // 10
    int m_arrayType;                     // 18
    hkArrayBase<int> m_int32Array;       // 20
    hkArrayBase<int64_t> m_int64Array;   // 30
    bool m_assigned;                     // 40
};

// src: PC_PDB_2019 0x1417d6dd0
void VariableIntArrayImplementation::setAll(const uint16_t* in, int size) {
    if (m_arrayType != 0) {
        m_arrayType = 0;
        m_int64Array._clearAndDeallocate(m_world->getAllocator());
    }
    m_int32Array._setSize(m_world->getAllocator(), size, 0);
    for (int i = 0; i < size; ++i)
        setInt(i, in[i]);
}
}   // namespace f4m_1417d6dd0

// @f4 0x1417d6ed0
namespace f4m_1417d6ed0 {
struct hkResult
{
    hkResult()
    {
    }
    int m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Deallocate(void* p, int size);
};

struct hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int capacity, int elemSize);
void FUN_1416550a0(void* dst, const void* src, int size);

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void Clear(hkMemoryAllocator& allocator)
    {
        int flags = m_capacityAndFlags;
        m_size = 0;
        if (flags >= 0)
        {
            void** vtbl = *(void***)&allocator;
            ((void(__cdecl*)(hkMemoryAllocator*, void*, int))vtbl[4])(&allocator, m_data, (flags & 0x3fffffff) * 8);
        }
    }
};

class hkDataWorldDict
{
public:
    char pad00[0x18];
    hkMemoryAllocator* m_allocator;
};

class hkDataArrayImpl
{
};

class VariableIntArrayImplementation : public hkDataArrayImpl
{
public:
    char pad08[8];
    hkDataWorldDict* m_world;
    int m_arrayType;
    char pad1c[4];
    hkArrayBase<int> m_int32Array;
    hkArrayBase<int64_t> m_int64Array;
    char m_assigned;

    // src: PC_PDB_2019 0x1417d6ed0
    virtual void setAll(const int* in, int size);
};

// src: PC_PDB_2019 0x1417d6ed0
void VariableIntArrayImplementation::setAll(const int* in, int size)
{
    if (m_arrayType)
    {
        hkDataWorldDict* world = m_world;
        m_arrayType = 0;
        hkMemoryAllocator* allocator = world->m_allocator;
        int capacity = m_int64Array.m_capacityAndFlags;
        m_int64Array.Clear(*allocator);
        m_int64Array.m_data = 0;
        m_int64Array.m_capacityAndFlags = 0x80000000;
    }

    hkArrayBase<int>& array = m_int32Array;
    int capacity = array.m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int newCapacity = size;
        if (size < capacity * 2)
            newCapacity = capacity * 2;
        hkMemoryAllocator* allocator = m_world->m_allocator;
        FUN_1414d7140(*allocator, &array, newCapacity, 4);
    }

    int oldSize = array.m_size;
    int remaining = size - oldSize;
    int* end = array.m_data + oldSize;
    for (int i = 0; i < remaining; ++i)
        end[i] = 0;
    int& stored = array.m_size;
    stored = size;
    FUN_1416550a0(array.m_data, in, size * 4);
}
}   // namespace f4m_1417d6ed0

// @f4 0x1417d6fb0
namespace f4m_1417d6fb0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
};


void FUN_1417d6fb0(Object* apArg1)
{
    apArg1->vf32();
}
}   // namespace f4m_1417d6fb0

// @f4 0x1417d6fc0
namespace f4m_1417d6fc0 {
class FUN_1417d6fc0_Writer {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Reserve(int count);
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void WriteItem(int index, uint64_t value);

    void FUN_1417d6fc0(const uint64_t* values, int count);
};

// Reserves room for the values, then writes each one in order.
void FUN_1417d6fc0_Writer::FUN_1417d6fc0(const uint64_t* values, int count)
{
    Reserve(count);
    for (int index = 0; index < count; index++) {
        WriteItem(index, *values);
        values++;
    }
}
}   // namespace f4m_1417d6fc0
