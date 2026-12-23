// src/f4staging/f4blk_1414a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x1414ae0b0
namespace f4m_1414ae0b0 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey DAT_1436cb080;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_1414ae0b0(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436cb080);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436cb080);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_1414ae0b0

// @f4 0x1414ae1e0
namespace f4m_1414ae1e0 {
struct HashKey_1414ae1e0
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1414ae1e0** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1414ae1e0* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1414ae1e0** FUN_1414ae1e0(HashTable* table, const HashKey_1414ae1e0* key, HashKey_1414ae1e0* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1414ae1e0** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1414ae1e0** slot = &table->entries[index];
        HashKey_1414ae1e0* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_1414ae1e0

// @f4 0x1414ae2b0
namespace f4m_1414ae2b0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1414ac790(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1414ae2b0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1414ac790(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1414ae2b0

// @f4 0x1414ae400
namespace f4m_1414ae400 {
// Engine helpers, bound by address.
extern void FUN_141b10830(void* result, void* key, bool flag);
extern bool FUN_1414a8b60(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void FUN_1414ad320(void* self);

// The owning object: it keeps a list handle at 0x318.
struct Object {
    uint8_t unknown[0x318];
    void* list;
};

void FUN_1414ae400(Object* self, void** arg2, void* arg3)
{
    uint32_t scratch;
    FUN_141b10830(&scratch, *arg2, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!FUN_1414a8b60(self, self->list, value, arg2, arg3, &out))
        FUN_1414ad320(self);
}
}   // namespace f4m_1414ae400

// @f4 0x1414ae500
namespace f4m_1414ae500 {
// addr: 0x1414ae500
// src: reasoned

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSSafeSleep_1414ae500
{
    uint32_t retryCount;
};

struct CtrlValue_1414ae500
{
    volatile long raw;
};

struct REntryCache_1414ae500
{
    CtrlValue_1414ae500 ctrl;
};

bool FUN_1414ae500(REntryCache_1414ae500* cache, BSSafeSleep_1414ae500& sleep)
{
    CtrlValue_1414ae500 writeCtrl = { LONG_MIN };
    CtrlValue_1414ae500 soleReaderCtrl = { 1 };
    const bool acquired =
        _InterlockedCompareExchange(&cache->ctrl.raw, writeCtrl.raw, soleReaderCtrl.raw) == 1;
    if (!acquired)
    {
        _InterlockedDecrement(&cache->ctrl.raw);
        if (sleep.retryCount < 10000)
        {
            ++sleep.retryCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    else
    {
        _mm_mfence();
    }
    return acquired;
}
}   // namespace f4m_1414ae500

// @f4 0x1414ae5c0
namespace f4m_1414ae5c0 {
int FUN_1414ae5c0()
{
    return 0;
}
}   // namespace f4m_1414ae5c0

// @f4 0x1414ae5d0
namespace f4m_1414ae5d0 {
// Empties an hkArray of 8-byte elements and gives its buffer back to the given allocator, unless the array does
// not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void FUN_1414ae5d0(hkMemoryAllocator& allocator);

    uint64_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::FUN_1414ae5d0(hkMemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(uint64_t));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_1414ae5d0

// @f4 0x1414ae630
namespace f4m_1414ae630 {
// FUN_1414ae630: appends an 8-byte element to an array, growing the buffer through the given allocator first when
// it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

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
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1414ae630(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArrayBase<T>::FUN_1414ae630(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(alloc, this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArrayBase<uint64_t>::FUN_1414ae630(hkMemoryAllocator& alloc, const uint64_t& t);
}   // namespace f4m_1414ae630

// @f4 0x1414ae690
namespace f4m_1414ae690 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1414ae690();
};

void BufferStub::FUN_1414ae690()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414ae690

// @f4 0x1414ae700
namespace f4m_1414ae700 {
struct Obj {
    char m_pad_0x0[0x10];
    void* m_value;
};

bool* FUN_1414ae700(Obj* self, bool* out) { out[0] = self->m_value != 0; return out; }
}   // namespace f4m_1414ae700

// @f4 0x1414ae710
namespace f4m_1414ae710 {
// FUN_1414ae710: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_1414ae710(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1414ae710(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1414ae710(const uint64_t& t);
}   // namespace f4m_1414ae710

// @f4 0x1414ae770
namespace f4m_1414ae770 {
class DispatchInterface1414ae770_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t, uint64_t) = 0;
};

uint64_t FUN_1414ae770(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0xc);
    if (!((value2 & 1) != 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface1414ae770_1e*>(value1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))), reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value5 = outputValue1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x18) + value5);
        return value5;
    }
    const uint64_t value3 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x18) + value3);
    return value3;
}
}   // namespace f4m_1414ae770

// @f4 0x1414ae7a0
namespace f4m_1414ae7a0 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};



Arg1* FUN_1414ae7a0(void*, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apArg1;
}
}   // namespace f4m_1414ae7a0

