// src/f4staging/f4blk_141930000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14193f040
namespace f4m_14193f040 {
// src: PC_PDB_2019 0x14193f040

class hkMemoryAllocator;

extern "C" {
extern hkMemoryAllocator DAT_14382a4d0;
}

struct hkResult {
    int m_enum;
};

struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

template <class K>
struct hkMapOperations {
};

struct hkContainerHeapAllocator {
};

template <class K, class V, class OPS>
class hkMapBase {
public:
    unsigned int tryInsert(hkMemoryAllocator& allocator, K key, V value, hkResult& result);
};

template <class K, class V, class OPS, class ALLOC>
class hkMap : public hkMapBase<K, V, OPS> {
public:
    unsigned int tryInsert(K key, V value, hkResult& result);
};

unsigned int hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::tryInsert(
    hkDataObject_Handle key, int value, hkResult& result)
{
    hkDataObject_Handle copy = key;
    return hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::tryInsert(
        DAT_14382a4d0, copy, value, result);
}
}   // namespace f4m_14193f040

// @f4 0x14193f070
namespace f4m_14193f070 {
typedef unsigned int hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    enum
    {
        NUM_ELEMS_MASK = 0x7fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Inserts key/val, first growing the table when it is more than half full; res reports the growth.
    // src: PC_PDB_2019 0x14193f070
    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res)
    {
        if ((m_numElems & static_cast<int>(NUM_ELEMS_MASK)) * 2 > m_hashMod)
        {
            res = resizeTable(alloc, m_hashMod + m_hashMod + 2);
            if (res.m_enum != HK_SUCCESS)
            {
                return 0;
            }
        }
        else
        {
            res = HK_SUCCESS;
        }
        return insert(alloc, key, val);
    }

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template hkBool32 hkMapBase<hkDataObject_Handle, int>::tryInsert(hkMemoryAllocator& alloc, hkDataObject_Handle key, int val, hkResult& res);
}   // namespace f4m_14193f070

// @f4 0x14193f590
namespace f4m_14193f590 {
class hkClassNameRegistry;

// Havok 2014.1 hkTypeInfo.h
class hkTypeInfo
{
	public:
		void cleanupLoadedObject(void* ptr) const;
};

// Havok 2014.1 hkStringMap.h
struct hkStringMapOperations
{
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();

		hkUlong getWithDefault(hkUlong key, hkUlong def) const;
		int getSize() const { return m_numElems; }
		void clear();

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
		V getWithDefault(const char* key, V def) const { return (V)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }
		int getSize() const { return m_map.getSize(); }
		void clear() { m_map.clear(); }

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkResource.h
class hkResource : public hkReferencedObject
{
	public:
		virtual const char* getName() const = 0;
		virtual ~hkResource() { }
		virtual void callDestructors() { }
};

// Havok 2014.1 hkPackfileData.h
class hkPackfileData : public hkResource
{
	public:
		virtual void callDestructors();

	protected:
		typedef hkPointerMap<void*, const char*> TrackedObjectMap;
		typedef hkStringMap<const hkTypeInfo*> TrackedTypeMap;

		void* m_topLevelObject;
		char* m_name;
		TrackedObjectMap m_trackedObjects;
		mutable TrackedTypeMap m_trackedTypes;
		hkRefPtr<const hkClassNameRegistry> m_packfileClassRegistry;
		hkBool32 m_destructorsEnabled;
};

// src: PC_PDB_2019 0x14193f590
void hkPackfileData::callDestructors()
{
	if ( m_destructorsEnabled && m_trackedTypes.getSize() > 0 )
	{
		for ( TrackedObjectMap::Iterator it = m_trackedObjects.getIterator(); m_trackedObjects.isValid(it); it = m_trackedObjects.getNext(it) )
		{
			const hkTypeInfo* typeInfo = m_trackedTypes.getWithDefault( m_trackedObjects.getValue(it), 0 );
			if ( typeInfo )
			{
				typeInfo->cleanupLoadedObject( m_trackedObjects.getKey(it) );
			}
		}
	}
	m_topLevelObject = 0;
	m_trackedObjects.clear();
	m_trackedTypes.clear();
}
}   // namespace f4m_14193f590

// @f4 0x14193f690
namespace f4m_14193f690 {
// src: PC_PDB_2019 0x14193f690
// virtual void hkPackfileData::getImportsExports(hkArray<hkResource::Import,hkContainerHeapAllocator>& impOut,
//     hkArray<hkResource::Export,hkContainerHeapAllocator>& expOut) const
// (Havok/Common/Serialize/Packfile/hkPackfileData.cpp): copies the packfile's imports and exports out.

class hkClassNameRegistry;
class hkTypeInfo;

// src: Havok SDK (hkResource)
class hkResource : public hkReferencedObject
{
public:
    struct Import
    {
        const char* name;
        void** location;
    };

