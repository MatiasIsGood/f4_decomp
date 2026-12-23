// src/f4staging/f4blk_141c20000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141c27020
namespace f4m_141c27020 {
struct IBSAnimNoteReceiver {};

namespace BSAnimNote
{
enum AnimNoteType : int {};
}

struct BSAnimReceiverType
{
    BSAnimNote::AnimNoteType type;
    uint32_t pad04;
    IBSAnimNoteReceiver* receiver;
};

struct NiTPrimitiveArrayReceiver
{
    uint8_t pad00[8];
    BSAnimReceiverType** entries;
    uint16_t pad10;
    uint16_t count;
    uint16_t esize;
};

struct BSAnimNoteListener
{
    NiTPrimitiveArrayReceiver ReceiverA;

    bool Unregister(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver);
};

extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
}

void FUN_141b0f450(void* pool, unsigned* initState);
void FUN_141b0f2e0(void* pool, void* block, bool freeBlock);
void FUN_141c274a0(BSAnimNoteListener* array);

// src: PC_PDB_2019 0x141c27020
bool BSAnimNoteListener::Unregister(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver)
{
    uint32_t count = ReceiverA.count;
    uint32_t index = 0xffffffff;
    uint32_t i = 0;
    void* removed = 0;

    if (count != 0)
    {
        BSAnimReceiverType** entries = ReceiverA.entries;
        for (; i < count; ++i, ++entries)
        {
            BSAnimReceiverType* entry = *entries;
            if (entry->type == aeType && entry->receiver == apReceiver)
                index = i;
        }

        if (index == 0xffffffff)
            return false;

        std::atomic_signal_fence(std::memory_order_seq_cst);
        if (index < count)
        {
            BSAnimReceiverType* ptr = ReceiverA.entries[index];
            ReceiverA.entries[index] = 0;
            if (ptr != nullptr)
                --ReceiverA.esize;
            uint32_t last = static_cast<uint16_t>(ReceiverA.count - 1);
            if (index == last)
                ReceiverA.count = last;
            removed = ptr;
        }

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, removed, false);
        FUN_141c274a0(this);
        return true;
    }

    return false;
}
}   // namespace f4m_141c27020

// @f4 0x141c27100
namespace f4m_141c27100 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct Pool_141c27100 {
    char pad0[8];
    void** slots;       // 0x08
    uint16_t pad10;
    uint16_t count;     // 0x12
    uint16_t used;      // 0x14

    void* Pop() throw()
    {
        void* item;
        if (count == 0) {
            item = 0;
        } else {
            --count;
            item = slots[count];
            slots[count] = 0;
            if (item)
                --used;
        }
        return item;
    }

    bool FUN_141c27100();
};

bool Pool_141c27100::FUN_141c27100()
{
    uint32_t c = count;
    if (c) {
        size_t n = c;
        do {
            void* item = Pop();
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(item, false);
        } while (--n);
        return true;
    }
    return false;
}
}   // namespace f4m_141c27100

// @f4 0x141c271c0
namespace f4m_141c271c0 {
class DispatchInterface141c271c0_39 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void FUN_141c271c0(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value231 = *reinterpret_cast<const uint16_t*>(arg1 + 0x12);
    if (static_cast<uint16_t>(0) >= value231) {
        return;
    } else {
        uint32_t loopValue1 = 0;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value321 + (static_cast<uint64_t>(loopValue1) * 8));
            const uint32_t value401 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
            const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value361);
            if (!(value431 != value401)) {
                const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value361 + 0x8);
                const uint64_t value541 = *reinterpret_cast<const uint64_t*>(value471);
                reinterpret_cast<DispatchInterface141c271c0_39*>(value471)->Invoke(arg2);
            }
            const uint16_t value601 = *reinterpret_cast<const uint16_t*>(arg1 + 0x12);
            loopValue1 = (loopValue1 + 1);
            if (loopValue1 < static_cast<uint32_t>(value601)) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_141c271c0

