// src/f4staging/f4blk_142100000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x1421065e0
namespace f4m_1421065e0 {
extern "C" void* FUN_142936d6e(void* destination, const void* source, size_t size);

namespace Scaleform {
namespace GFx {

class Resource {
public:
    void Release();
};

class MovieImpl {
public:
    struct MDKillListEntry {
        uint64_t frame;
        Resource* movieDef;
    };

    struct KillList {
        MDKillListEntry* entries;
        size_t size;
        size_t capacity;

        void RemoveAt(size_t index);
    };

    uint64_t movieState[0x2fc0 / sizeof(uint64_t)];
    KillList MovieDefKillList;
    void* savedMovieRoot;
    struct RenderContextState {
        uint64_t captureState[33];
        uint64_t captureFrame;
    } RenderContext;

    void ProcessMovieDefToKillList();
};

void FUN_142108820(MovieImpl::KillList* list, const void* heapAddress, size_t size);

inline void MovieImpl::KillList::RemoveAt(size_t index)
{
    if (size == 1) {
        FUN_142108820(this, this, 0);
    } else {
        Resource* movieDef = entries[index].movieDef;
        if (movieDef)
            movieDef->Release();

        MDKillListEntry* entry = entries + index;
        FUN_142936d6e(entry, entry + 1, (size - index - 1) * sizeof(*entry));
        --size;
    }
}

// src: PC_PDB_2019 0x1421065e0
void MovieImpl::ProcessMovieDefToKillList()
{
    if (MovieDefKillList.size) {
        size_t index = 0;
        const uint64_t captureFrame = RenderContext.captureFrame;
        while (index < MovieDefKillList.size) {
            if (captureFrame > MovieDefKillList.entries[index].frame)
                MovieDefKillList.RemoveAt(index);
            else
                ++index;
        }
    }
}

}
}
}   // namespace f4m_1421065e0

// @f4 0x1421066a0
namespace f4m_1421066a0 {
struct Cls_1421066a0 {
    uint8_t unk00[0x18];
    void* ptr18;
};

struct Param_1421066a0 {
    uint8_t unk00[0x8];
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
};

extern "C" void FUN_1421066a0(Cls_1421066a0* self, Param_1421066a0* param)
{
    void* obj = self->ptr18;
    struct {
        uint32_t f00;
        uint32_t f04;
        uint32_t f08;
        uint8_t f0c;
        uint8_t unk_field_1[3];
        uint32_t f10;
        uint8_t unk_field_2[4];
        uint64_t f18;
        uint64_t f20;
        uint64_t f28;
        uint64_t f30;
    } local;
    local.f00 = 0x1000026;
    local.f04 = 0;
    local.f08 = 0;
    local.f0c = 0;
    local.f10 = 0xff00;
    local.f18 = param->f08;
    local.f20 = param->f10;
    local.f28 = param->f18;
    local.f30 = param->f20;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[0x18]);
    fn(obj, &local);
}
}   // namespace f4m_1421066a0

