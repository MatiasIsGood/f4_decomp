// src/f4staging/f4blk_141fb0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141fb1020
namespace f4m_141fb1020 {
// A Havok memory allocator.  src: modding community (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t numBytes);
    virtual void blockFree(void* p, int32_t numBytes);
    virtual void* bufAlloc(int32_t& reqNumBytes);
    virtual void bufFree(void* p, int32_t numBytes);
};

// A 0x128-byte Havok element with an out-of-line destructor.
struct BigElement;
void FUN_141fb0da0(BigElement* element);

struct BigElement {
    ~BigElement() { FUN_141fb0da0(this); }

    uint8_t unk00[0x128];
};

// A Havok array of big elements.  src: modding community (hkArray)
struct BigElementArray {
    void FUN_141fb1020(hkMemoryAllocator& allocator);

    BigElement* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// Destroys every element (last first), frees the storage and resets the array.
void BigElementArray::FUN_141fb1020(hkMemoryAllocator& allocator) {
    BigElement* elements = data;
    for (int32_t i = size - 1; i >= 0; --i) {
        elements[i].~BigElement();
    }
    size = 0;
    if (capacityAndFlags >= 0) {
        allocator.bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(BigElement)));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141fb1020

// @f4 0x141fb10b0
namespace f4m_141fb10b0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
class hclBufferUsageTracker {
public:
    // class key unknown (no RTTI)
    struct BufferTracker {
        uint8_t data[0x128];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<hclBufferUsageTracker::BufferTracker>::_reserve(hkMemoryAllocator& allocator, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::FUN_1414d7140(allocator, this, newCapacity, sizeof(hclBufferUsageTracker::BufferTracker));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141fb10b0

// @f4 0x141fb11e0
namespace f4m_141fb11e0 {
class hclBufferUsageTracker
{
public:
    struct BufferTracker
    {
        ~BufferTracker();
        char data[0x128];
    };
};

template <class T> class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141fb11e0
template <class T> void hkArrayBase<T>::clear()
{
    T* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~T();
    m_size = 0;
}

template void hkArrayBase<hclBufferUsageTracker::BufferTracker>::clear();
}   // namespace f4m_141fb11e0

// @f4 0x141fb1240
namespace f4m_141fb1240 {
// src: PC_PDB_2019 0x141fb1240
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

namespace hclBufferUsageTracker
{
	class BufferTracker
	{
	public:
		~BufferTracker();

		char m_pad[296];
	};
}

template <typename T, typename A>
class hkArrayOut_141fb1240
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141fb1240();
};

// src: PC_PDB_2019 0x141fb1240
template <typename T, typename A>
hkArrayOut_141fb1240<T, A>::~hkArrayOut_141fb1240()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141fb1240<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator>::~hkArrayOut_141fb1240();
}   // namespace f4m_141fb1240

// @f4 0x141fb1540
namespace f4m_141fb1540 {
class hkBitField
{
public:
    hkArray<hkUint32> m_words;
    int m_numBits;
    void set(int bit) { m_words[bit >> 5] |= _rotl(1u, bit); }
    bool get(int bit) const { return ((m_words[bit >> 5] >> (bit & 31)) & 1) != 0; }
};
class hclTransformSetUsage
{
public:
    enum Component { TRANSFORM, INVERSE_TRANSPOSE };
    struct TransformTracker
    {
        hkBitField m_read, m_readBeforeWrite, m_written;
    };
};
class hclClothData;
class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_componentTrackers[2];
    };
    const hclClothData* m_clothData;
    hkArray<ComponentTransformTrackers> m_transformSetTransformUsage;
    void flagAllTransformsRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component);
};
// src: PC_PDB_2019 0x141fb1540
void hclTransformSetUsageTracker::flagAllTransformsRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component)
{
    hclTransformSetUsage::TransformTracker& tracker = m_transformSetTransformUsage[transformSetIndex].m_componentTrackers[component];
    const int count = tracker.m_readBeforeWrite.m_numBits;
    int i = 0;
    unsigned int mask = 1;
    for (; i < count; ++i, mask = _rotl(mask, 1))
    {
        tracker.m_read.m_words[i >> 5] |= mask;
        if (!tracker.m_written.get(i))
            tracker.m_readBeforeWrite.m_words[i >> 5] |= mask;
    }
}


}   // namespace f4m_141fb1540