    struct Export
    {
        const char* name;
        void* data;
    };

    virtual void getImportsExports(hkArray<Import>& impOut, hkArray<Export>& expOut) const = 0;
};

// src: Havok SDK (hkPackfileData)
class hkPackfileData : public hkResource
{
public:
    struct Chunk
    {
        void* pointer;
        int numBytes;
        int allocType;
    };

    virtual void getImportsExports(hkArray<Import>& impOut, hkArray<Export>& expOut) const;

    void* m_topLevelObject;                                 // 10
    char* m_name;                                           // 18
    hkPointerMap<void*, const char*> m_trackedObjects;      // 20
    char m_trackedTypes[0x18];                              // 30
    hkRefPtr<const hkClassNameRegistry> m_packfileClassRegistry;   // 48
    unsigned int m_destructorsEnabled;                      // 50
    hkArray<void*> m_memory;                                // 58
    hkArray<Chunk> m_chunks;                                // 68
    hkArray<Export> m_exports;                              // 78
    hkArray<Import> m_imports;                              // 88
};

void hkPackfileData::getImportsExports(hkArray<Import>& impOut, hkArray<Export>& expOut) const
{
    impOut = m_imports;
    expOut = m_exports;
}
}   // namespace f4m_14193f690

// @f4 0x14193f840
namespace f4m_14193f840 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414aea50(uint64_t, uint64_t);
extern uint64_t FUN_141654fb0(uint64_t);

void FUN_14193f840(int64_t argument1,uint64_t argument2)
{
  int64_t value1;
  uint64_t value2;

  value2 = *(uint64_t *)(argument1 + 0x18);
  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414aea50((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(value2));
  value2 = FUN_141654fb0((uint64_t)(argument2));
  *(uint64_t *)(argument1 + 0x18) = value2;
  return;
}
}   // namespace f4m_14193f840

// @f4 0x14193fa50
namespace f4m_14193fa50 {
struct Holder_14193fa50
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
};

void* FUN_1416dc990(void* data, void* arg, int flags);

void* FUN_14193fa50(Holder_14193fa50* holder)
{
    if (holder->unk10 != 0)
        return FUN_1416dc990(&holder->unk20, holder->unk10, 0);
    return 0;
}
}   // namespace f4m_14193fa50

// @f4 0x14193fa70
namespace f4m_14193fa70 {
struct EntryArray_14193c860;

struct PairEntry_14193fa70
{
    void* first;    
    void* second;   
};

struct PairArray_14193fa70
{
    PairEntry_14193fa70* data;  
    int32_t size;               
    uint32_t flags;             
};

struct Owner_14193fa70
{
    uint8_t unk00[0x78];        
    PairArray_14193fa70 array;  
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void*,EntryArray_14193c860*,uint32_t);

void FUN_14193fa70(Owner_14193fa70* owner, void* first, void* second)
{
    PairArray_14193fa70* array = &owner->array;

    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (EntryArray_14193c860*)array, 0x10);

    PairEntry_14193fa70* entry = array->data + array->size;
    array->size++;
    entry->first = first;
    entry->second = second;
}
}   // namespace f4m_14193fa70

// @f4 0x14193fae0
namespace f4m_14193fae0 {
// src: Havok (hkMemUtil::memCpyOneAligned: copies one element of ELEMENTSIZE bytes in ALIGNMENT-sized words)
namespace hkMemUtil
{
    template <unsigned int ELEMENTSIZE, unsigned int ALIGNMENT>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        const unsigned __int64* s = static_cast<const unsigned __int64*>(src);
        unsigned __int64* d = static_cast<unsigned __int64*>(dst);
        int i = 0;
        do {
            d[i] = s[i];
        } while (++i < int(ELEMENTSIZE / ALIGNMENT));
    }
}

