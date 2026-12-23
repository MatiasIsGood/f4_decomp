// src/f4staging/f4blk_1417c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417c6010
namespace f4m_1417c6010 {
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

extern void FUN_1417c58a0(hkReferencedObject* self);

void* FUN_1417c6010(hkReferencedObject* self, unsigned int flags)
{
    FUN_1417c58a0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1417c6010

// @f4 0x1417c6070
namespace f4m_1417c6070 {
namespace hkMemUtil
{
    // Copies nbytes bytes from src to dst.
    // src: PC_PDB_2019 0x1417c6070
    void memCpy(void* dst, void const* src, int nbytes)
    {
        memcpy(dst, src, nbytes);
    }
}
}   // namespace f4m_1417c6070

// @f4 0x1417c6080
namespace f4m_1417c6080 {
namespace hkMemUtil { void memCpyBackwards(void* dst, const void* src, int nbytes); }

// src: PC_PDB_2019 0x1417c6080
void hkMemUtil::memCpyBackwards(void* dst, const void* src, int nbytes)
{
    char* dp = (char*)dst;
    const char* sp = (const char*)src;
    if ((nbytes & ~7) && !(nbytes & 7) && !((unsigned long long)dp & 7) && !((unsigned long long)sp & 7)) {
        unsigned long long* d = (unsigned long long*)dp;
        const unsigned long long* s = (const unsigned long long*)sp;
        long long n = nbytes;
        int idx = (int)((unsigned long long)n >> 3) - 1;
        if ((unsigned)nbytes >= 8u) {
            unsigned long long c = (unsigned)nbytes >> 3;
            do {
                d[(unsigned)idx] = s[(unsigned)idx];
                --idx;
            } while (--c);
        }
        dp += (n & ~7LL);
        sp += (n & ~7LL);
        nbytes = 0;
    }
    if ((nbytes & ~3) && !(nbytes & 3) && !((unsigned long long)dp & 3) && !((unsigned long long)sp & 3)) {
        unsigned int* d = (unsigned int*)dp;
        const unsigned int* s = (const unsigned int*)sp;
        long long n = nbytes;
        int idx = (int)((unsigned long long)n >> 2) - 1;
        if ((unsigned)nbytes >= 4u) {
            unsigned long long c = (unsigned)nbytes >> 2;
            do {
                d[(unsigned)idx] = s[(unsigned)idx];
                --idx;
            } while (--c);
        }
        dp += (n & ~3LL);
        sp += (n & ~3LL);
        nbytes = 0;
    }
    if ((nbytes & ~1) && !(nbytes & 1) && !((unsigned long long)dp & 1) && !((unsigned long long)sp & 1)) {
        unsigned short* d = (unsigned short*)dp;
        const unsigned short* s = (const unsigned short*)sp;
        long long n = nbytes;
        int idx = (int)((unsigned long long)n >> 1) - 1;
        if ((unsigned)nbytes >= 2u) {
            unsigned long long c = (unsigned)nbytes >> 1;
            do {
                d[(unsigned)idx] = s[(unsigned)idx];
                --idx;
            } while (--c);
        }
        dp += (n & ~1LL);
        sp += (n & ~1LL);
        nbytes = 0;
    }
    char* d = dp;
    const char* s = sp;
    int idx = nbytes - 1;
    if ((unsigned)nbytes >= 1u) {
        unsigned long long c = (unsigned)nbytes;
        do {
            d[(unsigned)idx] = s[(unsigned)idx];
            --idx;
        } while (--c);
    }
}
}   // namespace f4m_1417c6080

// @f4 0x1417c61e0
namespace f4m_1417c61e0 {
void FUN_1417c6080(void* dest, void* src, int size);

void FUN_1417c61e0(void* dest, void* src, int size)
{
    if (dest > src)
        return FUN_1417c6080(dest, src, size);
    if (dest < src)
        memmove(dest, src, size);
}
}   // namespace f4m_1417c61e0

// @f4 0x1417c6200
namespace f4m_1417c6200 {
void FUN_142936d38(void*, void*, uint64_t) throw();
void FUN_1417c6200(void* apArg1, void* apArg2, uint32_t apArg3)
{
    FUN_142936d38(apArg1, apArg2, apArg3);
}
}   // namespace f4m_1417c6200

// @f4 0x1417c6210
namespace f4m_1417c6210 {
void FUN_1417c6210(uint64_t* dest, const uint64_t* src, int32_t byteCount)
{
    size_t n = byteCount;
    uint32_t index = (uint32_t)(n >> 3) - 1;

    if ((uint32_t)byteCount < 8u)
        return;

    size_t count = (uint32_t)byteCount >> 3;

    do
    {
        dest[index] = src[index];
        --index;
    } while (--count != 0);
}
}   // namespace f4m_1417c6210

// @f4 0x1417c6250
namespace f4m_1417c6250 {
void FUN_1417c6250(uint32_t* dest, const uint32_t* src, int count)
{
    uint32_t index = (uint32_t)(((uint64_t)count >> 2) - 1);
    if ((uint32_t)count < 4)
        return;
    uint64_t remaining = (uint64_t)(uint32_t)count >> 2;
    do {
        dest[index] = src[index];
        --index;
    } while (--remaining != 0);
}
}   // namespace f4m_1417c6250

// @f4 0x1417c6290
namespace f4m_1417c6290 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void FUN_1417c6290(void* dst, const void* src, int nbytes)
{
    uint32_t index = (uint32_t)((uint64_t)nbytes >> 1) - 1;
    if ((uint32_t)nbytes < 2)
        return;
    uint64_t count = (uint64_t)(uint32_t)nbytes >> 1;
    const uint16_t* source = (const uint16_t*)src;
    uint16_t* words = (uint16_t*)dst;
    do
    {
        words[index] = source[index];
        --index;
    } while (--count != 0);
}
}   // namespace f4m_1417c6290

// @f4 0x1417c62d0
namespace f4m_1417c62d0 {
// src: PC_PDB_2019 0x1417c62d0
template <int N>
void memCopyBackwards(unsigned char* dst, unsigned char* src, unsigned int nbytes)
{
    unsigned int last = nbytes - 1;
    if (nbytes >= 1)
    {
        unsigned __int64 count = nbytes;
        do
        {
            dst[last] = src[last];
            last = last - 1;
            --count;
        } while (count != 0);
    }
}

template void memCopyBackwards<1>(unsigned char*, unsigned char*, unsigned int);
}   // namespace f4m_1417c62d0

// @f4 0x1417c6300
namespace f4m_1417c6300 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkTypeInfo
{
    uint8_t unknown000[0x18];
    void (*cleanupFunction)(void*);

