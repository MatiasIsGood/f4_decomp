// src/f4staging/f4blk_141bb0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141bbe040
namespace f4m_141bbe040 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	char pad18[0x4];
	unsigned int u1c;
};

void FUN_141b96230(Object*, unsigned int);
void FUN_141bbf050(Object*, unsigned int, unsigned __int64);

unsigned int FUN_141bbe040(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int v0 = apThis->u14;
	if (v0 >= apThis->u10)
	{
	FUN_141b96230(apThis, apThis->u1c + v0);
	}
	FUN_141bbf050(apThis, v0, auiArg1);
	return v0;
}
}   // namespace f4m_141bbe040

// @f4 0x141bbe090
namespace f4m_141bbe090 {
// FUN_141bbe090: puts a non-null element into the first empty slot of a Gamebryo array and returns its index (or
// 0xFFFFFFFF for a null element). With no empty slot below the used end, it is stored at the end, after the block
// grows by the growth size when it is full; the count of non-null elements follows every store. The array is a
// private stand-in with CommonLibF4's names (NiTArray.h) until include/ has it.

// src: CommonLibF4 NiTArray.h
class NiTArray
{
public:
    virtual ~NiTArray();

    uint32_t FUN_141bbe090(void* const& element);
    void FUN_141bbf510(uint32_t capacity);   // gives the block a new capacity

    void Store(uint32_t index, void* const& element)
    {
        if (index >= _freeIdx)
        {
            _freeIdx = static_cast<uint16_t>(index + 1);
            if (element)
                ++_size;
        }
        else if (element)
        {
            if (!_data[index])
                ++_size;
        }
        else if (_data[index])
        {
            --_size;
        }
        _data[index] = element;
    }

    uint32_t StoreGrowing(uint32_t index, void* const& element)
    {
        if (index >= _capacity)
            FUN_141bbf510(index + _growthSize);
        Store(index, element);
        return index;
    }

    void** _data;
    uint16_t _capacity;
    uint16_t _freeIdx;
    uint16_t _size;
    uint16_t _growthSize;
};

uint32_t NiTArray::FUN_141bbe090(void* const& element)
{
    if (!element)
        return 0xFFFFFFFF;
    for (uint16_t i = 0; i < _freeIdx; ++i)
    {
        if (!_data[i])
        {
            _data[i] = element;
            ++_size;
            return i;
        }
    }
    return StoreGrowing(_freeIdx, element);
}
}   // namespace f4m_141bbe090

// @f4 0x141bbe180
namespace f4m_141bbe180 {
// FUN_141bbe180: NiTArray<BSFixedString>::AddFirstEmpty: an empty string is rejected (-1);
// otherwise the string goes into the first empty slot, or is appended (growing by the grow-by
// amount when full). Returns the slot index.

struct FixedName
{
    ~FixedName() throw() { FUN_141b41e60(); }

    FixedName* FUN_141b41d40(const char* a_text) throw();
    void FUN_141b41e60() throw();
    void FUN_141b41ed0(const FixedName& a_other) throw();

    void* data;
};

inline bool IsEmptyName(const FixedName& a_name)
{
    FixedName empty;
    return a_name.data == empty.FUN_141b41d40(0)->data;
}

class FixedNameArray
{
public:
    virtual void Unk_00();

    unsigned int FUN_141bbe180(const FixedName& a_name);
    void FUN_141bbf6d0(unsigned int a_size) throw();
    void FUN_141bbf0e0(unsigned int a_index, const FixedName& a_name) throw();

    FixedName* data;
    unsigned int capacity;
    unsigned int size;
    unsigned int used;
    unsigned int growBy;
};

unsigned int FixedNameArray::FUN_141bbe180(const FixedName& a_name)
{
    if (IsEmptyName(a_name)) {
        return 0xffffffff;
    }
    unsigned int i;
    for (i = 0; i < size; ++i) {
        bool isEmpty;
        {
            FixedName empty;
            FixedName* emptyName = empty.FUN_141b41d40(0);
            isEmpty = data[i].data == emptyName->data;
        }
        if (isEmpty) {
            data[i].FUN_141b41ed0(a_name);
            ++used;
            return i;
        }
    }
    i = size;
    if (i >= capacity) {
        FUN_141bbf6d0(growBy + i);
    }
    FUN_141bbf0e0(i, a_name);
    return i;
}
}   // namespace f4m_141bbe180

