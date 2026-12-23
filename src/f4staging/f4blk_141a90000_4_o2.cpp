// src/f4staging/f4blk_141a90000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141a940b0
namespace f4m_141a940b0 {
// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;
class hkDisplayGeometryBuilder;

class hkProcess
{
public:
	virtual ~hkProcess();
	virtual int getProcessTag() = 0;

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	typedef hkUint64 Hash;
	virtual ~hkDebugDisplayHandler();
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
protected:
	mutable class hkCriticalSection* m_outstreamLock;

	void processGeometryWithHashRequested(const Hash& hash);
	int findIndexForGeometryAwaitingRequest(const Hash& m_hash) const;

	struct UnbuiltGeometryInfo
	{
		Hash m_hash;
		const hkReferencedObject* m_source;
		hkDisplayGeometryBuilder* m_builder;
	};

	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingRequests;
	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingDeparture;
};

// src: PC_PDB_2019 0x141a940b0
void hkServerDebugDisplayHandler::processGeometryWithHashRequested(const Hash& hash)
{
	int index = findIndexForGeometryAwaitingRequest(hash);
	m_geometriesAwaitingDeparture.expandOne() = m_geometriesAwaitingRequests[index];
	m_geometriesAwaitingRequests.removeAt(index);
}
}   // namespace f4m_141a940b0

// @f4 0x141a941b0
namespace f4m_141a941b0 {
class hkServerDebugDisplayHandler
{
public:
    struct UnbuiltGeometryInfo
    {
        hkUint64 m_hash;
        hkReferencedObject* m_geometry;
        hkReferencedObject* m_displayGeometry;
        __forceinline ~UnbuiltGeometryInfo()
        {
            m_displayGeometry->removeReference();
            m_geometry->removeReference();
        }
    };

protected:
    int findIndexForGeometryAwaitingRequest(const hkUint64& hash) const;
    void processGeometryWithHashNotRequested(const hkUint64& hash);

public:
    char m_pad[0x50];
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingRequests;
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingDeparture;
    hkReferencedObject* m_continueData;
    hkPointerMap<hkUint64, int, hkContainerHeapAllocator> m_hashCountMap;
};

// src: PC_PDB_2019 0x141a941b0
void hkServerDebugDisplayHandler::processGeometryWithHashNotRequested(const hkUint64& hash)
{
    hkPointerMap<hkUint64, int, hkContainerHeapAllocator>::Iterator it = m_hashCountMap.findKey(hash);
    int count = m_hashCountMap.getValue(it) - 1;
    m_hashCountMap.setValue(it, count);
    if (count == 0)
    {
        int index = findIndexForGeometryAwaitingRequest(hash);
        m_geometriesAwaitingRequests.removeAt(index);
        m_hashCountMap.remove(it);
    }
}
}   // namespace f4m_141a941b0

// @f4 0x141a94760
namespace f4m_141a94760 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);
extern void FUN_141a913d0(uint64_t, uint64_t);
extern void FUN_141a93aa0(uint64_t, uint64_t);
extern uint64_t FUN_141a94870(uint64_t);

uint32_t * FUN_141a94760(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, char argument5)
{
  bool value1;
  int value2;
  char *value3;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 0x48)));
  if (*(int64_t *)(argument1 + 0x28) != 0) {
    value2 = (int)FUN_141a94870((uint64_t)(argument3));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint32_t)(value2 + 9));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint8_t)((argument5 != '\0') + '\x1c'));
    FUN_141a913d0((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument4));
    FUN_141a93aa0((uint64_t)(argument1), (uint64_t)(argument3));
  }
  if (*(int64_t *)(argument1 + 0x28) != 0) {
    value3 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + 0x28)), (uint64_t)(buffer8));
    if (*value3 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 0x48)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a94760