// @f4 0x1414ae7b0
namespace f4m_1414ae7b0 {
unsigned char* FUN_1414ae7b0(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_1414ae7b0

// @f4 0x1414ae7c0
namespace f4m_1414ae7c0 {
// The record the adaptor points at; layout from this function's own accesses.
struct BShkbHkxDB_StreamAdaptorRecord
{
    int64_t unk00;
    int32_t unk08;
};

// The stream adaptor of BShkbHkxDB. src: RTTI (vtable)
class BShkbHkxDB
{
public:
    class StreamAdaptor
    {
    public:
        int64_t unk00;
        int64_t unk08;
        BShkbHkxDB_StreamAdaptorRecord *unk10;

        int32_t FUN_1414ae7c0();
    };
};

// Returns the record's 32-bit field.
int32_t BShkbHkxDB::StreamAdaptor::FUN_1414ae7c0()
{
    return unk10->unk08;
}
}   // namespace f4m_1414ae7c0

// @f4 0x1414ae7d0
namespace f4m_1414ae7d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int FUN_1414ae7d0(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace f4m_1414ae7d0

// @f4 0x1414ae7e0
namespace f4m_1414ae7e0 {
union ExtentValue_1414ae7e0
{
    float value;                
    uint32_t bits;              
};

struct BlockPair_1414ae7e0
{
    __m128 first;               
    __m128 second;              
};

struct Source_1414ae7e0
{
    BlockPair_1414ae7e0 blocks;      
    ExtentValue_1414ae7e0 extent;    
    uint32_t unk24;                  
    uint32_t unk28;                  
    uint16_t unk2C;                  
    uint32_t unk30;                  
    uint32_t unk34;                  
    uint64_t unk38;                  
    uint32_t unk40;                  
    uint16_t unk44;                  
    uint32_t unk48;                  
    uint32_t unk4C;                  
    uint64_t unk50;                  
    uint32_t unk58;                  
    uint32_t unk5C;                  
};

struct Dest_1414ae7e0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    __m128 broadcast;                
    BlockPair_1414ae7e0 blocks;      
    ExtentValue_1414ae7e0 extent;    
    uint32_t unk44;                  
    uint32_t unk48;                  
    uint16_t unk4C;                  
    uint32_t unk50;                  
    uint32_t unk54;                  
    uint64_t unk58;                  
    uint32_t unk60;                  
    uint16_t unk64;                  
    uint32_t unk68;                  
    uint32_t unk6C;                  
    uint64_t unk70;                  
    uint32_t unk78;                  
    uint32_t unk7C;                  
    uint8_t flag;                    
};

void FUN_1414ae7e0(Dest_1414ae7e0* dest, const Source_1414ae7e0* source)
{
    if (dest->extent.value > source->extent.value)
    {
        dest->blocks = source->blocks;
        dest->extent.bits = source->extent.bits;
        dest->unk48 = source->unk28;
        dest->unk4C = source->unk2C;
        dest->unk50 = source->unk30;
        dest->unk54 = source->unk34;
        dest->unk58 = source->unk38;
        dest->unk60 = source->unk40;
        dest->unk64 = source->unk44;
        dest->unk68 = source->unk48;
        dest->unk6C = source->unk4C;
        dest->unk70 = source->unk50;
        dest->unk78 = source->unk58;
        dest->unk7C = source->unk5C;
        (&dest->flag)[0] = 1;
        dest->broadcast = _mm_set1_ps(source->extent.value);
    }
}
}   // namespace f4m_1414ae7e0

// @f4 0x1414ae870
namespace f4m_1414ae870 {
void FUN_1414ae870(float* destination, float* source)
{
    __m128 value = _mm_load_ss(source);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(destination, value);
}
}   // namespace f4m_1414ae870

// @f4 0x1414ae880
namespace f4m_1414ae880 {
// src: Havok hkVector4
struct hkVector4_1414ae880
{
    void FUN_1414ae880(const float& value); // setAll
    __m128 quad;
};

void hkVector4_1414ae880::FUN_1414ae880(const float& value)
{
    quad = _mm_set1_ps(value);
}
}   // namespace f4m_1414ae880

// @f4 0x1414ae890
namespace f4m_1414ae890 {
void FUN_1414ae890(float* destination, float* source)
{
    __m128 value = _mm_load_ss(source);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(destination, value);
}
}   // namespace f4m_1414ae890

// @f4 0x1414ae8a0
namespace f4m_1414ae8a0 {
void FUN_1414ae8a0(float* destination, float* source)
{
    __m128 value = _mm_load_ss(source);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(destination, value);
}
}   // namespace f4m_1414ae8a0

// @f4 0x1414ae8b0
namespace f4m_1414ae8b0 {
void* FUN_1414ae8b0(void* value)
{
    return value;
}
}   // namespace f4m_1414ae8b0

// @f4 0x1414ae8c0
namespace f4m_1414ae8c0 {
extern unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long, void*);

int FUN_1414ae8c0(void* object)
{
    return TlsSetValue(DAT_145b02960, object);
}
}   // namespace f4m_1414ae8c0

// @f4 0x1414ae8e0
namespace f4m_1414ae8e0 {
struct Object;

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	char pad70[0x8];
	unsigned int u78;
};

void FUN_141506b70(Object*, unsigned int);

Object* FUN_1414ae8e0(Object* apThis)
{
	FUN_141506b70(apThis, 0x8000);
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u78 = 0;
	return apThis;
}
}   // namespace f4m_1414ae8e0