// @f4 0x141bbe260
namespace f4m_141bbe260 {
// The same machine code as BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32>>::AddUninitialized(void) (0x1401eccb0); the declarations below are named after that copy's types.

struct NiPointerNiAVObject;  // NiPointer<NiAVObject>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>
struct NiPointerNiAVObjectArraySmall32 : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    uint32_t FUN_141bbe260();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArraySmall32::FUN_141bbe260()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace f4m_141bbe260

// @f4 0x141bbe350
namespace f4m_141bbe350 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x18];
    uint32_t value;
};

void FUN_141b11be0(Object* object);

void FUN_141bbe350(Object* object, bool notify)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (notify)
        {
            FUN_141b11be0(object);
        }
        object->value = 0;
    }
}
}   // namespace f4m_141bbe350

// @f4 0x141bbe390
namespace f4m_141bbe390 {
// Does nothing (an empty override or callback).
void FUN_141bbe390()
{
}
}   // namespace f4m_141bbe390

// @f4 0x141bbe3a0
namespace f4m_141bbe3a0 {
// Does nothing (an empty override or callback).
void FUN_141bbe3a0()
{
}
}   // namespace f4m_141bbe3a0

// @f4 0x141bbe3b0
namespace f4m_141bbe3b0 {
// Does nothing (an empty override or callback).
void FUN_141bbe3b0()
{
}
}   // namespace f4m_141bbe3b0

// @f4 0x141bbe3c0
namespace f4m_141bbe3c0 {
struct Object
{
    uint8_t unknown000[0x20];
    uint8_t flag;
};

struct Source
{
    uint8_t unknown000[8];
    void* pointer;
};

void NiFree(void* pointer);

void FUN_141bbe3c0(Object* object, Source* source)
{
    if (object->flag != 0)
        NiFree(source->pointer);
}
}   // namespace f4m_141bbe3c0

// @f4 0x141bbe3e0
namespace f4m_141bbe3e0 {
// NiStream keeps a registry that maps every NiObject class name to the factory that
// constructs instances of it. The map is a NiTStringTemplateMap: a string-keyed hash map
// that owns its keys, so ClearValue (vtable slot 4) releases an entry's key string.
// src: PDB 1.10.155 (NiStream.obj)
class NiObject;

// The registered factory: creates one NiObject instance.  // src: reasoned
typedef NiObject* (*NiObjectCreator)();

// One hash-bucket entry.  // src: PDB 1.10.155 (member names)
template <class Key, class Value>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    Key m_key;
    Value m_val;
};

// Tag base of the block allocator the map's items come from.  // src: PDB 1.10.155
struct BSPointerAllocator
{
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

// The string-keyed hash map.  // src: PDB 1.10.155 (member and slot names)
template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    // Carries the live-item count next to the allocator state.  // src: PDB 1.10.155
    struct AntiBloatAllocator : Allocator
    {
        unsigned int m_uiCount;
    };

    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(Key key) const;
    virtual bool IsKeysEqual(Key key1, Key key2) const;
    virtual void SetValue(NiTMapItem<Key, Value>* pkItem, Key key, Value val);
    virtual void ClearValue(NiTMapItem<Key, Value>* pkItem);
    virtual NiTMapItem<Key, Value>* NewItem();
    virtual void DeleteItem(NiTMapItem<Key, Value>* pkItem);

    unsigned int m_uiHashSize;
    NiTMapItem<Key, Value>** m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;
};

template <class Key, class Value>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, Key, Value>
{
};

template <class Map, class Value>
class NiTStringTemplateMap : public Map
{
public:
    // Slot 4 of the vtable: ClearValue. The map owns its key copies, so releasing an
    // entry frees the key string.  // src: PDB 1.10.155
    void FUN_141bbe3e0(NiTMapItem<const char*, Value>* pkItem);
    bool m_bCopy;
};

// Releases a block back to the NetImmerse allocator.  // src: PDB 1.10.155 (_NiFree)
void FUN_141b3d920(void* pMem);

void NiTStringTemplateMap<NiTPointerMap<const char*, NiObjectCreator>, NiObjectCreator>::FUN_141bbe3e0(
    NiTMapItem<const char*, NiObjectCreator>* pkItem)
{
    if (m_bCopy)
        FUN_141b3d920((void*)pkItem->m_key);
}
}   // namespace f4m_141bbe3e0

