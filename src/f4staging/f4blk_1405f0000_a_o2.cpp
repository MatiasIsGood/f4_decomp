// src/f4staging/f4blk_1405f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x1405fa010
namespace f4m_1405fa010 {
struct Inner18 { char pad[0x18]; unsigned short v; };
struct Inner14 { char pad[0x14]; unsigned int v; };
struct Item15 { char pad[0x15]; unsigned char b; };

struct Args {
    Inner18* a;
    Inner14* b;
    unsigned char flag;
    unsigned char arg;
};

struct Arr {
    Item15** data;
    unsigned int cap;
    unsigned int pad;
    unsigned int count;
    Item15** begin() { return count == 0 ? 0 : data; }
    Item15** end() { return count == 0 ? 0 : data + count; }
};

extern void* DAT_1458d0778;
extern void FUN_1407faac0(void* g, unsigned int a, unsigned int b, unsigned int c);
extern void FUN_1405f96b0(Item15* item, unsigned int arg);

int FUN_1405fa010(Arr* arr, Args* args)
{
    Item15** it = arr->begin();
    Item15** end = arr->end();
    for (; it != end; ++it) {
        Item15* item = *it;
        if (args->flag)
            FUN_1407faac0(DAT_1458d0778, args->b->v, args->a->v, item->b);
        FUN_1405f96b0(item, args->arg);
    }
    return 1;
}
}   // namespace f4m_1405fa010

// @f4 0x1405fa120
namespace f4m_1405fa120 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1405fa120(char* arg0, char* arg1)
{
    uint8_t out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*, uint32_t, uint8_t*)>(arg0))[4](arg0, 1, &out1);
    if (result2 == 0) {
        uint8_t value3 = out1;
        *reinterpret_cast<uint8_t*>(arg1) = value3;
    }
    return result2;
}
}   // namespace f4m_1405fa120

// @f4 0x1405fa150
namespace f4m_1405fa150 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1405fa150(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405fa150

// @f4 0x1405fa1f0
namespace f4m_1405fa1f0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1405fa1f0(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405fa1f0

// @f4 0x1405fa290
namespace f4m_1405fa290 {
// src: PDB 1.10.155
struct BSStorageDefs_StreamBuffer
{
    char pad0[0x10];
    unsigned char* pHead;
};

// src: PDB 1.10.155
struct BSStorage
{
    void** vftable;
    unsigned int refCount;
    BSStorageDefs_StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

typedef int (*WriteBytesFn)(BSStorage*, unsigned int, void*);

// src: PDB 1.10.155 -- BSStorage::PrepareStreamBuffer
extern "C" int FUN_140466520(BSStorage*, unsigned int);

// src: PDB 1.10.155 -- BSStorage::Write<unsigned char>
int FUN_1405fa290(BSStorage* self, unsigned char akValue)
{
    if (!self->UseStreamBuffer || self->upStreamBuffer == nullptr)
        return ((WriteBytesFn)self->vftable[5])(self, 1u, &akValue);

    int result = FUN_140466520(self, 1u);
    if (result == 0)
    {
        BSStorageDefs_StreamBuffer* buffer = self->upStreamBuffer;
        *buffer->pHead++ = akValue;
    }
    return result;
}
}   // namespace f4m_1405fa290

// @f4 0x1405fa310
namespace f4m_1405fa310 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405fa310(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405fa310

// @f4 0x1405fa340
namespace f4m_1405fa340 {
uint64_t FUN_140434400(uint64_t);

extern unsigned char DAT_142cbbd30[];

uint64_t FUN_1405fa340(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbbd30);
    static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>((arg1 + 8)), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x4f) + 0x1)), reinterpret_cast<const char*>(arg2), static_cast<size_t>(0x4f)));
    FUN_140434400(arg1);
    return arg1;
}
}   // namespace f4m_1405fa340

