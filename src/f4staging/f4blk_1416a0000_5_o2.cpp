// src/f4staging/f4blk_1416a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1416a5010
namespace f4m_1416a5010 {
class hknpModifier
{
public:
    virtual ~hknpModifier();
};

struct hknpCollisionFlags : public hkFlags<int, int>
{
};

class hknpModifierManager
{
public:
    enum Priority
    {
        PRIORITY_HIGHER = 0,
        PRIORITY_NORMAL = 1
    };

    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };

    struct ModifierEntries
    {
        hknpCollisionFlags m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

protected:
    void addModifier(hknpCollisionFlags enablingFlags, hknpModifier* modifier, unsigned int enabledFunctions, Priority priority);

private:
    ModifierEntries m_modifiersPerFunction[10];
};

// src: PC_PDB_2019 0x1416a5010
void hknpModifierManager::addModifier(hknpCollisionFlags enablingFlags, hknpModifier* modifier, unsigned int enabledFunctions, Priority priority)
{
    for (int f = 0; enabledFunctions; enabledFunctions >>= 1, f++)
    {
        if (0 != (enabledFunctions & 1))
        {
            ModifierEntries& entries = m_modifiersPerFunction[f];
            int i = entries.m_numModifiers;
            if (i == 8)
                __debugbreak();
            entries.m_numModifiers = i + 1;
            if (priority == PRIORITY_HIGHER)
            {
                for (; i > 0; i--)
                    entries.m_entries[i] = entries.m_entries[i - 1];
            }
            entries.m_allEnablingFlags.orWith(enablingFlags.get());
            entries.m_entries[i].m_enablingFlags = enablingFlags;
            entries.m_entries[i].m_modifier = modifier;
        }
    }
}
}   // namespace f4m_1416a5010

// @f4 0x1416a50c0
namespace f4m_1416a50c0 {
extern "C" void FUN_1416a50f0(void* self, float* value);

void FUN_1416a50c0(void* self, double* value)
{
    float v;
    v = static_cast<float>(value[0]);
    FUN_1416a50f0(self, &v);
}
}   // namespace f4m_1416a50c0

// @f4 0x1416a5250
namespace f4m_1416a5250 {
struct TaggedLink_1416a5250
{
    uintptr_t full;                       
};

struct Node_1416a5250
{
    virtual void unk00(int flags) = 0;    
    TaggedLink_1416a5250 link;            
    uintptr_t key;                        
};

struct Container_1416a5250
{
    TaggedLink_1416a5250 head;            
};

void FUN_1416a5250(Container_1416a5250* obj, uintptr_t key)
{
    TaggedLink_1416a5250* incoming = &obj->head;
    Node_1416a5250* node = (Node_1416a5250*)(obj->head.full & ~(uintptr_t)3);
    if (node == 0)
        return;

    while (node != 0)
    {
        uintptr_t link = node->link.full;
        Node_1416a5250* next = (Node_1416a5250*)(link & ~(uintptr_t)3);
        if (node->key == key)
        {
            if ((obj->head.full & 3) != 0)
            {
                node->link.full = (link & ~(uintptr_t)2) | 1;
                incoming = &node->link;
            }
            else
            {
                incoming->full = (uintptr_t)next | ((uint32_t)incoming->full & 3);
                node->unk00(1);
            }
        }
        else
        {
            incoming = &node->link;
        }
        node = next;
    }
}
}   // namespace f4m_1416a5250

// @f4 0x1416a52e0
namespace f4m_1416a52e0 {
// Havok 2014.1 hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
	public:
		__forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(hkClearBits(m_ptrAndInt, MASK)); }
		__forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
		__forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<hkUlong>(e) | getInt(); }
		__forceinline void setInt(ITYPE p) { m_ptrAndInt = reinterpret_cast<hkUlong>(getPtr()) | static_cast<hkUlong>(p); }

	private:
		hkUlong m_ptrAndInt;
};

// Havok 2014.1 hkSignalSlots.h
struct hkSlot
{
	typedef hkPtrAndInt<hkSlot> SlotList;

	__forceinline virtual ~hkSlot() {}
	__forceinline void unsubscribe() { m_next.setInt(1); }
	__forceinline hkSlot* getNext() const { return m_next.getPtr(); }
	virtual hkBool32 matchMethod(const void* methodData, int methodLength) const = 0;

	mutable SlotList m_next;
	void* m_object;
};

struct hkSignal
{
	typedef hkPtrAndInt<hkSlot> SlotList;