// @f4 0x141bbe400
namespace f4m_141bbe400 {
void FUN_141b3d920();

void FUN_141bbe400(void)
{
    FUN_141b3d920();
    return;
}
}   // namespace f4m_141bbe400

// @f4 0x141bbe410
namespace f4m_141bbe410 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

inline void Free_141bbe410(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

void FUN_141bbe410(BSFixedString_FUN_141b41e60* array)
{
    if (array)
    {
        int* block = (int*)array - 2;
        int i = *block;
        BSFixedString_FUN_141b41e60* p = array + i;
        for (--i; i >= 0; --i)
        {
            --p;
            p->~BSFixedString_FUN_141b41e60();
        }
        Free_141bbe410(block);
    }
}
}   // namespace f4m_141bbe410

// @f4 0x141bbe4a0
namespace f4m_141bbe4a0 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned short u10;
};

void FUN_141bb7480(unsigned __int64);

void FUN_141bbe4a0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	apArg1->u10 = 0;
	FUN_141bb7480(auiArg0 + 0x18);
}
}   // namespace f4m_141bbe4a0

// @f4 0x141bbe4b0
namespace f4m_141bbe4b0 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_141bb7480(unsigned __int64);

void FUN_141bbe4b0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	apArg1->u10 = 0;
	FUN_141bb7480(auiArg0 + 0x18);
}
}   // namespace f4m_141bbe4b0

// @f4 0x141bbe4d0
namespace f4m_141bbe4d0 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

void FUN_141bb7480(unsigned __int64);

void FUN_141bbe4d0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	apArg1->u10 = 0;
	FUN_141bb7480(auiArg0 + 0x18);
}
}   // namespace f4m_141bbe4d0

// @f4 0x141bbe4e0
namespace f4m_141bbe4e0 {
// Empty stub.
void FUN_141bbe4e0()
{
}
}   // namespace f4m_141bbe4e0

// @f4 0x141bbe4f0
namespace f4m_141bbe4f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_141bbe4f0(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_141bbe4f0

// @f4 0x141bbe500
namespace f4m_141bbe500 {
// Reasoned: element i of the 32-bit array at 0x08.
struct FUN_141bbe500_Array
{
    uint32_t* FUN_141bbe500(uint32_t index);

    uint64_t  unk00;
    uint32_t* data; // 0x08
};

uint32_t* FUN_141bbe500_Array::FUN_141bbe500(uint32_t index)
{
    return &data[index];
}
}   // namespace f4m_141bbe500

// @f4 0x141bbe510
namespace f4m_141bbe510 {
void** FUN_141bbe510(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}
}   // namespace f4m_141bbe510

// @f4 0x141bbe520
namespace f4m_141bbe520 {
// Reasoned: element i of the 32-bit array at 0x08.
struct FUN_141bbe520_Array
{
    uint32_t* FUN_141bbe520(uint32_t index);

    uint64_t  unk00;
    uint32_t* data; // 0x08
};

uint32_t* FUN_141bbe520_Array::FUN_141bbe520(uint32_t index)
{
    return &data[index];
}
}   // namespace f4m_141bbe520

// @f4 0x141bbe530
namespace f4m_141bbe530 {
void** FUN_141bbe530(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}
}   // namespace f4m_141bbe530

// @f4 0x141bbe540
namespace f4m_141bbe540 {
struct Cls_141bbe540 {
    void** vtable;
    uint8_t unk08[8];
    void** buckets;
};

struct Node_141bbe540 {
    Node_141bbe540* next;
    void* unk08;
    uint16_t unk10;
};

extern "C" bool FUN_141bbe540(Cls_141bbe540* self, void* key, uint16_t* out)
{
    uint32_t idx = reinterpret_cast<uint32_t(*)(Cls_141bbe540*)>(self->vtable[1])(self);
    Node_141bbe540* node = static_cast<Node_141bbe540*>(self->buckets[idx]);
    if (node != nullptr) {
        do {
            bool match = reinterpret_cast<bool(*)(Cls_141bbe540*, void*, void*)>(self->vtable[2])(self, key, node->unk08);
            if (match) {
                *out = node->unk10;
                return true;
            }
            node = node->next;
        } while (node != nullptr);
    }
    return false;
}
}   // namespace f4m_141bbe540

// @f4 0x141bbe5c0
namespace f4m_141bbe5c0 {
// Gamebryo NiTMapBase (src: Gamebryo SDK virtual order and layout).
template <class TKEY, class TVAL>
class NiTMapBase
{
public:
    struct NiTMapItem
    {
        NiTMapItem* m_pkNext;   // 0x00
        TKEY m_key;             // 0x08
        TVAL m_val;             // 0x10
    };

    virtual ~NiTMapBase();
    virtual uint32_t KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    bool GetAt(TKEY key, TVAL& val) const;

    uint32_t m_uiHashSize;          // 0x08
    NiTMapItem** m_ppkHashTable;    // 0x10
};

// Key and value types are assumed (both pointer-sized here).
class NiObject;

template <>
bool NiTMapBase<const char*, NiObject*>::GetAt(const char* key, NiObject*& val) const
{
    uint32_t uiIndex = KeyToHashIndex(key);
    NiTMapItem* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            val = pkItem->m_val;
            return true;
        }
        pkItem = pkItem->m_pkNext;
    }
    return false;
}
}   // namespace f4m_141bbe5c0

