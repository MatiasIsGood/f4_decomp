// src/f4staging/f4blk_142850000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "BSTSingletonSDM.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x14285f090
namespace f4m_14285f090 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct ListEntry
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_object10;  // 10
};

// The owner's member at +0x10 that takes the entry (FUN_141bb7480).
struct EntryList
{
	void* m_head;  // 00

	void FUN_141bb7480(ListEntry* a_entry);
};

struct EntryListOwner
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	EntryList m_list;  // 10

	void FUN_14285f090(ListEntry* a_entry);
};

// Drops the entry's pointer at +0x10 (set to null, the old object released), then hands the entry to the list at
// +0x10.
void EntryListOwner::FUN_14285f090(ListEntry* a_entry)
{
	NiRefObject* old = a_entry->m_object10.m_object;
	if (old) {
		a_entry->m_object10.m_object = 0;
		old->DecRefCount();
	}
	m_list.FUN_141bb7480(a_entry);
}
}   // namespace f4m_14285f090

// @f4 0x14285f0e0
namespace f4m_14285f0e0 {
void FUN_14285f0e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 != value61)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(value1);
        *reinterpret_cast<uint64_t*>(arg2) = value111;
        const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value171);
        *reinterpret_cast<uint64_t*>(arg1) = value201;
        if (!(value201 == 0)) {
            *reinterpret_cast<uint64_t*>(value201 + 0x8) = static_cast<uint64_t>(0);
        } else {
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        }
    } else {
        const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(value1 != value491)) {
            *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
            const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value601;
            if (!(value601 == 0)) {
                *reinterpret_cast<uint64_t*>(value601) = static_cast<uint64_t>(0);
            } else {
                *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
            }
        } else {
            const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
            const uint64_t value911 = *reinterpret_cast<const uint64_t*>(value1);
            *reinterpret_cast<uint64_t*>(arg2) = value911;
            if (!(value871 == 0)) {
                *reinterpret_cast<uint64_t*>(value871) = value911;
            }
            if (!(value911 == 0)) {
                *reinterpret_cast<uint64_t*>(value911 + 0x8) = value871;
            }
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) - 1);
}
}   // namespace f4m_14285f0e0

// @f4 0x14285f160
namespace f4m_14285f160 {
struct Node
{
    Node* next;
    uint8_t unknown008[0x8];
    uint64_t value;
};

struct List
{
    Node* head;

    Node* FUN_14285f160(const uint64_t& value, Node* start);
};

Node* List::FUN_14285f160(const uint64_t& value, Node* start)
{
    if (!start)
    {
        start = head;
    }
    if (start)
    {
        uint64_t target = value;
        do
        {
            const uint64_t& item = start->value;
            Node* current = start;
            start = start->next;
            if (target == item)
            {
                return current;
            }
        } while (start);
    }
    return 0;
}
}   // namespace f4m_14285f160

// @f4 0x14285f190
namespace f4m_14285f190 {
class NiAVObject;

class BSShaderManager
{
public:
    static void GarbageCollectorAdd(NiAVObject* apObject);
};

extern void (*DAT_146721a68)(NiAVObject*);

// src: PC_PDB_2019 0x14285f190
void BSShaderManager::GarbageCollectorAdd(NiAVObject* apObject)
{
    DAT_146721a68(apObject);
}
}   // namespace f4m_14285f190

// @f4 0x14285f1a0
namespace f4m_14285f1a0 {
// FUN_14285f1a0: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_14285f1a0 {
    uint64_t* data;  // 00

    uint64_t* FUN_14285f1a0(uint32_t a_index);
};