// @f4 0x1414ae920
namespace f4m_1414ae920 {
struct Object;
class Type1_60;
class Type2_58;
class Type3_68;
class Type4_50;

struct Object
{
	char pad00[0x50];
	Type4_50* p50;
	Type2_58* p58;
	Type1_60* p60;
	Type3_68* p68;
};

class Type1_60
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};

class Type3_68
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};

class Type4_50
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};



void FUN_1414ae920(Object* apThis)
{
	apThis->p60->V10();
	apThis->p58->V10();
	apThis->p68->V10();
	apThis->p50->V10();
}
}   // namespace f4m_1414ae920

// @f4 0x1414ae960
namespace f4m_1414ae960 {
struct Allocator_1414ae960
{
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct BlockHeader_1414ae960
{
    void* allocator;        
    uint32_t totalSize;     
    uint32_t offset;        
};

void* FUN_1414ae960(Allocator_1414ae960* allocator, uint64_t count, int alignment)
{
    uint32_t totalSize = (uint32_t)(count + alignment);
    void* base = allocator->unk08(totalSize + 16);

    uint8_t* data = (uint8_t*)(((uint64_t)base + 16 + (uint64_t)(alignment - 1)) & ~(uint64_t)((int64_t)alignment - 1));
    BlockHeader_1414ae960* header = ((BlockHeader_1414ae960*)data) - 1;

    header->allocator = allocator;
    header->totalSize = totalSize;
    header->offset = (uint32_t)(data - (uint8_t*)base);

    return data;
}
}   // namespace f4m_1414ae960

// @f4 0x1414ae9c0
namespace f4m_1414ae9c0 {
class Allocator_1414ae9c0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Free(void* block, uint32_t size);
};

// Header stored just before the user pointer.
struct BlockHeader_1414ae9c0
{
    void* reserved;     // 0x00
    uint32_t size;      // 0x08
    int32_t offset;     // 0x0C
};

void FUN_1414ae9c0(Allocator_1414ae9c0* allocator, char* block)
{
    if (block)
    {
        BlockHeader_1414ae9c0* header = (BlockHeader_1414ae9c0*)(block - sizeof(BlockHeader_1414ae9c0));
        uint32_t size = header->size;
        int32_t offset = header->offset;
        header->reserved = 0;
        allocator->Free(block - offset, size + sizeof(BlockHeader_1414ae9c0));
    }
}
}   // namespace f4m_1414ae9c0

// @f4 0x1414ae9f0
namespace f4m_1414ae9f0 {
class Object;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual Result0* V1(unsigned int);
};

struct Member10_Result0
{
	char data[0x8];
};

struct Result0
{
	Object* p0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Result0 k10;
};