// @f4 0x141bbe640
namespace f4m_141bbe640 {
// One node in a hash bucket's chain.  src: reasoned name
struct HashNode
{
    HashNode* next;    // 0x00
    const void* key;   // 0x08
    uint32_t value;    // 0x10
};

// A chained hash table whose hash and key comparison are virtual.  src: reasoned name
struct HashTable
{
    virtual void Unknown00() = 0;
    virtual uint32_t GetBucket(const void* key) = 0;
    virtual bool CompareKeys(const void* lhs, const void* rhs) = 0;

    unsigned char unknown08[8];  // 0x08
    HashNode** buckets;          // 0x10
};

// Looks up a key and copies its value to the output, returning whether it was found.
// src: reasoned name
bool FUN_141bbe640(HashTable* self, const void* key, uint32_t* value)
{
    uint32_t bucket = self->GetBucket(key);
    HashNode* node = self->buckets[bucket];
    while (node)
    {
        if (self->CompareKeys(key, node->key))
        {
            *value = node->value;
            return true;
        }
        node = node->next;
    }
    return false;
}
}   // namespace f4m_141bbe640

// @f4 0x141bbe720
namespace f4m_141bbe720 {
template <class T>
class NiTPointerAllocator
{
};

template <class TKey, class TVal>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKey m_key;
    TVal m_val;
};

template <class TAllocator, class TKey, class TVal>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int HashFunction(TKey key) const;

    void GetNext(void*& pos, TKey& key, TVal& val) const;

    unsigned int m_uiHashSize;
    NiTMapItem<TKey, TVal>** m_ppkHashTable;
};

// src: PC_PDB_2019 0x141bbe720
template <>
void NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, unsigned short>::GetNext(
    void*& pos, const char*& key, unsigned short& val) const
{
    NiTMapItem<const char*, unsigned short>* item =
        static_cast<NiTMapItem<const char*, unsigned short>*>(pos);

    key = item->m_key;
    val = item->m_val;

    if (item->m_pkNext)
    {
        pos = item->m_pkNext;
        return;
    }

    unsigned int index = HashFunction(item->m_key);
    for (++index; index < m_uiHashSize; ++index)
    {
        item = m_ppkHashTable[index];
        if (item)
        {
            pos = item;
            return;
        }
    }

    pos = nullptr;
}
}   // namespace f4m_141bbe720

// @f4 0x141bbe850
namespace f4m_141bbe850 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTSmallArray of pointers: the allocator, then the element count.
struct ScrapPointerArray141bbe850 {
    BSTSmallArrayHeapAllocator<0x20> allocator;  // 00
    BSTArrayBase base;                // 28

