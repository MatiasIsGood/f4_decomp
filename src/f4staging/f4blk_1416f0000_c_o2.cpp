// src/f4staging/f4blk_1416f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>

// @f4 0x1416fc080
namespace f4m_1416fc080 {
struct Pool_1416fc080;

extern "C" void* FUN_141b13790(Pool_1416fc080* pool, unsigned int size);

struct Block_1416fc080
{
    unsigned char data[0x800];
    Block_1416fc080* next;
};

struct Pool_1416fc080
{
    unsigned char pad_0[0x8];
    Block_1416fc080** tail;
    Block_1416fc080* current;
    Block_1416fc080* recycled;
    unsigned char* cursor;
    Block_1416fc080* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_1416fc080(Pool_1416fc080* pool)
{
    Block_1416fc080* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x800)
    {
        Block_1416fc080* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_1416fc080*)FUN_141b13790(pool, 0x808);
        }
        if (fresh != 0)
        {
            Block_1416fc080** link = &fresh->next;
            *link = 0;
            Block_1416fc080** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x8;
    return result;
}
}   // namespace f4m_1416fc080

// @f4 0x1416fc110
namespace f4m_1416fc110 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_1416fc110(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_1416fc110

// @f4 0x1416fc1e0
namespace f4m_1416fc1e0 {
// FUN_1416fc1e0: appends a run of 16-bit elements to a Havok array (the SDK's hkArrayBase::_append): the array grows
// first when the new size passes its capacity (to the larger of the new size and twice the capacity, through
// hkArrayUtil::_reserve, FUN_1414d7140), then the elements are copied in and the size grows. Written after the Havok
// 2014.1.0 SDK headers (hkArray.h/.inl, hkArrayUtil.h/.inl, hkBaseTypes.h), whose HK_FORCE_INLINE is __forceinline
// on this compiler; private stand-ins of those classes until include/ has them. The element type is 16-bit plain
// data; which one cannot be told from this code.

typedef unsigned short hkUint16;   // src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

class hkMemoryAllocator;

// The SDK's type traits, as far as this plain-data element needs them.
namespace hkTrait
{
    struct TypeIsPod {};

    template <typename T>
    struct IsPodType
    {
        typedef TypeIsPod type;
    };
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl
struct hkArrayUtil
{
    template <typename T>
    static __forceinline void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TypeIsPod)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy[i];
        }
    }

    static hkResult FUN_1414d7140(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);   // hkArrayUtil::_reserve
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = int(0x3FFFFFFF),
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    __forceinline int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::FUN_1414d7140(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }

    // The SDK's _append.
    void FUN_1416fc1e0(hkMemoryAllocator& alloc, const T* a, int numtoinsert);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::FUN_1416fc1e0(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
{
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity())
    {
        _reserve(alloc, newsize);
    }
    hkArrayUtil::constructWithArray(m_data + m_size, numtoinsert, a, typename hkTrait::IsPodType<T>::type());
    m_size = newsize;
}

template void hkArrayBase<hkUint16>::FUN_1416fc1e0(hkMemoryAllocator& alloc, const hkUint16* a, int numtoinsert);
}   // namespace f4m_1416fc1e0