uint64_t* Object_14285f1a0::FUN_14285f1a0(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_14285f1a0

// @f4 0x14285f1b0
namespace f4m_14285f1b0 {
struct UnkObject {
    void* unk00;
};

void* FUN_14285f1b0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_14285f1b0

// @f4 0x14285f1c0
namespace f4m_14285f1c0 {
class BSLight;

bool FUN_14285f1c0(const BSLight*)
{
    return false;
}
}   // namespace f4m_14285f1c0

// @f4 0x14285f1d0
namespace f4m_14285f1d0 {
// The payload a list entry carries at offset 0x10.
struct ListPayload {
    void* unk00;
    void* unk08;
};

// One entry of the singly linked list.
struct ListEntry {
    ListEntry* next;
    void* unk08;
    ListPayload payload;
};

// Detach the head entry of the list and return the payload it carries.
ListPayload* FUN_14285f1d0(void* unused, ListEntry** cursor)
{
    ListPayload* payload = &(*cursor)->payload;
    *cursor = (*cursor)->next;
    return payload;
}
}   // namespace f4m_14285f1d0

// @f4 0x14285f1e0
namespace f4m_14285f1e0 {
__m128 FUN_14285f1e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg1 + 0x20));
    const __m128 value2 = _mm_load_ps(reinterpret_cast<const float*>(arg1 + 0x30));
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg1 + 0x40));
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(arg1 + 0x50));
    _mm_store_ps(reinterpret_cast<float*>(arg3), value1);
    _mm_store_ps(reinterpret_cast<float*>(arg3 + 0x10), value2);
    _mm_store_ps(reinterpret_cast<float*>(arg3 + 0x20), value3);
    _mm_store_ps(reinterpret_cast<float*>(arg3 + 0x30), value4);
    return value1;
}
}   // namespace f4m_14285f1e0

// @f4 0x14285f210
namespace f4m_14285f210 {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSLightPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSLight*));
}
}   // namespace f4m_14285f210

// @f4 0x14285f240
namespace f4m_14285f240 {
struct Node_14285f240 {
    Node_14285f240* next;
    Node_14285f240* prev;
};

struct List_14285f240 {
    Node_14285f240* head;
    Node_14285f240* tail;
};

extern "C" void FUN_14285f240(List_14285f240* self, Node_14285f240* node, Node_14285f240* pos)
{
    if (node == pos) {
        return;
    }
    if (self->head == node) {
        self->head = node->next;
    }
    if (self->head == pos) {
        self->head = node;
    }
    if (self->tail == node) {
        self->tail = node->prev;
    }
    if (node->next != nullptr) {
        node->next->prev = node->prev;
    }
    if (node->prev != nullptr) {
        node->prev->next = node->next;
    }
    Node_14285f240* prev = pos->prev;
    node->next = pos;
    node->prev = prev;
    if (prev != nullptr) {
        prev->next = node;
    }
    pos->prev = node;
}
}   // namespace f4m_14285f240

// @f4 0x14285f2a0
namespace f4m_14285f2a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* FUN_141bb7450(void*) throw();

void FUN_14285f2a0(Object* apArg1)
{
    FUN_141bb7450(&apArg1->m10);
}
}   // namespace f4m_14285f2a0

// @f4 0x14285f2b0
namespace f4m_14285f2b0 {
uintptr_t FUN_14285f2b0(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_14285f2b0

// @f4 0x14285f2c0
namespace f4m_14285f2c0 {
float FUN_14285f2c0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa0);
}
}   // namespace f4m_14285f2c0

// @f4 0x14285f2d0
namespace f4m_14285f2d0 {
extern void* DAT_146721a68;

bool FUN_14285f2d0()
{
    return DAT_146721a68 != 0;
}
}   // namespace f4m_14285f2d0

// @f4 0x14285f2e0
namespace f4m_14285f2e0 {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void* FUN_14285f2e0(Obj* self) { return self->m_value; }
}   // namespace f4m_14285f2e0

// @f4 0x14285f2f0
namespace f4m_14285f2f0 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDwordA0To0AndA4To4AndA8To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[40];
    dest[1] = src[41];
    dest[2] = src[42];
    return dest;
}
}   // namespace f4m_14285f2f0

// @f4 0x14285f310
namespace f4m_14285f310 {
struct UnkObject {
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
    uint8_t unk60;
};

void* FUN_14285f310(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_14285f310

// @f4 0x14285f320
namespace f4m_14285f320 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDwordACTo0AndB0To4AndB4To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[43];
    dest[1] = src[44];
    dest[2] = src[45];
    return dest;
}
}   // namespace f4m_14285f320