    bool FUN_141bbe850(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray141bbe850::FUN_141bbe850(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_141bbe850

// @f4 0x141bbe890
namespace f4m_141bbe890 {
bool FUN_141bbe890(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_141bbe890

// @f4 0x141bbe8a0
namespace f4m_141bbe8a0 {
bool FUN_141bbe8a0(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_141bbe8a0

// @f4 0x141bbe8b0
namespace f4m_141bbe8b0 {
bool FUN_141bbe8b0(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_141bbe8b0

// @f4 0x141bbe8c0
namespace f4m_141bbe8c0 {
bool FUN_141bbe8c0(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}
}   // namespace f4m_141bbe8c0

// @f4 0x141bbe8e0
namespace f4m_141bbe8e0 {
bool FUN_141bbe8e0(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}
}   // namespace f4m_141bbe8e0

// @f4 0x141bbe900
namespace f4m_141bbe900 {
unsigned int FUN_141bbe900(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace f4m_141bbe900

// @f4 0x141bbe910
namespace f4m_141bbe910 {
unsigned int FUN_141bbe910(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace f4m_141bbe910

// @f4 0x141bbe920
namespace f4m_141bbe920 {
unsigned int FUN_141bbe920(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace f4m_141bbe920

// @f4 0x141bbe930
namespace f4m_141bbe930 {
unsigned int FUN_141bbe930(unsigned int* divisor, const char* text)
{
    unsigned int hash = 0;
    while (*text != '\0')
    {
        hash = hash * 0x21 + (int)(signed char)*text;
        ++text;
    }

    return hash % divisor[2];
}
}   // namespace f4m_141bbe930

// @f4 0x141bbe960
namespace f4m_141bbe960 {
unsigned int FUN_141bbe960(unsigned int* divisor, const char* text)
{
    unsigned int hash = 0;
    while (*text != '\0')
    {
        hash = hash * 0x21 + (int)(signed char)*text;
        ++text;
    }

    return hash % divisor[2];
}
}   // namespace f4m_141bbe960

// @f4 0x141bbe990
namespace f4m_141bbe990 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void* FUN_141bb7450(void*) throw();

void FUN_141bbe990(Object* apArg1)
{
    FUN_141bb7450(&apArg1->m18);
}
}   // namespace f4m_141bbe990

// @f4 0x141bbe9a0
namespace f4m_141bbe9a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void* FUN_141bb7450(void*) throw();

void FUN_141bbe9a0(Object* apArg1)
{
    FUN_141bb7450(&apArg1->m18);
}
}   // namespace f4m_141bbe9a0

// @f4 0x141bbe9b0
namespace f4m_141bbe9b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void* FUN_141bb7450(void*) throw();

void FUN_141bbe9b0(Object* apArg1)
{
    FUN_141bb7450(&apArg1->m18);
}
}   // namespace f4m_141bbe9b0

// @f4 0x141bbe9c0
namespace f4m_141bbe9c0 {
extern void* DAT_145c0a220;

void* FUN_141bbe9c0()
{
    return DAT_145c0a220;
}
}   // namespace f4m_141bbe9c0

// @f4 0x141bbe9d0
namespace f4m_141bbe9d0 {
class FUN_141bbe9d0_Object
{
public:
    virtual void DeleteThis(int32_t flags); // 0x00
};

// Reasoned: deletes the object, if any.
void FUN_141bbe9d0(FUN_141bbe9d0_Object* object)
{
    if (object)
        object->DeleteThis(1);
}
}   // namespace f4m_141bbe9d0

// @f4 0x141bbe9f0
namespace f4m_141bbe9f0 {
struct Container
{
    uint8_t unknown000[0x8];
    uint32_t* data;
    uint8_t unknown010[0x4];
    uint32_t count;
    uint32_t unknown018;
};

void FUN_141bbe9f0(Container* object)
{
    for (uint32_t i = 0; i < object->count; ++i)
        object->data[i] = 0;
    object->count = 0;
    object->unknown018 = 0;
}
}   // namespace f4m_141bbe9f0

// @f4 0x141bbea20
namespace f4m_141bbea20 {
struct RefObject_141bbea20 {
    virtual void unk00();
    virtual void release();
    long refCount;                       
};

struct ArrayContainer_141bbea20 {
    uint64_t unk00;                      
    RefObject_141bbea20** items;         
    uint32_t unk10;                      
    uint32_t count;                      
    uint32_t unk18;                      
};

void FUN_141bbea20(ArrayContainer_141bbea20* container)
{
    for (uint32_t i = 0; i < container->count; ++i) {
        RefObject_141bbea20* object = container->items[i];
        if (object != 0) {
            container->items[i] = 0;
            long count0 = _InterlockedDecrement(&object->refCount);
            if (count0 == 0)
                object->release();
        }
    }
    container->count = 0;
    container->unk18 = 0;
}
}   // namespace f4m_141bbea20

// @f4 0x141bbeb10
namespace f4m_141bbeb10 {
// FUN_141bbeb10: empties a Gamebryo hash map: unlinks every item of every bucket, letting the map clear its value
// (clear_value) and free it (free_value), and sets the count to 0. The map is a private stand-in after CommonLibF4
// NiTMapBase.h (layout and virtual slots) until include/ has it.

// src: CommonLibF4 NiTMapBase.h (NiTMapItem)
struct NiTMapItem
{
    NiTMapItem* next;
    void* first;
    void* second;
};

// src: CommonLibF4 NiTMapBase.h
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    void FUN_141bbeb10();

protected:
    virtual uint32_t hash_function(void* key) const;
    virtual bool key_eq(void* left, void* right) const;
    virtual void assign_value(NiTMapItem* value, void* key, void* mapped);
    virtual void clear_value(NiTMapItem* value);
    virtual NiTMapItem* malloc_value() = 0;
    virtual void free_value(NiTMapItem* value) = 0;

    uint32_t _capacity;
    NiTMapItem** _data;
    uint32_t _size;
};

void NiTMapBase::FUN_141bbeb10()
{
    for (uint32_t i = 0; i < _capacity; ++i)
    {
        while (_data[i])
        {
            NiTMapItem* item = _data[i];
            _data[i] = item->next;
            clear_value(item);
            free_value(item);
        }
    }
    _size = 0;
}
}   // namespace f4m_141bbeb10

// @f4 0x141bbebc0
namespace f4m_141bbebc0 {
struct HashChainNode { HashChainNode* next; };
// src: reasoned name; unlinks, destroys and frees every node in a bucket table.
void ClearResourceHashChains(void* table)
{
    char* state = static_cast<char*>(table);
    for (unsigned int index = 0; index < *reinterpret_cast<unsigned int*>(state + 8); ++index) {
        while ((*reinterpret_cast<HashChainNode***>(state + 0x10))[index]) {
            HashChainNode** buckets = *reinterpret_cast<HashChainNode***>(state + 0x10);
            HashChainNode* node = buckets[index];
            buckets[index] = node->next;
            typedef void (*DisposeNode)(void*, HashChainNode*);
            void** vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[4])(table, node);
            vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[6])(table, node);
        }
    }
    *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
}
}   // namespace f4m_141bbebc0

// @f4 0x141bbec70
namespace f4m_141bbec70 {
struct HashChainNode { HashChainNode* next; };
// src: reasoned name; unlinks, destroys and frees every node in a bucket table.
void ClearResourceBucketChains(void* table)
{
    char* state = static_cast<char*>(table);
    for (unsigned int index = 0; index < *reinterpret_cast<unsigned int*>(state + 8); ++index) {
        while ((*reinterpret_cast<HashChainNode***>(state + 0x10))[index]) {
            HashChainNode** buckets = *reinterpret_cast<HashChainNode***>(state + 0x10);
            HashChainNode* node = buckets[index];
            buckets[index] = node->next;
            typedef void (*DisposeNode)(void*, HashChainNode*);
            void** vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[4])(table, node);
            vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[6])(table, node);
        }
    }
    *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
}
}   // namespace f4m_141bbec70

// @f4 0x141bbed70
namespace f4m_141bbed70 {
inline uint32_t decref_18(int64_t * v1, int64_t * v3, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v3 + 8))(v3,v4);
    }
    return count;
}

uint8_t * FUN_141bbed70(uint8_t *self, uint8_t *a1,uint32_t a2)
{
    int64_t *v1;
    int64_t *v2;
    int64_t *v3;
    int64_t *v4;

    if (a2 >= *(uint32_t *)(self + 0x14)) {
        *(uint64_t *)a1 = 0;
        return a1;
    }
    v2 = *(int64_t **)((uint64_t)a2 * 8 + *(int64_t *)(self + 8));
    if (v2 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v2 + 1));
    }
    v4 = (int64_t *)(*(int64_t *)(self + 8) + (uint64_t)a2 * 8);
    v3 = (int64_t *)*v4;
    if (v3 != (int64_t *)0x0) {
        *v4 = 0;
        v1 = v3 + 1;
        decref_18(v1, v3, v4);
    }
    if (v2 != (int64_t *)0x0) {
        *(int *)(self + 0x18) = *(int *)(self + 0x18) + -1;
    }
    if (a2 == *(int *)(self + 0x14) - 1U) {
        *(uint32_t *)(self + 0x14) = *(int *)(self + 0x14) - 1U;
    }
    *(int64_t **)a1 = v2;
    if (v2 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v2 + 1));
    }
    *(int64_t **)a1 = v2;
    if (v2 != (int64_t *)0x0) {
        v3 = v2 + 1;
        if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
            (*(void (**)(int64_t *))(*v2 + 8))(v2);
        }
    }
    return a1;
}
}   // namespace f4m_141bbed70