	__forceinline hkSlot* getSlots() const { return m_slots.getPtr(); }
	hkBool unsubscribeInternal(void* object, const void* method, int length);

	mutable SlotList m_slots;
};

// src: PC_PDB_2019 0x1416a52e0
hkBool hkSignal::unsubscribeInternal(void* object, const void* method, int length)
{
	SlotList* prev = &m_slots;
	for (hkSlot* slot = getSlots(); slot; slot = slot->getNext())
	{
		if (slot->m_object == object && slot->matchMethod(method, length))
		{
			if (m_slots.getInt())
			{
				slot->unsubscribe();
			}
			else
			{
				prev->setPtr(slot->getNext());
				delete slot;
			}
			return true;
		}
		prev = &slot->m_next;
	}
	return false;
}
}   // namespace f4m_1416a52e0

// @f4 0x1416a53b0
namespace f4m_1416a53b0 {
struct TaggedNode_1416a53b0;

struct NodeVTable_1416a53b0 {
    void* unk00;
    int (*unk08)(TaggedNode_1416a53b0* node, void* key, uint32_t flags);
};

struct TaggedNode_1416a53b0 {
    NodeVTable_1416a53b0* vtable;
    uintptr_t next;
    void* key;
};

struct TaggedList_1416a53b0 {
    uintptr_t head;
};

TaggedNode_1416a53b0* FUN_1416a53b0(TaggedList_1416a53b0* list, void* key, void* context, uint32_t flags)
{
    TaggedNode_1416a53b0* node = (TaggedNode_1416a53b0*)(list->head & ~(uintptr_t)3);
    while (node != nullptr) {
        if (node->key == key && (node->next & 3) == 0) {
            if (node->vtable->unk08(node, context, flags) != 0) {
                return node;
            }
        }
        node = (TaggedNode_1416a53b0*)(node->next & ~(uintptr_t)3);
    }
    return nullptr;
}
}   // namespace f4m_1416a53b0

// @f4 0x1416a5430
namespace f4m_1416a5430 {
extern uint8_t DAT_142c4c16c[];
extern uint8_t DAT_142c4c178[];
extern uint8_t DAT_142cbbfc0[];
extern uint8_t DAT_142dc07f0[];
extern uint8_t DAT_142dc07f4[];
extern uint8_t DAT_142dc07f8[];
void FUN_1416de070(uint64_t, uint64_t, uint64_t);
uint64_t FUN_14174d030(uint64_t, uint64_t);
uint64_t FUN_14174cf70(uint64_t, uint64_t);
void FUN_1416ddf70(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_1416de130(uint64_t);

void FUN_1416a5430(uint64_t *argument1)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [32];
  uint8_t value4 [512];
  
  FUN_1416de070((uint64_t)(value3),(uint64_t)(value4),(uint64_t)(0x200));
  value2 = FUN_14174d030((uint64_t)(value3),(uint64_t)(DAT_142c4c178));
  value2 = FUN_14174d030((uint64_t)(value2),(uint64_t)(DAT_142cbbfc0));
  value2 = FUN_14174d030((uint64_t)(value2),(uint64_t)(DAT_142dc07f0));
  value2 = FUN_14174cf70((uint64_t)(value2),(uint64_t)(argument1));
  FUN_14174d030((uint64_t)(value2),(uint64_t)(DAT_142c4c16c));
  FUN_1416ddf70((uint64_t)(0),(uint64_t)(value4),(uint64_t)(0),(uint64_t)(0));
  FUN_1416de130((uint64_t)(value3));
  for (value1 = *argument1; value1 = value1 & 0xfffffffffffffffc, value1 != 0;
      value1 = *(uint64_t *)(value1 + 8)) {
    if ((*(uint8_t *)(value1 + 8) & 3) == 0) {
      FUN_1416de070((uint64_t)(value3),(uint64_t)(value4),(uint64_t)(0x200));
      value2 = FUN_14174d030((uint64_t)(value3),(uint64_t)(DAT_142dc07f4));
      value2 = FUN_14174d030((uint64_t)(value2),(uint64_t)(DAT_142cbbfc0));
      value2 = FUN_14174d030((uint64_t)(value2),(uint64_t)(DAT_142dc07f8));
      value2 = FUN_14174cf70((uint64_t)(value2),(uint64_t)(value1));
      FUN_14174d030((uint64_t)(value2),(uint64_t)(DAT_142c4c16c));
      FUN_1416ddf70((uint64_t)(0),(uint64_t)(value4),(uint64_t)(0),(uint64_t)(0));
      FUN_1416de130((uint64_t)(value3));
    }
  }
  return;
}
}   // namespace f4m_1416a5430