// @f4 0x141fb15e0
namespace f4m_141fb15e0 {
struct Cell_141fb15e0
{
    char pad00[0x30];
    uint32_t* data;     // 0x30
    int count;          // 0x38
    char pad3c[0x48 - 0x3c];
};

struct Grid_141fb15e0
{
    void FUN_141fb15e0(int a, int b);

    char pad00[8];
    Cell_141fb15e0* cells;  // 0x08
};

void Grid_141fb15e0::FUN_141fb15e0(int a, int b)
{
    Cell_141fb15e0* cell = &cells[(int64_t)b + (int64_t)a * 2];
    uint32_t* p = cell->data;
    int n = cell->count;
    while (--n >= 0)
        *p++ = 0xFFFFFFFF;
}
}   // namespace f4m_141fb15e0

// @f4 0x141fb1620
namespace f4m_141fb1620 {
// Stand-in layout for the owning table: entries follow a pointer at +0x08.
struct BitTableEntry {
    uint32_t* bitsA;     // +0x00
    uint8_t   unk08[0x10];
    uint32_t* bitsB;     // +0x18
    uint8_t   unk20[0x10];
    uint32_t* bitsC;     // +0x30
    uint8_t   unk38[0x10];
};

class BitTableHolder {
public:
    uint8_t        unk00[8];
    BitTableEntry* entries;   // +0x08

    void FUN_141fb1620(int x, int bit, int y);
};

void BitTableHolder::FUN_141fb1620(int x, int bit, int y)
{
    long long idx = (long long)y + 2 * (long long)x;
    BitTableEntry* e = &entries[idx];
    long long word = (long long)bit >> 5;
    uint32_t mask = 1u << (bit & 31);
    e->bitsA[word] |= mask;
    if (!((e->bitsC[word] >> (bit & 31)) & 1)) {
        e->bitsB[word] |= mask;
    }
}
}   // namespace f4m_141fb1620

// @f4 0x141fb1680
namespace f4m_141fb1680 {
void FUN_141fb1680(int64_t argument1,int argument2,int argument3,int argument4)
{
  uint32_t *value1;

  value1 = (uint32_t *)(*(int64_t *)
                      (*(int64_t *)(argument1 + 8) + 0x30 +
                       ((int64_t)argument4 + (int64_t)argument2 * 2) * 0x48) +
                      ((int64_t)argument3 >> 5) * 4);
  *value1 = *value1 | 1 << (argument3 & 0x1f);
  return;
}
}   // namespace f4m_141fb1680

// @f4 0x141fb16c0
namespace f4m_141fb16c0 {
__int64 FUN_141fb16c0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141fb16c0

// @f4 0x141fb18d0
namespace f4m_141fb18d0 {
// src: PC_PDB_2019 0x141fb18d0

template <typename ARRAY>
struct hkBitFieldStorage
{
    ARRAY m_storage;  // 0x00
    int m_numBits;    // 0x10

    hkBitFieldStorage& operator=(hkBitFieldStorage const& other);
};

typedef hkBitFieldStorage< hkArray<unsigned int, hkContainerHeapAllocator> > BitStorage;

struct hclTransformSetUsage
{
    enum Component
    {
        COMPONENT_0 = 0,
        COMPONENT_1 = 1
    };

    struct TransformTracker
    {
        BitStorage m_read;             // 0x00
        BitStorage m_readBeforeWrite;  // 0x18
        BitStorage m_written;          // 0x30
    }; // 0x48

    unsigned char m_perComponentFlags[2];                                                 // 0x00
    char m_pad02[6];                                                                      // 0x02
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;  // 0x08
};

class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_trackers[2]; // 0x00..0x90
    }; // 0x90

protected:
    const void* m_clothData;                                                                    // 0x00
    hkArray<ComponentTransformTrackers, hkContainerHeapAllocator> m_transformSetTransformUsage;  // 0x08