    void FUN_1417c6300(void* object) const;
};

void hkTypeInfo::FUN_1417c6300(void* object) const
{
    void (*callback)(void*) = cleanupFunction;
    if (callback != NULL)
        callback(object);
}
}   // namespace f4m_1417c6300

// @f4 0x1417c6320
namespace f4m_1417c6320 {
struct CallbackHolder
{
    uint8_t unknown000[0x10];
    void (*callback)(void*, uint32_t);
};

void FUN_1417c6320(CallbackHolder* holder, void* context, uint32_t value)
{
    void (*callback)(void*, uint32_t) = holder->callback;
    if (callback != NULL)
        callback(context, value);
}
}   // namespace f4m_1417c6320

// @f4 0x1417c6340
namespace f4m_1417c6340 {
struct hkTypeInfo
{
    const char* m_typeName;                                   // 0
    const char* m_scopedName;                                 // 8
    void (*m_finishLoadedObjectFunction)(void*, int);         // 16
    void (*m_cleanupLoadedObjectFunction)(void*, int);        // 24
    const void* m_vtable;                                     // 32
    unsigned __int64 m_size;                                  // 40

    void finishLoadedObjectWithoutTracker(void* ptr, int finishFlag) const;
};

void hkTypeInfo::finishLoadedObjectWithoutTracker(void* ptr, int finishFlag) const
// src: PC_PDB_2019 0x1417c6340
{
    if (m_finishLoadedObjectFunction)
    {
        m_finishLoadedObjectFunction(ptr, finishFlag);
    }
}
}   // namespace f4m_1417c6340