// @f4 0x1416a5580
namespace f4m_1416a5580 {
// Reads the current flag.  src: reasoned name
extern "C" void* FUN_141893c00(void* aOut);

// Applies the update.  src: reasoned name
extern "C" void FUN_1416a55c0(void* aSelf);

// Applies the update when the flag is set.
// src: reasoned name
void FUN_1416a5580(void* self)
{
    {
        unsigned char local;
        unsigned char* flag = (unsigned char*)FUN_141893c00(&local);
        if (*flag == 0)
            return;
    }
    FUN_1416a55c0(self);
}
}   // namespace f4m_1416a5580

// @f4 0x1416a55c0
namespace f4m_1416a55c0 {
struct hkSlot
{
    virtual ~hkSlot();
    uintptr_t m_next;       // hkPtrAndInt<hkSlot, unsigned int, 3>

    hkSlot* getNext() const { return (hkSlot*)(m_next & ~(uintptr_t)3); }
};

struct hkSignal
{
    uintptr_t m_slots;

    void reset();
};

// src: PC_PDB_2019 0x1416a55c0
void hkSignal::reset()
{
    hkSlot* slot = (hkSlot*)(m_slots & ~(uintptr_t)3);
    if (slot)
    {
        hkSlot* next = slot->getNext();
        while (slot)
        {
            delete slot;
            slot = next;
            next = next ? next->getNext() : 0;
        }
        m_slots = (uintptr_t)slot;
    }
}
}   // namespace f4m_1416a55c0

// @f4 0x1416a5670
namespace f4m_1416a5670 {
struct BehaviorGraph
{
    void** dispatch;
    union
    {
        volatile long referenceState;
        struct
        {
            uint16_t referenceCount;
            uint16_t allocationTag;
        } fields;
    };

    void Release()
    {
        if (fields.allocationTag)
        {
            long previous;
            long next;
            do
            {
                previous = referenceState;
                next = (previous & ~0xffff) | ((previous - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&referenceState, next, previous) != previous);

            if (static_cast<uint16_t>(next) == 0)
            {
                typedef void (*DeleteGraph)(BehaviorGraph*);
                reinterpret_cast<DeleteGraph>(dispatch[3])(this);
            }
        }
    }
};

struct BShkbVisitor
{
    const void* const* dispatch;
    BehaviorGraph* graph;
};

extern const void* const DAT_142c896c8[];

void FUN_1416a5670(BShkbVisitor* visitor)
{
    visitor->dispatch = DAT_142c896c8;
    BehaviorGraph* graph = visitor->graph;
    if (graph)
        graph->Release();
}
}   // namespace f4m_1416a5670

// @f4 0x1416a56c0
namespace f4m_1416a56c0 {
// The part's value at +0x80.  src: reasoned name
struct Part {
    char unknown000[0x80];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_1416a56c0() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_1416a56c0() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_1416a56c0

// @f4 0x1416a56e0
namespace f4m_1416a56e0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding a reference-counted Havok object at +8.  src: reasoned
struct HavokReferenceOwner_1416a56e0 {
    void SetReference(hkReferencedObject& replacement);