// @f4 0x142106700
namespace f4m_142106700 {
typedef void (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
void FUN_14210ecb0(uint64_t);

void FUN_142106700(int64_t argument1)

{
  int64_t *value1;
  int64_t *value2;
  int64_t *value3;
  
  value3 = *(int64_t **)(argument1 + 0x2f78);
  if (value3 != (int64_t *)0x0) {
    do {
      value1 = (int64_t *)value3[0x14];
      value3[0x14] = 0;
      (*reinterpret_cast<const StoredCallback1*>((*value3 + 600)))((uint64_t)(value3));
      value2 = (int64_t *)value3[7];
      if (value2 != (int64_t *)0x0) {
        (*reinterpret_cast<const StoredCallback2*>((*value2 + 0x3a8)))((uint64_t)(value2), (uint64_t)(value3));
      }
      FUN_14210ecb0((uint64_t)(value3));
      value3 = value1;
    } while (value1 != (int64_t *)0x0);
    *(uint64_t *)(argument1 + 0x2f78) = 0;
  }
  return;
}
}   // namespace f4m_142106700

// @f4 0x142106790
namespace f4m_142106790 {
extern "C" void FUN_1421086b0(void* self, void* param_rdx, uint64_t count);
extern "C" void FUN_1421281b0(void* ptr);

struct Container_142106790 {
    uint64_t* data;
    uint64_t count;
};

extern "C" void FUN_142106790(Container_142106790* self, uint64_t* src)
{
    FUN_1421086b0(self, self, self->count + 1);

    uint64_t count = self->count;
    uint8_t* slot = reinterpret_cast<uint8_t*>(self->data) - 0x10 + (count << 4);

    if (slot != nullptr) {
        uint64_t* p0 = reinterpret_cast<uint64_t*>(src[0]);
        if (p0 != nullptr) {
            FUN_1421281b0(p0);
        }
        *reinterpret_cast<uint64_t*>(slot) = src[0];

        uint64_t* p1 = reinterpret_cast<uint64_t*>(src[1]);
        if (p1 != nullptr) {
            FUN_1421281b0(p1);
        }
        *reinterpret_cast<uint64_t*>(slot + 8) = src[1];
    }
}
}   // namespace f4m_142106790

// @f4 0x142106810
namespace f4m_142106810 {
extern "C" void FUN_142108820(void* self, void* a, uint64_t count);
extern "C" void FUN_1421281b0(void* ptr);

struct Cls_142106810 {
    void* data;
    uint64_t size;
};

struct Elem_142106810 {
    uint64_t unk00;
    void* ptr08;
};

extern "C" void FUN_142106810(Cls_142106810* self, Elem_142106810* item)
{
    FUN_142108820(self, self, self->size + 1);
    Elem_142106810* slot = reinterpret_cast<Elem_142106810*>(
        reinterpret_cast<uint8_t*>(self->data) - 0x10 + (self->size << 4));
    if (slot != nullptr) {
        slot->unk00 = item->unk00;
        void* p = item->ptr08;
        if (p != nullptr) {
            FUN_1421281b0(p);
        }
        slot->ptr08 = item->ptr08;
    }
}
}   // namespace f4m_142106810

// @f4 0x142106870
namespace f4m_142106870 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_1421088e0(Object* object, Object* target, uint64_t count);
void FUN_14210ebf0(void* source);

void FUN_142106870(Object* object, void* const& source)
{
    FUN_1421088e0(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_14210ebf0(source);
        *last = source;
    }
}
}   // namespace f4m_142106870

// @f4 0x1421068d0
namespace f4m_1421068d0 {
struct Counter
{
    uint8_t unknown000[8];
    uint32_t value;
};

struct Object
{
    Counter** items;
    uint64_t count;
};

void FUN_142108990(Object* object, Object* target, uint64_t count);

void FUN_1421068d0(Object* object, Counter* const& source)
{
    FUN_142108990(object, object, object->count + 1);
    Counter** slot = &object->items[object->count - 1];
    if (slot != NULL)
    {
        Counter* counter = source;
        if (counter != NULL)
            ++counter->value;
        *slot = source;
    }
}
}   // namespace f4m_1421068d0

// @f4 0x142106930
namespace f4m_142106930 {
extern "C" void FUN_1421086b0(void* self, void* param_rdx, uint64_t count);
extern "C" void FUN_1421281b0(void* ptr);

struct Container_142106790 {
    uint64_t* data;
    uint64_t count;
};

extern "C" void FUN_142106930(Container_142106790* self, uint64_t* src)
{
    FUN_1421086b0(self, self, self->count + 1);

    uint64_t count = self->count;
    uint8_t* slot = reinterpret_cast<uint8_t*>(self->data) - 0x10 + (count << 4);

    if (slot != nullptr) {
        uint64_t* p0 = reinterpret_cast<uint64_t*>(src[0]);
        if (p0 != nullptr) {
            FUN_1421281b0(p0);
        }
        *reinterpret_cast<uint64_t*>(slot) = src[0];

        uint64_t* p1 = reinterpret_cast<uint64_t*>(src[1]);
        if (p1 != nullptr) {
            FUN_1421281b0(p1);
        }
        *reinterpret_cast<uint64_t*>(slot + 8) = src[1];
    }
}
}   // namespace f4m_142106930

// @f4 0x1421069a0
namespace f4m_1421069a0 {
void FUN_142108780(uint64_t, uint64_t, uint64_t);

void FUN_1421069a0(int64_t *argument1,int64_t *argument2)



{

  int64_t *destination1;

  int *destination2;

  int64_t *destination3;

  

  FUN_142108780((uint64_t)(argument1),(uint64_t)(argument1),(uint64_t)(argument1[1] + 1));

  destination3 = (int64_t *)(*argument1 + -0x20 + argument1[1] * 0x20);

  if (destination3 != (int64_t *)0x0) {

    if (*argument2 != 0) {

      destination1 = (int64_t *)(*argument2 + 8);

      *destination1 = *destination1 + 1;

    }

    *destination3 = *argument2;

    if (argument2[1] != 0) {

      destination2 = (int *)(argument2[1] + 8);

      *destination2 = *destination2 + 1;

    }

    destination3[1] = argument2[1];

    if (argument2[2] != 0) {

      destination2 = (int *)(argument2[2] + 8);

      *destination2 = *destination2 + 1;

    }

    destination3[2] = argument2[2];

    *(int *)(destination3 + 3) = (int)argument2[3];

  }

  return;

}
}   // namespace f4m_1421069a0