void* FUN_1414ae9f0(Object* apThis, unsigned int auiArg1)
{
	Result0* r0 = apThis->V1((unsigned int)auiArg1 + 0x10);
	r0->p0 = apThis;
	r0->u8 = (unsigned int)auiArg1;
	return &r0->k10;
}
}   // namespace f4m_1414ae9f0

// @f4 0x1414aea30
namespace f4m_1414aea30 {
__int64 FUN_1414aea30(int a, int *p)
{
    return p[-2];
}
}   // namespace f4m_1414aea30

// @f4 0x1414aea40
namespace f4m_1414aea40 {
// Returns the second argument shifted back by sixteen bytes.
void* FUN_1414aea40(void* unused, void* p)
{
    return (char*)p - 16;
}
}   // namespace f4m_1414aea40

// @f4 0x1414aea50
namespace f4m_1414aea50 {
struct hkMemoryAllocator {
    void* vtable;
};

struct hkMemoryRouter {
    static void easyFree(hkMemoryAllocator& b, void* p);
};

// src: PC_PDB_2019 0x1414aea50
void hkMemoryRouter::easyFree(hkMemoryAllocator& b, void* p) {
    if (!p) return;
    unsigned int n = *(unsigned int*)((char*)p - 8);
    void* q = (char*)p - 0x10;
    *(void**)q = 0;
    typedef void (*Fn)(hkMemoryAllocator*, void*, int);
    Fn f = (Fn)((void**)*(void**)(&b))[2];
    f(&b, q, (int)(n + 0x10));
}
}   // namespace f4m_1414aea50

// @f4 0x1414aea80
namespace f4m_1414aea80 {
uint32_t* FUN_1414aea80(uint32_t* index)
{
    *index = TlsAlloc();
    return index;
}
}   // namespace f4m_1414aea80

// @f4 0x1414aeae0
namespace f4m_1414aeae0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145b02980;
extern SingletonSource DAT_145b02990;
Singleton* FUN_1414aefb0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1414aeae0()
{
    if (!DAT_145b02980)
        DAT_145b02980 = FUN_1414aefb0(&DAT_145b02990);
}
}   // namespace f4m_1414aeae0

// @f4 0x1414aeb10
namespace f4m_1414aeb10 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b02980;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_1414aeb10() {
    if (DAT_145b02980) {
        DAT_145b02980->Destroy(false);
        DAT_145b02980 = nullptr;
    }
}
}   // namespace f4m_1414aeb10

// @f4 0x1414aeb40
namespace f4m_1414aeb40 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Object* DAT_145b02980;

void FUN_1414aed00(uint8_t* field, void* object);

void FUN_1414aeb40(void* object)
{
    FUN_1414aed00(&DAT_145b02980->unknown010, object);
}
}   // namespace f4m_1414aeb40

// @f4 0x1414aeb60
namespace f4m_1414aeb60 {
extern unsigned __int64 DAT_145b02980;
void FUN_1414aed00(unsigned __int64, unsigned __int64);

void FUN_1414aeb60(unsigned __int64 auiArg0)
{
	FUN_1414aed00(DAT_145b02980 + 0x48, auiArg0);
}
}   // namespace f4m_1414aeb60

// @f4 0x1414aeb80
namespace f4m_1414aeb80 {
extern unsigned __int64 DAT_145b02980;
void FUN_1414aed00(unsigned __int64, unsigned __int64);

void FUN_1414aeb80(unsigned __int64 auiArg0)
{
	FUN_1414aed00(DAT_145b02980 - 0xffffffffffffff80, auiArg0);
}
}   // namespace f4m_1414aeb80

// @f4 0x1414aeba0
namespace f4m_1414aeba0 {
extern char DAT_145b02970;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1414aeba0() const;
};

const void* BGSProcedureRangeExecState::FUN_1414aeba0() const
{
    return &DAT_145b02970;
}
}   // namespace f4m_1414aeba0

// @f4 0x1414aebb0
namespace f4m_1414aebb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1414aebb0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1414aebb0

// @f4 0x1414aebc0
namespace f4m_1414aebc0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1414aebc0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1414aebc0

