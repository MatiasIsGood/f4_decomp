// src/f4staging/f4blk_141990000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1419930e0
namespace f4m_1419930e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_1416dc990(void*, void*, int);

void FUN_1419930e0(Object* apArg1, void* apArg2)
{
    FUN_1416dc990(&apArg1->m58, apArg2, 0);
}
}   // namespace f4m_1419930e0

// @f4 0x141993210
namespace f4m_141993210 {
extern void FUN_1418b28e0(uint64_t);

void FUN_141993210(uint64_t argument1,int64_t argument2)
{
  if ((argument2 == 0) || (*(char *)(argument2 + 0x1ab) == '\0')) {
    return;
  }
  FUN_1418b28e0((uint64_t)(argument2));
  return;
}
}   // namespace f4m_141993210

// @f4 0x141993230
namespace f4m_141993230 {
int FUN_141993230(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141993230

// @f4 0x141993240
namespace f4m_141993240 {
// src: PC_PDB_2019 0x141993240  static unsigned __int64 hkPointerMap<hkbAnimationBindingSet const*,hkbProjectAssetManager::AnimationBindingSetInfo*,hkContainerHeapAllocator>::StoreCast<hkbProjectAssetManager::AnimationBindingSetInfo*>(hkbProjectAssetManager::AnimationBindingSetInfo* t)
struct FUN_141993240
{
    FUN_141993240();
};

FUN_141993240::FUN_141993240()
{
}
}   // namespace f4m_141993240

// @f4 0x141993250
namespace f4m_141993250 {
// src: PC_PDB_2019 0x141993250  static hkbAnimationBindingSet const* hkPointerMap<hkbAnimationBindingSet const*,hkbProjectAssetManager::AnimationBindingSetInfo*,hkContainerHeapAllocator>::LoadCast<hkbAnimationBindingSet const*>(unsigned __int64 s)
struct FUN_141993250
{
    FUN_141993250();
};

FUN_141993250::FUN_141993250()
{
}
}   // namespace f4m_141993250

// @f4 0x141993260
namespace f4m_141993260 {
// src: PC_PDB_2019 0x141993260  hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>::hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>()
struct FUN_141993260
{
    FUN_141993260();
};

FUN_141993260::FUN_141993260()
{
}
}   // namespace f4m_141993260

// @f4 0x141993270
namespace f4m_141993270 {
// src: PC_PDB_2019 0x141993270  static unsigned __int64 hkPointerMap<hkbAnimationBindingSet const*,hkbProjectAssetManager::AnimationBindingSetInfo*,hkContainerHeapAllocator>::StoreCast<hkbAnimationBindingSet const*>(hkbAnimationBindingSet const* t)
struct FUN_141993270
{
    FUN_141993270();
};

FUN_141993270::FUN_141993270()
{
}
}   // namespace f4m_141993270

// @f4 0x141993280
namespace f4m_141993280 {
// src: PC_PDB_2019 0x141993280  hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>::hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>()
struct FUN_141993280
{
    FUN_141993280();
};

FUN_141993280::FUN_141993280()
{
}
}   // namespace f4m_141993280

// @f4 0x141993290
namespace f4m_141993290 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_141993290(Object* apArg1)
{
    apArg1->mc = 0xffffffff;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141993290

// @f4 0x1419932b0
namespace f4m_1419932b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1419932b0(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1419932b0

// @f4 0x1419932c0
namespace f4m_1419932c0 {
// A reference-counted object: the reference count in the low 16 bits, the memory size and flags in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		long oldValue;
		long newValue;
		do {
			oldValue = m_memSizeAndRefCount;
			newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
		} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

class hkbCharacterSetup : public hkReferencedObject
{
};

// A smart pointer holding one reference to a Havok object.
template <class T>
class hkRefPtr
{
public:
	hkRefPtr(T* e);

	T* m_pntr;  // 00
};

template <class T>
hkRefPtr<T>::hkRefPtr(T* e)
{
	if (e && e->getMemorySizeAndFlags() != 0) {
		e->addReference();
		m_pntr = e;
	} else {
		m_pntr = e;
	}
}

// src: PC_PDB_2019 0x1419932c0
template hkRefPtr<hkbCharacterSetup>::hkRefPtr(hkbCharacterSetup* e);
}   // namespace f4m_1419932c0

// @f4 0x141993310
namespace f4m_141993310 {
// A reference-counted object: the reference count in the low 16 bits, the memory size and flags in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		long oldValue;
		long newValue;
		do {
			oldValue = m_memSizeAndRefCount;
			newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
		} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

class hkbRagdollInterface : public hkReferencedObject
{
};

// A smart pointer holding one reference to a Havok object.
template <class T>
class hkRefPtr
{
public:
	hkRefPtr(T* e);

	T* m_pntr;  // 00
};

template <class T>
hkRefPtr<T>::hkRefPtr(T* e)
{
	if (e && e->getMemorySizeAndFlags() != 0) {
		e->addReference();
		m_pntr = e;
	} else {
		m_pntr = e;
	}
}

// src: PC_PDB_2019 0x141993310
template hkRefPtr<hkbRagdollInterface>::hkRefPtr(hkbRagdollInterface* e);
}   // namespace f4m_141993310

// @f4 0x141993360
namespace f4m_141993360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_141993360(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_141993360

// @f4 0x141993370
namespace f4m_141993370 {
// src: PC_PDB_2019 0x141993370

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectAssetManager
{
public:
    struct ProjectDependencies
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStorageStringMap();
};

template<class T, class Alloc>
hkStorageStringMap<T, Alloc>::hkStorageStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>;
}   // namespace f4m_141993370

// @f4 0x141993390
namespace f4m_141993390 {
class hkStringMapOperations
{
};

void FUN_1417c88c0(void* pThis, hkStringMapOperations operations);

void* FUN_141993390(void* pThis)
{
    FUN_1417c88c0(pThis, hkStringMapOperations());
    return pThis;
}
}   // namespace f4m_141993390

// @f4 0x1419933b0
namespace f4m_1419933b0 {
// src: PC_PDB_2019 0x1419933b0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectData
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStorageStringMap();
};

template<class T, class Alloc>
hkStorageStringMap<T, Alloc>::hkStorageStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStorageStringMap<hkbProjectData *, hkContainerHeapAllocator>;
}   // namespace f4m_1419933b0

// @f4 0x1419933d0
namespace f4m_1419933d0 {
// src: REASONED - the pack's template-constructor name is already bound to a sibling instantiation
// (Q6), so this default constructor is submitted under a stand-in class name. Semantically it is
// hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator>::hkStorageStringMap().

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectData
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

class hkStorageStringMapProjectData : public hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
{
public:
    hkStorageStringMapProjectData();
};

hkStorageStringMapProjectData::hkStorageStringMapProjectData()
    : hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>(hkStringMapOperations())
{
}
}   // namespace f4m_1419933d0

// @f4 0x1419933f0
namespace f4m_1419933f0 {
// src: PC_PDB_2019 0x1419933f0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectAssetManager
{
public:
    struct ProjectDependencies
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>;
}   // namespace f4m_1419933f0

// @f4 0x141993410
namespace f4m_141993410 {
// src: PC_PDB_2019 0x141993410

struct hkStringMapOperations {
};

struct hkContainerHeapAllocator {
};

extern "C" void FUN_1417c88c0(void* p, hkStringMapOperations ops);

void* FUN_141993410(void* p) {
    FUN_1417c88c0(p, hkStringMapOperations());
    return p;
}
}   // namespace f4m_141993410

// @f4 0x141993430
namespace f4m_141993430 {
// src: PC_PDB_2019 0x141993430

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectData
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkbProjectData *, hkContainerHeapAllocator>;
}   // namespace f4m_141993430

// @f4 0x141993450
namespace f4m_141993450 {
class hkStringMapOperations
{
};

void FUN_1417c88c0(void* pThis, hkStringMapOperations operations);

void* FUN_141993450(void* pThis)
{
    FUN_1417c88c0(pThis, hkStringMapOperations());
    return pThis;
}
}   // namespace f4m_141993450

// @f4 0x1419934b0
namespace f4m_1419934b0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1419934b0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1419934b0

// @f4 0x1419934e0
namespace f4m_1419934e0 {
struct hkReferencedObject {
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
};

struct hkRefPtr_1419934e0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419934e0();
};

hkRefPtr_1419934e0::~hkRefPtr_1419934e0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1419934e0

// @f4 0x141993540
namespace f4m_141993540 {
struct hkReferencedObject {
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
};

struct hkRefPtr_141993540 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141993540();
};

hkRefPtr_141993540::~hkRefPtr_141993540() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141993540

// @f4 0x1419935a0
namespace f4m_1419935a0 {
void FUN_1417c8910(void*);
void FUN_141993d70(void*);

void FUN_1419935a0(void* apArg1)
{
    FUN_141993d70(apArg1);
    FUN_1417c8910(apArg1);
}
}   // namespace f4m_1419935a0

// @f4 0x1419935c0
namespace f4m_1419935c0 {
void FUN_1417c8910(void*);
void FUN_141993e00(void*);

void FUN_1419935c0(void* apArg1)
{
    FUN_141993e00(apArg1);
    FUN_1417c8910(apArg1);
}
}   // namespace f4m_1419935c0

// @f4 0x1419935e0
namespace f4m_1419935e0 {
void FUN_1417c8910(void*);
void FUN_141993e90(void*);

void FUN_1419935e0(void* apArg1)
{
    FUN_141993e90(apArg1);
    FUN_1417c8910(apArg1);
}
}   // namespace f4m_1419935e0

// @f4 0x141993600
namespace f4m_141993600 {
void FUN_1417c8910(void*);
void FUN_141993f20(void*);

void FUN_141993600(void* apArg1)
{
    FUN_141993f20(apArg1);
    FUN_1417c8910(apArg1);
}
}   // namespace f4m_141993600

// @f4 0x141993660
namespace f4m_141993660 {
// src: PC_PDB_2019 0x140060630 (twin 0x141993660)

struct hkMemoryAllocator_141993660 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141993660 {
    uint64_t f;
};

template <typename T>
struct hkArray_141993660 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141993660*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141993660<Elem_141993660>;
}   // namespace f4m_141993660

// @f4 0x141993770
namespace f4m_141993770 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator DAT_14382a4d0;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return DAT_14382a4d0; }

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkbProjectAssetManager
{
    struct ProjectDependencies
    {
        ~ProjectDependencies();

        hkStringPtr* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
};

// src: PC_PDB_2019 0x141993770
hkbProjectAssetManager::ProjectDependencies::~ProjectDependencies()
{
    hkStringPtr* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkStringPtr();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(hkStringPtr));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141993770

// @f4 0x1419937f0
namespace f4m_1419937f0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1419937f0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace f4m_1419937f0

// @f4 0x141993820
namespace f4m_141993820 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141993820(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace f4m_141993820

// @f4 0x141993850
namespace f4m_141993850 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* FUN_141993850()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141993850

// @f4 0x141993880
namespace f4m_141993880 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141993880(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141993880

// @f4 0x1419938b0
namespace f4m_1419938b0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1419938b0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419938b0

// @f4 0x1419938e0
namespace f4m_1419938e0 {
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

void FUN_1419938e0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419938e0

// @f4 0x141993920
namespace f4m_141993920 {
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

void FUN_141993920(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141993920

// @f4 0x141993960
namespace f4m_141993960 {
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

void FUN_141993960(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141993960

// @f4 0x1419939a0
namespace f4m_1419939a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419939a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419939a0

// @f4 0x141993a00
namespace f4m_141993a00 {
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

class Obj_141993a00 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141993a00
template <>
void hkRefPtr<Obj_141993a00>::operator=(Obj_141993a00* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141993a00

// @f4 0x141993a90
namespace f4m_141993a90 {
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

class Obj_141993a90 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141993a90
template <>
void hkRefPtr<Obj_141993a90>::operator=(Obj_141993a90* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141993a90

// @f4 0x141993b70
namespace f4m_141993b70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141993b70(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141993b70

// @f4 0x141993bf0
namespace f4m_141993bf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419936c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141993bf0(void* self, uint32_t flags) {
    FUN_1419936c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141993bf0

// @f4 0x141993c40
namespace f4m_141993c40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141993770(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141993c40(void* self, uint32_t flags) {
    FUN_141993770(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141993c40

// @f4 0x141993c90
namespace f4m_141993c90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14198e6e0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141993c90(hkObj* self, uint32_t flags) {
    FUN_14198e6e0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141993c90

// @f4 0x141993d70
namespace f4m_141993d70 {
// src: PC_PDB_2019 0x1417f0620
// hkStorageStringMap<int,hkContainerHeapAllocator>::clear
// Original source: Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp

class Dummy;
namespace hkbProjectAssetManager { class CharacterInfo; }

struct hkStringMapOperations
{
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
	Dummy* getIterator() const;
	hkBool isValid(Dummy* apDummy) const;
	hk_size_t getKey(Dummy* apDummy) const;
	Dummy* getNext(Dummy* apDummy) const;
	void clear();
};

template <class KEY, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};

template <class KEY, class ALLOC>
class hkStorageStringMap : public hkStringMap<KEY, ALLOC>
{
public:
	void clear();
};

namespace hkString
{
	void strFree(char* apString, hkMemoryAllocator& arAllocator);
}

template <>
void hkStorageStringMap<hkbProjectAssetManager::CharacterInfo*,hkContainerHeapAllocator>::clear()
{
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& rThis = *this;
	Dummy* pKey = rThis.getIterator();

	for (;;)
	{
		hkBool bValid = rThis.isValid(pKey);
		if (!static_cast<bool>(bValid))
			break;

		hkString::strFree(reinterpret_cast<char*>(rThis.getKey(pKey)), hkContainerHeapAllocator::s_alloc);
		pKey = rThis.getNext(pKey);
	}

	rThis.clear();
}
}   // namespace f4m_141993d70

// @f4 0x141993e00
namespace f4m_141993e00 {
// src: PC_PDB_2019 0x141993e00

class hkBool {
public:
    bool m_value;
    hkBool(bool value) : m_value(value) {}
};

class Dummy {};
class hkMemoryAllocator {};
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename OPS, typename ALLOC>
struct hkCachedHashMap {
    Dummy* getIterator() const;
    hkBool isValid(Dummy* it) const;
    unsigned __int64 getKey(Dummy* it) const;
    Dummy* getNext(Dummy* it) const;
    void clear();
};

namespace hkString {
    void strFree(char* str, hkMemoryAllocator& alloc);
}

extern hkMemoryAllocator DAT_14382a4d0;

extern "C" void FUN_141993e00(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map)
{
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* const table = map;
    Dummy* it = table->getIterator();
    while (true) {
        hkBool valid = table->isValid(it);
        if (!valid.m_value)
            break;
        hkString::strFree((char*)table->getKey(it), DAT_14382a4d0);
        it = table->getNext(it);
    }
    table->clear();
}
}   // namespace f4m_141993e00

// @f4 0x141993e90
namespace f4m_141993e90 {
// src: PC_PDB_2019 0x1417f0620
// hkStorageStringMap<int,hkContainerHeapAllocator>::clear
// Original source: Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp

class Dummy;
class hkbBehaviorGraph;

struct hkStringMapOperations
{
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
	Dummy* getIterator() const;
	hkBool isValid(Dummy* apDummy) const;
	hk_size_t getKey(Dummy* apDummy) const;
	Dummy* getNext(Dummy* apDummy) const;
	void clear();
};

template <class KEY, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};

template <class KEY, class ALLOC>
class hkStorageStringMap : public hkStringMap<KEY, ALLOC>
{
public:
	void clear();
};

namespace hkString
{
	void strFree(char* apString, hkMemoryAllocator& arAllocator);
}

template <>
void hkStorageStringMap<hkbBehaviorGraph*,hkContainerHeapAllocator>::clear()
{
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& rThis = *this;
	Dummy* pKey = rThis.getIterator();

	for (;;)
	{
		hkBool bValid = rThis.isValid(pKey);
		if (!static_cast<bool>(bValid))
			break;

		hkString::strFree(reinterpret_cast<char*>(rThis.getKey(pKey)), hkContainerHeapAllocator::s_alloc);
		pKey = rThis.getNext(pKey);
	}

	rThis.clear();
}
}   // namespace f4m_141993e90

// @f4 0x141993f20
namespace f4m_141993f20 {
struct hkbProjectData;
struct hkContainerHeapAllocator;
struct hkMemoryAllocator;
struct Dummy;

extern hkMemoryAllocator DAT_14382a4d0;

struct hkBool
{
    uint8_t value;
};

struct hkCachedHashMapBase
{
};

struct hkStorageStringMapBase
{
    uint8_t pad0[0x10];
};

void FUN_141654f60(char* str, hkMemoryAllocator& allocator);
void FUN_1417c8a70(hkCachedHashMapBase* map);
Dummy* FUN_1417c8d30(const hkCachedHashMapBase* map);
char* FUN_1417c8d60(const hkCachedHashMapBase* map, Dummy* iter);
Dummy* FUN_1417c8d70(const hkCachedHashMapBase* map, Dummy* iter);
hkBool FUN_1417c90b0(const hkCachedHashMapBase* map, hkBool* result, Dummy* iter);

template <typename T, typename Allocator>
struct hkStorageStringMap : hkStorageStringMapBase
{
    void clear();
};

// src: PC_PDB_2019 0x141993f20
void hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator>::clear()
{
    hkCachedHashMapBase* map = (hkCachedHashMapBase*)this;
    Dummy* iter = FUN_1417c8d30(map);
    {
        hkBool valid;
        FUN_1417c90b0(map, &valid, iter);
        while (valid.value != 0)
        {
            char* key = FUN_1417c8d60(map, iter);
            FUN_141654f60(key, DAT_14382a4d0);
            iter = FUN_1417c8d70(map, iter);
            FUN_1417c90b0(map, &valid, iter);
        }
    }
    FUN_1417c8a70(map);
}
}   // namespace f4m_141993f20
