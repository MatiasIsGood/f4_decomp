// src/f4staging/f4blk_1419c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x1419cb090
namespace f4m_1419cb090 {
class hkClassMember
{
public:
    int getCstyleArraySize() const;
};

// src: PC_PDB_2019 0x1419cb090
int objectCopier_calcCArraySize(const hkClassMember* member)
{
    if (member->getCstyleArraySize())
        return member->getCstyleArraySize();
    return 1;
}
}   // namespace f4m_1419cb090

// @f4 0x1419cb0c0
namespace f4m_1419cb0c0 {
class hkOArchive {
public:
    int writeRaw(const void* buf, int nbytes);
};

int FUN_1419cb0c0(hkOArchive& ar, int size, hkArray<hkUint8>& buf) {
    buf.setSize(size, 0);
    return ar.writeRaw(buf.begin(), size);
}
}   // namespace f4m_1419cb0c0

// @f4 0x1419cb160
namespace f4m_1419cb160 {
class hkOArchive {
public:
    void writeArrayGeneric(const void* data, int elemSize, int count);
};

void FUN_1419cb160(hkOArchive& oa, int elemSize, int count, const hkUint64* ptrs) {
    if (elemSize == 8) {
        oa.writeArrayGeneric(ptrs, elemSize, count);
        return;
    }
    hkUint32* buf = hkAllocateStack<hkUint32>(count);
    for (int i = 0; i < count; ++i) {
        buf[i] = (hkUint32)ptrs[i];
    }
    oa.writeArrayGeneric(buf, elemSize, count);
    hkDeallocateStack<hkUint32>(buf, count);
}
}   // namespace f4m_1419cb160

// @f4 0x1419cb460
namespace f4m_1419cb460 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator singleton

struct hkResult
{
    hkResult() {}
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    int m_enum;
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

namespace hkString
{
    int strLen(const char* s);
}

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    static void copy(T* dest, const T* src, int count) { while (count--) *dest++ = *src++; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
        copy(m_data + m_size, &t, 1);
        ++m_size;
    }
};

class hkStreamWriter
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual int tell() const;       // 0x48
};

class hkOArchive
{
public:
    hkStreamWriter* getStreamWriter();
    int writeRaw(const void* buf, int nbytes);
};

struct hkObjectCopierFixup
{
    int m_fromOffset;
    int m_toOffset;
};

void FUN_1419caed0(hkStreamWriter* writer, int alignment);   // objectCopierPadUp

// src: PC_PDB_2019 0x1419cb460
hkResult saveCstring(const char* dataIn, int klassMemOffset, int extrasStart, hkOArchive& dataOut, hkArray<hkObjectCopierFixup>& fixups)
{
    FUN_1419caed0(dataOut.getStreamWriter(), 2);
    hkStreamWriter* writer = dataOut.getStreamWriter();
    hkObjectCopierFixup fixup;
    fixup.m_fromOffset = klassMemOffset;
    fixup.m_toOffset = extrasStart + writer->tell();
    fixups.pushBack(fixup);
    dataOut.writeRaw(dataIn, hkString::strLen(dataIn) + 1);
    hkResult result;
    result.m_enum = hkResult::HK_SUCCESS;
    return result;
}
}   // namespace f4m_1419cb460

