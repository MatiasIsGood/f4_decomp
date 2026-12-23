// src/f4staging/f4blk_142470000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x142478010
namespace f4m_142478010 {
struct Source_142478010 {
    char pad[0x38];
    char member;            // 0x38
};

struct Pair_142478010 {
    Pair_142478010(void* p) : first(p), second(0) {}
    void* first;
    void* second;
};

struct Sink_142478010 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Accept(Pair_142478010* pair);     // slot 33
};

void FUN_142478010(Source_142478010* source, Sink_142478010* sink) {
    Pair_142478010 pair(source ? &source->member : 0);
    sink->Accept(&pair);
}
}   // namespace f4m_142478010

// @f4 0x142478050
namespace f4m_142478050 {
struct Obj142478050_V {
    char pad_0[0x38];
    char field_38;
};

struct Obj142478050_A {
    char pad_0[0x28];
    Obj142478050_V *p28;
};

struct Obj142478050_B;

struct Obj142478050_StackArg {
    void *p0;
    void *p8;
};

struct Obj142478050_BVtbl {
    char pad_0[0x108];
    void (*fn108)(Obj142478050_B *, Obj142478050_StackArg *);
};

struct Obj142478050_B {
    Obj142478050_BVtbl *vtbl;
};

struct Obj142478050_C {
    char pad_0[0x50];
    Obj142478050_B *p50;
};

void FUN_142478050(void *a1, void *a2, Obj142478050_A *a3, Obj142478050_C *a4)
{
    Obj142478050_V *v = a3->p28;
    if (v) {
        Obj142478050_B *obj = a4->p50;
        Obj142478050_StackArg arg;
        arg.p0 = &v->field_38;
        Obj142478050_BVtbl *vtbl = obj->vtbl;
        arg.p8 = 0;
        vtbl->fn108(obj, &arg);
    }
}
}   // namespace f4m_142478050

// @f4 0x142478090
namespace f4m_142478090 {
struct Element_142478090
{
    char unk00[0x60];
    int32_t kind;                            
};

struct Container_142478090
{
    char unk00[0x40];
    uint64_t count;                          
    Element_142478090** data;                
    uint64_t unk50;                          
    void* unk58;                             
};

struct Range_142478090
{
    void* unk00;                             
    char unk08[0x20];
    uint64_t position;                       
    char unk30[0x10];
    uint64_t unk40;                          
};

struct State_142478090
{
    void* unk00;                             
    Container_142478090* container;          
    uint64_t index;                          
    int32_t phase;                           
    uint64_t unk20;                          
};

struct Object_142478090
{
    void** vtbl;                             
};

typedef void (*CallbackStartMethod_142478090)(Object_142478090* self, void* context);
typedef void (*CallbackMethod_142478090)(Object_142478090* self);

extern "C" void FUN_14243bb10(Element_142478090* element, Element_142478090* owner, uint64_t* context, uint64_t* result, Object_142478090* callback);

void FUN_142478090(State_142478090* state, Range_142478090* range, Object_142478090* callback)
{
    uint64_t bound;
    bool finished = true;
    if (state->unk00 != range->unk00) {
        bound = state->container->count;
    } else {
        bound = range->position;
        if (bound < state->container->count) {
            ++bound;
            finished = false;
        }
    }

    if (state->index < bound) {
        do {
            Container_142478090* container = state->container;
            Element_142478090** elements;
            if (container->count > 2)
                elements = container->data;
            else
                elements = (Element_142478090**)&container->data;

            Element_142478090* element = elements[state->index];
            int32_t kind = element->kind;
            if (kind >= 11) {
                if (kind == 11) {
                    if (state->phase == 0 && container->unk58 != 0) {
                        ((CallbackStartMethod_142478090)callback->vtbl[0x24])(callback, container->unk58);
                        state->phase = 1;
                    }
                } else if (state->phase == 1) {
                    ((CallbackMethod_142478090)callback->vtbl[0x25])(callback);
                    state->phase = 2;
                }
            }
            FUN_14243bb10(element, element, &range->unk40, &state->unk20, callback);
            ++state->index;
        } while (state->index < bound);
    }

    if (finished) {
        if (state->phase != 0) {
            ((CallbackMethod_142478090)callback->vtbl[0x26])(callback);
            state->phase = 0;
        }
        state->unk00 = 0;
    } else {
        --state->index;
    }
}
}   // namespace f4m_142478090