// @f4 0x141a94830
namespace f4m_141a94830 {
struct LookupTable_141a94830 {
    uint8_t unk00[0x50];
    uint8_t* entries;   
    int32_t count;      
};

int32_t FUN_141a94830(LookupTable_141a94830* table, void** key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0)
    {
        void* target = *key;
        uint8_t* entry = table->entries;
        do {
            if (target == *(void**)entry)
                return index;
            ++i;
            ++index;
            entry += 0x18;
        } while (i < count);
    }
    return -1;
}
}   // namespace f4m_141a94830

// @f4 0x141a94870
namespace f4m_141a94870 {
struct EntryList_141a94870 {
    void** entries;
    int count;
};

int FUN_141a91470(void* entry);

int FUN_141a94870(EntryList_141a94870* list)
{
    int total = 4;
    for (int i = 0; i < list->count; ++i) {
        void** entries = list->entries;
        void* entry = entries[i];
        total += FUN_141a91470(entry);
    }
    return total;
}
}   // namespace f4m_141a94870

// @f4 0x141a948e0
namespace f4m_141a948e0 {
void FUN_1417c5950(void*, unsigned char);
void FUN_1417c59e0(void*, int);
void FUN_1417c5a10(void*, int, void*, int);
void FUN_1417c5a70(void*, void*);
void FUN_141a90e70(void*, void*);

void FUN_141a948e0(void* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    FUN_1417c5a10(apArg1, 0x29, apArg3, apArg4);
    FUN_1417c5950(apArg1, 2);
    FUN_141a90e70(apArg1, apArg2);
    FUN_1417c5a70(apArg1, apArg3);
    FUN_1417c59e0(apArg1, apArg4);
}
}   // namespace f4m_141a948e0

// @f4 0x141a94a00
namespace f4m_141a94a00 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a94a00)

struct hkMemoryAllocator_141a94a00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a94a00 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141a94a00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a94a00() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a94a00*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a94a00<Elem_141a94a00>;
}   // namespace f4m_141a94a00

// @f4 0x141a94a70
namespace f4m_141a94a70 {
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

void FUN_141a94a70(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a94a70

// @f4 0x141a94af0
namespace f4m_141a94af0 {
struct hkServerDebugDisplayHandlerPrimaryBase_141a94af0 {
    virtual ~hkServerDebugDisplayHandlerPrimaryBase_141a94af0();
    char pad[0x8];
};

struct hkServerDebugDisplayHandlerSecondaryBase_141a94af0 {
    virtual ~hkServerDebugDisplayHandlerSecondaryBase_141a94af0();
};

class hkServerDebugDisplayHandler : public hkServerDebugDisplayHandlerPrimaryBase_141a94af0, public hkServerDebugDisplayHandlerSecondaryBase_141a94af0 {
public:
    // src: RTTI 0x141a94af0
    virtual ~hkServerDebugDisplayHandler();
};


template <class T>
void InstantiateVtable_141a94af0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141a94af0<hkServerDebugDisplayHandler>();
}   // namespace f4m_141a94af0

// @f4 0x141a94afc
namespace f4m_141a94afc {
struct hkServerDebugDisplayHandlerPrimaryBase_141a94afc {
    virtual ~hkServerDebugDisplayHandlerPrimaryBase_141a94afc();
    char pad[0x38];
};

struct hkServerDebugDisplayHandlerSecondaryBase_141a94afc {
    virtual ~hkServerDebugDisplayHandlerSecondaryBase_141a94afc();
};

class hkServerDebugDisplayHandler : public hkServerDebugDisplayHandlerPrimaryBase_141a94afc, public hkServerDebugDisplayHandlerSecondaryBase_141a94afc {
public:
    // src: RTTI 0x141a94afc
    virtual ~hkServerDebugDisplayHandler();
};


template <class T>
void InstantiateVtable_141a94afc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141a94afc<hkServerDebugDisplayHandler>();
}   // namespace f4m_141a94afc

// @f4 0x141a94b10
namespace f4m_141a94b10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a92140(void* self);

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

hkObj* target_141a94b10(hkObj* self, uint32_t flags) {
    FUN_141a92140(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a94b10

// @f4 0x141a94b70
namespace f4m_141a94b70 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

namespace hkServerDebugDisplayHandler
{
    struct UnbuiltGeometryInfo // src: PDB 1.10.155
    {
        char data[24];
    };
}

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc); // src: PC_PDB_2019 0x141a94b70
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    int capacityAndFlags = m_capacityAndFlags;
    if (capacityAndFlags >= 0)
        alloc.bufFree(m_data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}

template void hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::_clearAndDeallocate(hkMemoryAllocator&);
}   // namespace f4m_141a94b70

// @f4 0x141a94bc0
namespace f4m_141a94bc0 {
// src: PC_PDB_2019 0x141a94bc0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkServerDebugDisplayHandler
{
	struct UnbuiltGeometryInfo
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a94bc0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>;
}   // namespace f4m_141a94bc0

// @f4 0x141a94c20
namespace f4m_141a94c20 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a94c20)

struct hkMemoryAllocator_141a94c20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a94c20 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141a94c20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a94c20() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a94c20*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a94c20<Elem_141a94c20>;
}   // namespace f4m_141a94c20

// @f4 0x141a94c80
namespace f4m_141a94c80 {
class hkReferencedObject;
class hkDisplayGeometryBuilder;

class hkServerDebugDisplayHandler
{
public:
    struct UnbuiltGeometryInfo
    {
        unsigned __int64 m_hash;
        const hkReferencedObject* m_source;
        hkDisplayGeometryBuilder* m_builder;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141a94c80
template <>
hkServerDebugDisplayHandler::UnbuiltGeometryInfo& hkArray<hkServerDebugDisplayHandler::UnbuiltGeometryInfo, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkServerDebugDisplayHandler::UnbuiltGeometryInfo));
    return m_data[m_size++];
}
}   // namespace f4m_141a94c80