// @f4 0x1419cb600
namespace f4m_1419cb600 {
int FUN_1419cb600(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1419cb600

// @f4 0x1419cb610
namespace f4m_1419cb610 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1419cb610(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1419cb610

// @f4 0x1419cb630
namespace f4m_1419cb630 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1419cb630(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1419cb630

// @f4 0x1419cb650
namespace f4m_1419cb650 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int nbytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
T* hkAllocateStack(int n, const char* what = 0) {
    (void)what;
    hkLifoAllocator& a = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(a.fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
template <class T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T>
class hkLocalArray : public hkArrayBase<T> {
public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};

// src: PC_PDB_2019 0x1419cb650
template hkLocalArray<char>::hkLocalArray(int capacity);
}   // namespace f4m_1419cb650

// @f4 0x1419cb700
namespace f4m_1419cb700 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace {
struct RelArrayFixup { uint64_t a, b, c, d, e; };
}

// hkArray<(anonymous namespace)::RelArrayFixup, hkContainerTempAllocator>::~hkArray
void FUN_1419cb700(hkArray<RelArrayFixup, hkContainerTempAllocator>* apArray) {
    apArray->~hkArray();
}
}   // namespace f4m_1419cb700

// @f4 0x1419cb820
namespace f4m_1419cb820 {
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

void FUN_1419cb820(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419cb820

// @f4 0x1419cb880
namespace f4m_1419cb880 {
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

extern void FUN_1419c8de0(hkReferencedObject* self);

void* FUN_1419cb880(hkReferencedObject* self, unsigned int flags)
{
    FUN_1419c8de0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1419cb880

// @f4 0x1419cb8e0
namespace f4m_1419cb8e0 {
class Allocator_1419cb8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Buffer_1419cb8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1419cb8e0(Buffer_1419cb8e0* buffer, Allocator_1419cb8e0* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace f4m_1419cb8e0

// @f4 0x1419cb930
namespace f4m_1419cb930 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

class hkRelocationInfo
{
public:
    struct Finish
    {
    public:
        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x1419cb930
template <>
void hkArrayBase<hkRelocationInfo::Finish>::_pushBack(hkMemoryAllocator& alloc, hkRelocationInfo::Finish const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkRelocationInfo::Finish)));
    hkArrayUtil::constructWithCopy<hkRelocationInfo::Finish>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_1419cb930

// @f4 0x1419cb990
namespace f4m_1419cb990 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

class hkRelocationInfo
{
public:
    struct Global
    {
    public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
    };
};

// src: PC_PDB_2019 0x1419cb990
template <>
void hkArrayBase<hkRelocationInfo::Global>::_pushBack(hkMemoryAllocator& alloc, hkRelocationInfo::Global const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkRelocationInfo::Global)));
    hkArrayUtil::constructWithCopy<hkRelocationInfo::Global>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_1419cb990

// @f4 0x1419cba00
namespace f4m_1419cba00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

void FUN_1414d7200(void*, Object*, int);

void FUN_1419cba00(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg3->m0;
        sub->m8 = apArg3->m8;
        sub->m10 = apArg3->m10;
        sub->m18 = apArg3->m18;
        sub->m20 = apArg3->m20;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1419cba00

// @f4 0x1419cba80
namespace f4m_1419cba80 {
class Allocator;
struct ElementArray_1419c75b0;

union FirstValue_1419cba80
{
    uint32_t low;     
    uint64_t full;    
    uint8_t pad[16];  
};

struct PairEntry_1419cba80
{
    uint64_t first;   
    uint64_t second;  
};

struct PairArray_1419cba80
{
    PairEntry_1419cba80* data;  
    int32_t size;               
    uint32_t capacity;          
};

struct PairOwner_1419cba80
{
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    uint32_t unk0c;  
    uint32_t unk10;  
    uint32_t unk14;  
    uint32_t unk18;  
    uint32_t unk1c;  
    uint32_t unk20;  
    uint32_t unk24;  
    uint32_t unk28;  
    uint32_t unk2c;  
};

extern Allocator DAT_14382a4d0;
void FUN_1414d7200(void*,ElementArray_1419c75b0*,uint32_t);

void FUN_1419cba80(PairOwner_1419cba80* owner, uint32_t first, uint64_t second)
{
    uint32_t capacity = owner->unk2c;
    PairArray_1419cba80* array = (PairArray_1419cba80*)&owner->unk20;

    FirstValue_1419cba80 key;
    key.low = first;

    if (array->size == (int32_t)(capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (ElementArray_1419c75b0*)array, 0x10);

    PairEntry_1419cba80* entry = array->data + array->size;
    entry->first = key.full;
    entry->second = second;
    ++array->size;
}
}   // namespace f4m_1419cba80

// @f4 0x1419cbae0
namespace f4m_1419cbae0 {
// Havok 2014.1 hkRelocationInfo.h
template<typename T, typename A> class hkStorageStringMap;

class hkRelocationInfo
{
public:
	struct Local
	{
		int m_fromOffset;
		int m_toOffset;
	};

	struct Global
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		Global(int f, void* ta, const hkClass* k, hkBool32 related)
			: m_fromOffset(f),
			  m_toAddress(ta),
			  m_toClass(k),
			  m_related(related)
		{
		}
		int m_fromOffset;
		void* m_toAddress;
		const hkClass* m_toClass;
		hkBool32 m_related;
	};

	struct Finish
	{
		int m_fromOffset;
		const char* m_className;
	};

	struct Import
	{
		int m_fromOffset;
		const char* m_identifier;
	};

	void addGlobal(int fromOffset, void* toAddr, const hkClass* klass, hkBool32 related);

	hkArray<Local> m_local;
	hkArray<Global> m_global;
	hkArray<Finish> m_finish;
	hkArray<Import> m_imports;
	hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

// src: PC_PDB_2019 0x1419cbae0
void hkRelocationInfo::addGlobal(int fromOffset, void* toAddr, const hkClass* klass, hkBool32 related)
{
	m_global.pushBack(Global(fromOffset, toAddr, klass, related));
}
}   // namespace f4m_1419cbae0

// @f4 0x1419cbb90
namespace f4m_1419cbb90 {
// src: PC_PDB_2019 0x1419cbb90
// Real name: hkArray<`anonymous namespace'::RelArrayFixup,hkContainerTempAllocator>::clearAndDeallocate
// Original source file: Havok/Common/Serialize/Copier/hkObjectCopier.cpp
//
// Empties the fixup array: the used count goes to zero, the block goes back to the
// container temp allocator, and the array is left pointing at nothing with the
// "do not deallocate" flag set.

// The element the copier's fixup array holds (40 bytes).
namespace
{
	struct RelArrayFixup
	{
		int m_fromPointer;
		int m_toPointer;
		int m_objectIndex;
		int m_typeIndex;
		int m_count;
		int m_flags;
		int m_objectSize;
		int m_elementSize;
		int m_alignment;
		int m_padding;
	};
}

// The allocator interface the array hands its block back to.
class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p);
	virtual void* bufAlloc(int& reqSizeInBytes, int alignment);
	virtual void* bufRealloc(void* p, int& reqSizeInBytes, int alignment);
	virtual void free(void* p, int numBytes);
};

// The container temp allocator singleton; its vtable is the first word.
extern hkMemoryAllocator DAT_14382a4c8;

// hkArrayBase: the block, the used count, and the capacity together with its flags.
struct hkArrayBase
{
	RelArrayFixup* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// Gives a block back, in bytes, to the allocator that supplied it.
static void deallocateArrayBlock(void* p, int numBytes, hkMemoryAllocator& alloc)
{
	alloc.free(p, numBytes);
}

void FUN_1419cbb90(hkArrayBase* self)
{
	int capacityAndFlags = self->m_capacityAndFlags;
	self->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		deallocateArrayBlock(self->m_data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(RelArrayFixup),
			DAT_14382a4c8);
	}
	self->m_data = 0;
	self->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_1419cbb90

// @f4 0x1419cbc20
namespace f4m_1419cbc20 {
// src: PC_PDB_2019 0x1419cbc20  virtual hkClass const* hkObjectCopier::lookupClass(hkClass const& klass)
void* FUN_1419cbc20(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419cbc20

// @f4 0x1419cbc30
namespace f4m_1419cbc30 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkRelocationInfo
{
public:
    struct Finish
    {
    public:
        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x1419cbc30
template <>
void hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::pushBack(hkRelocationInfo::Finish const& t)
{
    this->_pushBack(hkContainerHeapAllocator::get(), t);
}
}   // namespace f4m_1419cbc30

// @f4 0x1419cbc90
namespace f4m_1419cbc90 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkRelocationInfo
{
public:
    struct Global
    {
    public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
    };
};

// src: PC_PDB_2019 0x1419cbc90
template <>
void hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::pushBack(hkRelocationInfo::Global const& t)
{
    this->_pushBack(hkContainerHeapAllocator::get(), t);
}
}   // namespace f4m_1419cbc90

// @f4 0x1419cbd00
namespace f4m_1419cbd00 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_14382a4c8[];
void* FUN_1414d7200(void*, Object*, int);

// src: PC_PDB_2019 names this hkArray<RelArrayFixup, hkContainerTempAllocator>::pushBack with RelArrayFixup in an
// anonymous namespace, which does not bind, so the placeholder stays
void FUN_1419cbd00(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4c8, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg2->m0;
        sub->m8 = apArg2->m8;
        sub->m10 = apArg2->m10;
        sub->m18 = apArg2->m18;
        sub->m20 = apArg2->m20;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1419cbd00

// @f4 0x1419cbda0
namespace f4m_1419cbda0 {
void FUN_1419cbda0()
{
}
}   // namespace f4m_1419cbda0

// @f4 0x1419cbdb0
namespace f4m_1419cbdb0 {
void FUN_1419cbdb0()
{
}
}   // namespace f4m_1419cbdb0

// @f4 0x1419cbdc0
namespace f4m_1419cbdc0 {
// src: PC_PDB_2019 0x1419cbdc0  hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo(hkFinishLoadedObjectFlag flag)
struct FUN_1419cbdc0
{
    FUN_1419cbdc0();
};

FUN_1419cbdc0::FUN_1419cbdc0()
{
}
}   // namespace f4m_1419cbdc0

// @f4 0x1419cbdd0
namespace f4m_1419cbdd0 {
extern uint32_t DAT_145b02960;

struct ThreadData_1419cbdd0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1419cbdd0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_1419cbdd0(void* object)
{
    if (object != 0)
    {
        ThreadData_1419cbdd0* threadData = (ThreadData_1419cbdd0*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1419cbdd0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1419cbdd0

// @f4 0x1419cbe10
namespace f4m_1419cbe10 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t FUN_1419cbe10(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x28));
  }
  return argument1;
}
}   // namespace f4m_1419cbe10

// @f4 0x1419cbe60
namespace f4m_1419cbe60 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1418bb890(void* apThis);

void FUN_1419cbe60(void* apThis)
{
	if (apThis)
		FUN_1418bb890(apThis);
}
}   // namespace f4m_1419cbe60

// @f4 0x1419cbe80
namespace f4m_1419cbe80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419cbe80(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419cbe80

// @f4 0x1419cbe90
namespace f4m_1419cbe90 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbNode
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;

    hkbNode(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x1419cbe90
void* getVtablehkbNode()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbNode u(flag);
    return u.m_vtable;
}
}   // namespace f4m_1419cbe90

// @f4 0x1419cbef0
namespace f4m_1419cbef0 {
void FUN_1419cbef0()
{
}
}   // namespace f4m_1419cbef0

// @f4 0x1419cbf00
namespace f4m_1419cbf00 {
// Nothing to unload for an event.
// src: PC_PDB_2019 0x1419cbf00
void cleanupLoadedObjecthkbEvent()
{
}
}   // namespace f4m_1419cbf00

// @f4 0x1419cbf10
namespace f4m_1419cbf10 {
// Nothing to finish for an event property.  The generated name is shared with
// 0x1419cbf30, so both copies keep their own placeholder names.
// src: PC_PDB_2019 0x1419cbf10
extern "C" void FUN_1419cbf10()
{
}
}   // namespace f4m_1419cbf10

// @f4 0x1419cbf20
namespace f4m_1419cbf20 {
// Nothing to unload for an event base.
// src: PC_PDB_2019 0x1419cbf20
void cleanupLoadedObjecthkbEventBase()
{
}
}   // namespace f4m_1419cbf20

// @f4 0x1419cbf30
namespace f4m_1419cbf30 {
// Nothing to finish for an event property (duplicate generated name; own
// placeholder so the two copies never collide).
// src: PC_PDB_2019 0x1419cbf30
extern "C" void FUN_1419cbf30()
{
}
}   // namespace f4m_1419cbf30

// @f4 0x1419cbf40
namespace f4m_1419cbf40 {
// src: PC_PDB_2019 0x1419cbf40

struct hkRefObj_1419cbf40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_1419cbf40 {
    uint8_t unk00[0x8];
    hkRefObj_1419cbf40* m_pntr;
};

void target_1419cbf40(hkbClipTrigger_1419cbf40* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_1419cbf40