// @f4 0x1414aec50
namespace f4m_1414aec50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1414aec50(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1414aec50

// @f4 0x1414aeca0
namespace f4m_1414aeca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1414aeca0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1414aeca0

// @f4 0x1414aed00
namespace f4m_1414aed00 {
struct QueuedObject;
typedef QueuedObject *Entry;

struct QueueBlock {
  Entry entries[32];
  QueueBlock *next;
};

struct QueueIterator {
  Entry *entry;
  QueueBlock *block;
  QueueIterator(Entry *p, QueueBlock *b) : entry(p), block(b) {}
  void advance() {
    if (++entry >= block->entries + 32) {
      block = block->next;
      if (block)
        entry = block->entries;
    }
  }
};

struct BlockQueue {
  QueueBlock *head, **tailLink, *tail, *freeBlocks;
  Entry *write, *read;
  unsigned count;

  void recycle() {
    QueueBlock *next = head->next;
    if (head == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else {
      read = next->entries;
    }
    head->next = freeBlocks;
    QueueBlock *old = head;
    head = next;
    freeBlocks = old;
  }

  QueueIterator end() const {
    Entry *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return QueueIterator(limit, 0);
  }

  QueueIterator begin() const {
    return read == write ? end() : QueueIterator(head ? read : 0, head);
  }
};

extern QueueBlock *FUN_141b13790(BlockQueue *, unsigned);

void FUN_1414aed00(const BlockQueue &source, BlockQueue &destination) {
  while (destination.count) {
    if (++destination.read >= destination.head->entries + 32)
      destination.recycle();
    --destination.count;
  }
  while (destination.head)
    destination.recycle();
  destination.tailLink = &destination.head;
  destination.tail = 0;
  destination.write = 0;
  destination.read = 0;
  QueueIterator it = source.begin();
  QueueIterator end = source.end();
  for (; it.entry != end.entry; it.advance()) {
    if (!destination.tail ||
        destination.write == destination.tail->entries + 32) {
      QueueBlock *block = destination.freeBlocks;
      if (block)
        destination.freeBlocks = block->next;
      else
        block = FUN_141b13790(&destination, sizeof(QueueBlock));
      if (block) {
        block->next = 0;
        *destination.tailLink = block;
        destination.tailLink = &block->next;
      } else {
        block = 0;
      }
      destination.tail = block;
      destination.write = reinterpret_cast<Entry *>(block);
      if (!destination.read)
        destination.read = destination.write;
    }
    ++destination.count;
    new (destination.write++) Entry(*it.entry);
  }
}
}   // namespace f4m_1414aed00

// @f4 0x1414aefb0
namespace f4m_1414aefb0 {
extern void* DAT_145b02980;
extern const void* const DAT_142dba140[];

struct Secondary_1414aefb0 {
};

struct Object_1414aefb0 {
    void* unk00;                              
    Object_1414aefb0* link;                    
    void* unk10;                              
    void* unk18;                              
    void* unk20;                              
    void* unk28;                              
    uint32_t unk30;                           
};

struct Listener_1414aefb0 {
    const void* const* dispatch;              
    Secondary_1414aefb0 base;                 
    Object_1414aefb0 entries[3];               
};

static inline Listener_1414aefb0* owner_1414aefb0(Secondary_1414aefb0* base)
{
    return base ? reinterpret_cast<Listener_1414aefb0*>(reinterpret_cast<char*>(base) - 8) : 0;
}

void FUN_141b714c0(void* listener);

Listener_1414aefb0* FUN_1414aefb0(Listener_1414aefb0* listener)
{
    uint32_t zero = 0;
    DAT_145b02980 = owner_1414aefb0(&listener->base);
    listener->dispatch = DAT_142dba140;

    Object_1414aefb0* first = &listener->entries[0];
    first->unk00 = nullptr;
    first->unk10 = nullptr;
    first->unk18 = nullptr;
    first->unk20 = nullptr;
    first->unk28 = nullptr;
    first->unk30 = zero;
    first->link = first;

    Object_1414aefb0* second = &listener->entries[1];
    second->unk00 = nullptr;
    second->unk10 = nullptr;
    second->unk18 = nullptr;
    second->unk20 = nullptr;
    second->unk28 = nullptr;
    second->unk30 = zero;
    second->link = second;

    Object_1414aefb0* third = &listener->entries[2];
    third->unk00 = nullptr;
    third->unk10 = nullptr;
    third->unk18 = nullptr;
    third->unk20 = nullptr;
    third->unk28 = nullptr;
    third->unk30 = zero;
    third->link = third;

    FUN_141b714c0(listener);
    return listener;
}
}   // namespace f4m_1414aefb0