// @f4 0x1424781d0
namespace f4m_1424781d0 {
class Owner;

struct OwnerBase0
{
    virtual ~OwnerBase0();

    uint8_t unk08[0x30];
};

struct DrawContext;

class OwnerInterface
{
public:
    virtual ~OwnerInterface();
    virtual void FUN_1424781d0(const void* key, DrawContext* context);
};

class Owner : public OwnerBase0, public OwnerInterface
{
public:
    virtual void FUN_1424781d0(const void* key, DrawContext* context);
};

// Per-key cache of the owner being drawn.
struct OwnerCache
{
    const void* key;
    Owner* owner;
    void* unk10;
    uint32_t unk18;
    void* unk20;
};

struct DrawContext
{
    void* unk00;
    uint8_t unk08[0x28];
    uint32_t skip;
    uint8_t unk34[0x14];
    uint8_t unk48[0xc0];
    OwnerCache cache;
};

void FUN_142478090(OwnerCache* cache, void* data, void* first);

void Owner::FUN_1424781d0(const void* key, DrawContext* context)
{
    if (context->skip != 0)
        return;
    OwnerCache& cache = context->cache;
    void* data = context->unk48;
    if (key != cache.key)
    {
        cache.key = key;
        cache.owner = this;
        cache.unk10 = 0;
        cache.unk18 = 0;
        cache.unk20 = 0;
    }
    FUN_142478090(&cache, data, context->unk00);
}
}   // namespace f4m_1424781d0

// @f4 0x142478210
namespace f4m_142478210 {
struct Obj {
    void* m_value;
};

void FUN_142478210(Obj* self) { self->m_value = 0; }
}   // namespace f4m_142478210

// @f4 0x142478220
namespace f4m_142478220 {
void* FUN_142478220(void* p)
{
    return (void*)(((size_t)p + 3) & ~((size_t)3));
}
}   // namespace f4m_142478220

// @f4 0x142478230
namespace f4m_142478230 {
uint64_t FUN_142478230(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 <= 2)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        return value2;
    }
    return arg1 + 0x8;
}
}   // namespace f4m_142478230

// @f4 0x142478240
namespace f4m_142478240 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* FUN_142478240(Obj* self) { return self->m_value; }
}   // namespace f4m_142478240

// @f4 0x142478250
namespace f4m_142478250 {
// Wrapper around a single pointer.
struct PointerHolder
{
    void* pointer;

    void* FUN_142478250() const;
};

// Returns the held pointer.
void* PointerHolder::FUN_142478250() const
{
    return pointer;
}
}   // namespace f4m_142478250