// src: Havok (hkArray: data, size, capacity and flags)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    void removeAt(int index)
    {
        m_size--;
        if (m_size != index) {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// src: PC_PDB_2019 (hkPackfileData, Havok/Common/Serialize/Packfile/hkPackfileData.h; hkResource::Export)
class hkPackfileData
{
public:
    struct Export
    {
        const char* name;   // 00
        void* data;         // 08
    };

    void removeExport(void* object);

    void* m_vtable;                 // 00 (hkResource base)
    char m_unusedHere[0x70];        // 08
    hkArray<Export> m_exports;      // 78
};

// src: PC_PDB_2019 0x14193fae0
void hkPackfileData::removeExport(void* object)
{
    for (int i = m_exports.getSize() - 1; i >= 0; --i) {
        if (m_exports[i].data == object) {
            m_exports.removeAt(i);
        }
    }
}
}   // namespace f4m_14193fae0

// @f4 0x14193fb80
namespace f4m_14193fb80 {
struct EntryArray_14193c860;

struct PairEntry_14193fb80
{
    void* first;   
    void* second;  
};

struct PairArray_14193fb80
{
    PairEntry_14193fb80* data;
    int32_t size;
    uint32_t flags;
};

struct PairArrayOwner_14193fb80
{
    uint8_t unk00[0x88];
    PairArray_14193fb80 array;
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void*,EntryArray_14193c860*,uint32_t);

void FUN_14193fb80(PairArrayOwner_14193fb80* owner, void* first, void* second)
{
    PairArray_14193fb80* array = &owner->array;

    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (EntryArray_14193c860*)array, 0x10);

    PairEntry_14193fb80* entry = array->data + array->size++;
    entry->first = first;
    entry->second = second;
}
}   // namespace f4m_14193fb80

// @f4 0x14193fc80
namespace f4m_14193fc80 {
// src: PC_PDB_2019 0x14193fc80
class hkPackfileData {
public:
    void setContentsWithName(void *, char const *);
};

void hkPackfileData::setContentsWithName(void * arg0, char const *)
{
    *reinterpret_cast<void **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10) = arg0;
}
}   // namespace f4m_14193fc80

// @f4 0x14193fc90
namespace f4m_14193fc90 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = ((oldVal - 1) & 0xffff) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_14193fc90(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m48 != 0)
    {
        auto t1 = apArg1->m48;
        HkRemoveReference(t1);
    }
    apArg1->m48 = apArg2;
}
}   // namespace f4m_14193fc90

// @f4 0x14193fd20
namespace f4m_14193fd20 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};


bool FUN_14193fd20(Object* apArg1)
{
    return (apArg1->m38 != 0);
}
}   // namespace f4m_14193fd20

// @f4 0x14193fd30
namespace f4m_14193fd30 {
class hkBool {
public:
    hkBool() : m_bool(0) {}
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    operator bool() const { return m_bool != 0; }
private:
    char m_bool;
};

class hkClass {
public:
    hkBool isSuperClass(const hkClass& k) const;
};

class hkClassNameRegistry {
public:
    virtual ~hkClassNameRegistry();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual const hkClass* getClassByName(const char* className) const;
};

// src: PC_PDB_2019 0x14193fd30
bool baseOrSameClass(const char* typeName, const char* topLevelClassName, const hkClassNameRegistry* classReg) {
    const hkClass* topClass = classReg->getClassByName(topLevelClassName);
    const hkClass* typeClass = classReg->getClassByName(typeName);
    return typeClass->isSuperClass(*topClass);
}
}   // namespace f4m_14193fd30

// @f4 0x14193fe30
namespace f4m_14193fe30 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414aea50(uint64_t, uint64_t);

void FUN_14193fe30(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414aea50((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_14193fe30

// @f4 0x14193ff40
namespace f4m_14193ff40 {
// src: PC_PDB_2019 0x140060630 (twin 0x14193ff40)

struct hkMemoryAllocator_14193ff40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14193ff40 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14193ff40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14193ff40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14193ff40<Elem_14193ff40>;
}   // namespace f4m_14193ff40

// @f4 0x14193ffa0
namespace f4m_14193ffa0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14193ffa0)

struct hkMemoryAllocator_14193ffa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14193ffa0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14193ffa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14193ffa0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14193ffa0<Elem_14193ffa0>;
}   // namespace f4m_14193ffa0