// @f4 0x141a94d20
namespace f4m_141a94d20 {
// src: PC_PDB_2019 0x141a94d20  
int FUN_141a94d20()
{
    return -1;
}
}   // namespace f4m_141a94d20

// @f4 0x141a94d30
namespace f4m_141a94d30 {
// src: PC_PDB_2019 0x141a94d30  int hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::FUN_141a94d30() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141a94d30() const;
};

int hkArrayBase::FUN_141a94d30() const
{
    return size;
}
}   // namespace f4m_141a94d30

// @f4 0x141a94d40
namespace f4m_141a94d40 {
// src: PC_PDB_2019 0x141a94d40

class Dummy;

struct hkContainerHeapAllocator
{
};

template <typename K, typename V>
struct hkMapPair
{
    K key;
    V value;
};

template <typename K, typename V>
class hkMapOperations
{
};

template <typename K, typename V, typename Ops, typename Alloc>
class hkMap
{
public:
    hkMapPair<K, V>* m_items;
};

template <typename K, typename V, typename Alloc>
class hkPointerMap
{
public:
    int getValue(Dummy* i) const
    {
        return (int)m_map.m_items[(int)i].value;
    }

private:
    hkMap<K, V, hkMapOperations<K, V>, Alloc> m_map;
};

template class hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>;
}   // namespace f4m_141a94d40

// @f4 0x141a94d50
namespace f4m_141a94d50 {
void FUN_1416dcc10();

void FUN_141a94d50(void)
{
    FUN_1416dcc10();
    return;
}
}   // namespace f4m_141a94d50

// @f4 0x141a94e10
namespace f4m_141a94e10 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141a94e10(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141a94e10

// @f4 0x141a94e20
namespace f4m_141a94e20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Dummy
{
    uint64_t* entries;
};

void FUN_141a94e20(Dummy* object, int index, int value)
{
    object->entries[index * 2 + 1] = value;
}
}   // namespace f4m_141a94e20