// @f4 0x1417c6800
namespace f4m_1417c6800 {
// src: PC_PDB_2019 0x1417c6800
// hkPackfileWriter::setContentsWithRegistry (Havok/Common/Serialize/Packfile/hkPackfileWriter.cpp): adds the
// top-level object (using its exact class when it has a vtable) and remembers the pending-write indices of
// the contents pointer and of its class.

// src: Havok (hkBool)
class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

// src: PC_PDB_2019 (hkClass, reduced)
class hkClass
{
public:
    hkBool hasVtable() const;
};

// src: PC_PDB_2019 (hkVtableClassRegistry, reduced)
class hkVtableClassRegistry
{
public:
    virtual ~hkVtableClassRegistry();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;   // 06
};

// src: PC_PDB_2019 (hkBuiltinTypeRegistry, reduced)
class hkBuiltinTypeRegistry
{
public:
    virtual ~hkBuiltinTypeRegistry();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual hkVtableClassRegistry* getVtableClassRegistry();   // 06
};

extern hkBuiltinTypeRegistry* DAT_145b02b90;   // hkSingleton<hkBuiltinTypeRegistry>::s_instance
extern const char* DAT_143830418;              // hkPackfileWriter section tag for data

// src: PC_PDB_2019 (hkMapOperations, hkMapBase)
template <class KEY>
struct hkMapOperations
{
};

template <class KEY, class VAL, class OPS>
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;

    void* m_elem;            // 00
    int m_numElems;          // 08
    int m_hashMod;           // 0C
};

// src: PC_PDB_2019 (hkPointerMap, reduced to its map)
template <class K, class V>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const
    {
        return (V)m_map.getWithDefault((unsigned __int64)key, (unsigned __int64)def);
    }

    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;   // 00
};

// src: PC_PDB_2019 (hkPackfileWriter, reduced)
class hkPackfileWriter
{
public:
    class AddObjectListener;

    virtual ~hkPackfileWriter();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void setContentsWithRegistry(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener);

protected:
    void addObject(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener, const char* sectionTag);

public:
    unsigned int m_memSizeAndRefCount;              // 08
    char unk10[0x20 - 0x10];
    hkPointerMap<const void*, int> m_knownObjects;  // 20
    char unk30[0xb0 - 0x30];
    int m_contentsPtrPWIndex;                       // B0
    int m_contentsClassPWIndex;                     // B4
};

void hkPackfileWriter::setContentsWithRegistry(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener)
{
    const hkVtableClassRegistry* registry = classRegistry ? classRegistry : DAT_145b02b90->getVtableClassRegistry();
    const hkClass* k = klass.hasVtable() ? registry->getClassFromVirtualInstance(pointer) : &klass;

    addObject(pointer, *k, classRegistry, addListener, DAT_143830418);
    m_contentsPtrPWIndex = m_knownObjects.getWithDefault(pointer, -1);
    m_contentsClassPWIndex = m_knownObjects.getWithDefault(k, -1);
}
}   // namespace f4m_1417c6800

// @f4 0x1417c68d0
namespace f4m_1417c68d0 {
// src: PC_PDB_2019 0x1417c68d0
// hkPackfileWriter::setContents

class hkClass;
class hkVtableClassRegistry;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void calcContentStatistics(void* gatherer, const hkClass* klass) const;
    virtual void* slot3();
};

class hkBuiltinTypeRegistry;
extern "C" hkBuiltinTypeRegistry* DAT_145b02b90;

class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    static hkBuiltinTypeRegistry& getInstance()
    {
        return *DAT_145b02b90;
    }
    virtual void* getTypeInfoRegistry();
    virtual void* getClassNameRegistry();
    virtual hkVtableClassRegistry* getVtableClassRegistry();
};

class hkPackfileWriter : public hkReferencedObject
{
public:
    class AddObjectListener
    {
    public:
        virtual ~AddObjectListener();
    };

    virtual void setContentsWithRegistry(void const* object, hkClass const& klass, hkVtableClassRegistry const* registry, AddObjectListener* addListen);
    virtual void setContents(void const* object, hkClass const& klass, AddObjectListener* addListen);
};

void hkPackfileWriter::setContents(void const* object, hkClass const& klass, hkPackfileWriter::AddObjectListener* addListen)
{
    setContentsWithRegistry(object, klass, hkBuiltinTypeRegistry::getInstance().getVtableClassRegistry(), addListen);
}
}   // namespace f4m_1417c68d0

// @f4 0x1417c6940
namespace f4m_1417c6940 {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator singleton

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    V getWithDefault(K key, V def) const;
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A>
class hkPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
public:
    V getWithDefault(K key, V def) const
    {
        return (V)hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::getWithDefault((unsigned __int64)key, (unsigned __int64)def);
    }
    void insert(K key, V val)
    {
        hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::insert(A::get(), (unsigned __int64)key, (unsigned __int64)val);
    }
};

