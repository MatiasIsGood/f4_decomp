// src/f4staging/f4blk_141990000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141994220
namespace f4m_141994220 {
extern uint32_t DAT_14382a4d0;

// src: PC_PDB_2019 0x1417c8ad0
class Dummy;

// src: PC_PDB_2019 0x141654ea0
class hkMemoryAllocator;

// src: PC_PDB_2019 hkBool
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkStringMapOperations {
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkContainerHeapAllocator;

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    struct Elem;

    // src: PC_PDB_2019 0x1417c8ee0
    void insert(unsigned __int64 key, unsigned __int64 val);
    // src: PC_PDB_2019 0x1417c8ad0
    Dummy* findKey(unsigned __int64 key) const;
    // src: PC_PDB_2019 0x1417c8d60
    unsigned __int64 getKey(Dummy* it) const;
    // src: PC_PDB_2019 0x1417c90b0
    hkBool isValid(Dummy* it) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> StringHashMap_141994220;

// src: PC_PDB_2019 0x141654ea0
namespace hkString {
char* strDup(const char* src, hkMemoryAllocator& alloc);
}

void FUN_1417c93d0(StringHashMap_141994220* map, Dummy* it, unsigned __int64 val);

struct Type_141994220;

// A string-keyed map: thin typed wrappers over the shared hash map.
struct StringMap_141994220 {
    Dummy* findKey(const char* key) const { return map.findKey((unsigned __int64)key); }
    hkBool isValid(Dummy* it) const { return map.isValid(it); }
    const char* getKey(Dummy* it) const { return (const char*)map.getKey(it); }
    void setValue(Dummy* it, Type_141994220* val) { FUN_1417c93d0(&map, it, (unsigned __int64)val); }
    void insert(const char* key, Type_141994220* val) { map.insert((unsigned __int64)key, (unsigned __int64)val); }

    StringHashMap_141994220 map;
};

// A string map that owns copies of its keys.
struct StorageStringMap_141994220 : StringMap_141994220 {
};

// Sets the value stored under key, copying the key when it is new, and returns the stored key.
const char* FUN_141994220(StorageStringMap_141994220* self, const char* key, Type_141994220* val)
{
    Dummy* it = self->findKey(key);
    if (!self->isValid(it))
    {
        key = hkString::strDup(key, *(hkMemoryAllocator*)reinterpret_cast<char*>(&DAT_14382a4d0));
        self->insert(key, val);
    }
    else
    {
        key = self->getKey(it);
        self->setValue(it, val);
    }
    return key;
}
}   // namespace f4m_141994220

// @f4 0x1419942c0
namespace f4m_1419942c0 {
struct hkContainerHeapAllocator;
struct hkStringMapOperations;
struct hkBool { uint8_t value; };
struct Dummy;

struct hkbProjectAssetManager_9942c0
{
    struct ProjectDependencies;
};

struct hkbProjectAssetManager_9942c0::ProjectDependencies
{
    uint8_t pad0[0x10];
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
    Dummy* FUN_1417c8ad0(const char* key) const;
    hkBool FUN_1417c90b0(Dummy* entry) const;
    const char* FUN_1417c8d60(Dummy* entry) const;
    void FUN_1417c8ee0(uint64_t hash, hkbProjectAssetManager_9942c0::ProjectDependencies* value);
};

char* FUN_141654ea0(const char* str, hkContainerHeapAllocator& allocator);

void FUN_1417c93d0(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map,
    Dummy* entry, hkbProjectAssetManager_9942c0::ProjectDependencies* value);

template <typename T, typename A>
struct hkStorageStringMap
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator m_map;

