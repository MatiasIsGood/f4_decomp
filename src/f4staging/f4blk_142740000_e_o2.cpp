// src/f4staging/f4blk_142740000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14274e000
namespace f4m_14274e000 {
extern char DAT_14307f488[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_14274e000(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f488, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_14274e000

// @f4 0x14274e060
namespace f4m_14274e060 {
extern char DAT_14307f4b8[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_14274e060(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f4b8, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_14274e060

// @f4 0x14274e100
namespace f4m_14274e100 {
namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

class BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };
    enum SeekMode : int;
    class StreamBuffer {
    public:
        // Names inferred from stream preparation and writes.
        uint64_t uiCapacity;
        uint8_t* pBegin;
        uint8_t* pCurrent;
    };
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t, uint8_t*) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t, const uint8_t*);

    template<class T> BSStorageDefs::ErrorCode Write(T value)
    {
        BSStorageDefs::ErrorCode result = BSStorageDefs::kSuccess;
        if (UseStreamBuffer && upStreamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(buffer->pCurrent) = value;
                buffer->pCurrent += sizeof(T);
            }
        } else {
            result = Write(sizeof(T), reinterpret_cast<const uint8_t*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript {
    class IVirtualMachine : public BSIntrusiveRefCounted {
    public:
        virtual ~IVirtualMachine();
    };
    class IVMObjectBindInterface {
    public:
        virtual ~IVMObjectBindInterface();
    };
    class IVMSaveLoadInterface {
    public:
        virtual ~IVMSaveLoadInterface();
    };
    class Variable {
        uint64_t typeInfo; // TypeInfo read by WriteVariable.
    public:
        bool WriteVariable(BSStorage&, const IVMSaveLoadInterface&) const;
    };
    namespace Internal {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface {
        public:
            struct PendingLatentReturn {
                // Names inferred from SavePendingLatentReturns.
                uint32_t uiStackID;
                Variable returnValue;
            };
        };
    }
}

struct lambda_7749ac3992c77a9bda53d67a638dc77c {
    bool& success;
    BSStorage& storage;
    const BSScript::Internal::VirtualMachine* vm;
    BSContainer::ForEachResult operator()(const std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>& aspCurReturn) const;
};

// src: PC_PDB_2019 0x14274e100
BSContainer::ForEachResult lambda_7749ac3992c77a9bda53d67a638dc77c::operator()(
    const std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>& aspCurReturn) const
{
    if (aspCurReturn) {
        success = storage.Write(aspCurReturn->uiStackID) == BSStorageDefs::kSuccess;
        success = success && aspCurReturn->returnValue.WriteVariable(storage, *vm);
    }
    return success ? BSContainer::Continue : BSContainer::Stop;
}
}   // namespace f4m_14274e100

// @f4 0x14274e200
namespace f4m_14274e200 {
extern char DAT_142c4bb83[];
extern char DAT_14307f720[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void FUN_140550b00(Buffer_14274e200* buffer, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Formats the heading for the value into a buffer and copies its text (empty when none) into the message.
void FUN_14274e200(int32_t* value, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    FUN_140550b00(&buffer, DAT_14307f720, *value);
    FUN_141b41e70(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14274e200

// @f4 0x14274e530
namespace f4m_14274e530 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_14274e530(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_14274e530

// @f4 0x14274e590
namespace f4m_14274e590 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
};

void FUN_1426ed160(unsigned __int64);

unsigned int FUN_14274e590(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v2 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = auiArg1;
	if (auiArg1)
	{
	FUN_1426ed160(auiArg1);
	}
	}
	}
	return v1;
}
}   // namespace f4m_14274e590

// @f4 0x14274e610
namespace f4m_14274e610 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct Object_14274e610 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint32_t count;  
};

struct Holder_14274e610 {
    uint64_t value;  
};

uint64_t* FUN_141383a10(Object_14274e610* object);
void FUN_1426ed160(uint64_t address);
int FUN_1426ed210(uint64_t address);
void FUN_1426ebfa0(uint64_t address);

uint32_t FUN_14274e610(Object_14274e610* object, Holder_14274e610* holder)
{
    uint64_t* slot = FUN_141383a10(object);
    if (slot != 0) {
        uint64_t address = holder->value & ~(uint64_t)1;
        *slot = address;
        if (address != 0)
            FUN_1426ed160(address);
    }

    uint32_t remaining = object->count - 1;
    holder->value &= ~(uint64_t)1;
    uint64_t block = holder->value;
    if (block != 0 && FUN_1426ed210(block) == 0) {
        FUN_1426ebfa0(block);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate((void*)block, false);
    }
    return remaining;
}
}   // namespace f4m_14274e610

// @f4 0x14274e6a0
namespace f4m_14274e6a0 {
struct Array_14274e6a0 {
    uint32_t count;                      
    union {
        uint64_t inlineValue;            
        uint64_t* items;                 
    };                                   
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1426ed160(uint64_t value);
void FUN_141b0f450(MemoryManager* allocator, int* state);

void FUN_14274e6a0(Array_14274e6a0* array, uint64_t* value)
{
    uint32_t count = array->count;
    uint64_t* source = value;
    Array_14274e6a0* self = array;

    if (count == 0)
    {
        uint64_t* slot = &array->inlineValue;
        if (slot != 0)
        {
            uint64_t masked = *value & ~1ULL;
            *slot = masked;
            if (masked != 0)
                FUN_1426ed160(masked);
            *slot = *source;
        }
        array->count = 1;
        return;
    }

    uint32_t newCount = count + 1;
    array->count = newCount;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    uint64_t* newItems = (uint64_t*)DAT_1438cc980.Allocate((uint64_t)newCount * 8, 0, false);
    uint64_t** slot = &self->items;

    if (count == 1)
    {
        memcpy_s(newItems, (uint64_t)newCount * 8, &self->inlineValue, count + 7);
    }
    else
    {
        memcpy_s(newItems, (uint64_t)newCount * 8, *slot, (uint64_t)count * 8);
        uint64_t* oldItems = *slot;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(oldItems, false);
    }

    uint64_t* append = newItems + count;
    if (append != 0)
    {
        uint64_t masked = *source & ~1ULL;
        *append = masked;
        if (masked != 0)
            FUN_1426ed160(masked);
        *append = *source;
    }
    *slot = newItems;
}
}   // namespace f4m_14274e6a0

// @f4 0x14274e7d0
namespace f4m_14274e7d0 {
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

class Element_14274e7d0;

// A BSTArray of NiPointer<Element_14274e7d0>: data, capacity, then the array base holding the size.
class PointerArray_14274e7d0
{
public:
	struct Allocator
	{
		NiPointer<Element_14274e7d0>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<Element_14274e7d0>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int FUN_142761c60(const NiPointer<Element_14274e7d0>& a_object);
	unsigned int FUN_14274e7d0(const NiPointer<Element_14274e7d0>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int PointerArray_14274e7d0::FUN_14274e7d0(const NiPointer<Element_14274e7d0>& a_object)
{
	unsigned int index = Find(a_object);
	if (index == 0xFFFFFFFF) {
		index = FUN_142761c60(a_object);
	}
	return index;
}
}   // namespace f4m_14274e7d0

// @f4 0x14274e940
namespace f4m_14274e940 {
extern void FUN_14274e9a0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_14274e940(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_14274e9a0(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_14274e940

// @f4 0x14274e9a0
namespace f4m_14274e9a0 {
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b138c0(void*, void*);
void FUN_1426ebfa0(void*);
int FUN_1426ed210(void*);

void FUN_14274e9a0(__int64 obj, __int64 obj2, __int64 value, bool flag)
{
    unsigned int value2;
    __int64 index;
    __int64 ptr4;
    unsigned int count;
    __int64 ptr5;
    __int64 value3;
    __int64 ptr = *(__int64*)obj2;
    __int64 ptr2 = obj2;
    __int64 ptr3 = ptr;
    if (ptr != 0) {
        value2 = *(int*)((char*)ptr + 0x68);
        if (value2 != 0) {
            index = ptr + 48;
            ptr4 = ptr - index;
            count = value2;
            ptr5 = ptr4;
            do {
                FUN_14274e9a0(obj, index, value, flag);
                value3 = *(__int64*)((char*)ptr4 + index);
                if (value3 != 0) {
                    if ((unsigned int)FUN_1426ed210((void*)value3) == 0) {
                        FUN_1426ebfa0((void*)value3);
                        if (DAT_1438cce00 != 2) {
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(DAT_1438cc980, (void*)value3, 0);
                    }
                }
                index += 8;
                --count;
            } while (count != 0);
            FUN_14274e9a0(obj, index, value, flag);
            ptr = ptr3;
            ptr2 = obj2;
        }
        if (flag) {
            FUN_141b138c0((void*)obj, (void*)ptr);
            *(int*)((char*)obj + 0xc) += -6;
            *(__int64*)ptr2 = 0;
            return;
        }
        *(__int64*)((char*)ptr + 0x30) = *(__int64*)((char*)obj + 0x18);
        *(int*)((char*)ptr + 0x68) = 0;
        *(__int64*)((char*)obj + 0x18) = ptr;
        *(__int64*)ptr2 = 0;
        return;
    }
    *(__int64*)obj2 = 0;
}
}   // namespace f4m_14274e9a0

// @f4 0x14274ed90
namespace f4m_14274ed90 {
extern void FUN_142703a20(void* stack);
extern void FUN_141b0f450(void* mgr, uint32_t* initState);
extern void FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
extern void FUN_14275fa30(void* entry, unsigned int flags);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

struct StackObj_14274ed90 {
    volatile long refCount;
};

struct SmartPtr_14274ed90 {
    StackObj_14274ed90* ptr;

    __forceinline SmartPtr_14274ed90& operator=(const SmartPtr_14274ed90& o) {
        StackObj_14274ed90* np = o.ptr;
        StackObj_14274ed90* old = ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_142703a20(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, old, false);
            }
        }
        return *this;
    }
};

struct ScatterEntry_14274ed90 {
    uint32_t key;
    SmartPtr_14274ed90 value;
    ScatterEntry_14274ed90* next;

    __forceinline ~ScatterEntry_14274ed90() {
        FUN_14275fa30(this, 0);
    }
};

struct ExtractFunctor_14274ed90 {
    SmartPtr_14274ed90* outValue;
};

struct ScatterTable_14274ed90 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14274ed90* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_14274ed90* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_14274ed90* pred);
};

// src: PC_PDB_2019 0x14274ed90
bool ScatterTable_14274ed90::ConditionalRemoveAt(ScatterEntry_14274ed90* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_14274ed90* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_14274ed90* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_14274ed90* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_14274ed90* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_14274ed90();
                    } else {
                        cur->~ScatterEntry_14274ed90();
                        memcpy_s(cur, sizeof(ScatterEntry_14274ed90), next, sizeof(ScatterEntry_14274ed90));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14274ed90

// @f4 0x14274eef0
namespace f4m_14274eef0 {
extern void* FUN_14275cef0(void* dst, const void* src);
extern void FUN_142761180(void* elem, unsigned int flags);

struct SmallSharedArray_14274eef0 {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline SmallSharedArray_14274eef0& operator=(const SmallSharedArray_14274eef0& o) {
        FUN_14275cef0(this, &o);
        return *this;
    }
    __forceinline ~SmallSharedArray_14274eef0() {
        if (size == 1) {
            FUN_142761180(&data, 0);
        }
    }
};

struct ScatterEntry_14274eef0 {
    uint64_t key;
    SmallSharedArray_14274eef0 value;
    ScatterEntry_14274eef0* next;

    __forceinline ~ScatterEntry_14274eef0() {
        next = 0;
    }
};

struct ExtractFunctor_14274eef0 {
    SmallSharedArray_14274eef0* outValue;
};

struct ScatterTable_14274eef0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14274eef0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_14274eef0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_14274eef0* pred);
};

// src: PC_PDB_2019 0x14274eef0
bool ScatterTable_14274eef0::ConditionalRemoveAt(ScatterEntry_14274eef0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_14274eef0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_14274eef0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_14274eef0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_14274eef0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_14274eef0();
                    } else {
                        cur->~ScatterEntry_14274eef0();
                        memcpy_s(cur, sizeof(ScatterEntry_14274eef0), next, sizeof(ScatterEntry_14274eef0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14274eef0