// @f4 0x1416fc280
namespace f4m_1416fc280 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hkbBehaviorGraph {
public:
    // class key unknown (no RTTI)
    struct StateMachineInfo {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbBehaviorGraph::StateMachineInfo)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1416fc280

// @f4 0x1416fc350
namespace f4m_1416fc350 {
// Moves the elements of the container into a new block.  src: reasoned name
extern "C" void FUN_1414d7140(void* container, void* source, void* table, int32_t count,
                              int32_t elementSize);

// The table whose capacity word is at 0x0c.  src: reasoned name
struct Table {
    uint8_t pad000[0x0c];
    uint32_t capacityFlags;  // 0x0c
};

// The container being grown: its element count is the first word.  src: reasoned name
struct Container {
    uint32_t count;  // 0x00
};

// Appends one element, doubling the table capacity when it is too small.  src: reasoned name
Container* FUN_1416fc350(Table* table, Container* container, void* source, int32_t count)
{
    int32_t capacity = (int32_t)(table->capacityFlags & 0x3fffffff);
    if (capacity < count) {
        int32_t grown = capacity + capacity;
        if (count < grown)
            count = grown;

        FUN_1414d7140(container, source, table, count, 2);
        return container;
    }

    container->count = 0;
    return container;
}
}   // namespace f4m_1416fc350

// @f4 0x1416fc3a0
namespace f4m_1416fc3a0 {
uint64_t FUN_1414d7140(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_1416fc3a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg4)))) {
        FUN_1414d7140(arg2, arg3, arg1, arg4, 4);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_1416fc3a0

// @f4 0x1416fc440
namespace f4m_1416fc440 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1416fc440(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1416fc440

// @f4 0x1416fc4e0
namespace f4m_1416fc4e0 {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator DAT_14382a4d0;     // hkContainerHeapAllocator::s_alloc

struct Element_1416fc4e0
{
    char data[0x30];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void FUN_1416fc4e0(hkArray<Element_1416fc4e0>* array)
{
    array->clearAndDeallocate();
}
}   // namespace f4m_1416fc4e0

// @f4 0x1416fc620
namespace f4m_1416fc620 {
int FUN_1416fc620(int64_t argument1,int argument2)
{
  if (argument2 < 0) {
    return argument2;
  }
  return *(int *)(*(int64_t *)(argument1 + 0x10) + (int64_t)argument2 * 4);
}
}   // namespace f4m_1416fc620

// @f4 0x1416fc640
namespace f4m_1416fc640 {
class Target
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual uint32_t unknown020(uint32_t value);
};

class Object
{
public:
    uint8_t unknown000[0xf0];
    Target* target;
};

uint32_t FUN_1416fc640(Object* object, uint32_t value)
{
    Target* target = object->target;
    if (target == NULL)
        return value;
    return target->unknown020(value);
}
}   // namespace f4m_1416fc640

// @f4 0x1416fc660
namespace f4m_1416fc660 {
int64_t FUN_1416dc990(void* self, int64_t index, int64_t count);

int FUN_1416fc660(void* self, int index, int64_t count)
{
    if (index < 0)
        return index;

    return (int)FUN_1416dc990((char*)self + 0x20, index, -1);
}
}   // namespace f4m_1416fc660

// @f4 0x1416fc680
namespace f4m_1416fc680 {
struct Node
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint32_t unknown028();
};

struct Object
{
    uint8_t unknown000[0xf0];
    Node* node;
};

uint32_t FUN_1416fc680(Object* object, uint32_t value)
{
    Node* node = object->node;
    if (node == NULL)
        return value;
    return node->unknown028();
}
}   // namespace f4m_1416fc680

// @f4 0x1416fc6a0
namespace f4m_1416fc6a0 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t FUN_1416fc6a0(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace f4m_1416fc6a0

// @f4 0x1416fc6d0
namespace f4m_1416fc6d0 {
uint32_t FUN_1416fc6d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))))) * 8));
    return value2;
}
}   // namespace f4m_1416fc6d0

// @f4 0x1416fc6e0
namespace f4m_1416fc6e0 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t FUN_1416fc6e0(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace f4m_1416fc6e0

// @f4 0x1416fc720
namespace f4m_1416fc720 {
struct Obj {
    char m_pad[0xd8];
    int m_value;
};

int FUN_1416fc720(Obj* self) { return self->m_value; }
}   // namespace f4m_1416fc720

// @f4 0x1416fc730
namespace f4m_1416fc730 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* FUN_1416fc730(Obj* self) { return self->m_value; }
}   // namespace f4m_1416fc730