// @f4 0x1405fa400
namespace f4m_1405fa400 {
struct TESQuestStageItem;  // TESQuestStageItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>
struct TESQuestStageItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405fa400();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestStageItemPtrArray::FUN_1405fa400()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405fa400

// @f4 0x1405fa450
namespace f4m_1405fa450 {
extern void* DAT_142cbbd30[];
void FUN_140434490(void* apThis);
void FUN_140434360(void* apThis);

void FUN_1405fa450(void** apThis)
{
	*apThis = DAT_142cbbd30;
	FUN_140434490(apThis);
	FUN_140434360(apThis);
}
}   // namespace f4m_1405fa450

// @f4 0x1405fa4c0
namespace f4m_1405fa4c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14072aa20(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_1405fa4c0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14072aa20(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_1405fa4c0

// @f4 0x1405fa520
namespace f4m_1405fa520 {
// Finishes one quest stage item; called with the stage data the callback carries.
void FUN_140437020(uint32_t unk1, uint16_t unk2, uint8_t unk3);

// src: RTTI .?AVStageItemFinishedCallback@@; slot 1 of its vtable runs the callback. Its real name is not known yet.
class StageItemFinishedCallback {
public:
    virtual void FUN_1405fa520();  // vtable slot 1

    uint64_t unk08;
    uint32_t unk10;  // 10
    uint16_t unk14;  // 14
    uint8_t unk16;   // 16
};

// Passes the stored stage data on.
void StageItemFinishedCallback::FUN_1405fa520()
{
    FUN_140437020(unk10, unk14, unk16);
}
}   // namespace f4m_1405fa520

// @f4 0x1405fa540
namespace f4m_1405fa540 {
void FUN_140434490(void* object);
extern const void* const DAT_142cbbd30[];
void FUN_140434360(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfStageItemFinishedCallback; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfStageItemFinishedCallback(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbbd30;
    FUN_140434490(object);
    FUN_140434360(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405fa540

// @f4 0x1405fa5b0
namespace f4m_1405fa5b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404340a0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405fa5b0(void* object, uint32_t flags)
{
    FUN_1404340a0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405fa5b0

// @f4 0x1405fa610
namespace f4m_1405fa610 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14072aa20(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405fa610(void* object, uint32_t flags)
{
    FUN_14072aa20(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405fa610

// @f4 0x1405fa680
namespace f4m_1405fa680 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405fa680(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1405fa680

// @f4 0x1405fa6e0
namespace f4m_1405fa6e0 {
struct TESQuestStageItem;  // TESQuestStageItem

// BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>
struct TESQuestStageItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestStageItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestStageItem*));
}
}   // namespace f4m_1405fa6e0

// @f4 0x1405fa720
namespace f4m_1405fa720 {
struct TESQuestStageItem;  // TESQuestStageItem

// BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>
struct TESQuestStageItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestStageItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405fa720

// @f4 0x1405fa750
namespace f4m_1405fa750 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern const void* const DAT_142cbbcf0[];

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitFence);
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAlignmentRequired);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

namespace REFREventCallbacks {

class IEventCallback {
public:
    const void* const* pVftable;
    volatile long uiRefCount;

    void IncRef() {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            reinterpret_cast<void (*)(IEventCallback*, unsigned int)>(const_cast<void*>(pVftable[0]))(this, 1);
        }
    }
};

struct StageItemFinishedCallback : public IEventCallback {
    uint64_t unk10;

    static void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    StageItemFinishedCallback() {
        uiRefCount = 0;
        pVftable = DAT_142cbbcf0;
    }
};

} // namespace REFREventCallbacks

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) {
        if (apPtr) {
            apPtr->IncRef();
        }
    }
    static void Release(T* apPtr) {
        if (apPtr) {
            apPtr->DecRef();
        }
    }
};

template <class T, template <class> class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apPtr = 0) : pPtr(apPtr) {
        TRefCount<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer() {
        TRefCount<T>::Release(pPtr);
    }

    BSTSmartPointer& operator=(T* apNew) {
        BSTSmartPointer spTemp(apNew);
        if (pPtr != spTemp.pPtr) {
            T* pOld = pPtr;
            pPtr = spTemp.pPtr;
            spTemp.pPtr = pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace REFREventCallbacks {

class IEventCallbackFactory {
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<IEventCallback, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <class T>
class ConcreteEventCallbackFactory : public IEventCallbackFactory {
public:
    virtual void Create(BSTSmartPointer<IEventCallback, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x1405fa750
template <>
void ConcreteEventCallbackFactory<StageItemFinishedCallback>::Create(
    BSTSmartPointer<IEventCallback, BSTSmartPointerIntrusiveRefCount>& apNewObj) const {
    apNewObj = new StageItemFinishedCallback();
}

} // namespace REFREventCallbacks
}   // namespace f4m_1405fa750

// @f4 0x1405fa800
namespace f4m_1405fa800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405fa800(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405fa800

// @f4 0x1405fa810
namespace f4m_1405fa810 {
struct Object_1405fa810
{
    uint32_t FUN_1405fa810() const;

    uint8_t unk00[0x14];
    uint8_t unkBits : 1; // 0x14
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_1405fa810::FUN_1405fa810() const
{
    return flag;
}
}   // namespace f4m_1405fa810

// @f4 0x1405fa820
namespace f4m_1405fa820 {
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
    void* unk58;
};

void* FUN_1405fa820(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1405fa820

// @f4 0x1405fa830
namespace f4m_1405fa830 {
extern void* DAT_1459db198;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459db198.
void* FUN_1405fa830()
{
    return &DAT_1459db198;
}
}   // namespace f4m_1405fa830

// @f4 0x1405fa840
namespace f4m_1405fa840 {
struct Object;
struct StageItemFinishedCallback;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

struct StageItemFinishedCallback
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    unsigned short m14; // +0x14
    unsigned char m16; // +0x16
};

struct StackObj40
{
    uint8_t m0;
    uint8_t m0_hi; // +0x0
    unsigned char m2; // +0x2
};

unsigned char FUN_140434350(void*, void*);
int FUN_140cff490(void*);

bool FUN_1405fa840(StageItemFinishedCallback* apThis, Object* akStorage)
{
    StackObj40 tmp;
    unsigned short tmp2;
    int value3;
    unsigned char result;
    int result2;
    int result3;
    int result4;
    int result5;
    result = FUN_140434350(apThis, akStorage);
    tmp.m0 = 0x0; tmp.m0_hi = 0x0;
    tmp.m2 = 0;
    unsigned char value5;
    if (result != 0)
    {
        result2 = akStorage->vf4(3, &tmp);
        if (result2 != 0)
        {
            value3 = result2;
            goto L_46;
        }
        value5 = 1;
    }
    else
    {
        value3 = result;
        L_46: ;
        value5 = 0;
    }
    result3 = FUN_140cff490(&tmp);
    apThis->m10 = result3;
    if (value5 != 0)
    {
        result4 = akStorage->vf4(2, &tmp2);
        if (result4 == 0)
        {
            apThis->m14 = tmp2;
            result5 = akStorage->vf4(1, &tmp2);
            if (result5 == 0)
            {
                apThis->m16 = (*(unsigned char*)&tmp2);
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1405fa840

// @f4 0x1405fa900
namespace f4m_1405fa900 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_1405fa900(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_1405fa900

// @f4 0x1405fa930
namespace f4m_1405fa930 {
void FUN_1405fa930(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1405fa930

// @f4 0x1405fa990
namespace f4m_1405fa990 {
struct SourcePacket_1405fa990 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint32_t count;       
    uint16_t shortValue;  
    uint8_t byteValue;    
};

struct HeaderBuffer_1405fa990 {
    uint16_t unk00;  
    uint8_t unk02;   
};

struct WriteBuffer_1405fa990 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint8_t* current; 
};

struct StreamWriter_1405fa990 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int write(uint32_t size, void* data);

    uint64_t unk08Pad;               
    WriteBuffer_1405fa990* buffer;   
    uint8_t directWrite;             
};

union ValueLocal_1405fa990 {
    uint16_t shortValue;  
    uint8_t byteValue;    
};

extern "C" bool FUN_1404340c0(SourcePacket_1405fa990* source, StreamWriter_1405fa990* writer);
extern "C" void FUN_140cff4e0(HeaderBuffer_1405fa990* header, uint32_t count);
extern "C" int FUN_140466520(StreamWriter_1405fa990* writer, uint32_t size);

template <class T>
static inline bool writeInline_1405fa990(StreamWriter_1405fa990* writer, T& value)
{
    const uint32_t size = (uint32_t)sizeof(T);
    if (writer->directWrite && writer->buffer != 0) {
        if (FUN_140466520(writer, size) != 0)
            return false;
        WriteBuffer_1405fa990* buffer = writer->buffer;
        *(T*)buffer->current = value;
        buffer->current += size;
    } else {
        if (writer->write(size, &value) != 0)
            return false;
    }
    return true;
}

bool FUN_1405fa990(SourcePacket_1405fa990* source, StreamWriter_1405fa990* writer)
{
    bool valid = FUN_1404340c0(source, writer);
    HeaderBuffer_1405fa990 header;
    *(uint8_t*)&header = 0;
    *(uint8_t*)((char*)&header + 1) = 0;
    *(uint8_t*)((char*)&header + 2) = 0;
    FUN_140cff4e0(&header, source->count);

    if (valid) {
        if (writer->write(3, &header) != 0)
            return false;

        ValueLocal_1405fa990 value;
        value.shortValue = source->shortValue;
        if (!writeInline_1405fa990(writer, value.shortValue))
            return false;

        value.byteValue = source->byteValue;
        if (!writeInline_1405fa990(writer, value.byteValue))
            return false;

        return true;
    }
    return false;
}
}   // namespace f4m_1405fa990

// @f4 0x1405faad0
namespace f4m_1405faad0 {
struct StateNode;

struct StateNodeDispatch
{
    void (*stateMethods[4])();
    void (*InheritState)(StateNode* replacement, StateNode* previous);
};

struct StateNode
{
    const StateNodeDispatch* dispatch;
};

struct StateOwner
{
    uint8_t ownerState[0x58];
    StateNode* current;

    void FUN_1405faad0(StateNode* replacement);
};

void StateOwner::FUN_1405faad0(StateNode* replacement)
{
    StateNode* previous = current;
    if (previous)
        replacement->dispatch->InheritState(replacement, previous);
    current = replacement;
}
}   // namespace f4m_1405faad0

// @f4 0x1405fabe0
namespace f4m_1405fabe0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405fabe0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405fabe0

// @f4 0x1405fac30
namespace f4m_1405fac30 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1405fac30(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405fac30

// @f4 0x1405fad30
namespace f4m_1405fad30 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1405fad30 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1405fad30() throw() {}
};

class BGSKeyword;

class TESCondition
{
public:
    TESCondition() throw();
    void* pHead;
};

class TESQuestTarget
{
public:
    struct REF_DATA;
    TESQuestTarget() throw();

    uint8_t cFlags;                         // 0x00
    TESCondition objConditions;             // 0x08
    uint32_t uiTargetAlias;                 // 0x10
    BGSKeyword* pKeyword;                   // 0x18
    BSTArray_1405fad30<REF_DATA*> TargetA;  // 0x20
};

// src: PC_PDB_2019 0x1405fad30
TESQuestTarget::TESQuestTarget() throw()
{
    cFlags = 0;
    pKeyword = 0;
}
}   // namespace f4m_1405fad30

// @f4 0x1405fae00
namespace f4m_1405fae00 {
// The record reader the parser reads from.  src: reasoned name
struct Reader;

// The QSTA record payload the parser fills.  src: reasoned name
// (a four-byte id, a value and a flag)
struct ParsedRecord {
    uint32_t signature;   // 0x00
    uint32_t value;       // 0x04
    uint8_t flag;         // 0x08
    uint8_t pad009[3];    // 0x09
};

// The record the caller receives.  src: reasoned name (call site)
struct Record {
    uint8_t flag;          // 0x00
    uint8_t pad001[0x0f];  // 0x01
    uint32_t value;        // 0x10
    uint32_t pad014;       // 0x14
    uint64_t signature;    // 0x18
};

// The reader's current record id.  src: traced callee
extern "C" unsigned int FUN_1401316e0(Reader* reader);
// Parses the record payload.  src: traced callee
extern "C" void FUN_1405fc740(Reader* reader, ParsedRecord* parsed);

// Parses a QSTA record into the caller's record structure.
// src: reasoned name (QSTA record parser; 0x41545351 is "QSTA")
void FUN_1405fae00(Record* out, Reader* reader)
{
    if (!reader)
        return;

    if (FUN_1401316e0(reader) != 0x41545351)
        return;

    ParsedRecord parsed = {};
    FUN_1405fc740(reader, &parsed);

    out->flag = parsed.flag;
    out->value = parsed.value;
    out->signature = parsed.signature;
}
}   // namespace f4m_1405fae00

// @f4 0x1405fae70
namespace f4m_1405fae70 {
// src: PC_PDB_2019 0x1405fae70
// v3: g_ data names for RTTI (no DAT_ leftovers).

class TESFile;
class BGSKeyword;
class TESForm;

class TESCondition {
public:
	void InitItem(TESForm* apOwner);

	void* pHead;
};

class TESForm {
public:
	TESFile* GetFile(int aiIndex);
	static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
	static TESForm* GetFormByNumericID(unsigned int aiFormID);
};

class TESQuestTarget {
public:
	unsigned char cFlags;
	char _pad01[7];
	TESCondition objConditions;
	unsigned int uiTargetAlias;
	char _pad14[4];
	BGSKeyword* pKeyword;

	void InitItem(TESForm* apOwner);
};

extern void* __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);
extern char g_1436cb140;
extern char g_1436cdf48;

void TESQuestTarget::InitItem(TESForm* apOwner)
{
	TESCondition* pCond = &objConditions;
	if (pCond)
		pCond->InitItem(apOwner);

	unsigned int uiid = *reinterpret_cast<unsigned int*>(&pKeyword);
	if (uiid && apOwner) {
		TESFile* pFile = apOwner->GetFile(-1);
		TESForm::AddCompileIndex(uiid, pFile);
		TESForm* pForm = TESForm::GetFormByNumericID(uiid);
		pKeyword = reinterpret_cast<BGSKeyword*>(
			__RTDynamicCast(pForm, 0, &g_1436cb140, &g_1436cdf48, 0));
	}
}
}   // namespace f4m_1405fae70

// @f4 0x1405faf00
namespace f4m_1405faf00 {
// The temporary constructor.  src: traced callee
extern "C" void FUN_14072aa00(void* tmp);

// The temporary destructor.  src: traced callee
extern "C" void FUN_14072aa20(void* tmp);

// The setter.  src: traced callee
extern "C" void FUN_14072ac20(void* self, void* a2, void* a3);

// The temporary object.  src: reasoned name
struct Tmp {
    void* m_pValue;
};

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[8];
};

// Sets the object, through a temporary when no object is supplied.
// src: reasoned name
void FUN_1405faf00(Self* self, void* a2)
{
    if (a2)
    {
        FUN_14072ac20((char*)self + 8, a2, 0);
    }
    else
    {
        Tmp tmp;
        FUN_14072aa00(&tmp);
        FUN_14072ac20((char*)self + 8, &tmp, 0);
        FUN_14072aa20(&tmp);
    }
}
}   // namespace f4m_1405faf00

// @f4 0x1405faf50
namespace f4m_1405faf50 {
class TESObjectREFR;
class HandleManager;

template <unsigned int ID_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle()
    {
        this->handle = 0;
    }

    BSPointerHandle(const BSPointerHandle& other)
    {
        this->handle = other.handle;
    }
};

class BSHandleRefObject
{
public:
    virtual void Destruct(bool freeMemory) {}
    virtual void DeleteThis() {}

    volatile long refCount;
};

inline void ReleaseRefObject(BSHandleRefObject* refObj)
{
    if ((_InterlockedDecrement(&refObj->refCount) & 0x3FF) == 0)
    {
        refObj->DeleteThis();
    }
}

struct PtrHolder { TESObjectREFR* p; };

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;
};

class TESObjectREFR
{
public:
    uint64_t vtable;
    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t unk18;
    BSHandleRefObject refObject;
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;

    bool IsDeleted() const
    {
        return (formFlags >> 5) & 1;
    }
};

template <class T>
class NiPointer
{
public:
    T* ptr;

    NiPointer() : ptr(0) {}

    void Release()
    {
        if (ptr)
        {
            BSHandleRefObject* refObj = &ptr->refObject;
            if ((_InterlockedDecrement(&refObj->refCount) & 0x3FF) == 0)
            {
                refObj->DeleteThis();
            }
        }
    }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& outPtr);
};

class TESQuestTarget
{
public:
    struct REF_DATA
    {
        uint64_t teleportPath00;
        uint64_t teleportPath08;
        uint64_t teleportPath10;
        uint64_t teleportPath18;
        uint64_t teleportPath20;
        uint64_t teleportPath28;
        uint64_t teleportPath30;
        uint64_t teleportPath38;
        uint64_t teleportPath40;
        uint64_t teleportPath48;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;
        void* spPathMessageQueue;
        bool ForceRebuildQueued;

        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetReference(bool abAllowPickUpActor) const;
    };
};

// src: PC_PDB_2019 0x1405faf50
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESQuestTarget::REF_DATA::GetReference(bool abAllowPickUpActor) const
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > result = hReference;
    if (abAllowPickUpActor)
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(result, spref);
        PtrHolder holder;
        holder.p = spref.ptr;
        if (holder.p)
        {
            if (holder.p->IsDeleted())
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hactor = holder.p->extraList->GetContainerReferenceHandle();
                NiPointer<TESObjectREFR> spActor;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hactor, spActor);
                if (spActor.ptr)
                {
                    spActor.Release();
                    result = hactor;
                    holder.p = spref.ptr;
                }
            }
            ReleaseRefObject(&holder.p->refObject);
        }
    }
    return result;
}
}   // namespace f4m_1405faf50