    hkBool isRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;
    hkBool isWritten(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;
    hkBool isReadBeforeWrite(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;

    void getTransformSetUsageResult(unsigned int transformSetIndex, hclTransformSetUsage& transformSetUsageOut) const;
};

namespace FUN_141fb1b50
{
    struct Tracker
    {
        hkBool isWrittenBeforeRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;
    };
}

void hclTransformSetUsageTracker::getTransformSetUsageResult(unsigned int transformSetIndex, hclTransformSetUsage& transformSetUsageOut) const
{
    for (int component = 0; component < 2; ++component)
    {
        hclTransformSetUsage::Component which = (hclTransformSetUsage::Component)component;

        unsigned char flags = 0;
        if (isRead(transformSetIndex, which))
            flags |= 1;
        if (isWritten(transformSetIndex, which))
            flags |= 2;
        if (isReadBeforeWrite(transformSetIndex, which))
            flags |= 8;
        if (((const FUN_141fb1b50::Tracker*)this)->isWrittenBeforeRead(transformSetIndex, which))
            flags |= 4;

        transformSetUsageOut.m_perComponentFlags[component] = flags;

        const hclTransformSetUsage::TransformTracker& src =
            m_transformSetTransformUsage[transformSetIndex].m_trackers[component];
        hclTransformSetUsage::TransformTracker& dst = transformSetUsageOut.m_perComponentTransformTrackers[component];

        dst.m_read = src.m_read;
        dst.m_readBeforeWrite = src.m_readBeforeWrite;
        dst.m_written = src.m_written;
    }
}
}   // namespace f4m_141fb18d0

// @f4 0x141fb1a00
namespace f4m_141fb1a00 {
// FUN_141fb1a00: reports whether any bit is set in the bit set for (a_row, a_column) (two
// columns per row).

struct AnyResult
{
    bool any;
};

struct BitSetEntry
{
    unsigned int* bits;
    unsigned char pad08[0x8];
    int bitCount;
    unsigned char pad14[0x34];
};

struct BitSetGrid
{
    AnyResult FUN_141fb1a00(int a_row, int a_column) const;

    void* unk00;
    BitSetEntry (*entries)[2];
};

AnyResult BitSetGrid::FUN_141fb1a00(int a_row, int a_column) const
{
    AnyResult result;
    const BitSetEntry& entry = entries[a_row][a_column];
    for (int i = 0; i < entry.bitCount; ++i) {
        if ((entry.bits[i >> 5] >> (i & 0x1f)) & 1) {
            result.any = true;
            return result;
        }
    }
    result.any = false;
    return result;
}
}   // namespace f4m_141fb1a00

// @f4 0x141fb1a70
namespace f4m_141fb1a70 {
struct Sub48 {
    uint8_t unk00[0x18];
    uint32_t* bits;
    uint8_t unk20[0x08];
    int32_t bitCount;
    uint8_t unk2C[0x1C];
};

struct Obj {
    uint8_t unk00[0x08];
    Sub48* subs;

    bool* FUN_141fb1a70(bool* out, int row, int col);
};

// src: reasoned from disassembly
bool* Obj::FUN_141fb1a70(bool* out, int row, int col) {
    Sub48* s = &subs[(int64_t)row * 2 + (int64_t)col];
    int32_t n = s->bitCount;
    for (int32_t i = 0; i < n; ++i) {
        if ((s->bits[i >> 5] >> (i & 0x1f)) & 1) {
            *out = true;
            return out;
        }
    }
    *out = false;
    return out;
}
}   // namespace f4m_141fb1a70

// @f4 0x141fb1ae0
namespace f4m_141fb1ae0 {
struct Sub48 {
    uint8_t unk00[0x30];
    uint32_t* bits;
    uint8_t unk38[0x08];
    int32_t bitCount;
    uint8_t unk44[0x04];
};

struct Obj {
    uint8_t unk00[0x08];
    Sub48* subs;

    bool* FUN_141fb1ae0(bool* out, int row, int col);
};

// src: reasoned from disassembly
bool* Obj::FUN_141fb1ae0(bool* out, int row, int col) {
    Sub48* s = &subs[(int64_t)row * 2 + (int64_t)col];
    int32_t n = s->bitCount;
    for (int32_t i = 0; i < n; ++i) {
        if ((s->bits[i >> 5] >> (i & 0x1f)) & 1) {
            *out = true;
            return out;
        }
    }
    *out = false;
    return out;
}
}   // namespace f4m_141fb1ae0

// @f4 0x141fb1b50
namespace f4m_141fb1b50 {
struct Result_141fb1b50 {
    bool value;
    Result_141fb1b50(bool v) : value(v) {}
};

struct Cell_141fb1b50 {
    char pad[0x30];
    uint32_t* bits;
    char pad2[0x40 - 0x38];
    int count;
    char pad3[72 - 0x44];
};

struct Grid_141fb1b50 {
    char pad[8];
    Cell_141fb1b50* cells;