// @f4 0x1416fc740
namespace f4m_1416fc740 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1416fc740(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1416fc740

// @f4 0x1416fc750
namespace f4m_1416fc750 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1416fc750(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1416fc750

// @f4 0x1416fc760
namespace f4m_1416fc760 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1416fc760(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1416fc760

// @f4 0x1416fc770
namespace f4m_1416fc770 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
};
int FUN_1416fc770(const UnknownRecord* record)
{
    return record->unk68;
}
}   // namespace f4m_1416fc770

// @f4 0x1416fc780
namespace f4m_1416fc780 {
// Forward declarations for Havok Behavior types (not in shared headers yet) // src: PDB 1.10.155

struct hkbStateMachine__StateInfo; // src: PDB 1.10.155

struct hkArrayPtr_StateInfo // src: PDB 1.10.155
{
    hkbStateMachine__StateInfo **m_data;
};

struct hkbStateMachine // src: PDB 1.10.155
{
    char _pad[0xd0];
    const hkbStateMachine__StateInfo **m_states;
};

/* hkbStateMachine::getStateInfoByIndex // src: PDB 1.10.155 */
const hkbStateMachine__StateInfo *FUN_1416fc780(hkbStateMachine *pThis, int stateIndex)
{
    return pThis->m_states[stateIndex];
}
}   // namespace f4m_1416fc780

// @f4 0x1416fc790
namespace f4m_1416fc790 {
// Reads the 16-bit value at offset 8 of entry `index` in the table the object points to.
uint16_t FUN_1416fc790(uint8_t** owner, int index) {
    return *(uint16_t*)(*owner + (int64_t)index * 16 + 8);
}
}   // namespace f4m_1416fc790

// @f4 0x1416fc7a0
namespace f4m_1416fc7a0 {
struct Obj {
    char m_pad_0x0[0x100];
    void* m_value;
};

void* FUN_1416fc7a0(Obj* self) { return self->m_value; }
}   // namespace f4m_1416fc7a0

// @f4 0x1416fc7b0
namespace f4m_1416fc7b0 {
// FUN_1416fc7b0: 8 bytes.
// src: disasm analysis - sign-extend and tail call (member function, second param)
struct SomeClass {
    void FUN_1416dc990(int64_t);
    void FUN_1416fc7b0(int32_t val);
};

void SomeClass::FUN_1416fc7b0(int32_t val)
{
    this->FUN_1416dc990(static_cast<int64_t>(val));
}
}   // namespace f4m_1416fc7b0

// @f4 0x1416fc7c0
namespace f4m_1416fc7c0 {
__int64 FUN_1416dc990(void* table, unsigned __int64 key, __int64 defaultValue);

// FUN_1416fc7c0: widens the default value to 64 bits and forwards to the lookup.
__int64 FUN_1416fc7c0(void* table, unsigned __int64 key, int defaultValue)
{
    return FUN_1416dc990(table, key, defaultValue);
}
}   // namespace f4m_1416fc7c0

// @f4 0x1416fc7d0
namespace f4m_1416fc7d0 {
extern char DAT_14382a4d0[];
void FUN_1416dca50(unsigned __int64, void*, unsigned int, unsigned __int64);

void FUN_1416fc7d0(unsigned __int64 auiArg0, unsigned short auiArg1, unsigned __int64 auiArg2)
{
	FUN_1416dca50(auiArg0, DAT_14382a4d0, (unsigned short)auiArg1, auiArg2);
}
}   // namespace f4m_1416fc7d0

// @f4 0x1416fc7f0
namespace f4m_1416fc7f0 {
extern char DAT_14382a4d0[];
void FUN_1416dca50(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void FUN_1416fc7f0(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned short auiArg2)
{
	FUN_1416dca50(auiArg0, DAT_14382a4d0, (int)((unsigned int)auiArg1), (short)((unsigned short)auiArg2));
}
}   // namespace f4m_1416fc7f0

// @f4 0x1416fc810
namespace f4m_1416fc810 {
extern char DAT_14382a4d0[];
void FUN_1416dca50(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void FUN_1416fc810(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	FUN_1416dca50(auiArg0, DAT_14382a4d0, (int)((unsigned int)auiArg1), auiArg2);
}
}   // namespace f4m_1416fc810

// @f4 0x1416fc830
namespace f4m_1416fc830 {
extern char DAT_14382a4d0[];
void FUN_1416dca50(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void FUN_1416fc830(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	FUN_1416dca50(auiArg0, DAT_14382a4d0, auiArg1, (int)((unsigned int)auiArg2));
}
}   // namespace f4m_1416fc830

// @f4 0x1416fc850
namespace f4m_1416fc850 {
struct Record_1416fc850
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    int value;
};
unsigned int FUN_1416fc850(const Record_1416fc850* record)
{
    return record->value > 0;
}
}   // namespace f4m_1416fc850

// @f4 0x1416fc860
namespace f4m_1416fc860 {
uint64_t FUN_1416fc860(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)) <= static_cast<int32_t>(value1));
    return arg2;
}
}   // namespace f4m_1416fc860

