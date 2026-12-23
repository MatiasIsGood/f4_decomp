// src/f4staging/f4blk_141740000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14174c000
namespace f4m_14174c000 {
// addr: 0x14174c000
// src: reasoned name -- Havok array push-back for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct Pair16_14174c000
{
    uint64_t first;
    uint64_t second;
};

struct hkArray_14174c000
{
    Pair16_14174c000* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void FUN_14174c000(hkArray_14174c000* array, hkMemoryAllocator& allocator, const Pair16_14174c000* value)
{
    if (array->size == (int32_t)(array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(allocator, array, sizeof(Pair16_14174c000));

    Pair16_14174c000* slot = array->data + array->size;
    if (slot != 0)
        *slot = *value;

    array->size++;
}
}   // namespace f4m_14174c000

// @f4 0x14174c070
namespace f4m_14174c070 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
};

void FUN_14174abb0(void*, int);

void FUN_14174c070(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        FUN_14174abb0(apArg1->m10, apArg1->m18);
        apArg1->m20 = 0;
        apArg1->m28 = 0;
    }
}
}   // namespace f4m_14174c070

// @f4 0x14174c0a0
namespace f4m_14174c0a0 {
// src: PC_PDB_2019 (hkResource), 16 bytes
class hkResource {
public:
    virtual void callDestructors();
};

// A plain resource has no destructors to run.
// src: PC_PDB_2019 0x14174c0a0
void hkResource::callDestructors()
{
}
}   // namespace f4m_14174c0a0

// @f4 0x14174c0b0
namespace f4m_14174c0b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_14174c0b0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14174c0b0

// @f4 0x14174c0c0
namespace f4m_14174c0c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_14174c0c0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14174c0c0

// @f4 0x14174c0d0
namespace f4m_14174c0d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_14174c0d0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14174c0d0

// @f4 0x14174c0e0
namespace f4m_14174c0e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_14174c0e0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14174c0e0

// @f4 0x14174c0f0
namespace f4m_14174c0f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c0f0)

struct hkMemoryAllocator_14174c0f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14174c0f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_14174c0f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174c0f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174c0f0<Elem_14174c0f0>;
}   // namespace f4m_14174c0f0

// @f4 0x14174c150
namespace f4m_14174c150 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c150)

struct hkMemoryAllocator_14174c150 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14174c150 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14174c150 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174c150*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174c150<Elem_14174c150>;
}   // namespace f4m_14174c150

// @f4 0x14174c1b0
namespace f4m_14174c1b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c1b0)

struct hkMemoryAllocator_14174c1b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14174c1b0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14174c1b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174c1b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174c1b0<Elem_14174c1b0>;
}   // namespace f4m_14174c1b0

// @f4 0x14174c210
namespace f4m_14174c210 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c210)

struct hkMemoryAllocator_14174c210 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14174c210 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_14174c210 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174c210*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174c210<Elem_14174c210>;
}   // namespace f4m_14174c210

// @f4 0x14174c2c0
namespace f4m_14174c2c0 {
struct GlobalObject_1417487e0;

struct Item_14174c2c0;

struct Resolver_14174c2c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual Item_14174c2c0* unk28(void* arg);
};

struct Provider_14174c2c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual Resolver_14174c2c0* unk28();
};

struct Source_14174c2c0 {
    uint8_t unk00[0x20];         
    void* location;              
    void* key;                   
};

struct Context_14174c2c0 {
    uint8_t unk00;               
};

extern GlobalObject_1417487e0* DAT_145b02b90;

uint8_t* FUN_1414ff470(Item_14174c2c0* first, Context_14174c2c0* context, Item_14174c2c0* second);

void* FUN_14174c2c0(Source_14174c2c0* source, void* arg)
{
    if (arg != 0)
    {
        Resolver_14174c2c0* resolver = (*reinterpret_cast<Provider_14174c2c0**>(&DAT_145b02b90))->unk28();
        Item_14174c2c0* firstItem = resolver->unk28(source->key);
        Item_14174c2c0* secondItem = resolver->unk28(arg);
        if (firstItem != 0 && secondItem != 0)
        {
            Context_14174c2c0 context;
            if (*FUN_1414ff470(secondItem, &context, firstItem) == 0)
                return 0;
        }
    }
    return source->location;
}
}   // namespace f4m_14174c2c0

// @f4 0x14174c360
namespace f4m_14174c360 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_14174c360(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_14174c360

// @f4 0x14174c370
namespace f4m_14174c370 {
struct Record_14174c370
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
};
unsigned int FUN_14174c370(const Record_14174c370* record)
{
    return record->unk28 - record->unk24;
}
}   // namespace f4m_14174c370