    void* unk00;
    hkReferencedObject* object;
};

// src: reasoned name (drops the old object, then keeps a reference to the new one)
void HavokReferenceOwner_1416a56e0::SetReference(hkReferencedObject& replacement)
{
    if (object)
        object->removeReference();
    object = &replacement;
    replacement.addReference();
}
}   // namespace f4m_1416a56e0

// @f4 0x1416a59a0
namespace f4m_1416a59a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[3]; };

Elem* FUN_1416a59a0(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_1416a59a0

// @f4 0x1416a59f0
namespace f4m_1416a59f0 {
// A per-thread LIFO allocator.  src: modding community (hkLifoAllocator)
struct LifoAllocator {
    uint64_t unk00;
    uint64_t unk08;
    int32_t slabSize;
    uint32_t unk14;
    char* current;
    uint64_t unk20;
    void* firstNonLifoEnd;
};

extern DWORD DAT_145b02960;
void FUN_141507190(LifoAllocator* allocator, void* block, int32_t size);

// Frees a block of count 24-byte items (rounded to 128 bytes) back to the thread's LIFO allocator.
void FUN_1416a59f0(void* block, int32_t count) {
    int32_t size = (count * 24 + 127) & ~127;
    LifoAllocator* allocator = static_cast<LifoAllocator*>(TlsGetValue(DAT_145b02960));
    int32_t aligned = (size + 15) & ~15;
    if (size <= allocator->slabSize && static_cast<char*>(block) + aligned == allocator->current && allocator->firstNonLifoEnd != block) {
        allocator->current = static_cast<char*>(block);
    } else {
        FUN_141507190(allocator, block, aligned);
    }
}
}   // namespace f4m_1416a59f0

// @f4 0x1416a5aa0
namespace f4m_1416a5aa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hkbNodeChildInfo {
    uint8_t data[0x18];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbNodeChildInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkbNodeChildInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1416a5aa0

// @f4 0x1416a5b40
namespace f4m_1416a5b40 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_1416a5b40(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1416a5b40

// @f4 0x1416a5bb0
namespace f4m_1416a5bb0 {
// src: Havok (hkLocalArray<T>::~hkLocalArray): returns the local buffer to the thread's LIFO allocator (hkDeallocateStack; frees in place when it is the
// in place when it is the last block of the slab, otherwise hkLifoAllocator::slowBlockFree, FUN_141507190), then
// the hkArray base frees heap storage through hkContainerHeapAllocator::s_alloc (DAT_14382a4d0).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            FUN_141507190(p, numBytes);
    }

    void FUN_141507190(void* p, int numBytes) throw();   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

template <class T>
void hkDeallocateStack1416a5bb0(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);   // slot 4
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

struct Element1416a5bb0
{
    char data[0x18];
};

// src: Havok (hkArrayBase<T> / hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray1416a5bb0
{
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray1416a5bb0() { _clearAndDeallocate(DAT_14382a4d0); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkLocalArray<T>: an hkArray whose first buffer comes from the thread's LIFO allocator)
template <class T>
class hkLocalArray1416a5bb0 : public hkArray1416a5bb0<T>
{
public:
    ~hkLocalArray1416a5bb0()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack1416a5bb0(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

template class hkLocalArray1416a5bb0<Element1416a5bb0>;
}   // namespace f4m_1416a5bb0

// @f4 0x1416a5c90
namespace f4m_1416a5c90 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 24-byte array element; its fields are not used here.
struct hkArrayElement1416a5c90 {
    void* first;
    void* second;
    void* third;
};

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::_clearAndDeallocate for a 24-byte element)
void hkArray_ClearAndDeallocate_1416a5c90(hkArray<hkArrayElement1416a5c90>* array, hkMemoryAllocator& alloc)
{
    array->_clearAndDeallocate(alloc);
}
}   // namespace f4m_1416a5c90

// @f4 0x1416a5cf0
namespace f4m_1416a5cf0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_1416a5cf0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1416a5cf0

// @f4 0x1416a5fe0
namespace f4m_1416a5fe0 {
class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING,
        HK_CHARACTER_IN_AIR,
        HK_CHARACTER_CLIMBING,
        HK_CHARACTER_FLYING
    };
};

class hknpCharacterStateManager : public hkReferencedObject
{
};

class hknpCharacterContext : public hkReferencedObject
{
public:
    enum CharacterType
    {
        HK_CHARACTER_PROXY = 0,
        HK_CHARACTER_RIGIDBODY = 1
    };

    hknpCharacterContext(hknpCharacterStateManager const* Manager, hknpCharacterState::hknpCharacterStateType initialState);

    CharacterType m_characterType;
    const hknpCharacterStateManager* m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState;
    hknpCharacterState::hknpCharacterStateType m_previousState;
    hkBool m_filterEnable;
    hkReal m_maxLinearAcceleration;
    hkReal m_maxLinearSpeed;
    hkReal m_gain;
    hkVector4 m_previousSurfaceVelocity;
    int m_numUpdatesInCurrentState;
};

// src: PC_PDB_2019 0x1416a5fe0
hknpCharacterContext::hknpCharacterContext(hknpCharacterStateManager const* Manager, hknpCharacterState::hknpCharacterStateType initialState)
    : m_characterType(HK_CHARACTER_PROXY)
    , m_stateManager(Manager)
    , m_currentState(initialState)
    , m_previousState(initialState)
    , m_filterEnable(true)
    , m_maxLinearAcceleration(625.0f)
    , m_maxLinearSpeed(20.0f)
    , m_gain(1.0f)
{
    m_previousSurfaceVelocity.setZero();
    m_numUpdatesInCurrentState = 0;
    m_stateManager->addReference();
}
}   // namespace f4m_1416a5fe0