// @f4 0x142478260
namespace f4m_142478260 {
__int64 FUN_142478260(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142478260

// @f4 0x142478270
namespace f4m_142478270 {
struct Obj_142478270 { void* field; };

Obj_142478270* FUN_142479080(void* a, void* b) throw();
void FUN_14210ebf0(void* p) throw();

bool FUN_142478270(void* a, void* b, void** value)
{
    Obj_142478270* slot = FUN_142479080(a, b);
    if (slot) {
        if (*value)
            FUN_14210ebf0(*value);
        slot->field = *value;
        return true;
    }
    return false;
}
}   // namespace f4m_142478270

// @f4 0x1424782c0
namespace f4m_1424782c0 {
void FUN_14239bdf0();

void FUN_1424782c0(void)
{
    FUN_14239bdf0();
    return;
}
}   // namespace f4m_1424782c0

// @f4 0x1424782d0
namespace f4m_1424782d0 {
// Object whose only known field is the 64-bit counter at 0x88.
struct Unk1424782d0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    unsigned __int64 unk88;
};

static_assert(offsetof(Unk1424782d0, unk88) == 0x88, "counter must sit at 0x88");

// Increments the counter at 0x88.
void FUN_1424782d0(Unk1424782d0* object)
{
    ++object->unk88;
}
}   // namespace f4m_1424782d0

// @f4 0x1424782e0
namespace f4m_1424782e0 {
namespace Scaleform {
namespace Render {

class TextMeshProvider {
public:
    uint64_t Slot00;
    uint64_t Slot08;
    uint64_t Slot10;
    uint64_t Slot18;
    uint64_t Slot20;
    uint64_t Slot28;
    uint64_t Slot30;
    uint64_t Slot38;
    uint64_t Slot40;
    uint64_t Slot48;
    uint64_t Slot50;
    uint64_t Slot58;
    uint64_t Slot60;
    uint64_t Slot68;
    uint64_t Slot70;
    uint64_t Slot78;
    uint64_t Slot80;
    uint64_t PinCount;
};

struct TreeCacheText {
    TextMeshProvider* GetMeshProvider();
};

struct BundleEntry {
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    uint16_t ChainHeight;
    uint16_t IndexHint;
    uint32_t Reserved0;
    void* Key0;
    void* Key1;
    void* pBundle;
    void* Reserved30;
    TreeCacheText* pSourceNode;
};

struct Primitive {
    void* Slot00;
    void* Slot08;
    void* Slot10;
    void* Slot18;
    void* Slot20;
    void* Slot28;
    void* Slot30;
    void* Slot38;
    void* Slot40;
    void* Slot48;
    void* Slot50;
    void* Slot58;
};

struct TextLayerPrimitive : Primitive {
    int Type;
    int Reserved64;
    BundleEntry** Data;
    uint64_t Size;
    uint64_t Capacity;