// @f4 0x14174c380
namespace f4m_14174c380 {
struct Record_14174c380
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
};
unsigned int FUN_14174c380(const Record_14174c380* record)
{
    return record->unk24 - record->unk20;
}
}   // namespace f4m_14174c380

// @f4 0x14174c390
namespace f4m_14174c390 {
struct Record_14174c390
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
};
unsigned int FUN_14174c390(const Record_14174c390* record)
{
    return record->unk20 - record->unk1c;
}
}   // namespace f4m_14174c390

// @f4 0x14174c3a0
namespace f4m_14174c3a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14174ab20(void*, void*, void*);

void FUN_14174c3a0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_14174ab20(apArg1->m10, apArg3, apArg2);
}
}   // namespace f4m_14174c3a0

// @f4 0x14174c3c0
namespace f4m_14174c3c0 {
struct Record_14174c3c0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};
unsigned int FUN_14174c3c0(const Record_14174c3c0* record)
{
    return record->unk2c - record->unk28;
}
}   // namespace f4m_14174c3c0

// @f4 0x14174c3d0
namespace f4m_14174c3d0 {
// src: PC_PDB_2019 0x14174c3d0
struct hkPackfileSectionHeader
{
    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
    char m_pad[16];
};

int FUN_14174c3d0(const hkPackfileSectionHeader* header)
{
    return header->m_globalFixupsOffset - header->m_localFixupsOffset;
}
}   // namespace f4m_14174c3d0

// @f4 0x14174c3e0
namespace f4m_14174c3e0 {
const char* FUN_14174c3e0()
{
    return "hkNativeResource";
}
}   // namespace f4m_14174c3e0

// @f4 0x14174c3f0
namespace f4m_14174c3f0 {
// src: PC_PDB_2019 0x14174c3f0  int hkArrayBase<hkPackfileSectionHeader>::FUN_14174c3f0() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_14174c3f0() const;
};

int hkArrayBase::FUN_14174c3f0() const
{
    return size;
}
}   // namespace f4m_14174c3f0

// @f4 0x14174c400
namespace f4m_14174c400 {
// src: PC_PDB_2019 0x14174c400  int hkArrayBase<hkPackfileSectionHeader>::FUN_14174c400() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_14174c400() const;
};

int hkArrayBase::FUN_14174c400() const
{
    return size;
}
}   // namespace f4m_14174c400

// @f4 0x14174c410
namespace f4m_14174c410 {
// FUN_14174c410: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_14174c410(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_14174c410(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_14174c410(const uint64_t& t);
}   // namespace f4m_14174c410

// @f4 0x14174c470
namespace f4m_14174c470 {
struct UShortArray_141748180;

struct TwoQwordEntry_14174c470
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_14174c470
{
    TwoQwordEntry_14174c470* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,UShortArray_141748180*,uint32_t);

void FUN_14174c470(TwoQwordEntryArray_14174c470* array, const TwoQwordEntry_14174c470* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (UShortArray_141748180*)array, 0x10);

    TwoQwordEntry_14174c470* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_14174c470

// @f4 0x14174c4d0
namespace f4m_14174c4d0 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(unsigned char* allocator, Array* array, int entrySize);

void FUN_14174c4d0(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace f4m_14174c4d0

// @f4 0x14174c530
namespace f4m_14174c530 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_14174c530 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_14174c530 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14174c530
template <>
void hkArray<Elem_14174c530, Alloc_14174c530>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14174c530::get(), this, newCap, static_cast<int>(sizeof(Elem_14174c530)));
    }
    m_size = n;
}
}   // namespace f4m_14174c530