// @f4 0x141a94e40
namespace f4m_141a94e40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e02f38[];
void FUN_141941100(void*, void*, int);

void* FUN_141a94e40(Object* apArg1, void* apArg2)
{
    FUN_141941100(apArg1, apArg2, 0);
    apArg1->m0 = DAT_142e02f38;
    return apArg1;
}
}   // namespace f4m_141a94e40

// @f4 0x141a94e70
namespace f4m_141a94e70 {
// hkDisplaySerializeIStream::readQuadVector4: reads x, y, z of a vector and clears w.
// src: symbol map (?readQuadVector4@hkDisplaySerializeIStream@@QEAAXAEAVhkVector4f@@@Z)

class hkVector4f
{
public:
    float m_quad[4];
};

class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
};

class hkDisplaySerializeIStream : public hkIArchive
{
public:
    void readQuadVector4(hkVector4f& v);
};

void hkDisplaySerializeIStream::readQuadVector4(hkVector4f& v)
{
    readArrayGeneric(&v, 4, 3);
    v.m_quad[3] = 0.0f;
}
}   // namespace f4m_141a94e70

// @f4 0x141a94ea0
namespace f4m_141a94ea0 {
// src: PC_PDB_2019 0x141a94ea0
extern const float DAT_142c48d60;
class hkVector4f { public: __m128 q; };
class hkQuaternionf { public: __declspec(align(16)) float v[4]; };
class hkRotationf {
public:
  __declspec(align(16)) float m[12];
  void set(const hkQuaternionf& q);
};
class hkTransformf {
public:
  hkRotationf m_rotation;
  hkVector4f m_translation;
};
class hkIArchive {
public:
  void readArrayGeneric(void* p, int size, int count);
};
class hkDisplaySerializeIStream : public hkIArchive {
public:
  void readTransform(hkTransformf& t);
};
void hkDisplaySerializeIStream::readTransform(hkTransformf& t)
{
  hkVector4f trans;
  readArrayGeneric(&trans, 4, 3);
  ((float*)&trans)[3] = DAT_142c48d60;
  hkQuaternionf q;
  readArrayGeneric(&q, 4, 4);
  _mm_store_ps((float*)&t.m_translation, _mm_load_ps((float*)&trans));
  t.m_rotation.set(q);
}
}   // namespace f4m_141a94ea0

// @f4 0x141a94f10
namespace f4m_141a94f10 {
struct IntTriple_141a94f10
{
    int x;  
    int y;  
    int z;  
};
void FUN_1419413e0(void*,void**,int,int);

void FUN_141a94f10(void* stream, IntTriple_141a94f10* out)
{
    int value;

    FUN_1419413e0(stream, (void**)&value, 4, 1);
    out->x = value;

    FUN_1419413e0(stream, (void**)&value, 4, 1);
    out->y = value;

    FUN_1419413e0(stream, (void**)&value, 4, 1);
    out->z = value;
}
}   // namespace f4m_141a94f10

// @f4 0x141a94f90
namespace f4m_141a94f90 {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;  // 10
    hkArray<Triangle> m_triangles;   // 20
};

class hkIArchive {
public:
    void readArrayGeneric(void* buf, int elemSize, int arraySize);

    hkInt32 read32()
    {
        hkInt32 i;
        readArrayGeneric(&i, 4, 1);
        return i;
    }

    char pad00[0x20];
};

class hkDisplaySerializeIStream : public hkIArchive {
public:
    void readGeometry(hkGeometry& g);
    void readTriangle(hkGeometry::Triangle& t);
    void readVectorArray(hkArray<hkVector4f>& v);
};

// src: PC_PDB_2019 0x141a94f90
void hkDisplaySerializeIStream::readGeometry(hkGeometry& g)
{
    readVectorArray(g.m_vertices);
    int numTriangles = read32();
    for (int i = 0; i < numTriangles; i++) {
        readTriangle(*g.m_triangles.expandBy(1));
    }
}
}   // namespace f4m_141a94f90
