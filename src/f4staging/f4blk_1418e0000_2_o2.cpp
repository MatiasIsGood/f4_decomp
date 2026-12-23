// src/f4staging/f4blk_1418e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1418e20d0
namespace f4m_1418e20d0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PC_PDB_2019 0x1418e20d0
int FUN_1418e2210(const void*, int&);
namespace hkResource
{
    struct Import
    {
        const char* name;
        void** location;
    };
}

class hkPackfileSectionHeader
{
public:
    int getImportsSize() const { return m_endOffset - m_importsOffset; }  // src: Havok 2014.1 hkPackfileSectionHeader.h:70
    char pad0[0x28];
    hkInt32 m_importsOffset;
    hkInt32 m_endOffset;
};

extern const char* FUN_1418e21b0(const void* p, int& offset);

void FUN_1418e20d0(const hkPackfileSectionHeader* __restrict self, const void* sectionBegin,
    hkArray<hkResource::Import, hkContainerHeapAllocator>& importsOut)
{
    const void* cursor = static_cast<const void*>(
    reinterpret_cast<const char*>(sectionBegin) + self->m_importsOffset);
    for (int offset = 0; offset < self->getImportsSize(); )
    {
        int locationOffset = FUN_1418e2210(cursor, offset);
        if (locationOffset == -1)
            break;
        const char* __restrict name = FUN_1418e21b0(cursor, offset);
        hkResource::Import& entry = importsOut.expandOne();
        entry.name = name;
        entry.location = static_cast<void**>(hkAddByteOffset(const_cast<void*>(sectionBegin), locationOffset));
    }
}
}   // namespace f4m_1418e20d0

// @f4 0x1418e21b0
namespace f4m_1418e21b0 {
struct StringTableEntry_1418e21b0
{
    int32_t offset;
};

char* FUN_1418e21b0(char* base, StringTableEntry_1418e21b0* entry)
{
    int32_t offset = entry->offset;
    char* start = base + offset;
    uint32_t length = 0;

    if (*start != 0)
    {
        char* current = start;
        do
        {
            ++current;
            ++length;
        } while (*current != 0);
    }
    ++length;

    while ((length & 3) != 0)
        ++length;

    entry->offset = offset + length;
    return start;
}
}   // namespace f4m_1418e21b0