// @f4 0x1416fc870
namespace f4m_1416fc870 {
struct SixQwordEntry_1416fc870
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct SixQwordEntryArray_1416fc870
{
    SixQwordEntry_1416fc870* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(void* lock, void* owner, int size);

void FUN_1416fc870(SixQwordEntryArray_1416fc870* array, const SixQwordEntry_1416fc870* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x30);

    SixQwordEntry_1416fc870* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1416fc870

// @f4 0x1416fc8f0
namespace f4m_1416fc8f0 {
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

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator DAT_14382a4d0;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<int, hkContainerHeapAllocator>::reserveExactly(int n)
{
    if (getCapacity() < n) {
        return hkArrayUtil::FUN_1414d7140(hkContainerHeapAllocator::get(), this, n, sizeof(int));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1416fc8f0

// @f4 0x1416fc940
namespace f4m_1416fc940 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1416fc940(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1416fc940

// @f4 0x1416fc9b0
namespace f4m_1416fc9b0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1416fc9b0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1416fc9b0

// @f4 0x1416fca20
namespace f4m_1416fca20 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1416fca20(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1416fca20

// @f4 0x1416fca90
namespace f4m_1416fca90 {
struct ReferencedObject
{
    virtual void Destroy();
    virtual void GetClass();
    virtual void GetStatistics();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void Release()
    {
        if (state.counts.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.references;
                next = updated.word;
            } while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (static_cast<uint16_t>(next) == 0)
            {
                DeleteThis();
            }
        }
    }
};

struct ReferencePointer
{
    ReferencedObject* object;

    void FUN_1416fca90(ReferencedObject* replacement);
};

void ReferencePointer::FUN_1416fca90(ReferencedObject* replacement)
{
    ReferencedObject* previous = object;
    if (previous && previous != replacement)
        previous->Release();
    object = replacement;
}
}   // namespace f4m_1416fca90

// @f4 0x1416fcb70
namespace f4m_1416fcb70 {
extern unsigned char DAT_145b04550[];
extern void* DAT_145b04548;
void* FUN_1416fd050(void*);

void FUN_1416fcb70()
{
    if (DAT_145b04548 == 0)
    {
        DAT_145b04548 = FUN_1416fd050(DAT_145b04550);
    }
}
}   // namespace f4m_1416fcb70

// @f4 0x1416fcba0
namespace f4m_1416fcba0 {
uint64_t FUN_1418a4df0(uint64_t);
uint64_t FUN_1418986f0(uint64_t);

extern uint64_t DAT_145b04548;

void FUN_1416fcba0()
{
    const uint64_t value1 = DAT_145b04548;
    if (value1 == 0) {
        return;
    }
    FUN_1418a4df0(value1 + 0x150);
    FUN_1418986f0(value1 + 0x8);
    DAT_145b04548 = 0;
    return;
}
}   // namespace f4m_1416fcba0

// @f4 0x1416fcbe0
namespace f4m_1416fcbe0 {
extern unsigned __int64 DAT_145b04548;

unsigned __int64 FUN_1416fcbe0()
{

	return DAT_145b04548 + 8;
}
}   // namespace f4m_1416fcbe0

// @f4 0x1416fcc00
namespace f4m_1416fcc00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct StackObj20
{
    float m0; // +0x0
    int m4; // +0x4
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    unsigned char ma; // +0xa
    uint8_t mb;
    uint8_t mb_hi; // +0xb
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern Object* DAT_145b04548;
extern unsigned char DAT_142dc19a8[];
void FUN_14172aff0(void*, void*, void*);

void FUN_1416fcc00(void* apArg1)
{
    StackObj30 tmp;
    StackObj20 tmp2;
    tmp.m0 = DAT_142dc19a8;
    tmp2.m0 = 0.0f;
    tmp2.m4 = 0x1010100;
    tmp2.m8 = 0x0; tmp2.m8_hi = 0x1;
    tmp2.mb = 0x0; tmp2.mb_hi = 0x0;
    tmp2.ma = 1;
    tmp.m8 = &DAT_145b04548->m8;
    tmp.m10 = 0;
    FUN_14172aff0(&tmp2, apArg1, &tmp);
}
}   // namespace f4m_1416fcc00

// @f4 0x1416fcc70
namespace f4m_1416fcc70 {
struct StackObj20
{
    float m0; // +0x0
    int m4; // +0x4
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    unsigned char ma; // +0xa
    uint8_t mb;
    uint8_t mb_hi; // +0xb
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142dc19e8[];
void FUN_14172aff0(void*, void*, void*);

int FUN_1416fcc70(void* apArg1, void* apArg2)
{
    StackObj30 tmp;
    StackObj20 tmp2;
    tmp.m8 = apArg2;
    tmp2.m0 = 0.0f;
    tmp2.m4 = 0x1010100;
    tmp2.m8 = 0x0; tmp2.m8_hi = 0x1;
    tmp2.mb = 0x0; tmp2.mb_hi = 0x0;
    tmp2.ma = 1;
    tmp.m0 = DAT_142dc19e8;
    tmp.m10 = 0;
    FUN_14172aff0(&tmp2, apArg1, &tmp);
    return tmp.m10;
}
}   // namespace f4m_1416fcc70

// @f4 0x1416fccd0
namespace f4m_1416fccd0 {
struct Target;
struct Registry;

// What the registry holds about a target.
struct Entry;

Entry* FUN_14173d880(Target* target, Registry* registry);

// The registry sits 0x150 bytes into the object the global points to.
struct RegistryOwner {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    Registry* GetRegistry() { return reinterpret_cast<Registry*>(&registry); }
    uint64_t registry;
};

extern RegistryOwner* DAT_145b04548;

// Something with a target that may be registered.
struct TargetHolder {
    bool FUN_1416fccd0() const;

    Entry* FindEntry() const
    {
        if (target) {
            return FUN_14173d880(target, DAT_145b04548->GetRegistry());
        }
        return 0;
    }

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
    Target* target;
};

// Whether the holder has a target that the registry knows.
bool TargetHolder::FUN_1416fccd0() const
{
    return FindEntry() != 0;
}
}   // namespace f4m_1416fccd0

// @f4 0x1416fcd20
namespace f4m_1416fcd20 {
struct SubgraphIdentifier // src: PC_PDB_2019 0x1416fcd20
{
    unsigned __int64 ulIdentifier; // 0x0
};

struct BehaviorGraphProjectData // src: PDB 1.10.155
{
    char pad00[0x138];
    SubgraphIdentifier Identifier; // 0x138
};

struct hkbBehaviorGraphInfo
{
    char pad00[0x30];
    unsigned __int64 m_userData; // 0x30
};

struct AnimationGraph : hkbBehaviorGraphInfo
{
    char pad38[0x338];
    BehaviorGraphProjectData* pProjectDBData; // 0x370
};

struct hkbCharacterInfo
{
    char pad00[0x80];
    hkbBehaviorGraphInfo* rootBehavior; // 0x80
};

struct hkbContext
{
    hkbCharacterInfo* m_character;          // 0x0
    hkbBehaviorGraphInfo* m_rootBehavior;   // 0x8
    hkbBehaviorGraphInfo* m_behavior;       // 0x10
};

extern "C" void* DAT_145a58600;
extern "C" SubgraphIdentifier DAT_145b04540;

hkbBehaviorGraphInfo* FUN_141627da0(const hkbContext& arContext);
bool FUN_1416f4160(void* instance, AnimationGraph* graph, void* userData, SubgraphIdentifier& out);

namespace BSBehaviorGraphSwapUtils
{
bool GetIDForContext(const hkbContext& arContext, SubgraphIdentifier& arIdentifier) // src: PC_PDB_2019 0x1416fcd20
{
    hkbBehaviorGraphInfo* graphFromContext = FUN_141627da0(arContext);
    AnimationGraph* v5 = static_cast<AnimationGraph*>(graphFromContext);

    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (graphFromContext)
    {
        hkbBehaviorGraphInfo* m_behavior = arContext.m_behavior;
        hkbBehaviorGraphInfo* m_rootBehavior = arContext.m_rootBehavior;
        BehaviorGraphProjectData*& pProjectDBData = v5->pProjectDBData;

        if (!m_rootBehavior)
            m_rootBehavior = arContext.m_character->rootBehavior;

        if (m_behavior != m_rootBehavior && m_behavior)
        {
            if (m_behavior->m_userData)
            {
                std::atomic_signal_fence(std::memory_order_seq_cst);
                AnimationGraph*& t0 = v5;
                AnimationGraph*& t2 = t0;
                return FUN_1416f4160(DAT_145a58600, t2, (void*)m_behavior->m_userData, arIdentifier);
            }
        }

        arIdentifier = pProjectDBData ? pProjectDBData->Identifier : DAT_145b04540;
        return true;
    }
    return false;
}

}
}   // namespace f4m_1416fcd20

// @f4 0x1416fcde0
namespace f4m_1416fcde0 {
struct SubgraphIdentifier
{
    uint64_t ulIdentifier;
};

struct SubgraphHandle
{
    uint64_t ulHandle;
};

extern SubgraphHandle* FUN_1414a5bc0(SubgraphHandle* result, uint64_t value);

class BSBehaviorGraphSwapUtils
{
public:
    static bool ConvertFromSubGraphIDToHandle(SubgraphIdentifier const& arulIdentifier, SubgraphHandle& arHandle);
};

// src: PC_PDB_2019 0x1416fcde0
bool BSBehaviorGraphSwapUtils::ConvertFromSubGraphIDToHandle(SubgraphIdentifier const& arulIdentifier, SubgraphHandle& arHandle)
{
    uint64_t value = arulIdentifier.ulIdentifier;
    bool valid = value != 0;
    uint64_t converted = valid ? ~value : 0;
    SubgraphHandle handle;
    SubgraphHandle* result = FUN_1414a5bc0(&handle, converted);
    uint64_t resultValue = result->ulHandle;
    arHandle.ulHandle = resultValue;
    return resultValue != 0;
}
}   // namespace f4m_1416fcde0

// @f4 0x1416fce30
namespace f4m_1416fce30 {
struct Handle_1416fce30 {
    uint64_t value;
};

Handle_1416fce30* FUN_1414a5bf0(Handle_1416fce30* result, uint64_t key);

bool FUN_1416fce30(const uint64_t* self, uint64_t* out)
{
    uint64_t key = *self;
    Handle_1416fce30 handle;
    uint64_t arg = key ? ~key : 0;
    uint64_t value = FUN_1414a5bf0(&handle, arg)->value;
    *out = value;
    return value != 0;
}
}   // namespace f4m_1416fce30

// @f4 0x1416fce90
namespace f4m_1416fce90 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1416fce90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1416fce90

// @f4 0x1416fcf20
namespace f4m_1416fcf20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416fcf20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1416fcf20

// @f4 0x1416fcf70
namespace f4m_1416fcf70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416fcf70(ManagedObject* const& object)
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
}   // namespace f4m_1416fcf70