// @f4 0x142106a20
namespace f4m_142106a20 {
extern "C" void FUN_142108820(void* self, void* a, uint64_t count);
extern "C" void FUN_1421281b0(void* ptr);

struct Cls_142106810 {
    void* data;
    uint64_t size;
};

struct Elem_142106810 {
    uint64_t unk00;
    void* ptr08;
};

extern "C" void FUN_142106a20(Cls_142106810* self, Elem_142106810* item)
{
    FUN_142108820(self, self, self->size + 1);
    Elem_142106810* slot = reinterpret_cast<Elem_142106810*>(
        reinterpret_cast<uint8_t*>(self->data) - 0x10 + (self->size << 4));
    if (slot != nullptr) {
        slot->unk00 = item->unk00;
        void* p = item->ptr08;
        if (p != nullptr) {
            FUN_1421281b0(p);
        }
        slot->ptr08 = item->ptr08;
    }
}
}   // namespace f4m_142106a20

// @f4 0x142106a80
namespace f4m_142106a80 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_1421088e0(Object* object, Object* target, uint64_t count);
void FUN_14210ebf0(void* source);

void FUN_142106a80(Object* object, void* const& source)
{
    FUN_1421088e0(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_14210ebf0(source);
        *last = source;
    }
}
}   // namespace f4m_142106a80

// @f4 0x142106ae0
namespace f4m_142106ae0 {
// Array of reference-counted pointers, push back: grows the array by one and copy-constructs the new last slot
// from the given pointer, taking a reference.

struct RefCountedObject142106ae0
{
	void AddRef() { ++refCount; }

	uint64_t unk00;    // 00
	int32_t refCount;  // 08
};

struct RefPtr142106ae0
{
	RefPtr142106ae0(const RefPtr142106ae0& a_rhs)
	{
		if (a_rhs.object)
			a_rhs.object->AddRef();
		object = a_rhs.object;
	}

	RefCountedObject142106ae0* object;  // 00
};

struct RefPtrArray142106ae0
{
	void FUN_142108990(const void* a_heapAddr, uint64_t a_newSize);
	void FUN_142106ae0(const RefPtr142106ae0& a_value);

	RefPtr142106ae0* data;  // 00
	uint64_t size;          // 08
};

void RefPtrArray142106ae0::FUN_142106ae0(const RefPtr142106ae0& a_value)
{
	FUN_142108990(this, size + 1);
	new (&data[size - 1]) RefPtr142106ae0(a_value);
}
}   // namespace f4m_142106ae0

// @f4 0x142106b30
namespace f4m_142106b30 {
namespace Scaleform {

typedef uint64_t UPInt;

class MemoryHeap;

namespace GFx {
class DisplayObject;
}

// Elements constructed by copy and destroyed in reverse order.
template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count) {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p) {
            p->~T();
        }
    }
};

// Allocates array storage from an explicitly given heap under the stat id SID.
template <class T, int SID>
struct AllocatorDH : ConstructorMov<T> {};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val);

    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x142106b30
template <class T, class Allocator, class SizePolicy>
void ArrayDataDH<T, Allocator, SizePolicy>::PushBack(const T& val) {
    BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
    Allocator::Construct(this->Data + this->Size - 1, val);
}

template void ArrayDataDH<GFx::DisplayObject*, AllocatorDH<GFx::DisplayObject*, 2>, ArrayDefaultPolicy>::PushBack(
    GFx::DisplayObject* const& val);

}  // namespace Scaleform
}   // namespace f4m_142106b30

// @f4 0x142106da0
namespace f4m_142106da0 {
struct Source_142106da0
{
    void** vtable;
};

struct Target_142106da0
{
    void* unk00;
};

int FUN_1420c9f50(void* target, int64_t index);

bool FUN_142106da0(Target_142106da0* target, Source_142106da0* source, int* result)
{
    int initial = reinterpret_cast<int (*)(Source_142106da0*)>(source->vtable[6])(source);
    *result = initial;
    if (initial == 0)
        return false;

    FUN_1420c9f50(target, initial);

    int updated = *result;
    void* targetObject = target->unk00;
    int checked = reinterpret_cast<int (*)(Source_142106da0*, void*, int)>(source->vtable[10])(source, targetObject, updated);
    return checked == *result;
}
}   // namespace f4m_142106da0