// @f4 0x141c27260
namespace f4m_141c27260 {
// NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> (Gamebryo array of 8-byte BSAnimNoteListener::BSAnimReceiverType* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_BSAnimNoteListenerBSAnimReceiverType {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> (src: RTTI)
extern const void* const DAT_142e1ee38[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>>(maxSize, growBy)
NiTArray_BSAnimNoteListenerBSAnimReceiverType* ConstructNiTArray_BSAnimNoteListenerBSAnimReceiverType(NiTArray_BSAnimNoteListenerBSAnimReceiverType* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e1ee38;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141c27260

// @f4 0x141c272b0
namespace f4m_141c272b0 {
// NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*>, a NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> base and of NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*> (src: RTTI)
extern const void* const DAT_142e1ee38[];
extern const void* const DAT_142e1ee48[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType* ConstructNiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType(NiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e1ee38;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142e1ee48;
    return array;
}
}   // namespace f4m_141c272b0

// @f4 0x141c27360
namespace f4m_141c27360 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e1ee38;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c27360(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e1ee38;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c27360

// @f4 0x141c273d0
namespace f4m_141c273d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e1ee38;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c273d0(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e1ee38;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c273d0

// @f4 0x141c27440
namespace f4m_141c27440 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void FUN_141c27710(Object* object, uint32_t count, uint16_t capacity);
void FUN_141c27650(Object* object, uint32_t count, void* source);

uint32_t FUN_141c27440(Object* object, void* source)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        FUN_141c27710(object, count + object->unknown016, capacity);
    FUN_141c27650(object, count, source);
    return count;
}
}   // namespace f4m_141c27440

// @f4 0x141c274a0
namespace f4m_141c274a0 {
void* NiMalloc(unsigned long long size);
void NiFree(void* p);
struct BSAnimReceiverType;
class NiTArrayRecv
{
public:
    char unk00[8];
    BSAnimReceiverType** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    void FUN_141c274a0();
};
// src: PC_PDB_2019 0x141c274a0
void NiTArrayRecv::FUN_141c274a0()
{
    unsigned short usE = m_usESize;
    unsigned short usS = m_usSize;
    if (usE == usS)
        return;
    if (usE != 0)
    for (unsigned short i = 0, usDest = 0; i < m_usSize; i++)
    {
        BSAnimReceiverType* e = m_pBase[i];
        if (e)
        {
            if (m_pBase[usDest] != e)
                m_pBase[usDest] = e;
            usDest++;
        }
    }
    unsigned short usNew = m_usESize;
    BSAnimReceiverType** pOld = m_pBase;
    m_usSize = usNew;
    m_usMaxSize = usNew;
    if (usNew > 0)
    {
        m_pBase = (BSAnimReceiverType**)NiMalloc(usNew * sizeof(void*));
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = pOld[i];
    }
    else
    {
        m_pBase = 0;
    }
    NiFree(pOld);
}
}   // namespace f4m_141c274a0

// @f4 0x141c27650
namespace f4m_141c27650 {
// Stores a pointer into a slot of a sparse pointer array, growing the used size and keeping the occupied count.

struct SlotArray
{
    void*           owner;
    void**          slots;
    unsigned short  capacity;
    unsigned short  size;
    unsigned short  occupied;
};

void FUN_141c27650(SlotArray* array, unsigned int index, void** value)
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
}   // namespace f4m_141c27650

// @f4 0x141c276c0
namespace f4m_141c276c0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void FUN_141c27710(Object* object, uint32_t index);
void FUN_141c27650(Object* object, uint32_t index, void* context);

uint32_t FUN_141c276c0(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        FUN_141c27710(object, object->offset + index);
    }
    FUN_141c27650(object, index, context);
    return index;
}
}   // namespace f4m_141c276c0

// @f4 0x141c27710
namespace f4m_141c27710 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct NiTArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void FUN_141c27710(NiTArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(FUN_141b3d6c0(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    FUN_141b3d920(oldData);
}
}   // namespace f4m_141c27710

// @f4 0x141c27800
namespace f4m_141c27800 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141c27800
{
    explicit ScopedMemoryContext_141c27800(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c27800() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiCloningProcess;
class NiObject;

// src: RTTI
class NiBlendAccumTransformInterpolator
{
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiBlendAccumTransformInterpolator* pkDest, NiCloningProcess& kCloning) throw();

protected:
    NiBlendAccumTransformInterpolator() throw();

    char data[0x78 - 8];
};

// src: PC_PDB_2019 0x141c27800
NiObject* NiBlendAccumTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext_141c27800 context(0x74);
    NiBlendAccumTransformInterpolator* pkClone = new NiBlendAccumTransformInterpolator;
    CopyMembers(pkClone, kCloning);
    return (NiObject*)pkClone;
}
}   // namespace f4m_141c27800

// @f4 0x141c279d0
namespace f4m_141c279d0 {
// src: PC_PDB_2019 0x141c279d0

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class NiStream { public: void* vptr; char pad[0x6f0]; };
typedef struct { char pad[0x30]; void LoadBinary(NiStream&); } NiMatrix3;
typedef struct { char pad[0x20]; void LoadBinary(NiStream&); } NiQuatTransform;

struct NiBlendInterpolator
{
    virtual ~NiBlendInterpolator() throw() {}
    virtual void LoadBinary(NiStream&);
    char pad[0x11];
    unsigned char m_ucArrayCount; // +0x19
    char pad2[0x48 - 0x1a];
};

struct MemoryManager
{
    friend struct MemoryManagerInit;
    friend struct NiBlendAccumTransformInterpolator;
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void* Allocate(size_t, unsigned int, bool);
};
struct MemoryManagerInit {
    static void update(char* p, unsigned int* f) { MemoryManager::UpdateInitState(p, f); }
};

struct NiBlendAccumTransformInterpolator : NiBlendInterpolator
{
    struct AccumArrayItem
    {
        float m_fLastTime;
        NiQuatTransform m_kFirst;   // +0x04
        NiQuatTransform m_kSecond;  // +0x24
        char pad[0x50 - 0x44];
        NiMatrix3 m_kRotate;        // +0x50
        // total 0x80
        AccumArrayItem() throw();

        static void* operator new[](size_t n)
        {
            if (DAT_1438cce00 != 2)
                MemoryManagerInit::update(DAT_1438cc980, &DAT_1438cce00);
            return ((MemoryManager*)DAT_1438cc980)->Allocate(n, 0, false);
        }
    };

    NiQuatTransform m_kAccumulatedTransformValue; // +0x48
    AccumArrayItem* m_pkAccumArray;               // +0x68
    char pad6c[4];
    bool m_bReset;                                // +0x70

    virtual void LoadBinary(NiStream&);
};

// ?LoadBinary@NiBlendAccumTransformInterpolator@@UEAAXAEAVNiStream@@@Z
void NiBlendAccumTransformInterpolator::LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator::LoadBinary(kStream);

    unsigned int count = m_ucArrayCount;
    AccumArrayItem* array = new AccumArrayItem[count];
    m_pkAccumArray = array;

    for (unsigned char j = 0; j < m_ucArrayCount; ++j)
    {
        AccumArrayItem& item = m_pkAccumArray[j];
        item.m_kFirst.LoadBinary(kStream);
        item.m_kSecond.LoadBinary(kStream);
        item.m_kRotate.LoadBinary(kStream);
    }

    m_kAccumulatedTransformValue.LoadBinary(kStream);
}
}   // namespace f4m_141c279d0

// @f4 0x141c27af0
namespace f4m_141c27af0 {
void FUN_141c29d10();

void FUN_141c27af0(void)
{
    FUN_141c29d10();
    return;
}
}   // namespace f4m_141c27af0

// @f4 0x141c27b00
namespace f4m_141c27b00 {
void FUN_141c29d20();

void FUN_141c27b00(void)
{
    FUN_141c29d20();
    return;
}
}   // namespace f4m_141c27b00

// @f4 0x141c27b10
namespace f4m_141c27b10 {
class NiBlendStream;

// src: reasoned layout from this function: the interpolator's 0x80-byte blend items
struct NiBlendAccumItem {
    uint8_t unk00[4];
    uint8_t unk04[0x20];   // 04
    uint8_t unk24[0x2c];   // 24
    uint8_t unk50[0x30];   // 50
};

// src: RTTI (.?AVNiBlendAccumTransformInterpolator@@, an NiBlendInterpolator); the fields this function streams
struct NiBlendAccumTransformInterpolatorView {
    uint8_t unk00[0x19];
    uint8_t itemCount;          // 19
    uint8_t unk1A[0x2e];
    uint8_t unk48[0x20];        // 48
    NiBlendAccumItem* items;    // 68
};

void FUN_141c29da0(NiBlendAccumTransformInterpolatorView* interpolator, NiBlendStream& stream);  // the base interpolator's step
void FUN_141c1c050(void* value, NiBlendStream& stream);                                          // streams a transform value
void FUN_141b92bf0(void* value, NiBlendStream& stream);                                          // streams a matrix

// src: RTTI (slot 30 of NiBlendAccumTransformInterpolator's vtable); the function's name is not known. Runs the base
// step, streams the two transform values and the matrix of each blend item, then the accumulated value at +0x48.
void FUN_141c27b10(NiBlendAccumTransformInterpolatorView* interpolator, NiBlendStream& stream)
{
    FUN_141c29da0(interpolator, stream);
    for (uint8_t i = 0; i < interpolator->itemCount; ++i) {
        NiBlendAccumItem* item = &interpolator->items[i];
        FUN_141c1c050(item->unk04, stream);
        FUN_141c1c050(item->unk24, stream);
        FUN_141b92bf0(item->unk50, stream);
    }
    FUN_141c1c050(interpolator->unk48, stream);
}
}   // namespace f4m_141c27b10

// @f4 0x141c27ba0
namespace f4m_141c27ba0 {
struct AccumulatedTransform
{
    float rotation[4];
    float translation[3];
    float scale;
};

struct BlendInterpolator
{
    void* dispatch;
    uint32_t referenceCount;
    float lastUpdateTime;
    uint64_t interpolationState;
    uint8_t flags;
    uint8_t itemCount;
    uint8_t activeCount;
    uint8_t activeIndex;
    uint32_t priorityState;
    void* blendItems;
    void* activeInterpolator;
    float weightThreshold;
    float totalWeight;
    float alternateWeight;
    float lastBlendTime;
    uint64_t blendState;