    void PinEntryBatches();
};

// src: PC_PDB_2019 0x1424782e0
void TextLayerPrimitive::PinEntryBatches()
{
    for (uint64_t i = 0; i < Size; ++i) {
        BundleEntry* entry = Data[i];
        TreeCacheText* node = entry->pSourceNode;
        TextMeshProvider* provider = node->GetMeshProvider();
        ++provider->PinCount;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1424782e0

// @f4 0x142478330
namespace f4m_142478330 {
extern uint64_t FUN_142478380(uint64_t, uint64_t);
extern void FUN_142479350(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_142478330(int64_t argument1,int64_t argument2,int64_t argument3,uint8_t argument4)
{
  uint64_t value1;

  if (*(int *)(argument3 + 0x2c) != 0) {
    return 0;
  }
  if (argument2 != *(int64_t *)(argument3 + 0x48)) {
    FUN_142479350((uint64_t)(argument1 + -0x38), (uint64_t)(argument2), (uint64_t)(argument3 + 0x48), (uint64_t)(argument3));
  }
  value1 = FUN_142478380((uint64_t)(argument3 + 0x48), (uint64_t)(argument4));
  return value1;
}
}   // namespace f4m_142478330

// @f4 0x142478380
namespace f4m_142478380 {
namespace Scaleform { namespace Render {

class HAL;
class MeshCache;
class TreeCacheText;
class TextPrepareBuffer;
class RenderQueueItem {
public:
    enum QIPrepareResult { QIP_Done, QIP_NeedCache };
};
class RQPrepareBuffer {
    RenderQueueItem* pItem;
public:
    void SetItem(RenderQueueItem* item) { pItem = item; }
};
class PrimitivePrepareBuffer : public RQPrepareBuffer {};
class PrimitiveEmitBuffer;
class TextEmitBuffer {
public:
    PrimitiveEmitBuffer* GetPrimitiveBuffer()
    {
        return reinterpret_cast<PrimitiveEmitBuffer*>(reinterpret_cast<char*>(this) + 0x20);
    }
};
class Primitive {
    friend class TextPrepareBuffer;
protected:
    RenderQueueItem::QIPrepareResult prepare(void* data, PrimitivePrepareBuffer* prepareBuffer,
                                             PrimitiveEmitBuffer* emitBuffer, HAL* hal,
                                             MeshCache* cache, bool waitForCache);
};
class TextLayerPrimitive : public Primitive {};

template<class T, size_t InlineCapacity> class ArrayReserveLH_Mov {
    size_t Size;
    union {
        T Inline[InlineCapacity];
        T* Dynamic;
    } Data;
public:
    size_t GetSize() const { return Size; }
    const T& operator[](size_t index) const
    {
        return (Size > InlineCapacity ? Data.Dynamic : Data.Inline)[index];
    }
};

class TextPrimitiveBundle {
    friend class TextPrepareBuffer;
    void clearBatchLayers();
    void FUN_142479440(); // Unpin all layer batches.

    const ArrayReserveLH_Mov<TextLayerPrimitive*, 2>& GetLayers() const
    {
        return *reinterpret_cast<const ArrayReserveLH_Mov<TextLayerPrimitive*, 2>*>(
            reinterpret_cast<const char*>(this) + 0x40);
    }
};

class TextPrepareBuffer : public RQPrepareBuffer {
    TextEmitBuffer* pEmitBuffer;
    HAL* pHal;
    MeshCache* pCache;
    TextPrimitiveBundle* pBundle;
    size_t ProcessingLayer;
    bool LayersPinned;
    bool LayersFinished;
    TreeCacheText* pRemainingTextFields;
    PrimitivePrepareBuffer PPBuffer;

    void addTextFieldLayers(bool start);
public:
    RenderQueueItem::QIPrepareResult ProcessPrimitive(bool waitForCache);
};

// src: reasoned from the registered method and text queue call sites
RenderQueueItem::QIPrepareResult TextPrepareBuffer::ProcessPrimitive(bool waitForCache)
{
    if (LayersFinished) {
        PPBuffer.SetItem(nullptr);
        pBundle->clearBatchLayers();
        addTextFieldLayers(false);
        LayersFinished = false;
        ProcessingLayer = 0;
    }
    for (; ProcessingLayer < pBundle->GetLayers().GetSize(); ++ProcessingLayer) {
        TextLayerPrimitive* layer = pBundle->GetLayers()[ProcessingLayer];
        if (layer->prepare(layer, &PPBuffer, pEmitBuffer->GetPrimitiveBuffer(), pHal, pCache,
                           waitForCache) == RenderQueueItem::QIP_NeedCache)
            return RenderQueueItem::QIP_NeedCache;
    }
    if (LayersPinned) {
        pBundle->FUN_142479440();
        LayersPinned = false;
    }
    if (pRemainingTextFields) {
        LayersFinished = true;
        return RenderQueueItem::QIP_NeedCache;
    }
    return RenderQueueItem::QIP_Done;
}

}}
}   // namespace f4m_142478380

// @f4 0x142478490
namespace f4m_142478490 {
void FUN_14239c320(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            FUN_14239c320(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        FUN_14239c320(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void FUN_142478490(GrowableArray* array, void** value)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *value;
    }
}
}   // namespace f4m_142478490

// @f4 0x142478510
namespace f4m_142478510 {
struct ArrayData
{
    uint64_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern Allocator* DAT_146577eb0;
extern void* FUN_142936d6e(void* destination, const void* source, uint64_t size);

void FUN_142478510(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = DAT_146577eb0;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        FUN_142936d6e(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace f4m_142478510

// @f4 0x142478590
namespace f4m_142478590 {
void* FUN_142936d6e(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

class SysAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* apMemory);
};
extern SysAllocator* DAT_146577eb0;

namespace Scaleform
{
class RefCountVImpl;
}
void FUN_14210ec90(Scaleform::RefCountVImpl* p);   // Scaleform::RefCountVImpl::Release

namespace Scaleform
{

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            FUN_14210ec90((RefCountVImpl*)pObject);
    }
    C* pObject;
};

namespace Render
{

struct TextLayerPrimitive;

template <class T, int N>
class ArrayReserveLH_Mov
{
public:
    void FUN_142478590(unsigned __int64 index);

    struct AllocData
    {
        T* pData;
        T* pHeapSave;   // second word of the inline buffer
    };

    unsigned __int64 Size;
    AllocData AD;

    T* GetDataPtr() { return (Size <= N) ? (T*)&AD : (T*)AD.pData; }
};

// src: PC_PDB_2019 0x142478590
template <class T, int N>
void ArrayReserveLH_Mov<T, N>::FUN_142478590(unsigned __int64 index)
{
    T* data;
    if (Size > N)
        data = AD.pData;
    else
        data = (T*)&AD;
    T* p = data + index;
    p->~T();
    FUN_142936d6e(p, p + 1, (Size - index - 1) * sizeof(T));
    --Size;
    if (Size == N)
    {
        AllocData* heap = (AllocData*)AD.pData;
        AD = *heap;
        DAT_146577eb0->Free(heap);
    }
}

template class ArrayReserveLH_Mov<Ptr<TextLayerPrimitive>, 2>;

}
}
}   // namespace f4m_142478590

// @f4 0x142478800
namespace f4m_142478800 {
// memmove import thunk (unnamed in the symbol map)
extern "C" void* FUN_142936d6e(void* dest, const void* src, unsigned __int64 count);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void VirtualSlot13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* DAT_146577eb0;

    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
        static void Construct(T* p, const T& src) { ::new (p) T(src); }
        static bool IsMovable() { return true; }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    struct ArrayDefaultPolicy
    {
        enum { Granularity = 4 };

        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
        bool NeverShrinking() const { return false; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;

        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;
            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = SizePolicy::Granularity;
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Allocator::IsMovable())
                    {
                        Data = static_cast<T*>(Allocator::Realloc(Data, sizeof(T) * newCapacity));
                    }
                    else
                    {
                        T* newData = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                        UPInt i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Allocator::Construct(&newData[i], Data[i]);
                            Allocator::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Allocator::Destruct(&Data[i]);
                        Allocator::Free(Data);
                        Data = newData;
                    }
                }
                else
                    Data = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(this, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(this, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize) { this->ResizeNoConstruct(newSize); }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        void Clear() { Data.Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                FUN_142936d6e(Data.Data + index, Data.Data + index + 1, (Data.Size - 1 - index) * sizeof(ValueType));
                --Data.Size;
            }
        }

        ArrayData Data;
    };
}

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    namespace Render
    {
        class BundleEntry;

        enum TextLayerType
        {
            TextLayer_Background
        };

        class Primitive
        {
        public:
            void Remove(unsigned index, unsigned count);

            void* unk00[12];
        };

        struct TextLayerPrimitive : public Primitive
        {
            bool RemoveEntry(BundleEntry* e);

            TextLayerType Type;
            ArrayLH<BundleEntry*> Entries;
        };

        // src: PC_PDB_2019 0x142478800
        bool TextLayerPrimitive::RemoveEntry(BundleEntry* e)
        {
            for (UPInt i = 0; i < Entries.GetSize(); i++)
            {
                if (Entries[i] == e)
                {
                    Entries.RemoveAt(i);
                    Remove((unsigned)i, 1);
                    i--;
                }
            }
            return false;
        }
    }
}
}   // namespace f4m_142478800

// @f4 0x142478900
namespace f4m_142478900 {
struct Source_142478900
{
    virtual void unk00(); virtual void unk01(); virtual void unk02(); virtual void unk03(); virtual void unk04();
    virtual void unk05(); virtual void unk06(); virtual void unk07(); virtual void unk08(); virtual void unk09();
    virtual void unk0A(); virtual void unk0B(); virtual void unk0C(); virtual void unk0D(); virtual void unk0E();
    virtual void unk0F(); virtual void unk10(); virtual void unk11(); virtual void unk12(); virtual void unk13();
    virtual void unk14(); virtual void unk15(); virtual void unk16(); virtual void unk17(); virtual void unk18();
    virtual void unk19(); virtual void unk1A(); virtual void unk1B(); virtual void unk1C(); virtual void unk1D();
    virtual void unk1E(); virtual void unk1F(); virtual void unk20(); virtual void unk21(); virtual void unk22();
    virtual void unk23(); virtual void unk24(); virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void unk28(); virtual void unk29(); virtual void unk2A(); virtual void unk2B(); virtual void unk2C();
    virtual void unk2D(); virtual void unk2E(); virtual void unk2F(); virtual void unk30(); virtual void unk31();
    virtual void unk32(); virtual void unk33(); virtual void unk34(); virtual void unk35(); virtual void unk36();
    virtual void unk37(); virtual void unk38(); virtual void unk39(); virtual void unk3A(); virtual void unk3B();
    virtual void unk3C(); virtual void unk3D();
    virtual void* GetData(); // slot 62
};

struct Request_142478900
{
    void FUN_142478900(void* a, void* c, void* d, void* b, Source_142478900* source);
    void FUN_142478df0(bool start); // starts the request

    void*             a;      // 0x00
    void*             b;      // 0x08
    Source_142478900* source; // 0x10
    void*             data;   // 0x18
    void*             c;      // 0x20
    uint64_t          unk28;  // 0x28
    uint16_t          unk30;  // 0x30
    uint8_t           unk32[6];
    void*             d;      // 0x38
    uint64_t          unk40;  // 0x40
};

// Sets up the request from the arguments and the source's data, then starts it.
void Request_142478900::FUN_142478900(void* a, void* c, void* d, void* b, Source_142478900* source)
{
    this->a = a;
    this->b = b;
    this->source = source;
    data = source->GetData();
    this->c = c;
    unk28 = 0;
    unk30 = 0;
    this->d = d;
    unk40 = 0;
    FUN_142478df0(true);
}
}   // namespace f4m_142478900

// @f4 0x142478980
namespace f4m_142478980 {
// Scaleform::Render::TreeCacheText::GetMeshProvider  // src: PDB 1.10.155
extern "C" struct TextMeshProvider* FUN_142457830(void* pSourceNode);

// Scaleform::Render::TextMeshProvider  // src: PDB 1.10.155
struct TextMeshProvider {
    char pad_00[0x88];
    unsigned __int64 PinCount;  // 0x88  // src: PDB 1.10.155
};

// Scaleform::Render::BundleEntry  // src: PDB 1.10.155
struct BundleEntry {
    char pad_00[0x38];
    void* pSourceNode;  // 0x38  // src: PDB 1.10.155
};

// Scaleform::ArrayData  // src: PDB 1.10.155
struct ArrayData {
    BundleEntry** Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
};

// Scaleform::ArrayLH  // src: PDB 1.10.155
struct ArrayLH {
    ArrayData Data;
};

// Scaleform::Render::TextLayerPrimitive  // src: PDB 1.10.155
struct TextLayerPrimitive {
    char pad_00[0x68];
    ArrayLH Entries;  // 0x68  // src: PDB 1.10.155
};

// Scaleform::Render::TextLayerPrimitive::UnpinEntryBatches  // src: PDB 1.10.155
void FUN_142478980(TextLayerPrimitive* thisPtr)
{
    unsigned __int64 i = 0;
    while (i < thisPtr->Entries.Data.Size)
    {
        TextMeshProvider* meshProvider = FUN_142457830(thisPtr->Entries.Data.Data[i++]->pSourceNode);
        --meshProvider->PinCount;
    }
}
}   // namespace f4m_142478980

// @f4 0x1424789d0
namespace f4m_1424789d0 {
struct Target_1424789d0 {
    uint8_t unk00[0x28];
    void* field28;
};

struct Manager_1424789d0 {
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* create(void* arg, uint32_t size, uint32_t* type);
};

extern Manager_1424789d0* DAT_146577eb0;

void* FUN_142477b10(void* object);
void FUN_14239b420(Target_1424789d0* target, void* value, uint32_t flags);
void FUN_14210ecb0(void* object);

bool FUN_1424789d0(void* unused, void* arg, Target_1424789d0* target, void* param)
{
    if (target->field28 == 0)
    {
        uint32_t type = 0x43;
        void* created = DAT_146577eb0->create(param, 0x60, &type);
        void* value;
        if (created)
            value = FUN_142477b10(created);
        else
            value = 0;

        FUN_14239b420(target, value, 0);

        if (value)
            FUN_14210ecb0(value);
    }

    return target->field28 != 0;
}
}   // namespace f4m_1424789d0

// @f4 0x142478a60
namespace f4m_142478a60 {
struct LinkManager;
struct LinkHandle;
struct LinkEntry;

// Per-item link state; the pair at 0x90 is cleared once the link is released.
struct LinkState
{
    uint8_t headerData[0x90];
    void* linkedObject;  // 0x90
    void* linkedData;    // 0x98
};

// Data block the item points at.
struct LinkData
{
    uint8_t headerData[0x70];
    LinkHandle* handle;  // 0x70
};

struct LinkItem
{
    uint8_t headerData[0x38];
    LinkData* data;  // 0x38
};

bool FUN_14239c740(LinkManager* manager, LinkEntry** entry, LinkItem* item);
LinkState* FUN_142457830(LinkData* data);
void FUN_142479220(LinkManager* manager, LinkHandle** handle);

// Releases the item's link if the manager knows the item and the link is still held.
void FUN_142478a60(LinkManager* manager, LinkItem* item)
{
    LinkEntry* entry;
    if (FUN_14239c740(manager, &entry, item))
    {
        LinkData* data = item->data;
        LinkState* state = FUN_142457830(data);
        if (state && state->linkedObject)
        {
            FUN_142479220(manager, &data->handle);
            state->linkedObject = 0;
            state->linkedData = 0;
        }
    }
}
}   // namespace f4m_142478a60

// @f4 0x142478df0
namespace f4m_142478df0 {
namespace Scaleform {
namespace Render {

class TextMeshProvider
{
public:
    void AddToInUseList();

    char pad[0x90];
    void* bundle;   // 0x90
    void* source;   // 0x98
};

class TreeCacheText;
class TextPrimitiveBundle;

class TreeCacheText
{
public:
    TextMeshProvider* GetMeshProvider();
    TextMeshProvider* CreateMeshProvider();

    char pad[0x70];
    char sourceData[0x48];  // 0x70
    TreeCacheText* pNext;   // 0xb8
};

class TextPrimitiveBundle
{
    friend class TextBundleOwner_142478df0;

private:
    void pinLayerBatches();
    bool addAndPinBatchLayers(TreeCacheText* pCache, TextMeshProvider* pProvider);
};

class TextBundleOwner_142478df0
{
public:
    void FUN_142478df0(bool keep);

    char pad[0x20];
    TextPrimitiveBundle* pBundle;   // 0x20
    char pad2[8];
    bool pinned;                    // 0x30
    TreeCacheText* pCache;          // 0x38
};

void TextBundleOwner_142478df0::FUN_142478df0(bool keep)
{
    TreeCacheText* pStart = pCache;
    while (pCache)
    {
        TreeCacheText* pNext = pCache->pNext;
        if (!pinned)
        {
            pBundle->pinLayerBatches();
            pinned = true;
        }
        TextMeshProvider* pProvider = pCache->GetMeshProvider();
        if (!pProvider)
        {
            pProvider = pCache->CreateMeshProvider();
            if (!pProvider)
                break;
        }
        pProvider->AddToInUseList();
        if (pBundle->addAndPinBatchLayers(pCache, pProvider))
        {
            void* pSource = pCache->sourceData;
            pProvider->bundle = pBundle;
            pProvider->source = pSource;
        }
        pCache->pNext = 0;
        pCache = pNext;
    }
    if (!keep && pStart == pCache)
        pCache = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142478df0

// @f4 0x142478ee0
namespace f4m_142478ee0 {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

int64_t FUN_142478ee0(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, int64_t argument5)
{
  int64_t value1;

  value1 = ((Callback4R)(*(uint64_t *)(*DAT_146577eb0 + 0x70)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1), (uint64_t)(argument5 * 8), (uint64_t)(0));
  if (value1 != 0) {
    if (argument2 != 0) {
      memcpy((void *)(value1), (const void *)(argument3), (size_t)(argument2 * 8));
    }
    if (argument2 < argument4) {
      memcpy((void *)(value1 + (argument2 + 1) * 8), (const void *)(argument3 + argument2 * 8), (size_t)((argument4 - argument2) * 8));
    }
  }
  return value1;
}
}   // namespace f4m_142478ee0

// @f4 0x142478f80
namespace f4m_142478f80 {
// src: PC_PDB_2019 0x142478f80
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* apMem); // slot 12 (+0x60)
};
extern MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

class RefCountVImpl
{
public:
    void FUN_14210ec90(); // Scaleform::RefCountVImpl::Release
};

template <class C> class Ptr
{
public:
    ~Ptr() { if (pObject) pObject->FUN_14210ec90(); }
    void Clear() { if (pObject) pObject->FUN_14210ec90(); pObject = 0; }
    C* pObject;
};

template <class T, int N> class ArrayStaticBuff_142478f80
{
public:
    static void DestructArray(T* apItems, UPInt auiCount)
    {
        for (UPInt i = 0; i < auiCount; ++i, ++apItems)
            apItems->~T();
    }
    T* GetData() { return Size > N ? pData : (T*)Static; }
    void Clear()
    {
        DestructArray(GetData(), Size);
        if (Size > N)
            DAT_146577eb0->Free(pData);
        Size = 0;
    }
    UPInt Size;
    union
    {
        T* pData;
        UPInt Static[N * sizeof(T) / sizeof(UPInt)];
    };
};

namespace Render {

class TextMeshProvider
{
public:
    char pad00[0x90];
    void* pBundle;  // +0x90
    void* pEntry;   // +0x98
};

class TreeCacheNode {};
class TreeCacheText : public TreeCacheNode
{
public:
    TextMeshProvider* GetMeshProvider();
};

struct BundleEntry
{
    char pad00[0x38];
    TreeCacheNode* pSourceNode; // +0x38
};

class TextMeshLayer_142478f80 : public RefCountVImpl {};

class TextPrimitiveBundle
{
    void clearBatchLayers();
    char pad00[0x10];
    BundleEntry** pEntries;        // +0x10
    UPInt uiEntryCount;            // +0x18
    char pad20[0x20];
    ArrayStaticBuff_142478f80<Ptr<TextMeshLayer_142478f80>, 2> Layers; // +0x40
    Ptr<TextMeshLayer_142478f80> pMask;                                // +0x58
};

void TextPrimitiveBundle::clearBatchLayers()
{
    for (UPInt i = 0; i < uiEntryCount; ++i)
    {
        TreeCacheText* pTextNode = (TreeCacheText*)pEntries[i]->pSourceNode;
        TextMeshProvider* pProvider = pTextNode->GetMeshProvider();
        if (pProvider)
        {
            pProvider->pBundle = 0;
            pProvider->pEntry = 0;
        }
    }
    Layers.Clear();
    pMask.Clear();
}

} }
}   // namespace f4m_142478f80