// @f4 0x14174c590
namespace f4m_14174c590 {
void FUN_14174c590(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_14174c590

// @f4 0x14174c5c0
namespace f4m_14174c5c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_14174c5c0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
}   // namespace f4m_14174c5c0

// @f4 0x14174c5d0
namespace f4m_14174c5d0 {
extern unsigned char DAT_145b069e0[];

void* FUN_14174c5d0()
{
    return DAT_145b069e0;
}
}   // namespace f4m_14174c5d0

// @f4 0x14174c5e0
namespace f4m_14174c5e0 {
void FUN_1418e27f0(void* flag);

void FUN_14174c5e0(void* thisPtr)
{
    if (thisPtr != nullptr)
    {
        FUN_1418e27f0(thisPtr);
    }
}
}   // namespace f4m_14174c5e0

// @f4 0x14174c600
namespace f4m_14174c600 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_14174c600(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_14174c600

// @f4 0x14174c610
namespace f4m_14174c610 {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag_141de5db0
{
    int m_finishing;
};

struct Geometry_141de5db0
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void FUN_1418e27f0(Geometry_141de5db0* self, hkFinishLoadedObjectFlag_141de5db0 flag);
}

void* FUN_14174c610()
{
    hkFinishLoadedObjectFlag_141de5db0 flag = {0};
    Geometry_141de5db0 obj;
    FUN_1418e27f0(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_14174c610

// @f4 0x14174c640
namespace f4m_14174c640 {
extern unsigned char DAT_145b06ab0[];

void* FUN_14174c640()
{
    return DAT_145b06ab0;
}
}   // namespace f4m_14174c640

// @f4 0x14174c650
namespace f4m_14174c650 {
extern unsigned char DAT_145b06a60[];

void* FUN_14174c650()
{
    return DAT_145b06a60;
}
}   // namespace f4m_14174c650

// @f4 0x14174c660
namespace f4m_14174c660 {
void FUN_141748e80(void* param);

void FUN_14174c660(void* param)
{
    if (param != nullptr)
    {
        FUN_141748e80(param);
    }
}
}   // namespace f4m_14174c660

// @f4 0x14174c680
namespace f4m_14174c680 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};


void FUN_1414b01c0(void*);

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

void FUN_14174c680(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    FUN_1414b01c0(&apArg1->m8);
    FUN_1414b01c0(apArg1);
}
}   // namespace f4m_14174c680

// @f4 0x14174c6f0
namespace f4m_14174c6f0 {
void FUN_141748c50(void* param);

void FUN_14174c6f0(void* param)
{
    if (param != nullptr)
    {
        FUN_141748c50(param);
    }
}
}   // namespace f4m_14174c6f0

// @f4 0x14174c710
namespace f4m_14174c710 {
// src: PC_PDB_2019 0x14174c710
// The reflection cleanup invokes the object's scalar deleting destructor with
// the "keep allocation" flag cleared.
extern "C" void FUN_14174c860(void* p, int flags);

void FUN_14174c710(void* p)
{
    FUN_14174c860(p, 0);
}
}   // namespace f4m_14174c710

// @f4 0x14174c820
namespace f4m_14174c820 {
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

void FUN_14174c820(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_14174c820

// @f4 0x14174c980
namespace f4m_14174c980 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dbce88[];

void* FUN_14174c980(Object* apArg1)
{
    apArg1->m0 = DAT_142dbce88;
    return DAT_142dbce88;
}
}   // namespace f4m_14174c980

// @f4 0x14174c9a0
namespace f4m_14174c9a0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1(int);
};

struct Object2
{
    int m0; // +0x0
};


void FUN_14174c9a0(Object* apArg1, Object2* apArg2)
{
    apArg1->vf1(apArg2->m0);
}
}   // namespace f4m_14174c9a0

// @f4 0x14174c9c0
namespace f4m_14174c9c0 {
namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

// src: PC_PDB_2019 0x14174c9c0
void* hkMemoryAllocator::bufRealloc(void* pold, int oldNumBytes, int& reqBytesInOut)
{
    void* pnew = bufAlloc(reqBytesInOut);
    if (pnew)
    {
        int n = oldNumBytes < reqBytesInOut ? oldNumBytes : reqBytesInOut;
        hkMemUtil::memCpy(pnew, pold, n);
    }
    bufFree(pold, oldNumBytes);
    return pnew;
}
}   // namespace f4m_14174c9c0

// @f4 0x14174ca40
namespace f4m_14174ca40 {
// src: PC_PDB_2019 0x14174ca40
// Allocates numPtrs blocks of blockSize bytes and stores them in ptrsOut.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);
};

void hkMemoryAllocator::blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize)
{
    for (int i = 0; i < numPtrs; ++i)
    {
        ptrsOut[i] = blockAlloc(blockSize);
    }
}
}   // namespace f4m_14174ca40

// @f4 0x14174cab0
namespace f4m_14174cab0 {
struct Receiver_14174cab0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* item, int value) = 0;
};

void FUN_14174cab0(Receiver_14174cab0* receiver, void** items, uint32_t count, int value)
{
    if ((int)count <= 0)
        return;

    void** cursor = items;
    size_t remaining = count;

    do {
        void* item = *cursor;
        if (item != 0)
            receiver->unk10(item, value);
        cursor += 1;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_14174cab0

// @f4 0x14174cb30
namespace f4m_14174cb30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern const uint16_t DAT_142dc3b20[];

uint16_t FUN_14174cb30(uint8_t index)
{
    return DAT_142dc3b20[index];
}
}   // namespace f4m_14174cb30

// @f4 0x14174cb40
namespace f4m_14174cb40 {
struct hkOstream;

struct hkOstream
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};


extern unsigned char DAT_142dc3d28[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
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

void* FUN_14174cb40(hkOstream* apThis, void* sw)
{
    apThis->m8 = 0xffff0001;
    apThis->m0 = DAT_142dc3d28;
    if (sw != 0)
    {
        HkAddReference(sw);
    }
    apThis->m10 = sw;
    return apThis;
}
}   // namespace f4m_14174cb40

// @f4 0x14174cba0
namespace f4m_14174cba0 {
// src: PC_PDB_2019 0x14174cba0
class __declspec(novtable) hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() { m_countAndSize = (long)0xFFFF0001; }
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefNew
{
public:
    explicit hkRefNew(T* t) : m_pntr(t) {}
    T* stealOwnership() { T* p = m_pntr; m_pntr = 0; return p; }
    T* m_pntr;
};

template <class T> class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    void operator=(hkRefNew<T> rp)
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.stealOwnership();
    }
    T* m_pntr;
};