// @f4 0x1418e21f0
namespace f4m_1418e21f0 {
namespace hkResource {
// src: PC_PDB_2019 (hkResource::Import), 16 bytes
struct Import {
    uint8_t m_data[16];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1418e21f0
template void hkArrayUtil::construct<hkResource::Import>(hkResource::Import* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_1418e21f0

// @f4 0x1418e2200
namespace f4m_1418e2200 {
void FUN_1418e2200()
{
}
}   // namespace f4m_1418e2200

// @f4 0x1418e2210
namespace f4m_1418e2210 {
// src: PC_PDB_2019 0x1418e2210
//
// Anonymous-namespace helper: point at the next value of the given type in a
// packed buffer, step the running offset past it, and read the value.

namespace
{
	template <class T>
	T extractAndAdvance(const void* a_pData, int& a_off)
	{
		const T* at = (const T*)((const char*)a_pData + a_off);
		a_off += sizeof(T);
		return *at;
	}

	template int extractAndAdvance<int>(const void* a_pData, int& a_off);
}
}   // namespace f4m_1418e2210

// @f4 0x1418e2220
namespace f4m_1418e2220 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& FUN_1418e2220(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_1418e2220

// @f4 0x1418e2270
namespace f4m_1418e2270 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& FUN_1418e2270(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_1418e2270

// @f4 0x1418e22c0
namespace f4m_1418e22c0 {
class hkResource
{
public:
    struct Export
    {
        const char* name;
        void* data;
    };

    struct Import
    {
        const char* name;
        void** location;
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

// src: PC_PDB_2019 0x1418e22c0
template <>
hkResource::Export& hkArray<hkResource::Export, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkResource::Export));
    return m_data[m_size++];
}
}   // namespace f4m_1418e22c0

// @f4 0x1418e2310
namespace f4m_1418e2310 {
class hkResource
{
public:
    struct Export
    {
        const char* name;
        void* data;
    };

    struct Import
    {
        const char* name;
        void** location;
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

// src: PC_PDB_2019 0x1418e2310
template <>
hkResource::Import& hkArray<hkResource::Import, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkResource::Import));
    return m_data[m_size++];
}
}   // namespace f4m_1418e2310

// @f4 0x1418e2390
namespace f4m_1418e2390 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1418e2400(void* apThis);

void FUN_1418e2390(void* apThis)
{
	if (apThis)
		FUN_1418e2400(apThis);
}
}   // namespace f4m_1418e2390

// @f4 0x1418e23b0
namespace f4m_1418e23b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1418e23b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418e23b0

// @f4 0x1418e23c0
namespace f4m_1418e23c0 {
// src: REASONED 0x1418e23c0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbProjectStringData
{
public:
    hkbProjectStringData(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaultProjectStringDataName()
{
    hkbProjectStringData data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_1418e23c0

// @f4 0x1418e2400
namespace f4m_1418e2400 {
// src: PC_PDB_2019 0x1418e2400 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

extern char DAT_142dd31a8[];

void* FUN_1414b0100(void* self);
void* FUN_1414b01b0(void* self, hkFinishLoadedObjectFlag);

class hkbProjectStringData
{
public:
    hkbProjectStringData(hkFinishLoadedObjectFlag);

    void* vtable00;
    uint8_t pad08[0x8];
    uint8_t m_animationFilenames[0x10];   // 10 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_behaviorFilenames[0x10];   // 20 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_characterFilenames[0x10];   // 30 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_eventNames[0x10];   // 40 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_animationPath[0x8];   // 50 hkStringPtr
    uint8_t m_behaviorPath[0x8];   // 58 hkStringPtr
    uint8_t m_characterPath[0x8];   // 60 hkStringPtr
    uint8_t m_scriptsPath[0x8];   // 68 hkStringPtr
    uint8_t m_fullPathToSource[0x8];   // 70 hkStringPtr
    uint8_t m_rootPath[0x8];   // 78 hkStringPtr
};

hkbProjectStringData::hkbProjectStringData(hkFinishLoadedObjectFlag flag)
{
    ((void**)this)[0] = (void*)DAT_142dd31a8;
    FUN_1414b01b0(&m_animationPath, flag);
    FUN_1414b01b0(&m_behaviorPath, flag);
    FUN_1414b01b0(&m_characterPath, flag);
    FUN_1414b01b0(&m_scriptsPath, flag);
    FUN_1414b01b0(&m_fullPathToSource, flag);
    FUN_1414b0100(&m_rootPath);
}
}   // namespace f4m_1418e2400

// @f4 0x1418e2670
namespace f4m_1418e2670 {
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

void FUN_1418e2670(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418e2670

// @f4 0x1418e26c0
namespace f4m_1418e26c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t DAT_145b02960;

struct hkMemoryAllocator {
    virtual void f0();
    virtual void f1();
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkbProjectStringData {
public:
    virtual ~hkbProjectStringData();
    uint16_t m_propertyBag;
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

// src: PC_PDB_2019 0x1418e26c0
void* FUN_1418e26c0(hkbProjectStringData* self, unsigned int flags) {
    self->hkbProjectStringData::~hkbProjectStringData();
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xffff) ? 0x80 : memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_1418e26c0

// @f4 0x1418e2760
namespace f4m_1418e2760 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbProjectStringData : public hkReferencedObject
{
};

class hkbProjectData : public hkReferencedObject
{
public:
    void setStringData(hkbProjectStringData* stringData);

    uint64_t unk010;
    uint64_t unk018;
    hkRefPtr<hkbProjectStringData> m_stringData;
};

// src: PC_PDB_2019 0x1418e2760
void hkbProjectData::setStringData(hkbProjectStringData* stringData)
{
    m_stringData = stringData;
}
}   // namespace f4m_1418e2760

// @f4 0x1418e27f0
namespace f4m_1418e27f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd3200[];

Object* FUN_1418e27f0(Object* apArg1)
{
    apArg1->m0 = DAT_142dd3200;
    return apArg1;
}
}   // namespace f4m_1418e27f0

// @f4 0x1418e2800
namespace f4m_1418e2800 {
struct Obj_1418e2800 { unsigned char f; Obj_1418e2800(int e); };
Obj_1418e2800::Obj_1418e2800(int e) { f = (unsigned char)e; }
}   // namespace f4m_1418e2800

// @f4 0x1418e2810
namespace f4m_1418e2810 {
// src: PC_PDB_2019 0x1418e2810  hkRefPtr<hkbProjectStringData>::hkRefPtr<hkbProjectStringData>(hkFinishLoadedObjectFlag)
struct FUN_1418e2810
{
    FUN_1418e2810();
};

FUN_1418e2810::FUN_1418e2810()
{
}
}   // namespace f4m_1418e2810

// @f4 0x1418e2820
namespace f4m_1418e2820 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1418e2820(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1418e2820

// @f4 0x1418e2830
namespace f4m_1418e2830 {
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

struct hkRefPtr_1418e2830 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418e2830();
};

hkRefPtr_1418e2830::~hkRefPtr_1418e2830() {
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
}   // namespace f4m_1418e2830

// @f4 0x1418e2890
namespace f4m_1418e2890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};


extern unsigned char DAT_142c4a7c0[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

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
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_1418e2890(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1418e2890

// @f4 0x1418e28f0
namespace f4m_1418e28f0 {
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

void FUN_1418e28f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418e28f0

// @f4 0x1418e2940
namespace f4m_1418e2940 {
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

class Obj_1418e2940 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418e2940
template <>
void hkRefPtr<Obj_1418e2940>::operator=(Obj_1418e2940* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418e2940

// @f4 0x1418e29d0
namespace f4m_1418e29d0 {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x1418e29d0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Heap_1418e29d0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router_1418e29d0 {
    uint64_t f0[11];
    Heap_1418e29d0* m_heap;
};

struct hkRefObj_1418e29d0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1418e29d0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper_1418e29d0 {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    uint64_t f_pre0;
    uint64_t f_pre1;
    const hkRefObj_1418e29d0* m_nameReg;

    void* FUN_1418e29d0(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &DAT_142c4a7c0;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 48 : m_memSizeAndFlags;
            Router_1418e29d0* r = reinterpret_cast<Router_1418e29d0*>(TlsGetValue(DAT_145b02960));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call_1418e29d0(Wrapper_1418e29d0* w, uint32_t flags) {
    return w->FUN_1418e29d0(flags);
}
}   // namespace f4m_1418e29d0

// @f4 0x1418e2ac0
namespace f4m_1418e2ac0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    int m1c;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];
void FUN_1418e2b20(void*);

void FUN_1418e2ac0(Object* apArg1)
{
    FUN_1418e2b20(apArg1);
    int value2 = apArg1->m1c;
    apArg1->m18 = 0;
    if (value2 >= 0)
    {
        void* sectors = apArg1->m10;
        ((Object2*)DAT_14382a4d0)->vf4(sectors, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m1c = 0x80000000;
    (&apArg1->m10)[0] = 0;
}
}   // namespace f4m_1418e2ac0

// @f4 0x1418e2b20
namespace f4m_1418e2b20 {
// Havok 2014.1 hkArrayStreamWriter.h
class hkMemoryTrack
{
public:
	void clear();

	int m_numBytesPerSector;
	int m_numBytesLastSector;
	int m_numBytesRead;
	int m_numSectorsUnloaded;
	hkArray<hkUint8*> m_sectors;
};

// src: PC_PDB_2019 0x1418e2b20
void hkMemoryTrack::clear()
{
	for (int i = 0; i < m_sectors.getSize(); i++)
	{
		hkDeallocateChunk<hkUint8>(m_sectors[i], m_numBytesPerSector, HK_MEMORY_CLASS_ARRAY);
	}
	m_sectors.clearAndDeallocate();
	m_numBytesLastSector = m_numBytesPerSector;
	m_numBytesRead = 0;
	m_numSectorsUnloaded = 0;
}
}   // namespace f4m_1418e2b20

// @f4 0x1418e2bf0
namespace f4m_1418e2bf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// hkMemoryRouter::s_memoryRouter's TLS slot and hkContainerHeapAllocator::s_alloc.
extern unsigned long DAT_145b02960;
extern char DAT_14382a4d0;

struct hkMemoryAllocator_1418e2bf0 {
    virtual ~hkMemoryAllocator_1418e2bf0();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter_1418e2bf0 {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    hkMemoryAllocator_1418e2bf0* m_heap;
};

// hkArrayUtil::_reserveMore
void FUN_1414d7200(void* alloc, void* array, int sizeElem);
// hkString::memCpy
void FUN_1416550a0(void* dst, const void* src, int n);

struct hkArrayCharPtr_1418e2bf0 {
    char** m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(char* const& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            FUN_1414d7200(&DAT_14382a4d0, this, sizeof(char*));
        m_data[m_size++] = e;
    }
};

class hkMemoryTrack {
public:
    void write(const void* data, int numBytes);

    int m_numBytesPerBlock;
    int m_numBytesLastBlock;
    uint64_t unk08;
    hkArrayCharPtr_1418e2bf0 m_blocks;
};

// src: PC_PDB_2019 0x1418e2bf0
void hkMemoryTrack::write(const void* data, int numBytes)
{
    const char* cur = static_cast<const char*>(data);
    int bufIndex = m_blocks.m_size - 1;
    while (numBytes > 0)
    {
        int blockSize = m_numBytesPerBlock;
        int space = blockSize - m_numBytesLastBlock;
        if (space == 0)
        {
            hkMemoryRouter_1418e2bf0* router = static_cast<hkMemoryRouter_1418e2bf0*>(TlsGetValue(DAT_145b02960));
            char* block = static_cast<char*>(router->m_heap->blockAlloc(blockSize));
            m_blocks.pushBack(block);
            space = m_numBytesPerBlock;
            m_numBytesLastBlock = 0;
            bufIndex++;
        }
        char* dst = m_blocks.m_data[bufIndex] + m_numBytesLastBlock;
        if (numBytes > space)
        {
            FUN_1416550a0(dst, cur, space);
            numBytes -= space;
            cur += space;
            m_numBytesLastBlock = m_numBytesPerBlock;
        }
        else
        {
            FUN_1416550a0(dst, cur, numBytes);
            m_numBytesLastBlock += numBytes;
            break;
        }
    }
}
}   // namespace f4m_1418e2bf0

// @f4 0x1418e2d00
namespace f4m_1418e2d00 {
class hkMemoryTrack
{
public:
    int m_numBytesPerSector;
    int m_numBytesLastSector;
    int m_numBytesRead;
    int m_numSectorsUnloaded;
    hkArray<unsigned char*, hkContainerHeapAllocator> m_sectors;

    void unloadReadSectors();
};

// src: PC_PDB_2019 0x1418e2d00
void hkMemoryTrack::unloadReadSectors()
{
    int count = (m_numBytesRead - m_numBytesPerSector * m_numSectorsUnloaded) / m_numBytesPerSector;
    for (int i = 0; i < count; ++i)
    {
        int sectorSize = m_numBytesPerSector;
        unsigned char* sector = m_sectors[0];
        hkMemoryRouter::getInstance().heap().blockFree(sector, sectorSize);
        m_sectors.removeAtAndCopy(0);
        m_numSectorsUnloaded++;
    }
}
}   // namespace f4m_1418e2d00

// @f4 0x1418e2dc0
namespace f4m_1418e2dc0 {
// src: PC_PDB_2019 0x1418e2dc0

extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t DAT_145b02960;
}

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator DAT_14382a4d0;

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline void clearAndDeallocate() {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            hkMemoryAllocator& alloc = DAT_14382a4d0;
            alloc.bufFree(m_data, (cap & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkMemoryTrack {
public:
    void write(const void* data, int numBytes);
    void clear();
    void appendByMove(hkMemoryTrack* other);

    int m_sectorSize;
    int m_curOffset;
    void* m_unk08;
    hkArray<void*> m_sectors;
};

void hkMemoryTrack::appendByMove(hkMemoryTrack* other) {
    int numSectors = other->m_sectors.m_size;
    for (int i = 0; i < numSectors - 1; ++i) {
        void* sec = other->m_sectors.m_data[i];
        write(sec, other->m_sectorSize);
        int sectorSize = other->m_sectorSize;
        void** tls = (void**)TlsGetValue(DAT_145b02960);
        ((hkMemoryAllocator*)tls[11])->blockFree(sec, sectorSize);
    }
    if (numSectors != 0) {
        void* lastSec = other->m_sectors.m_data[numSectors - 1];
        write(lastSec, other->m_curOffset);
        int sectorSize = other->m_sectorSize;
        void** tls = (void**)TlsGetValue(DAT_145b02960);
        ((hkMemoryAllocator*)tls[11])->blockFree(lastSec, sectorSize);
    }
    other->m_sectors.clearAndDeallocate();
    other->clear();
}
}   // namespace f4m_1418e2dc0

// @f4 0x1418e2ef0
namespace f4m_1418e2ef0 {
// Havok 2014.1 hkArrayStreamWriter.h
class hkMemoryTrack
{
public:
	void read(void* data, int numBytes);

	int m_numBytesPerSector;
	int m_numBytesLastSector;
	int m_numBytesRead;
	int m_numSectorsUnloaded;
	hkArray<hkUint8*> m_sectors;
};

void FUN_1416550a0(void* dst, const void* src, int n);

// src: PC_PDB_2019 0x1418e2ef0
void hkMemoryTrack::read(void* data, int numBytes)
{
	int sectorIndex = m_numBytesRead / m_numBytesPerSector - m_numSectorsUnloaded;
	int offset = m_numBytesRead - (sectorIndex + m_numSectorsUnloaded) * m_numBytesPerSector;
	while (numBytes > 0)
	{
		int sectorSize = (sectorIndex < m_sectors.getSize() - 1) ? m_numBytesPerSector : m_numBytesLastSector;
		int numAvailable = sectorSize - offset;
		const hkUint8* src = m_sectors[sectorIndex] + offset;
		if (numBytes <= numAvailable)
		{
			FUN_1416550a0(data, src, numBytes);
			m_numBytesRead += numBytes;
			return;
		}
		FUN_1416550a0(data, src, numAvailable);
		m_numBytesRead += numAvailable;
		numBytes -= numAvailable;
		data = static_cast<hkUint8*>(data) + numAvailable;
		sectorIndex++;
		offset = 0;
	}
}
}   // namespace f4m_1418e2ef0

// @f4 0x1418e2fb0
namespace f4m_1418e2fb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1418e2b20(void*);

void FUN_1418e2fb0(Object* apArg1)
{
    FUN_1418e2b20(apArg1->m10);
}
}   // namespace f4m_1418e2fb0

// @f4 0x1418e2fc0
namespace f4m_1418e2fc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1418e2bf0(void*, void*, int);

int FUN_1418e2fc0(Object* apArg1, void* apArg2, int apArg3)
{
    FUN_1418e2bf0(apArg1->m10, apArg2, apArg3);
    return apArg3;
}
}   // namespace f4m_1418e2fc0

// @f4 0x1418e2fe0
namespace f4m_1418e2fe0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
};

extern unsigned char DAT_142dd35d8[];

Object* FUN_1418e2fe0(Object* apArg1, void* apArg2, int apArg3, unsigned char apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m1c = apArg3;
    apArg1->m0 = DAT_142dd35d8;
    apArg1->m10 = apArg2;
    apArg1->m18 = 0xffffffff;
    apArg1->m20 = apArg4;
    return apArg1;
}
}   // namespace f4m_1418e2fe0
