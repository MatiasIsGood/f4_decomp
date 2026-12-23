// src/f4staging/f4blk_141500000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141506830
namespace f4m_141506830 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 1 allocates a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long DAT_145b02960;
};

// The base of Havok's reference-counted objects; the allocated size lives in the top half of the count word.
class hkReferencedObject {
public:
    static void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    static void operator delete(void* p, size_t nbytes);

    hkReferencedObject() { m_memSizeAndRefCount = 0xffff0001; }
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        mutable uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

// The string-keyed hash map that caches each key's hash.
template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    hkCachedHashMap(Operations ops = Operations());

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    char m_ops[8];
};

// Class name to hkClass lookup, filled at run time.
class hkDynamicClassNameRegistry : public hkReferencedObject {
public:
    hkDynamicClassNameRegistry(const char* name = "hk_2014.1.0-r1") : m_name(name) {}
    virtual ~hkDynamicClassNameRegistry();

    const char* m_name;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
    void* m_next;
};

// The registry of the classes built into the game.
class hkDefaultClassNameRegistry : public hkDynamicClassNameRegistry {
public:
    hkDefaultClassNameRegistry() {}
    virtual ~hkDefaultClassNameRegistry();
};

// Class name to finish-loading function lookup.
class hkTypeInfoRegistry : public hkReferencedObject {
public:
    hkTypeInfoRegistry() : m_finishFlag(1), m_loadFlag(1) {}
    virtual ~hkTypeInfoRegistry();

    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
    int m_finishFlag;
    int m_loadFlag;
};

// An open-addressing pointer map.
template <typename K, typename V>
class hkPointerMap {
public:
    hkPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hkClass;

// Vtable address to hkClass lookup.
class hkVtableClassRegistry : public hkReferencedObject {
public:
    hkVtableClassRegistry() {}
    virtual ~hkVtableClassRegistry();

    hkPointerMap<const void*, const hkClass*> m_map;
};

// The current registries: hkSingleton<T>::s_instance of each type.
extern hkDefaultClassNameRegistry* DAT_145b070b0;
extern hkTypeInfoRegistry* DAT_145b070b8;
extern hkVtableClassRegistry* DAT_145b070a8;

// hkSingleton<T>::replaceInstance: drop the old instance, keep the new one.
template <class T>
inline void replaceInstance(T*& instance, T* t)
{
    if (instance)
        instance->removeReference();
    instance = t;
}

class hkBuiltinTypeRegistry {
public:
    virtual ~hkBuiltinTypeRegistry();
};

class hkDefaultBuiltinTypeRegistry : public hkBuiltinTypeRegistry {
public:
    virtual void reinitialize();
    void init();
};

// src: PC_PDB_2019 0x141506830
void hkDefaultBuiltinTypeRegistry::reinitialize()
{
    replaceInstance(DAT_145b070b0, new hkDefaultClassNameRegistry());
    replaceInstance(DAT_145b070b8, new hkTypeInfoRegistry());
    replaceInstance(DAT_145b070a8, new hkVtableClassRegistry());
    init();
}
}   // namespace f4m_141506830