    Result_141fb1b50 FUN_141fb1b50(int a, int b);
};

Result_141fb1b50 Grid_141fb1b50::FUN_141fb1b50(int a, int b)
{
    Cell_141fb1b50* cell = &cells[(int64_t)b + (int64_t)a * 2];
    for (int i = 0; i < cell->count; ++i) {
        if (!((cell->bits[i >> 5] >> (i & 31)) & 1))
            return Result_141fb1b50(false);
    }
    return Result_141fb1b50(true);
}
}   // namespace f4m_141fb1b50

// @f4 0x141fb1bb0
namespace f4m_141fb1bb0 {
struct Element_141fb1bb0
{
    uint64_t unk00;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t unk10;      
    uint32_t unk14;      
    uint64_t unk18;      
    uint32_t unk20;      
    uint32_t unk24;      
    uint32_t unk28;      
    uint64_t unk2c;      
    uint32_t unk34;      
    uint32_t unk38;      
    uint32_t unk3c;      
};

void FUN_141fb1bb0(Element_141fb1bb0* elements, int count)
{
    if (count <= 0)
        return;

    uint64_t n = (uint32_t)count;
    do
    {
        if (elements != 0)
        {
            int inner = 1;
            uint8_t* p = (uint8_t*)elements + 0x24;
            do
            {
                --inner;
                *(uint64_t*)(p - 0x24) = 0;
                *(uint32_t*)(p - 0x1c) = 0;
                *(uint32_t*)(p - 0x18) = 0x80000000;
                *(uint32_t*)(p - 0x14) = 0;
                *(uint64_t*)(p - 0xc) = 0;
                *(uint32_t*)(p - 4) = 0;
                *(uint32_t*)(p) = 0x80000000;
                *(uint32_t*)(p + 4) = 0;
                *(uint64_t*)(p + 0xc) = 0;
                *(uint32_t*)(p + 0x14) = 0;
                *(uint32_t*)(p + 0x18) = 0x80000000;
                *(uint32_t*)(p + 0x1c) = 0;
                p += 0x48;
            } while (inner >= 0);
        }
        elements = (Element_141fb1bb0*)((uint8_t*)elements + 0x90);
    } while (--n != 0);
}
}   // namespace f4m_141fb1bb0

// @f4 0x141fb1d30
namespace f4m_141fb1d30 {
extern "C" void FUN_141db2150(void* a) throw();

struct SubElem {
    uint8_t data[0x48];
};

struct Elem {
    SubElem arr[2];
    ~Elem() throw() {
        SubElem* p = &arr[2];
        for (int j = 1; j >= 0; --j) {
            --p;
            FUN_141db2150(p);
        }
    }
};

struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* DAT_14382a4d0;

struct Array {
    Elem* data;
    int32_t size;
    int32_t capacityAndFlags;

    void FUN_141fb1d30();
};

void Array::FUN_141fb1d30()
{
    Elem* arr = data;
    for (int i = size - 1; i >= 0; --i) {
        arr[i].~Elem();
    }
    size = 0;
    if (capacityAndFlags >= 0) {
        ((Allocator*)&DAT_14382a4d0)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Elem));
    }
    data = 0;
    capacityAndFlags = (int32_t)0x80000000;
}
}   // namespace f4m_141fb1d30

// @f4 0x141fb1e00
namespace f4m_141fb1e00 {
typedef uint8_t SlotStorage48[0x48];
extern void FUN_141db2150(SlotStorage48*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy2SlotsInReverse(SlotStorage48* slots) {
    SlotStorage48* end = slots + 2;
    for (int remaining = 1; remaining >= 0; --remaining) {
        FUN_141db2150(--end);
    }
}
}   // namespace f4m_141fb1e00

// @f4 0x141fb1f10
namespace f4m_141fb1f10 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141fb1f10(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
}
}   // namespace f4m_141fb1f10

// @f4 0x141fb1f80
namespace f4m_141fb1f80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;

class MemoryAllocator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void BlockFree(void* memory, int size);
};

struct MemoryRouter
{
    uint8_t unk00[0x58];
    MemoryAllocator* heap;
};

struct PairElement
{
    uint8_t unk00[0x48];

    void FUN_141db2150();
};

struct ElementPair
{
    PairElement elements[2];

    static void operator delete(void* memory, size_t size)
    {
        if (memory)
        {
            MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960));
            router->heap->BlockFree(memory, static_cast<int>(size));
        }
    }

    ElementPair* FUN_141fb1f80(uint32_t flags);
};

ElementPair* ElementPair::FUN_141fb1f80(uint32_t flags)
{
    PairElement* element = elements + 2;
    int remaining = 1;
    do
    {
        --element;
        element->FUN_141db2150();
    } while (--remaining >= 0);
    if (flags & 1)
        operator delete(this, sizeof(ElementPair));
    return this;
}
}   // namespace f4m_141fb1f80