    const char* insert(const char* key, hkbProjectAssetManager_9942c0::ProjectDependencies* val);
};

// src: PC_PDB_2019 0x1419942c0
template <typename T, typename A>
const char* hkStorageStringMap<T, A>::insert(const char* key, hkbProjectAssetManager_9942c0::ProjectDependencies* val)
{
    Dummy* entry = m_map.FUN_1417c8ad0(key);
    hkBool valid = m_map.FUN_1417c90b0(entry);
    const char* result;
    if (valid.value == 0)
    {
        result = FUN_141654ea0(key, DAT_14382a4d0);
        m_map.FUN_1417c8ee0((uint64_t)result, val);
    }
    else
    {
        result = m_map.FUN_1417c8d60(entry);
        FUN_1417c93d0(&m_map, entry, val);
    }
    return result;
}

template const char* hkStorageStringMap<hkbProjectAssetManager_9942c0::ProjectDependencies*, hkContainerHeapAllocator>::insert(const char*, hkbProjectAssetManager_9942c0::ProjectDependencies*);
}   // namespace f4m_1419942c0

// @f4 0x141994360
namespace f4m_141994360 {
typedef size_t hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

namespace hkString
{
    char* strDup(const char* src, hkMemoryAllocator& a);
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator DAT_14382a4d0;
};

struct hkStringMapOperations;

class Dummy;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
    // hkCachedHashMap::setValue (not named in the symbol map)
    void FUN_1417c93d0(Iterator it, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename V, typename Allocator>
class hkStorageStringMap
{
public:
    // Inserts or updates key; new keys are duplicated into the map. Returns the stored key.
    // src: PC_PDB_2019 0x141994360
    const char* insert(const char* key, V val)
    {
        typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator it = m_map.findKey(hkUlong(key));
        const hkBool valid = m_map.isValid(it);
        if (!valid)
        {
            char* k = hkString::strDup(key, hkContainerHeapAllocator::DAT_14382a4d0);
            m_map.insert(hkUlong(k), hkUlong(val));
            return k;
        }
        const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
        m_map.FUN_1417c93d0(it, hkUlong(val));
        return k;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorGraph;
class hkbProjectData;

template const char* hkStorageStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator>::insert(const char* key, hkbBehaviorGraph* val);
}   // namespace f4m_141994360

// @f4 0x141994400
namespace f4m_141994400 {
typedef size_t hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

namespace hkString
{
    char* strDup(const char* src, hkMemoryAllocator& a);
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator DAT_14382a4d0;
};

struct hkStringMapOperations;

class Dummy;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
    // hkCachedHashMap::setValue (not named in the symbol map)
    void FUN_1417c93d0(Iterator it, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename V, typename Allocator>
class hkStorageStringMap
{
public:
    // Inserts or updates key; new keys are duplicated into the map. Returns the stored key.
    // src: PC_PDB_2019 0x141994400
    const char* insert(const char* key, V val)
    {
        typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator it = m_map.findKey(hkUlong(key));
        const hkBool valid = m_map.isValid(it);
        if (!valid)
        {
            char* k = hkString::strDup(key, hkContainerHeapAllocator::DAT_14382a4d0);
            m_map.insert(hkUlong(k), hkUlong(val));
            return k;
        }
        const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
        m_map.FUN_1417c93d0(it, hkUlong(val));
        return k;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorGraph;
class hkbProjectData;

template const char* hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator>::insert(const char* key, hkbProjectData* val);
}   // namespace f4m_141994400

// @f4 0x1419944f0
namespace f4m_1419944f0 {
void FUN_1417c90b0(void*, void*);

void* FUN_1419944f0(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1419944f0

// @f4 0x141994510
namespace f4m_141994510 {
void FUN_1417c90b0(void*, void*);

void* FUN_141994510(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141994510

// @f4 0x141994530
namespace f4m_141994530 {
void FUN_1417c90b0(void*, void*);

void* FUN_141994530(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141994530

// @f4 0x141994550
namespace f4m_141994550 {
void FUN_1417c90b0(void*, void*);

void* FUN_141994550(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141994550

// @f4 0x141994570
namespace f4m_141994570 {
void FUN_1416dcbc0(void*, void*);

void* FUN_141994570(void* apArg1, void* apArg2)
{
    FUN_1416dcbc0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141994570

// @f4 0x141994590
namespace f4m_141994590 {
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

struct Obj_141994590 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141994590
template <>
void hkRefPtr<Obj_141994590>::setAndDontIncrementRefCount(Obj_141994590* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141994590

// @f4 0x141994600
namespace f4m_141994600 {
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

struct Obj_141994600 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141994600
template <>
void hkRefPtr<Obj_141994600>::setAndDontIncrementRefCount(Obj_141994600* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141994600

// @f4 0x141994670
namespace f4m_141994670 {
// src: PC_PDB_2019 0x141994670

class hkbScriptAssetLoader
{
public:
    virtual ~hkbScriptAssetLoader();
    virtual void addReference();
    virtual void removeReference();
    virtual void deleteThis();

    unsigned short m_referenceCount;    // 0x08: low half of the packed word
    unsigned short m_memSizeAndFlags;   // 0x0a: memory size and flags, beside the count
    char m_pad0[4];                     // 0x0c
    bool m_precompileScripts;           // 0x10
    char m_pad1[7];                     // 0x11
    void* m_scriptEntries;              // 0x18
};

template <typename T>
class hkRefPtr
{
public:
    void setAndDontIncrementRefCount(T* e);

private:
    T* m_pntr;
};

template <typename T>
void hkRefPtr<T>::setAndDontIncrementRefCount(T* e)
{
    T* owned = m_pntr;

    // Only heap objects (the ones that carry memory size and flags) give up a reference.
    if (owned != nullptr && owned != e && owned->m_memSizeAndFlags != 0)
    {
        unsigned int* packed = (unsigned int*)&owned->m_referenceCount;
        unsigned int old;
        unsigned int desired;
        do
        {
            old = *packed;
            desired = (old & 0xffff0000u) | ((old - 1) & 0xffffu);
        } while (_InterlockedCompareExchange((long*)packed, (long)desired, (long)old) != (long)old);

        if ((unsigned short)desired == 0)
            owned->deleteThis();
    }
    m_pntr = e;
}

template class hkRefPtr<hkbScriptAssetLoader>;
}   // namespace f4m_141994670

// @f4 0x141994760
namespace f4m_141994760 {
void FUN_141994760()
{
}
}   // namespace f4m_141994760

// @f4 0x141994770
namespace f4m_141994770 {
void FUN_141994770()
{
}
}   // namespace f4m_141994770

// @f4 0x141994780
namespace f4m_141994780 {
extern unsigned char DAT_145b083d0[];

void* FUN_141994780()
{
    return DAT_145b083d0;
}
}   // namespace f4m_141994780

// @f4 0x141994790
namespace f4m_141994790 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1416a5580(void*);

void FUN_141994790(Object* apArg1)
{
    FUN_1416a5580(&apArg1->m8);
    FUN_1416a5580(apArg1);
}
}   // namespace f4m_141994790

// @f4 0x1419947b0
namespace f4m_1419947b0 {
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

void FUN_1419947b0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1419947b0

// @f4 0x1419947f0
namespace f4m_1419947f0 {
extern uint32_t DAT_145b02960;

void FUN_1416a5580(void* object);

struct ThreadContext_1419947f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* allocator;
};

struct AllocatorDispatch_1419947f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void release(void* object, uint32_t flags);
};

void* FUN_1419947f0(void* object, uint32_t flags)
{
    FUN_1416a5580((char*)object + 8);
    FUN_1416a5580(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadContext_1419947f0* context = (ThreadContext_1419947f0*)tls;
        AllocatorDispatch_1419947f0* dispatch = (AllocatorDispatch_1419947f0*)context->allocator;
        void** vtable = *(void***)dispatch;
        ((void (*)(void*, void*, uint32_t))vtable[2])(dispatch, object, 0x10);
    }

    return object;
}
}   // namespace f4m_1419947f0

// @f4 0x141994850
namespace f4m_141994850 {
void FUN_141994850()
{
}
}   // namespace f4m_141994850

// @f4 0x141994860
namespace f4m_141994860 {
// src: PC_PDB_2019 0x141994860

// The container's scalar deleting destructor releases a reflection-loaded object.
extern "C" void FUN_141994b40(void* p, int flags);

void cleanupLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations(void* p)
{
    FUN_141994b40(p, 0);
}
}   // namespace f4m_141994860

// @f4 0x141994870
namespace f4m_141994870 {
void FUN_141994870()
{
}
}   // namespace f4m_141994870

// @f4 0x141994880
namespace f4m_141994880 {
class Allocator_141994880 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

struct ValueBuffer_141994880 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141994880(ValueBuffer_141994880* buffer)
{
    uint32_t* slot = &buffer->unk08;
    *slot = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 64;
        Allocator_141994880* allocator = reinterpret_cast<Allocator_141994880*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141994880

// @f4 0x1419948f0
namespace f4m_1419948f0 {
void FUN_1419948f0()
{
}
}   // namespace f4m_1419948f0

// @f4 0x141994900
namespace f4m_141994900 {
extern void* FUN_141994a30(void* object, unsigned int flags);
// src: PC_PDB_2019 0x141994900
void cleanupLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstance(void* object) { FUN_141994a30(object, 0); }
}   // namespace f4m_141994900

// @f4 0x141994910
namespace f4m_141994910 {
// src: PC_PDB_2019 0x141994910  hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>(hkFinishLoadedObjectFlag f)
struct FUN_141994910
{
    FUN_141994910();
};

FUN_141994910::FUN_141994910()
{
}
}   // namespace f4m_141994910

// @f4 0x141994920
namespace f4m_141994920 {
// src: PC_PDB_2019 0x141994920  hkArrayBase<hkFreeListArrayElement<hknpMaterial> >::hkArrayBase<hkFreeListArrayElement<hknpMaterial> >(hkFinishLoadedObjectFlag f)
struct FUN_141994920
{
    FUN_141994920();
};

FUN_141994920::FUN_141994920()
{
}
}   // namespace f4m_141994920

// @f4 0x141994930
namespace f4m_141994930 {
// src: PC_PDB_2019 0x141994930  
struct FUN_141994930
{
    FUN_141994930();
};

FUN_141994930::FUN_141994930()
{
}
}   // namespace f4m_141994930

// @f4 0x141994940
namespace f4m_141994940 {
// src: PC_PDB_2019 0x141994940  static void* hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::operator new(unsigned __int64, void* p)
void* FUN_141994940(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141994940

// @f4 0x141994950
namespace f4m_141994950 {
// src: PC_PDB_2019 0x141994950  static void* hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::operator new(unsigned __int64, void* p)
void* FUN_141994950(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141994950

// @f4 0x141994960
namespace f4m_141994960 {
// src: PC_PDB_2019 0x141994960  static void* hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::operator new(unsigned __int64, void* p)
void* FUN_141994960(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141994960

// @f4 0x141994970
namespace f4m_141994970 {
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

void FUN_141994970(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141994970

// @f4 0x1419949b0
namespace f4m_1419949b0 {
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

void FUN_1419949b0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419949b0

// @f4 0x1419949f0
namespace f4m_1419949f0 {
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

void FUN_1419949f0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419949f0

// @f4 0x141994a30
namespace f4m_141994a30 {
extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;
}

struct HkAlloc {
    void** vtbl;
    void BlockFree(void* p, int32_t sz) {
        typedef void (*Fn)(HkAlloc*, void*, int32_t);
        ((Fn)vtbl[2])(this, p, sz);
    }
    void BufFree(void* p, int32_t sz) {
        typedef void (*Fn)(HkAlloc*, void*, int32_t);
        ((Fn)vtbl[4])(this, p, sz);
    }
};
extern "C" HkAlloc DAT_14382a4d0;

struct HkThreadMem {
    uint8_t pad0[0x58];
    HkAlloc* heapAlloc;
};

struct HkRefObj {
    void** vtbl;
    union {
        long raw;
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        } s;
    } ref;
    void DeleteThis() {
        typedef void (*Fn)(HkRefObj*);
        ((Fn)vtbl[3])(this);
    }
    void RemoveReference() {
        if (ref.s.refCount != 0) {
            long cur, next;
            do {
                cur = ref.raw;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&ref.raw, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct ArrayElem {
    uint8_t pad0[0x50];
    HkRefObj* obj;
    uint8_t pad58[8];
    uint8_t flag60;
    uint8_t pad61[0x1f];
};

struct ArrayOwner {
    ArrayElem* data;
    int32_t size;
    int32_t capAndFlags;
};

extern "C" ArrayOwner* FUN_141994a30(ArrayOwner* self, uint32_t flags) {
    for (int32_t i = 0; i < self->size; ++i) {
        ArrayElem* e = &self->data[i];
        if (!e->flag60) {
            if (e->obj) {
                e->obj->RemoveReference();
            }
            e->obj = 0;
        }
    }
    int32_t& sizeRef = self->size;
    sizeRef = 0;
    if ((self->capAndFlags & 0x80000000) == 0) {
        DAT_14382a4d0.BufFree(self->data, (self->capAndFlags & 0x3fffffff) * sizeof(ArrayElem));
    }
    self->data = 0;
    self->capAndFlags = 0x80000000;
    if (flags & 1) {
        HkThreadMem* tm = (HkThreadMem*)TlsGetValue(DAT_145b02960);
        tm->heapAlloc->BlockFree(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141994a30

// @f4 0x141994c10
namespace f4m_141994c10 {
struct hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hkFreeListArrayElement_hknpMotionProperties;
struct Allocator_141994c10;
struct ThreadContext_141994c10;
struct Deleter_141994c10;

struct hkArray_hkFreeListArrayElement_hknpMotionProperties
{
    hkFreeListArrayElement_hknpMotionProperties* m0;
    int m8;
    int mc;
};

struct hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8
{
    hkArray_hkFreeListArrayElement_hknpMotionProperties m_elements;
    int m_firstFree;
    int pad14;
};

struct Allocator_141994c10
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct ThreadContext_141994c10
{
    uint8_t pad0[0x58];
    Deleter_141994c10* m58;
};

struct Deleter_141994c10
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
extern "C" ThreadContext_141994c10* (__stdcall *DAT_142c175d0)(int);

// src: PC_PDB_2019 0x141994c10
void* hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8_ScalarDeletingDestructor(hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8* self, unsigned int flags)
{
    int& count = self->m_elements.m8;
    count = 0;
    int capacity = self->m_elements.mc;
    if (capacity >= 0)
    {
        ((Allocator_141994c10*)DAT_14382a4d0)->vf4(self->m_elements.m0, (capacity & 0x3fffffff) * 0x40);
    }
    self->m_elements.m0 = nullptr;
    self->m_elements.mc = 0x80000000;
    if ((flags & 1) != 0)
    {
        ThreadContext_141994c10* context = DAT_142c175d0(DAT_145b02960);
        context->m58->vf2(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141994c10

// @f4 0x141994d70
namespace f4m_141994d70 {
void FUN_141994d70()
{
}
}   // namespace f4m_141994d70

// @f4 0x141994d80
namespace f4m_141994d80 {
void FUN_141994d80()
{
}
}   // namespace f4m_141994d80

// @f4 0x141994d90
namespace f4m_141994d90 {
void FUN_141994d90()
{
}
}   // namespace f4m_141994d90

// @f4 0x141994da0
namespace f4m_141994da0 {
void FUN_141994da0()
{
}
}   // namespace f4m_141994da0

// @f4 0x141994db0
namespace f4m_141994db0 {
// Nothing to unload for a modeller node type attribute.
// src: PC_PDB_2019 0x141994db0
void cleanupLoadedObjecthkModelerNodeTypeAttribute()
{
}
}   // namespace f4m_141994db0

// @f4 0x141994dc0
namespace f4m_141994dc0 {
// Nothing to unload for a link attribute.
// src: PC_PDB_2019 0x141994dc0
void cleanupLoadedObjecthkLinkAttribute()
{
}
}   // namespace f4m_141994dc0

// @f4 0x141994dd0
namespace f4m_141994dd0 {
// Nothing to unload for an int32 range attribute.
// src: PC_PDB_2019 0x141994dd0
void cleanupLoadedObjecthkRangeInt32Attribute()
{
}
}   // namespace f4m_141994dd0

// @f4 0x141994de0
namespace f4m_141994de0 {
// Nothing to unload for a post-finish attribute.
// src: PC_PDB_2019 0x141994de0
void cleanupLoadedObjecthkPostFinishAttribute()
{
}
}   // namespace f4m_141994de0

// @f4 0x141994df0
namespace f4m_141994df0 {
void FUN_141994df0()
{
}
}   // namespace f4m_141994df0

// @f4 0x141994e00
namespace f4m_141994e00 {
void FUN_141994e00()
{
}
}   // namespace f4m_141994e00

// @f4 0x141994e10
namespace f4m_141994e10 {
void FUN_141994e10()
{
}
}   // namespace f4m_141994e10

// @f4 0x141994e20
namespace f4m_141994e20 {
// src: PC_PDB_2019 0x141994e20
class hkBaseObject { public: virtual void cleanupLoadedObjecthkSemanticsAttribute(); };

void hkBaseObject::cleanupLoadedObjecthkSemanticsAttribute() {}
}   // namespace f4m_141994e20

// @f4 0x141994e30
namespace f4m_141994e30 {
void FUN_141994e30()
{
}
}   // namespace f4m_141994e30

// @f4 0x141994e40
namespace f4m_141994e40 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141994e40(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141994e40

// @f4 0x141994e60
namespace f4m_141994e60 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141994e60(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141994e60

// @f4 0x141994e90
namespace f4m_141994e90 {
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 FUN_141994e90(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}
}   // namespace f4m_141994e90

// @f4 0x141994eb0
namespace f4m_141994eb0 {
struct Obj_141994eb0
{
    void FUN_141994eb0();
};

void Obj_141994eb0::FUN_141994eb0()
{
}
}   // namespace f4m_141994eb0

// @f4 0x141994ec0
namespace f4m_141994ec0 {
struct Obj_141994ec0
{
    void FUN_141994ec0();
};

void Obj_141994ec0::FUN_141994ec0()
{
}
}   // namespace f4m_141994ec0

// @f4 0x141994ed0
namespace f4m_141994ed0 {
class NopVftTarget { public: virtual void FUN_141994ed0(); };

// src: PC_PDB_2019 0x141994ed0
void NopVftTarget::FUN_141994ed0() {}
}   // namespace f4m_141994ed0

// @f4 0x141994ee0
namespace f4m_141994ee0 {
// src: PC_PDB_2019 0x141994ee0
// `anonymous namespace'::nopShapeCast — shape-cast query callback with no work to do.
class CdEmptyVtable1741 {
public:
    virtual void zqvNoopFn1741();
};

void CdEmptyVtable1741::zqvNoopFn1741() {}
}   // namespace f4m_141994ee0

// @f4 0x141994ef0
namespace f4m_141994ef0 {
extern "C" uint32_t DAT_145b02960;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 DAT_142db9ea0;
extern "C" const __m128 DAT_142db9eb0;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_141994ef0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x141994ef0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f q0; q0.setSubMul(d0, e0, t.getComponent<0>());
            hkVector4f q1; q1.setSubMul(d1, e1, t.getComponent<1>());
            hkVector4f q2; q2.setSubMul(d2, e2, t.getComponent<2>());

            hkSimdFloat32 l1 = q1.dot<3>(q1);
            hkSimdFloat32 l0 = q0.dot<3>(q0);
            hkVector4f q01; q01.setSelect(l0.less(l1), q0, q1);
            hkSimdFloat32 lb = q01.dot<3>(q01);
            hkSimdFloat32 l2 = q2.dot<3>(q2);
            q01.setSelect(lb.less(l2), q01, q2);
            closest.m_quad = _mm_sub_ps((&p.m_quad)[0], q01.m_quad);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(DAT_142db9eb0, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(DAT_142db9ea0, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_141994ef0
}   // namespace f4m_141994ef0