// @f4 0x14285f340
namespace f4m_14285f340 {
void FUN_14285f340(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14285f340

// @f4 0x14285f5a0
namespace f4m_14285f5a0 {
// Ref-counted object; the release path is the engine's
// DecRefCount(): atomic decrement, DeleteThis() at zero.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08

    void DecRefCount()
    {
        long refCount = _InterlockedDecrement(&m_uiRefCount);
        if (refCount == 0)
            DeleteThis();
    }
};

struct NiTListItem
{
    NiTListItem* m_pkNext;    // +0x00
    NiTListItem* m_pkPrev;    // +0x08
    NiRefObject* m_spObject;  // +0x10
};

// Node storage of the list.
struct NiTListPool
{
    uint32_t m_uiCount;   // +0x00
};

struct NiTList
{
    NiTListItem* m_pkFirst;   // +0x00
    NiTListItem* m_pkLast;    // +0x08
    NiTListPool m_kPool;      // +0x10
};

extern void FUN_141bb7480(NiTListPool* pool, NiTListItem* item);

// src: reasoned name (list node storage)
void FUN_14285f5a0(NiTList* list)
{
    NiTListItem* next = list->m_pkFirst;
    while (next)
    {
        NiTListItem* item = next;
        next = next->m_pkNext;

        if (item->m_spObject)
        {
            NiRefObject* object = item->m_spObject;
            item->m_spObject = 0;
            object->DecRefCount();
        }

        FUN_141bb7480(&list->m_kPool, item);
    }

    list->m_kPool.m_uiCount = 0;
    list->m_pkFirst = 0;
    list->m_pkLast = 0;
}
}   // namespace f4m_14285f5a0

// @f4 0x14285f610
namespace f4m_14285f610 {
// Stand-in (Q5 flagged until include/ has the class): data at 0, base at +0x10.
class Cls14285f610 {
public:
    void* f00;                  // +0x00 data block
    char pad1[8];               // Q4 debt (0x08-0x0f)
    BSTArrayBase f10;           // +0x10 (size field at +0x10)

    void FUN_14285f610(uint32_t idx, uint32_t num);
};

void Cls14285f610::FUN_14285f610(uint32_t idx, uint32_t num)
{
    uint32_t sz = f10.size;
    uint32_t avail = sz - idx - num;
    uint32_t n = avail < num ? avail : num;
    f10.MoveItems(f00, idx, sz - n, n, 8);
    f10.size -= num;
}
}   // namespace f4m_14285f610

// @f4 0x14285f670
namespace f4m_14285f670 {
void FUN_14285f670(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_14285f670

// @f4 0x14285f6d0
namespace f4m_14285f6d0 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

void FUN_141b10d10(uint32_t* count, void** entries, uint32_t start,
                   uint32_t source, uint32_t length, uint32_t elementSize);

void FUN_14285f6d0(PointerArray* array, uint32_t start, uint32_t length)
{
    uint32_t available = array->count - start - length;
    uint32_t moveCount = available < length ? available : length;
    FUN_141b10d10(&array->count, array->entries, start, array->count - moveCount,
                  moveCount, sizeof(*array->entries));
    array->count -= length;
}
}   // namespace f4m_14285f6d0

// @f4 0x14285f860
namespace f4m_14285f860 {
// src: PC_PDB_2019 0x14285f860 (declaration types; members are read and written at byte offsets)

void FUN_141bb7480(uint8_t*, uint8_t*);
void FUN_14285f730();
void FUN_14285f950();

uint8_t* FUN_14285f860(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    int32_t r6;
    t0 = *(uint64_t*)(a2);
    if ((t0 == *(uint64_t*)(self))) {
        *(uint64_t*)(a2) = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
        FUN_14285f730();
        return a1;
    } else {
        if ((t0 == *(uint64_t*)(self + 0x8))) {
            *(uint64_t*)(a2) = (uint64_t)0;
            FUN_14285f950();
            return a1;
        } else {
            t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
            *(uint64_t*)(a2) = t2;
            if ((t1 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t1) = t2;
                v0 = t1;
            } else {
                v0 = (uint64_t)0;
            }
            if ((t2 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8) = v0;
                v1 = t2;
            } else {
                v1 = (uint64_t)0;
            }
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
            if ((t3 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
                v2 = t3;
            } else {
                v2 = (uint64_t)0;
            }
            t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
            if ((t4 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = (uint64_t)0;
                r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
                if ((r5 == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
                }
            }
            FUN_141bb7480((self + 0x10), (uint8_t*)t0);
            *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) - 1);
            *(uint64_t*)(a1) = v2;
            if ((v2 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)v2 + 0x8));
                v3 = v2;
            } else {
                v3 = (uint64_t)0;
            }
            *(uint64_t*)(a1) = v3;
            if ((v3 != (uint64_t)0)) {
                r6 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)v3 + 0x8));
                if ((r6 == 0)) {
                    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v3) + 0x8))(v3);
                }
                v4 = v3;
            } else {
                v4 = (uint64_t)0;
            }
            return a1;
        }
    }
}
}   // namespace f4m_14285f860