// @f4 0x141bbee30
namespace f4m_141bbee30 {
template <class TKEY, class TVAL>
struct NiTMapItem
{
	NiTMapItem* m_pkNext;  // 00
	TKEY        m_key;     // 08
	TVAL        m_val;     // 10
};

// src: Gamebryo NiTMapBase::RemoveAt (hash map with virtual key policy)
template <class TKEY, class TVAL>
class NiTMapBase
{
public:
	typedef NiTMapItem<TKEY, TVAL> Item;

	virtual ~NiTMapBase();
	virtual uint32_t KeyToHashIndex(TKEY a_key);                 // 08
	virtual bool IsKeysEqual(TKEY a_key1, TKEY a_key2);          // 10
	virtual void SetValue(Item* a_item, TKEY a_key, TVAL a_val);  // 18
	virtual void ClearValue(Item* a_item);                       // 20
	virtual Item* NewItem();                                     // 28
	virtual void DeleteItem(Item* a_item);                       // 30

	bool FUN_141bbee30(TKEY a_key);

	uint32_t m_uiHashSize;     // 08
	Item**   m_ppkHashTable;   // 10
	uint32_t m_uiCount;        // 18
};

template <>
bool NiTMapBase<uint64_t, uint64_t>::FUN_141bbee30(uint64_t a_key)
{
	uint32_t index = KeyToHashIndex(a_key);
	Item* item = m_ppkHashTable[index];
	if (item) {
		if (IsKeysEqual(a_key, item->m_key)) {
			m_ppkHashTable[index] = item->m_pkNext;
			ClearValue(item);
			DeleteItem(item);
			m_uiCount--;
			return true;
		} else {
			Item* prev = item;
			Item* curr = prev->m_pkNext;
			while (curr) {
				if (IsKeysEqual(a_key, curr->m_key)) {
					prev->m_pkNext = curr->m_pkNext;
					ClearValue(curr);
					DeleteItem(curr);
					m_uiCount--;
					return true;
				}
				prev = curr;
				curr = curr->m_pkNext;
			}
		}
	}
	return false;
}
}   // namespace f4m_141bbee30