class hkStreamWriter : public hkReferencedObject {};

class hkFileSystem
{
public:
    enum OpenFlags { OPEN_DEFAULT = 3 };
    virtual ~hkFileSystem();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual hkRefNew<hkStreamWriter> openWriter(const char* name, OpenFlags flags); // slot 5
};
extern hkFileSystem* DAT_145b03138; // hkSingleton<hkFileSystem>::s_instance

class hkOstream : public hkReferencedObject
{
public:
    hkOstream(const char* filename);
    virtual ~hkOstream();
    hkRefPtr<hkStreamWriter> m_writer;
};

hkOstream::hkOstream(const char* filename)
{
    m_writer = DAT_145b03138->openWriter(filename, hkFileSystem::OPEN_DEFAULT);
}
}   // namespace f4m_14174cba0

// @f4 0x14174cd20
namespace f4m_14174cd20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142dc3d28[];
void* FUN_14174d900(void*, void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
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

Object* FUN_14174cd20(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = DAT_142dc3d28;
    apArg1->m10 = 0;
    Object2* result = (Object2*)(TlsGetValue(DAT_145b02960, apArg2));
    void* result2 = result->m58->vf1(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = FUN_14174d900(result2, apArg2, 0 + 1);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace f4m_14174cd20

// @f4 0x14174ceb0
namespace f4m_14174ceb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dc3d28[];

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

void* FUN_14174ceb0(Object* apArg1)
{
    apArg1->m0 = DAT_142dc3d28;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14174ceb0

// @f4 0x14174cf30
namespace f4m_14174cf30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object3* vf4(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};

struct Object4
{
    unsigned char m0; // +0x0
};


void* FUN_14174cf30(Object* apArg1, Object4* apArg2)
{
    __int64 tmp;
    if (apArg1->m10 != 0)
    {
        if (apArg1->m10->vf4(&tmp)->m0 != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_14174cf30

// @f4 0x14174cf70
namespace f4m_14174cf70 {
extern const char DAT_142dc3e3c[];

struct Context_14174cf70
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void FUN_1416547a0(void* buffer, unsigned int size, const char* format, void* arg);
void FUN_14174d830(void* owner, void* buffer);

Context_14174cf70* FUN_14174cf70(Context_14174cf70* context, void* arg)
{
    char buffer[0x2750 - 0x28];

    FUN_1416547a0(buffer, sizeof(buffer), DAT_142dc3e3c, arg);
    FUN_14174d830(context->unk10, buffer);

    return context;
}
}   // namespace f4m_14174cf70

// @f4 0x14174cfc0
namespace f4m_14174cfc0 {
// src: Havok 2014.1.0 SDK, Common/Base/System/Io/OStream/hkOStream.h, Common/Base/System/Io/Writer/hkStreamWriter.h,
// Common/Base/Object/hkBaseObject.h, Common/Base/Object/hkReferencedObject.h, Common/Base/Types/hkRefPtr.h and
// hkRefPtr.inl, Common/Base/Types/hkBaseTypes.h

typedef unsigned int hkUint32;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

template <class TYPE>
class hkRefPtr
{
public:
    TYPE* val() const { return m_pntr; }
    operator TYPE*() const { return val(); }

private:
    TYPE* m_pntr;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
private:
    hkUint32 m_memSizeAndRefCount;
};

class hkStreamWriter;

// writeString(hkStreamWriter*, const char*), file-static in hkOStream (src: PDB 1.10.155)
void FUN_14174d830(hkStreamWriter* sb, const char* s);

class hkOstream : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x14174cfc0
    hkOstream& operator<<(hkBool b);

protected:
    hkRefPtr<hkStreamWriter> m_writer;
};

// src: PC_PDB_2019 0x14174cfc0 (function name)
// src: PDB 1.10.155 (parameter names)
hkOstream& hkOstream::operator<<(hkBool b)
{
    FUN_14174d830(m_writer, b ? "true" : "false");
    return *this;
}
}   // namespace f4m_14174cfc0