// @f4 0x14285fa50
namespace f4m_14285fa50 {
class BSMaterialManager;
extern BSMaterialManager* DAT_1459d96a0;
extern bool DAT_146723a18;
template<class T> class BSTSingletonSDMOpStaticBuffer {};
template<class T,class Op> struct BSTSDMTraits {typedef T Singleton;typedef Op Operations;static void Register(T* value){DAT_1459d96a0=value;}};
template<class Traits> struct BSTSingletonSDMBase:public Traits,public Traits::Operations {BSTSingletonSDMBase(){Traits::Register(static_cast<typename Traits::Singleton*>(this));}};
template<class T,template<class>class Op> class BSTSingletonSDM:public BSTSingletonSDMBase<BSTSDMTraits<T,Op<T> > > {};
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t,unsigned int,bool);
    static MemoryManager& GetInstance(){if(DAT_1438cce00!=2)UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00);return DAT_1438cc980;}
protected:static void UpdateInitState(char*,unsigned int*);
};
template<class T> class BSTAtomicValue {
public:
    T Value;
    BSTAtomicValue(T value){SetValue(value);}
    typename std::remove_volatile<T>::type SetValue(const T& value){return Value=value;}
};
class BSShaderMaterial;
class BSMaterialManager:public BSTSingletonSDM<BSMaterialManager,BSTSingletonSDMOpStaticBuffer> {
public:
    BSShaderMaterial** ppTable;
    unsigned int TableSize,Active,MaxActive;
    BSTAtomicValue<unsigned int> UniqueCounter;
    BSTAtomicValue<volatile unsigned int> Ctrl;
    BSMaterialManager();
};
// src: PC_PDB_2019 0x14285fa50
BSMaterialManager::BSMaterialManager()
    :ppTable(static_cast<BSShaderMaterial**>(MemoryManager::GetInstance().Allocate(8192*sizeof(BSShaderMaterial*),0,false))),TableSize(8192),Active(0),MaxActive(5461),UniqueCounter(0),Ctrl(0) {
    memset(ppTable,0,TableSize*sizeof(*ppTable));
    DAT_146723a18=true;
}
}   // namespace f4m_14285fa50

// @f4 0x14285fae0
namespace f4m_14285fae0 {
extern unsigned char DAT_146723a18;
extern void* DAT_1459d96a0;

void FUN_14285fae0()
{
    DAT_146723a18 = 0;
    DAT_1459d96a0 = 0;
}
}   // namespace f4m_14285fae0

// @f4 0x14285fb00
namespace f4m_14285fb00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) { _InterlockedExchange((long *)&value, desired); }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
  virtual ~BSShaderMaterial();
  virtual BSShaderMaterial *Create() const;
  virtual void CopyMembers(const BSShaderMaterial *);
  virtual unsigned ComputeCRC32(unsigned, bool) const;
  virtual BSShaderMaterial *GetDefault() const;
  virtual unsigned GetType() const;
  void GetRegistrationPolicy(bool &forceUnique) const {
    switch (GetType()) {
    case 5:
      forceUnique = true;
      break;
    default:
      forceUnique = false;
      break;
    }
  }
  bool IsCopy(const BSShaderMaterial *) const;
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  NiPoint2 kTexCoordOffset[2], kTexCoordScale[2];
  unsigned uiHashKey, uiUniqueCode;
};