struct PendingWrite
{
    char pad00[0x20];
    int m_pointerIndex;         // 0x20
    char pad24[4];
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkPackfileWriter : public hkReferencedObject
{
public:
    virtual void vf4();
    virtual void vf5();
    virtual void addImport(const void* object, const char* id);

    hkArray<PendingWrite> m_pendingWrites;                                           // 0x10
    hkPointerMap<const void*, int, hkContainerHeapAllocator> m_knownObjects;         // 0x20
    hkPointerMap<const void*, const char*, hkContainerHeapAllocator> m_imports;      // 0x30
};

// src: PC_PDB_2019 0x1417c6940
void hkPackfileWriter::addImport(const void* object, const char* id)
{
    int index = m_knownObjects.getWithDefault(object, -1);
    if (index >= 0)
        m_pendingWrites.m_data[index].m_pointerIndex = -2;
    m_knownObjects.insert(object, -2);
    m_imports.insert(object, id);
}
}   // namespace f4m_1417c6940

// @f4 0x1417c69d0
namespace f4m_1417c69d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern unsigned char DAT_14382a4d0[];
void FUN_1416dca50(void*, void*, void*, void*);

void FUN_1417c69d0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1416dca50(&apArg1->m40, DAT_14382a4d0, apArg2, apArg3);
}
}   // namespace f4m_1417c69d0

// @f4 0x1417c69f0
namespace f4m_1417c69f0 {
void FUN_1417c7230();

void FUN_1417c69f0(void)
{
    FUN_1417c7230();
    return;
}
}   // namespace f4m_1417c69f0

// @f4 0x1417c6a00
namespace f4m_1417c6a00 {
extern uint8_t DAT_14382a4d0;

struct Object_1417c6a00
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
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    uint64_t unk80;   
    uint64_t unk88;   
    uint64_t unk90;   
    uint64_t unk98;   
    uint64_t unkA0;   
    uint64_t unkA8;   
    uint64_t unkB0;   
    uint64_t unkB8;   
    uint64_t unkC0;   
};

uint32_t FUN_1417c7230(Object_1417c6a00* self, void* arg);
void FUN_1416dca50(void* self, void* data, void* arg, uint32_t value);

void FUN_1417c6a00(Object_1417c6a00* self, void* arg2, void* arg3)
{
    uint32_t value = FUN_1417c7230(self, arg3);
    FUN_1416dca50(&self->unkC0, &DAT_14382a4d0, arg2, value);
}
}   // namespace f4m_1417c6a00

// @f4 0x1417c6a50
namespace f4m_1417c6a50 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void* FUN_1414ff3b0(void*);
int FUN_1417c7230(void*, void*, void*);
void FUN_1417c8ee0(void*, void*, int);

void FUN_1417c6a50(Object* apArg1, void* apArg2, void* apArg3)
{
    int result = FUN_1417c7230(apArg1, apArg3, apArg3);
    void* result2 = FUN_1414ff3b0(apArg2);
    FUN_1417c8ee0(&apArg1->md0, result2, result);
}
}   // namespace f4m_1417c6a50

// @f4 0x1417c6aa0
namespace f4m_1417c6aa0 {
void FUN_1416547a0(void*, void*, const char*, const char*);

void FUN_1417c6aa0(void* apArg1, void* apArg2)
{
    FUN_1416547a0(apArg1, apArg2, "%s", "hk_2014.1.0-r1");
}
}   // namespace f4m_1417c6aa0

// @f4 0x1417c6ac0
namespace f4m_1417c6ac0 {
// Havok 2014.1 hkClass.h
class hkClass
{
	public:
		const char* getName() const;
};

// hkClass::getParent (not in the shared symbol map)
extern "C" const hkClass* FUN_1414ff420( const hkClass* klass );

// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
	public:
		hkUlong getWithDefault( hkUlong key, hkUlong def ) const;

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
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	public:
		__forceinline V getWithDefault( const char* key, V def ) const
		{
			return (V)m_map.getWithDefault( hkUlong(key), hkUlong(def) );
		}

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkPackfileWriter.h
class hkPackfileWriter : public hkReferencedObject
{
	public:
		typedef const char* SectionTag;