// @f4 0x141bbef40
namespace f4m_141bbef40 {
struct NiObjectGroup;  // NiObjectGroup

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32>>
struct NiObjectGroupPtrArraySmall32 : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiObjectGroupPtrArraySmall32::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, sizeof(NiObjectGroup*));
}
}   // namespace f4m_141bbef40

// @f4 0x141bbef80
namespace f4m_141bbef80 {
// Stores a pointer into a slot of a sparse pointer array, growing the used size and keeping the occupied count.

struct SlotArray
{
    void*           owner;
    void**          slots;
    unsigned short  capacity;
    unsigned short  size;
    unsigned short  occupied;
};

void FUN_141bbef80(SlotArray* array, unsigned int index, void** value)
{
    if (index >= array->size) {
        array->size = (unsigned short)(index + 1);
        if (*value) {
            ++array->occupied;
        }
    } else if (*value) {
        if (!array->slots[index]) {
            ++array->occupied;
        }
    } else if (array->slots[index]) {
        --array->occupied;
    }
    array->slots[index] = *value;
}
}   // namespace f4m_141bbef80

// @f4 0x141bbeff0
namespace f4m_141bbeff0 {
// Gamebryo NiTArray-style array with 32-bit sizes.
class IndexArray_141bbeff0
{
public:
    virtual ~IndexArray_141bbeff0();

    void FUN_141bbeff0(uint32_t index, const uint32_t& element);

    uint32_t* base;     // 0x08
    uint32_t maxSize;   // 0x10
    uint32_t size;      // 0x14
    uint32_t usedSize;  // 0x18
    uint32_t growBy;    // 0x1c
};

void IndexArray_141bbeff0::FUN_141bbeff0(uint32_t index, const uint32_t& element)
{
        if (index >= size)
        {
            size = index + 1;
            if (element != 0)
                ++usedSize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++usedSize;
        }
        else if (base[index] != 0)
        {
            --usedSize;
        }
        base[index] = element;
    }
}   // namespace f4m_141bbeff0