extern BSShaderMaterial DAT_1438c9538;
extern bool DAT_146723a18;
extern BSTAtomicValue<unsigned> DAT_146723a1c, DAT_146723a20;

class BSMaterialManager : public BSTSingletonSDM<BSMaterialManager, BSTSingletonSDMOpStaticBuffer> {
  BSShaderMaterial **ppTable;
  unsigned TableSize, Active, MaxActive;
  BSTAtomicValue<unsigned> UniqueCounter;
  BSTAtomicValue<volatile unsigned> Ctrl;

  static __forceinline BSShaderMaterial **AllocateTable(unsigned count) {
    MemoryManager &manager = MemoryManager::Instance();
    size_t bytes = size_t(count) * sizeof(BSShaderMaterial *);
    BSShaderMaterial **table = static_cast<BSShaderMaterial **>(manager.Allocate(bytes, 0, false));
    memset(table, 0, bytes);
    return table;
  }

  __forceinline void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned expected = Ctrl.value & 0x7fffffffu;
    unsigned observed = Ctrl.compareExchange(expected, expected + 1);
    while (observed != expected) {
      if (observed & 0x80000000u) {
        arSleeper.wait();
        expected = Ctrl.value;
      } else {
        expected = observed;
      }
      expected &= 0x7fffffffu;
      observed = Ctrl.compareExchange(expected, expected + 1);
    }
  }

  __forceinline bool TryWrite(BSSafeSleep &sleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      sleeper.wait();
    }
    return acquired;
  }

  __forceinline static unsigned FreeSlot(BSShaderMaterial **table, unsigned mask, unsigned key) {
    unsigned i = key & mask;
    while (table[i])
      i = (5 * i + 1) & mask;
    return i;
  }

  __forceinline BSShaderMaterial *RegisterImpl(BSShaderMaterial *apMaterial, bool &abForceUnique,
                                               bool abDefaultGlowmap) {
    BSShaderMaterial *result = 0;
    if (DAT_146723a18 && apMaterial) {
      const bool requested = abForceUnique;
      apMaterial->GetRegistrationPolicy(abForceUnique);
      abForceUnique |= requested;
      if (!abForceUnique) {
        if ((apMaterial->uiHashKey != ~0u && !apMaterial->uiUniqueCode) ||
            apMaterial == apMaterial->GetDefault()) {
          apMaterial->IncRef();
          result = apMaterial;
        } else {

          unsigned code = unsigned(abDefaultGlowmap) << 31;
          unsigned key = apMaterial->ComputeCRC32(code, false);
          BSSafeSleep sleeper;
          do {
            AcquireReadCtrl(sleeper);
            unsigned remaining = TableSize;
            unsigned mask = remaining - 1;
            unsigned empty = ~0u;
            bool done = false;
            unsigned i = key & mask;
            while (!done && remaining) {
              BSShaderMaterial *entry = ppTable[i];
              if (!entry) {
                if (empty == ~0u)
                  empty = i;
                done = true;
              } else if (entry == &DAT_1438c9538) {
                if (empty == ~0u)
                  empty = i;
              } else if (entry->uiHashKey == key) {
                done = entry->IsCopy(apMaterial);
                if (done) {
                  result = ppTable[i];
                  result->IncRef();
                  // Publish the reference before releasing the read lock.
                  _mm_mfence();
                  Ctrl.decrement();
                }
                DAT_146723a1c.increment();
              }
              i = (5 * i + 1) & mask;
              --remaining;
            }

            if (result)
              break;
            if (!TryWrite(sleeper))
              continue;
            DAT_146723a20.increment();
            if (Active == MaxActive) {
              unsigned count = TableSize << 1;
              BSShaderMaterial **table = AllocateTable(count);
              unsigned mask = count - 1;
              for (unsigned j = 0; j < TableSize; ++j) {
                BSShaderMaterial *old = ppTable[j];
                if (old)
                  table[FreeSlot(table, mask, old->uiHashKey)] = old;
              }
              i = FreeSlot(table, mask, key);
              result = apMaterial->Create();
              if (result) {
                result->CopyMembers(apMaterial);
                result->uiHashKey = key;
                result->uiUniqueCode = code;
                result->IncRef();
                table[i] = result;
                ++Active;
                TableSize = count;
                MaxActive = count * 2 / 3;
                BSShaderMaterial **old = ppTable;
                MemoryManager::Instance().Deallocate(old, false);
                ppTable = table;
              }
            } else {
              result = apMaterial->Create();
              if (result) {
                result->CopyMembers(apMaterial);
                result->uiHashKey = key;
                result->uiUniqueCode = code;
                result->IncRef();
                ppTable[empty] = result;
                ++Active;
              }
            }
            // Publish the table update before releasing the write lock.
            _mm_mfence();
            Ctrl.releaseWriter(0);
          } while (!result);
        }
      } else {
        result = apMaterial->Create();
        result->CopyMembers(apMaterial);
        result->uiHashKey = ~0u;
        result->uiUniqueCode = _InterlockedIncrement((long *)&UniqueCounter.value);
        result->IncRef();
      }
    }
    return result;
  }