		struct PendingWrite
		{
			const void* m_pointer;
			const hkClass* m_klass;
			const void* m_origPointer;
			const hkClass* m_origClass;
			int m_sectionIndex;
			int m_dataSize;
		};

	protected:
		hkUint32 findSectionFor( const void* obj, const hkClass& k, SectionTag tag );
		hkUint32 sectionTagToIndex( SectionTag sectionTag );

	protected:
		hkArray<PendingWrite> m_pendingWrites;
		hkPointerMap<const void*, int> m_knownObjects;
		hkPointerMap<const void*, const char*> m_imports;
		hkPointerMap<const void*, const char*> m_exports;
		hkStringMap<const hkClass*> m_knownClasses;
		hkPointerMap<const void*, const void*> m_replacements;
		hkArray<char*> m_knownSections;
		hkStringMap<int> m_sectionTagToIndex;
		hkArray<hkVariant> m_objectsWithUnregisteredClass;

		hkInt32 m_contentsPtrPWIndex;
		hkInt32 m_contentsClassPWIndex;
		int m_numDataInstances;
		int m_numClassInstances;

		hkPointerMap<const void*, hkUint32> m_sectionOverrideByPointer;
		hkStringMap<hkUint32> m_sectionOverrideByType;
};

// src: PC_PDB_2019 0x1417c6ac0
hkUint32 hkPackfileWriter::findSectionFor( const void* obj, const hkClass& k, SectionTag tag )
{
	hkUint32 sectionIndex = m_sectionOverrideByPointer.getWithDefault( obj, hkUint32(-1) );
	if ( sectionIndex != hkUint32(-1) )
	{
		return sectionIndex;
	}

	const hkClass* c = &k;
	sectionIndex = m_sectionOverrideByType.getWithDefault( c->getName(), hkUint32(-1) );
	while ( sectionIndex == hkUint32(-1) )
	{
		c = FUN_1414ff420( c );
		if ( c == nullptr )
		{
			return sectionTagToIndex( tag );
		}
		sectionIndex = m_sectionOverrideByType.getWithDefault( c->getName(), hkUint32(-1) );
	}
	return sectionIndex;
}
}   // namespace f4m_1417c6ac0

// @f4 0x1417c6fb0
namespace f4m_1417c6fb0 {
// Havok: queues an object for writing into the packfile and counts it as a class or a data object.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417c8810
    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        new (m_data + m_size) T(t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkClass;

// The class descriptor of hkClass itself.
extern const hkClass DAT_145b07d70;

// src: Havok (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok
    int16_t m_referenceCount;    // src: Havok
};

// src: Havok (class name)
class hkPackfileWriter : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (class name)
    struct PendingWrite {
        const void* m_pointer;      // src: reasoned name
        const hkClass* m_klass;     // src: reasoned name
        const void* m_pointerIn;    // src: reasoned name
        const hkClass* m_klassIn;   // src: reasoned name
        uint32_t m_sectionIndex;    // src: reasoned name
        int m_dataSize;             // src: reasoned name
    };

protected:
    // src: PC_PDB_2019 0x1417c6ac0
    uint32_t findSectionFor(const void* pointer, const hkClass& klass, const char* sectionHint);
    // src: PC_PDB_2019 0x1417c6fb0
    void addPendingWrite(const void* pointer, const hkClass& klass, const void* pointerIn, const hkClass& klassIn,
                         const char* sectionHint);

    hkArray<PendingWrite> m_pendingWrites;  // src: reasoned name
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    int m_numDataObjects;   // src: reasoned name
    int m_numClassObjects;  // src: reasoned name
};

// src: PC_PDB_2019 0x1417c6fb0
void hkPackfileWriter::addPendingWrite(const void* pointer, const hkClass& klass, const void* pointerIn,
                                       const hkClass& klassIn, const char* sectionHint)
{
    PendingWrite pend;
    pend.m_pointer = pointer;
    pend.m_klass = &klass;
    pend.m_pointerIn = pointerIn;
    pend.m_klassIn = &klassIn;
    pend.m_sectionIndex = findSectionFor(pointerIn, klassIn, sectionHint);
    pend.m_dataSize = -1;
    m_pendingWrites.pushBack(pend);
    m_numClassObjects += (&klass == &DAT_145b07d70);
    m_numDataObjects += (&klass != &DAT_145b07d70);
}
}   // namespace f4m_1417c6fb0
