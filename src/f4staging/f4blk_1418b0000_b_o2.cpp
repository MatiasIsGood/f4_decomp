// src/f4staging/f4blk_1418b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418bb030
namespace f4m_1418bb030 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418bb030(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1418bb030

// @f4 0x1418bb070
namespace f4m_1418bb070 {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418bb070 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418bb070
template <>
void hkRefPtr<Obj_1418bb070>::operator=(Obj_1418bb070* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418bb070

// @f4 0x1418bb120
namespace f4m_1418bb120 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dcf720[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1418bb120(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dcf720);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_1418bb120

// @f4 0x1418bb160
namespace f4m_1418bb160 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dcf720[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1418bb160(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dcf720);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1418bb160

// @f4 0x1418bb1a0
namespace f4m_1418bb1a0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1418bb1a0
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbBindable;

template void hkArrayBase<hkbBindable*>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace f4m_1418bb1a0

// @f4 0x1418bb210
namespace f4m_1418bb210 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbBindable;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418bb210
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbBindable*>::_pushBack(hkMemoryAllocator& alloc, hkbBindable* const& t);
}   // namespace f4m_1418bb210

// @f4 0x1418bb260
namespace f4m_1418bb260 {
extern void FUN_1419b61c0(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1419b6660(uint64_t, uint64_t, uint64_t);

void FUN_1418bb260(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4)
{
  uint64_t value1;
  int64_t value2;

  if (*(int *)(argument3 + 0x20) != -1) {
    if (*(char *)(argument3 + 0x25) == '\0') {
      if (0 < (int)*(uint32_t *)(argument3 + 0x18)) {
        value2 = 0;
        value1 = (uint64_t)*(uint32_t *)(argument3 + 0x18);
        do {
          FUN_1419b6660((uint64_t)(argument3), (uint64_t)(*(int64_t *)(argument3 + 0x10) + value2), (uint64_t)(argument1));
          value2 = value2 + 0x28;
          value1 = value1 - 1;
        } while (value1 != 0);
      }
      *(uint8_t *)(argument3 + 0x25) = 1;
    }
    FUN_1419b61c0((uint64_t)(argument3), (uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(argument4));
  }
  return;
}
}   // namespace f4m_1418bb260

// @f4 0x1418bb2f0
namespace f4m_1418bb2f0 {
struct hkbSyncVariableSetup;
class hkbBehaviorGraph;
class hkbBindable;

class hkBool
{
public:
	operator bool() const { return m_bool != 0; }
	hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
	char m_bool;
};

template <class T> struct hkArray { T* m_data; int m_size; int m_capacityAndFlags; };

class hkbVariableBindingSet
{
public:
	struct Binding { uint8_t raw[0x28]; };
	void copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, bool reverse, hkbBindable* rootBindable, hkbBehaviorGraph* rootBehavior);
private:
	void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable);
public:
	uint8_t unk00[0x10];
	hkArray<Binding> m_bindings;      // 10
	int m_indexOfBindingToEnable;     // 20
	hkBool m_hasOutputBinding;        // 24
	hkBool m_initializedOffsets;      // 25
	friend class hkbBindable;
};

class hkbBindable
{
public:
	static unsigned int copyVariablesToMembersInternal(hkbBindable* bindable, hkbSyncVariableSetup& syncVariableSetup, hkbVariableBindingSet& variableBindingSet, hkbBehaviorGraph& rootBehavior, bool reverse);
};

// src: PC_PDB_2019 0x1418bb2f0
unsigned int hkbBindable::copyVariablesToMembersInternal(hkbBindable* bindable, hkbSyncVariableSetup& syncVariableSetup, hkbVariableBindingSet& variableBindingSet, hkbBehaviorGraph& rootBehavior, bool reverse)
{
	unsigned int hasOutputBinding = 0;
	if (!variableBindingSet.m_initializedOffsets) {
		const int numBindings = variableBindingSet.m_bindings.m_size;
		for (int i = 0; i < numBindings; i++)
			variableBindingSet.initMemberOffsetsInternal(variableBindingSet.m_bindings.m_data[i], bindable);
		variableBindingSet.m_initializedOffsets = true;
	}
	hasOutputBinding = variableBindingSet.m_hasOutputBinding;
	if (!reverse || hasOutputBinding)
		variableBindingSet.copyVariablesToMembers(syncVariableSetup, reverse, bindable, &rootBehavior);
	return hasOutputBinding;
}
}   // namespace f4m_1418bb2f0

// @f4 0x1418bb3e0
namespace f4m_1418bb3e0 {
extern void FUN_1419b6660(uint64_t, uint64_t, uint64_t);

void FUN_1418bb3e0(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  int64_t value2;

  if (*(char *)(argument1 + 0x25) == '\0') {
    if (0 < (int)*(uint32_t *)(argument1 + 0x18)) {
      value2 = 0;
      value1 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        FUN_1419b6660((uint64_t)(argument1), (uint64_t)(*(int64_t *)(argument1 + 0x10) + value2), (uint64_t)(argument2));
        value2 = value2 + 0x28;
        value1 = value1 - 1;
      } while (value1 != 0);
    }
    *(uint8_t *)(argument1 + 0x25) = 1;
  }
  return;
}
}   // namespace f4m_1418bb3e0

// @f4 0x1418bb450
namespace f4m_1418bb450 {
extern uint32_t DAT_14382a4d0;

void FUN_1414d72a0(void* lock, void* owner, uint32_t itemSize, uint32_t unused, uint32_t newCapacity);

struct HashTable_1418bb450
{
    void* entries;          
    uint32_t count;         
    uint32_t capacityBits;  
};

void FUN_1418bb450(HashTable_1418bb450* table, uint32_t additional, uint32_t isExact)
{
    uint32_t newCapacity;
    if (isExact)
    {
        newCapacity = additional + table->count;
    }
    else
    {
        uint32_t v = additional - 1 + table->count;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(table->capacityBits & 0x3fffffff))
    {
        FUN_1414d72a0(&DAT_14382a4d0, table, 8, 0, newCapacity);
    }
}
}   // namespace f4m_1418bb450

// @f4 0x1418bb4c0
namespace f4m_1418bb4c0 {
// FUN_1418bb4c0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1418bb4c0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1418bb4c0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1418bb4c0(const uint64_t& t);
}   // namespace f4m_1418bb4c0

// @f4 0x1418bb520
namespace f4m_1418bb520 {
// addr: 0x1418bb520
// src: reasoned constructor sequence

extern void* DAT_142dc2158[];

void* FUN_1414b0100(void* self);

struct hkReferencedObject_1418bb520
{
    hkReferencedObject_1418bb520() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;   // 08
};

struct hkArray_1418bb520
{
    hkArray_1418bb520() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void* m_data;                // 00
    int32_t m_size;              // 08
    uint32_t m_capacityAndFlags; // 0C
};

struct hkbBindable_1418bb520 : public hkReferencedObject_1418bb520
{
    hkbBindable_1418bb520() : m_variableBindingSet(0), m_areBindablesCached(false), m_hasEnableChanges(false) {}
    void* m_variableBindingSet;          // 10
    hkArray_1418bb520 m_cachedBindables; // 18
    bool m_areBindablesCached;           // 28
    bool m_hasEnableChanges;             // 29
};

struct hkStringPtr_1418bb520
{
    hkStringPtr_1418bb520() { FUN_1414b0100(this); }
    const char* m_stringAndFlag;
};

struct hkbNodeVtbl_1418bb520
{
    void* vtable;                    // 00
};

struct hkbNode_1418bb520
{
    hkbNode_1418bb520(int nodeType);
    void* vtable;                    // 00
    hkbBindable_1418bb520 m_base;    // 08
    uint64_t m_userData;             // 30
    const char* m_name;              // 38
    uint16_t m_id;                   // 40
    uint8_t m_cloneState;            // 42
    uint8_t m_type;                  // 43
    void* m_nodeInfo;                // 48
};

hkbNode_1418bb520::hkbNode_1418bb520(int nodeType)
{
    vtable = DAT_142dc2158;
    m_userData = 0;
    FUN_1414b0100(&m_name);
    m_id = 0;
    m_cloneState = 0;
    m_type = (uint8_t)nodeType;
    m_nodeInfo = 0;
}
}   // namespace f4m_1418bb520

// @f4 0x1418bb680
namespace f4m_1418bb680 {
struct Object;

struct Object
{
    uint8_t pad0[0x43];
    unsigned char m43; // +0x43
};


bool FUN_1418bb680(Object* apArg1)
{
    return (apArg1->m43 != 0);
}
}   // namespace f4m_1418bb680

// @f4 0x1418bb690
namespace f4m_1418bb690 {
class hkbBehaviorGraph;

struct hkTypeInfoRegistryLike {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void finishLoadedObjectWithName(void *object, const char *name);
};
struct hkVtableClassRegistryLike {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual const hkClass *getClassFromVirtualInstance(const void *object) const;
};
struct hkBuiltinTypeRegistryLike {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual hkTypeInfoRegistryLike *getTypeInfoRegistry();
  virtual void slot5();
  virtual hkVtableClassRegistryLike *getVtableClassRegistry();
};
extern hkBuiltinTypeRegistryLike *DAT_145b02b90;

extern int FUN_1414ffa80(const hkClass *self);
extern const char *FUN_1414ff3b0(const hkClass *self);
extern hkStringPtr &FUN_1414b0210(hkStringPtr *self, const hkStringPtr &string);
extern void FUN_1416550a0(void *dst, const void *src, int n);

class hkbBindable : public hkReferencedObject {
public:
  hkReferencedObject *m_variableBindingSet;
  char m_bindablePad[0x18];
};

class hkbNode : public hkbBindable {
public:
  virtual hkbNode *cloneNode(hkbBehaviorGraph &rootBehavior) const;
  hkUlong m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  mutable char m_cloneState;
  unsigned char m_type;
};

// src: PC_PDB_2019 0x1418bb690
hkbNode *hkbNode::cloneNode(hkbBehaviorGraph &rootBehavior) const
{
  const hkClass *klass = DAT_145b02b90->getVtableClassRegistry()->getClassFromVirtualInstance(this);
  const int size = FUN_1414ffa80(klass);
  hkbNode *clone = reinterpret_cast<hkbNode *>(hkMemHeapBlockAlloc<char>(size));
  FUN_1416550a0(clone, this, size);
  DAT_145b02b90->getTypeInfoRegistry()->finishLoadedObjectWithName(clone, FUN_1414ff3b0(klass));
  clone->setMemorySizeFlagsAndReferenceCount((short)size, 1);
  clone->m_cloneState = 2;
  m_cloneState = 1;
  if (m_variableBindingSet)
    m_variableBindingSet->addReference();
  *reinterpret_cast<void **>(&clone->m_name) = 0;
  FUN_1414b0210(&clone->m_name, m_name);
  return clone;
}
}   // namespace f4m_1418bb690

// @f4 0x1418bb7b0
namespace f4m_1418bb7b0 {
struct Obj_1418bb7b0
{
    void* FUN_1418bb7b0();
};

void* Obj_1418bb7b0::FUN_1418bb7b0()
{
    return 0;
}
}   // namespace f4m_1418bb7b0

// @f4 0x1418bb7c0
namespace f4m_1418bb7c0 {
extern void *DAT_142dcf750;

struct CollectorContext_1418bb7c0
{
    void *vtable;
    void *target;
};

struct BehaviorNode_1418bb7c0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(CollectorContext_1418bb7c0 *context);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0(void *target);
};

void FUN_1418bb7c0(BehaviorNode_1418bb7c0 *node, void *target)
{
    CollectorContext_1418bb7c0 context;
    context.vtable = &DAT_142dcf750;
    context.target = target;

    node->unk20(&context);
    node->unkb0(target);
}
}   // namespace f4m_1418bb7c0

// @f4 0x1418bb810
namespace f4m_1418bb810 {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

// The allocator of Havok's containers: the heap allocator.
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// The key operations of hkMapBase.
template <class KEY>
struct hkMapOperations {};

// An open-addressing hash map of 64-bit keys and values.
template <class KEY, class VAL, class OPS = hkMapOperations<KEY> >
class hkMapBase {
public:
    unsigned int insert(hkMemoryAllocator& alloc, KEY key, VAL val);
};

// A map of pointer-sized keys and values on top of hkMapBase.
template <class KEY, class VAL, class ALLOCATOR>
class hkPointerMap {
public:
    void insert(KEY key, VAL val)
    {
        m_map.insert(ALLOCATOR::get(), (unsigned __int64)key, (unsigned __int64)val);
    }

    hkMapBase<unsigned __int64, unsigned __int64> m_map;
};

// The base of Havok's reference-counted objects.
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

// A growable array of T allocated through ALLOCATOR.
template <class T, class ALLOCATOR>
struct hkArray {
    T& operator[](int i) { return m_data[i]; }
    int getSize() const { return m_size; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// The bindings of a node's members to behavior variables.
class hkbVariableBindingSet : public hkReferencedObject {
public:
    struct Binding {
        enum BindingType { BINDING_TYPE_VARIABLE = 0, BINDING_TYPE_CHARACTER_PROPERTY = 1 };

        const char* m_memberPath;
        const void* m_memberClass;
        int m_offsetInObjectPlusOne;
        int m_arrayIndexPlusOne;
        int m_rootVariableIndex;
        int m_variableIndex;
        signed char m_bitIndex;
        signed char m_bindingType;
        unsigned char m_memberType;
        signed char m_variableType;
        signed char m_flags;
    };

    hkArray<Binding, hkContainerHeapAllocator> m_bindings;
};

// An object whose members can be bound to behavior variables.
class hkbBindable : public hkReferencedObject {
public:
    hkbVariableBindingSet* m_variableBindingSet;
};

// A visitor shown every bindable of a behavior graph.
class hkbBindableCollector {
public:
    virtual void collectBindable(hkbBindable* bindable) = 0;
};

class hkbNode {
public:
    // Collects the indices of the variables bound by the bindables it is shown.
    class BoundVariablesCollector : public hkbBindableCollector {
    public:
        virtual void collectBindable(hkbBindable* bindable);

        hkPointerMap<int, bool, hkContainerHeapAllocator>* m_variablesMap;
    };
};

// Adds the index of every variable that a bindable's variable bindings read to the map.
// src: PC_PDB_2019 0x1418bb810
void hkbNode::BoundVariablesCollector::collectBindable(hkbBindable* bindable)
{
    hkbVariableBindingSet* variableBindingSet = bindable->m_variableBindingSet;
    if (variableBindingSet) {
        const int numBindings = variableBindingSet->m_bindings.getSize();
        for (int i = 0; i < numBindings; i++) {
            hkbVariableBindingSet::Binding& binding = variableBindingSet->m_bindings[i];
            if (binding.m_bindingType == hkbVariableBindingSet::Binding::BINDING_TYPE_VARIABLE) {
                m_variablesMap->insert(binding.m_variableIndex, true);
            }
        }
    }
}
}   // namespace f4m_1418bb810

// @f4 0x1418bb890
namespace f4m_1418bb890 {
// src: PC_PDB_2019 0x1418bb890 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };
class hkbNodeInfo;

extern char DAT_142dc2158[];

void* FUN_1414b01b0(void* self, hkFinishLoadedObjectFlag);

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag);

    void* vtable00;
    uint8_t pad08[0x10];
    uint64_t unk18;   // 18
    uint32_t unk20;   // 20
    uint32_t unk24;   // 24
    uint8_t pad28[0x8];
    unsigned __int64 m_userData;   // 30
    uint8_t m_name[0x8];   // 38 hkStringPtr
    unsigned short m_id;   // 40
    uint8_t m_cloneState[0x1];   // 42 hkEnum<enum hkbNode::CloneState,signed char>
    uint8_t m_type[0x5];   // 43 hkEnum<enum hkbNodeType,unsigned char>
    hkbNodeInfo* m_nodeInfo;   // 48
};

hkbNode::hkbNode(hkFinishLoadedObjectFlag flag)
{
    unk24 = (uint32_t)0x80000000;
    unk18 = 0;
    unk20 = 0;
    ((void**)this)[0] = (void*)DAT_142dc2158;
    FUN_1414b01b0(&m_name, flag);
    if (flag.unk00) {
        *(uint8_t*)((uint8_t*)this + 0x43) = 0;
    }
}
}   // namespace f4m_1418bb890

// @f4 0x1418bb8e0
namespace f4m_1418bb8e0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418bb8e0(uint32_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1418bb8e0

// @f4 0x1418bb9a0
namespace f4m_1418bb9a0 {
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

void FUN_1418bb9a0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1418bb9a0

// @f4 0x1418bba00
namespace f4m_1418bba00 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dcf720[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1418bba00(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dcf720);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_1418bba00

// @f4 0x1418bba60
namespace f4m_1418bba60 {
extern void FUN_1418bbae0(uint64_t);

int64_t FUN_1418bba60(int64_t argument1)
{
  int64_t value1;

  *(uint64_t *)(argument1 + 0x88) = 0x3f800000;
  *(uint64_t *)(argument1 + 0x80) = 0;
  FUN_1418bbae0((uint64_t)(argument1 + 0x90));
  *(uint32_t *)(argument1 + 0xa4) = 0x3f800000;
  value1 = 0;
  do {
    *(uint32_t *)(argument1 + value1 * 8) = 0xffffffff;
    *(uint32_t *)(argument1 + 4 + value1 * 8) = 0;
    value1 = value1 + 1;
  } while (value1 < 0x10);
  return argument1;
}
}   // namespace f4m_1418bba60

// @f4 0x1418bbad0
namespace f4m_1418bbad0 {
// src: PC_PDB_2019 0x1418bbad0  hkbGeneratorSyncInfo::hkbGeneratorSyncInfo(hkFinishLoadedObjectFlag flag)
struct FUN_1418bbad0
{
    FUN_1418bbad0();
};

FUN_1418bbad0::FUN_1418bbad0()
{
}
}   // namespace f4m_1418bbad0

// @f4 0x1418bbae0
namespace f4m_1418bbae0 {
// src: PC_PDB_2019 0x1418bbae0

struct hkbGeneratorSyncInfo_SyncPoint
{
    int m_id;
    float m_time;
};

namespace hkbGeneratorSyncInfo
{
class ActiveInterval
{
public:
    ActiveInterval();

    hkbGeneratorSyncInfo_SyncPoint m_syncPoints[2];
    float m_fraction;
};
}

hkbGeneratorSyncInfo::ActiveInterval::ActiveInterval()
{
    m_fraction = -1.0f;
    m_syncPoints[0].m_id = -1;
    m_syncPoints[0].m_time = 0.0f;
    m_syncPoints[1].m_time = 0.0f;
    m_syncPoints[1].m_id = -1;
}
}   // namespace f4m_1418bbae0

// @f4 0x1418bbb10
namespace f4m_1418bbb10 {
class hkbBehaviorGraph
{
public:
    int getMirroredExternalEventId(int id) const;
};

class hkbCharacter
{
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;      // 0x80
};

class hkbContext
{
public:
    hkbCharacter* m_character;              // 0x00
    hkbBehaviorGraph* m_rootBehavior;       // 0x08
};

class hkbGeneratorSyncInfo
{
public:
    void mirrorSyncInfo(const hkbContext& context);

    struct SyncPoint
    {
        int m_id;
        float m_time;
    };

    SyncPoint m_syncPoints[16];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_numSyncPoints;
    bool m_isCyclic;
    bool m_isMirrored;
    bool m_isAdditive;
};

// src: PC_PDB_2019 0x1418bbb10
void hkbGeneratorSyncInfo::mirrorSyncInfo(const hkbContext& context)
{
    const hkbBehaviorGraph* behavior = context.m_rootBehavior;
    if (!behavior)
        behavior = context.m_character->m_behaviorGraph;
    for (int i = 0; i < m_numSyncPoints; i++)
        m_syncPoints[i].m_id = behavior->getMirroredExternalEventId(m_syncPoints[i].m_id);
    m_isMirrored = true;
}
}   // namespace f4m_1418bbb10

// @f4 0x1418bbbb0
namespace f4m_1418bbbb0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkbGeneratorSyncInfo;

struct hkbGeneratorSyncInfo
{
    bool computeActiveIntervalFromCommonPoints(void* syncPointIds, int numSyncPointIds);
    uint8_t pad0[0x84];
    float m84; // +0x84
    uint8_t pad88[0x8];
    unsigned char m90; // +0x90
    uint8_t pad91[0x3];
    float m94; // +0x94
    unsigned char m98; // +0x98
    uint8_t pad99[0x3];
    float m9c; // +0x9c
    float ma0; // +0xa0
};

float FUN_1418bc230(hkbGeneratorSyncInfo*, float, float, float);
void FUN_1418bc250(hkbGeneratorSyncInfo*, float, void*, int, void*);
void FUN_1418bc3a0(hkbGeneratorSyncInfo*, float, void*, int, void*);

// src: PC_PDB_2019 0x1418bbbb0
bool hkbGeneratorSyncInfo::computeActiveIntervalFromCommonPoints(void* syncPointIds, int numSyncPointIds)
{
    FUN_1418bc3a0(this, this->m84, syncPointIds, numSyncPointIds, &this->m90);
    FUN_1418bc250(this, this->m94, syncPointIds, numSyncPointIds, &this->m98);
    this->ma0 = FUN_1418bc230(this, this->m84, this->m9c, this->m94);
    return true;
}
}   // namespace f4m_1418bbbb0

// @f4 0x1418bbc50
namespace f4m_1418bbc50 {
class hkbGeneratorSyncInfo
{
public:
    bool computeActiveIntervalFromOther(const hkbGeneratorSyncInfo& other, bool syncLocalTime);
    void computeLocalTimeFromOther(const hkbGeneratorSyncInfo& other);

protected:
    struct SyncPoint
    {
        int m_id;
        float m_time;
    };

    struct ActiveInterval
    {
        SyncPoint m_start;
        SyncPoint m_end;
        float m_fraction;
    };

    void findNextSyncPoint(float time, const int* ids, int numIds, SyncPoint& point) const;
    void findPreviousSyncPoint(float time, const int* ids, int numIds, SyncPoint& point) const;
    float computeActiveIntervalFraction(float time, float end, float start) const;

    enum { CLIP_BOUNDARY = -2 };
    SyncPoint m_syncPoints[16];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    signed char m_numSyncPoints;
    hkBool m_isCyclic;
    ActiveInterval m_activeInterval;
};

// src: PC_PDB_2019 0x1418bbc50
bool hkbGeneratorSyncInfo::computeActiveIntervalFromOther(const hkbGeneratorSyncInfo& other, bool syncLocalTime)
{
    if (other.m_activeInterval.m_end.m_id == CLIP_BOUNDARY) {
        m_activeInterval.m_end.m_id = CLIP_BOUNDARY;
        m_activeInterval.m_end.m_time = m_duration;
    } else {
        findNextSyncPoint(syncLocalTime ? 0.0f : m_localTime, &other.m_activeInterval.m_end.m_id, 1,
                          m_activeInterval.m_end);
    }

    if (other.m_activeInterval.m_start.m_id == CLIP_BOUNDARY) {
        m_activeInterval.m_start.m_time = 0.0f;
        m_activeInterval.m_start.m_id = CLIP_BOUNDARY;
    } else {
        findPreviousSyncPoint(syncLocalTime ? m_activeInterval.m_end.m_time : m_localTime,
                              &other.m_activeInterval.m_start.m_id, 1, m_activeInterval.m_start);
    }

    if (!(m_localTime >= m_activeInterval.m_start.m_time) && !syncLocalTime) {
        findNextSyncPoint(m_localTime, &other.m_activeInterval.m_start.m_id, 1, m_activeInterval.m_start);
        findNextSyncPoint(m_activeInterval.m_start.m_time, &other.m_activeInterval.m_end.m_id, 1,
                          m_activeInterval.m_end);
    } else if (syncLocalTime) {
        computeLocalTimeFromOther(other);
    }

    m_activeInterval.m_fraction = computeActiveIntervalFraction(m_localTime, m_activeInterval.m_end.m_time,
                                                               m_activeInterval.m_start.m_time);

    // Two non-cyclic clips can synchronize at the clip boundary.
    bool valid = true;
    if (!m_isCyclic && !other.m_isCyclic) {
        valid = true;
    } else if (!m_isCyclic && m_activeInterval.m_end.m_id == CLIP_BOUNDARY) {
        valid = false;
    }
    return valid;
}
}   // namespace f4m_1418bbc50