public:
  BSShaderMaterial *RegisterMaterial(BSShaderMaterial *, bool, bool);
};

// src: PC_PDB_2019 0x14285fb00
BSShaderMaterial *BSMaterialManager::RegisterMaterial(BSShaderMaterial *apMaterial, bool abForceUnique,
                                                      bool abDefaultGlowmap) {
  return RegisterImpl(apMaterial, abForceUnique, abDefaultGlowmap);
}
}   // namespace f4m_14285fb00

// @f4 0x14285ffa0
namespace f4m_14285ffa0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) { _InterlockedExchange((long *)&value, desired); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

class BSShaderMaterial {
public:
  virtual ~BSShaderMaterial();
  virtual BSShaderMaterial *Create() const;
  virtual void CopyMembers(const BSShaderMaterial *);
  virtual unsigned ComputeCRC32(unsigned, bool) const;
  virtual BSShaderMaterial *GetDefault() const;
  virtual unsigned GetType() const;
  long refs;
  float kTexCoordOffset[2][2], kTexCoordScale[2][2];
  unsigned uiHashKey, uiUniqueCode;
};
extern BSShaderMaterial DAT_1438c9538;
extern bool DAT_146723a18;

class BSMaterialManager {
  char singleton;
  BSShaderMaterial **ppTable;
  unsigned TableSize, Active, MaxActive;
  unsigned UniqueCounter;
  BSTAtomicValue<volatile unsigned> Ctrl;

public:
  void UnregisterMaterial(BSShaderMaterial *apMaterial);
};

// src: PC_PDB_2019 0x14285ffa0
void BSMaterialManager::UnregisterMaterial(BSShaderMaterial *apMaterial) {
  if (!DAT_146723a18)
    return;
  if (_InterlockedDecrement(&apMaterial->refs) != 0)
    return;
  if (apMaterial->uiHashKey == ~0u) {
    delete apMaterial;
    return;
  }
  BSSafeSleep sleeper;
  while (Ctrl.compareExchange(0, 0x80000000u) != 0)
    sleeper.wait();
  unsigned remaining = TableSize;
  unsigned mask = remaining - 1;
  unsigned i = apMaterial->uiHashKey & mask;
  unsigned found = ~0u;
  while (remaining && found == ~0u) {
    if (ppTable[i] == apMaterial)
      found = i;
    i = (5 * i + 1) & mask;
    --remaining;
  }
  if (apMaterial->refs == 0) {
    if (found != ~0u) {
      ppTable[found] = &DAT_1438c9538;
      --Active;
      _mm_mfence();
    }
    _mm_mfence();
    Ctrl.releaseWriter(0);
    delete apMaterial;
  } else {
    _mm_mfence();
    Ctrl.releaseWriter(0);
  }
}
}   // namespace f4m_14285ffa0
