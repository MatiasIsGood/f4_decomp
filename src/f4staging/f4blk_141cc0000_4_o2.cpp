// src/f4staging/f4blk_141cc0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x141cc4400
namespace f4m_141cc4400 {
// Sleep is the Win32 one, reached through the import table.
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

extern "C" uint32_t DAT_146098d48;   // guard around the item table
extern "C" uint32_t DAT_1438cce00;   // memory-manager state
extern "C" uint32_t DAT_145c08e70;   // live-item counter
extern "C" uint8_t DAT_1438cc980[];  // the memory manager
extern "C" uint8_t DAT_142c4cc38[];  // NiRefObject vtable
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);

// The engine's heap.  src: symbol (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
typedef class
{
public:
    void Deallocate(void* block, bool flag);
} MemoryManager;

// The renderer-side manager that is notified when an item goes away.
// src: reasoned name (global singleton, vtable slot 0x148)
typedef struct
{
    void* slot[0x148 / 8];
    void (*Notify)(void* self, void* value);
} ManagerVtbl;

typedef struct
{
    ManagerVtbl* vtbl;   // 0x00
} Manager;

extern "C" Manager* DAT_145c08f08;

// One item of the table: a reference-counted object with a payload handle.
// src: reasoned name (vtable and +0x40 are the only fields read)
typedef struct
{
    void* vtbl;         // 0x00
    char pad08[0x38];
    void* field40;      // 0x40
} Element;

// The owner of the table: the item block at +0x170 and the count at +0x1A8.
// src: reasoned name
typedef struct
{
    char pad000[0x170];
    Element** items;    // 0x170
    char pad178[0x30];
    uint32_t count;     // 0x1A8
} Owner;

// Drops one item from the table: unlinks it, notifies the renderer, and frees it.
// src: reasoned name
void RemoveItem(Owner* owner, uint32_t index)
{
    uint32_t spin = 0;
    if (_InterlockedCompareExchange((long*)&DAT_146098d48, 1, 0) != 0)
    {
        do
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange((long*)&DAT_146098d48, 1, 0) != 0);
    }
    _mm_mfence();

    Element* elem = owner->items[index];
    if (elem)
    {
        DAT_145c08f08->vtbl->Notify(DAT_145c08f08, elem->field40);
        elem->vtbl = DAT_142c4cc38;
        _InterlockedDecrement((long*)&DAT_145c08e70);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(elem, false);
    }
    owner->items[index] = 0;
    --owner->count;

    _mm_mfence();
    _InterlockedExchange((long*)&DAT_146098d48, 0);
}
}   // namespace f4m_141cc4400

// @f4 0x141cc4510
namespace f4m_141cc4510 {
extern "C" void FUN_141cc5a80(void* self, void* out, uint32_t size, uint32_t arg);

struct Cls_141cc4510 {
    uint8_t unk00[0x170];
    void** array;
};

struct Item_141cc4510 {
    uint8_t unk00[0x20];
    float f20;
    float f24;
    float f28;
    uint32_t unk2c;
    float f30;
    float f34;
    float f38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
};

struct Out_141cc4510 {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    uint32_t u18;
    uint32_t u1c;
    uint32_t u20;
};

extern "C" void FUN_141cc4510(Cls_141cc4510* self, uint32_t index, void* out, uint32_t arg)
{
    Item_141cc4510* item = static_cast<Item_141cc4510*>(self->array[index]);
    Out_141cc4510 tmp;
    tmp.f00 = item->f20;
    tmp.f04 = item->f24;
    tmp.f08 = item->f28;
    tmp.f0c = item->f30;
    tmp.f10 = item->f34;
    tmp.f14 = item->f38;
    tmp.u20 = arg;
    tmp.u1c = item->unk4c;
    tmp.u18 = item->unk48;
    FUN_141cc5a80(static_cast<uint8_t*>(out) + 8, &tmp, 0x24, arg);
}
}   // namespace f4m_141cc4510

// @f4 0x141cc4a00
namespace f4m_141cc4a00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void Lock() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];

struct HeapArrayFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

template <class T> class BSTArray {
public:
  T *Data() const { return static_cast<T *>(allocator.data); }
  uint32_t Push(const T &item) {
    HeapArrayFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        allocator.capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff)
      new (&Data()[index]) T(item);
    return index;
  }
  uint32_t GetItemIndex(const T &item) const {
    uint32_t index = 0xffffffff;
    for (uint32_t j = 0; j < base.size && index == 0xffffffff; ++j) {
      if (Data()[j] == item)
        index = j;
    }
    return index;
  }
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};

class BSMultiStreamInstanceTriShape {
public:
  struct InstanceGroup;
  struct AttachEntry {
    BSMultiStreamInstanceTriShape *pShape;
    InstanceGroup *pGroup;
    BSTArray<uint32_t> *pGroupIndices;
  };

  char pad0[0x170];
  BSTArray<InstanceGroup *> GroupsA;
  uint32_t uiNumTrianglesPerInstance;
  uint32_t uiMaxInstancesPerGroup;
  float fMaxFar;
  unsigned short *pfInstanceDataBuffer;
  uint32_t uiCurrentGroupInstanceCount;
  uint32_t uiCurrentGroupFloatsPerInstance;
  uint32_t uiActiveGroupCount;