    bool FUN_141c29f70(const BlendInterpolator* other) const;
};

struct BlendAccumTransformInterpolator : BlendInterpolator
{
    AccumulatedTransform accumulatedTransform;

    bool FUN_141c27ba0(const BlendInterpolator* other) const;
};

bool FUN_141c20d60(const AccumulatedTransform* left, const AccumulatedTransform* right);

bool BlendAccumTransformInterpolator::FUN_141c27ba0(const BlendInterpolator* other) const
{
    const bool baseMatches = FUN_141c29f70(other);
    if (!baseMatches)
        return baseMatches;

    const BlendAccumTransformInterpolator* accumulation =
        static_cast<const BlendAccumTransformInterpolator*>(other);
    return !FUN_141c20d60(&accumulatedTransform, &accumulation->accumulatedTransform);
}
}   // namespace f4m_141c27ba0

// @f4 0x141c27c80
namespace f4m_141c27c80 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x60];
	unsigned __int64 u68;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e1ec08[];
void FUN_141b0f450(void*, void*);
void FUN_141c2a070(Object*);

void FUN_141c27c80(Object* apThis)
{
	unsigned __int64 v0 = apThis->u68;
	apThis->pVtable = DAT_142e1ec08;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	FUN_141c2a070(apThis);
}
}   // namespace f4m_141c27c80

// @f4 0x141c27eb0
namespace f4m_141c27eb0 {
class NiBlendAccumTransformInterpolator;

bool FUN_141c27eb0(const NiBlendAccumTransformInterpolator*)
{
    return true;
}
}   // namespace f4m_141c27eb0