  static void ProcessGroupAttachQueue();
};

extern BSTArray<BSMultiStreamInstanceTriShape::AttachEntry> DAT_146098d30;
extern BSNonReentrantSpinLock DAT_146098d48;

// src: PC_PDB_2019 0x141cc4a00
void BSMultiStreamInstanceTriShape::ProcessGroupAttachQueue() {
  DAT_146098d48.Lock();
  for (uint32_t i = 0; i < DAT_146098d30.base.size; ++i) {
    BSMultiStreamInstanceTriShape *pShape = DAT_146098d30.Data()[i].pShape;
    BSTArray<InstanceGroup *> &groups = pShape->GroupsA;
    uint32_t uiIndex = groups.GetItemIndex(0);
    if (uiIndex == 0xffffffff)
      uiIndex = groups.Push(DAT_146098d30.Data()[i].pGroup);
    else
      groups.Data()[uiIndex] = DAT_146098d30.Data()[i].pGroup;
    DAT_146098d30.Data()[i].pGroupIndices->Push(uiIndex);
    ++pShape->uiActiveGroupCount;
  }
  if (DAT_146098d30.Data())
    DAT_146098d30.base.size = 0;
  DAT_146098d48.Unlock();
}
}   // namespace f4m_141cc4a00

// @f4 0x141cc4bd0
namespace f4m_141cc4bd0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f450(void* cbuffer, unsigned int* initFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f2e0(void* cbuffer, void* ptr, bool zero);

extern const unsigned char DAT_142c4cc38[];  // NiRefObject vtable
extern unsigned char DAT_1438cc980[];        // MemoryManager instance buffer
extern unsigned int DAT_1438cce00;           // MemoryManager init fence
extern unsigned int DAT_145c08e70;           // live object count
extern void* DAT_146098d30;                  // queue data
extern unsigned int DAT_146098d40;           // queue size
extern unsigned int DAT_146098d48;           // queue lock

// src: PDB 1.10.155
class BSMultiStreamInstanceTriShape
{
public:
    void RemoveFromGroupAttachQueue();
};

// The renderer-side group of streamed instances a queue entry carries.  src: PDB 1.10.155
struct InstanceGroup
{
    const void* __vftable;  // 0x00
    char pad08[0x38];       // 0x08
    void* pVertexStream;    // 0x40
};

// src: PDB 1.10.155
struct GroupAttachTask
{
    BSMultiStreamInstanceTriShape* pTriShape;  // 0x00
    InstanceGroup* pGroup;                     // 0x08
    void* pHandles;                            // 0x10
};

// src: CommonLibF4 (the vtable order the interface was published with)
class IRendererResourceManager
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void DecRefVertexBuffer(void* apRendererData);  // 0x148
};

extern IRendererResourceManager* DAT_145c08f08;

// Drops every queue entry that waits to attach a group of this shape, releasing the
// group's vertex stream and compacting the queue under its lock.  src: PDB 1.10.155
void BSMultiStreamInstanceTriShape::RemoveFromGroupAttachQueue()
{
    unsigned int spinCount = 0;
    while (_InterlockedCompareExchange((long*)&DAT_146098d48, 1, 0) != 0)
    {
        if (spinCount < 0x2710)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    unsigned int iSize = DAT_146098d40;
    for (unsigned int i = 0; i < iSize; ++i)
    {
        GroupAttachTask* pTask = &((GroupAttachTask*)DAT_146098d30)[i];
        if (this == pTask->pTriShape)
        {
            InstanceGroup* pGroup = pTask->pGroup;
            if (pGroup != nullptr)
            {
                DAT_145c08f08->DecRefVertexBuffer(pGroup->pVertexStream);
                pGroup->__vftable = DAT_142c4cc38;
                _InterlockedDecrement((long*)&DAT_145c08e70);
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, pGroup, false);
                iSize = DAT_146098d40;
            }

            unsigned int count = 1;
            unsigned int tail = iSize - i - 1;
            if (tail < count)
            {
                count = tail;
            }
            ((BSTArrayBase*)&DAT_146098d40)->MoveItems((GroupAttachTask*)DAT_146098d30, i, iSize - count, count, sizeof(GroupAttachTask));

            iSize = DAT_146098d40 - 1;
            --i;
            --DAT_146098d40;
        }
    }

    _mm_mfence();
    _InterlockedExchange((long*)&DAT_146098d48, 0);
}
}   // namespace f4m_141cc4bd0

// @f4 0x141cc4e90
namespace f4m_141cc4e90 {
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
	unsigned __int64 u8;
	unsigned __int64 u10;
};



unsigned int FUN_141cc4e90(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = auiArg2;
	v1->u10 = auiArg3;
	}
	}
	return r0;
}
}   // namespace f4m_141cc4e90

// @f4 0x141cc4f80
namespace f4m_141cc4f80 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141cc4f80(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141cc4f80

// @f4 0x141cc4fd0
namespace f4m_141cc4fd0 {
struct BSMultiStreamInstanceTriShape_InstanceGroup;  // BSMultiStreamInstanceTriShape::InstanceGroup

// BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_InstanceGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSMultiStreamInstanceTriShape_InstanceGroupPtrArray& array, BSMultiStreamInstanceTriShape_InstanceGroup*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSMultiStreamInstanceTriShape_InstanceGroup**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141cc4fd0
