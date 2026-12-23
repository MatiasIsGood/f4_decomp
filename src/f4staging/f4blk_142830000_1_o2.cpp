// src/f4staging/f4blk_142830000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x142831120
namespace f4m_142831120 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

Object* FUN_142831120(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        FUN_141b111f0(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    FUN_141b10fc0(&apArg1->m20);
    FUN_141b11250(&apArg1->m10);
    if (apArg1->m8 != 0)
    {
        Object2* value4 = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value4->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142831120

// @f4 0x1428311c0
namespace f4m_1428311c0 {
// BSDistantObjectInstanceRenderer::InstanceBlock
struct BSDistantObjectInstanceRenderer_InstanceBlock {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
    uint64_t value3;
    uint64_t value4;
    uint64_t value5;
};

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSDistantObjectInstanceRenderer_InstanceBlock& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSDistantObjectInstanceRenderer_InstanceBlockArray::Add(const BSDistantObjectInstanceRenderer_InstanceBlock& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSDistantObjectInstanceRenderer_InstanceBlock));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSDistantObjectInstanceRenderer_InstanceBlock*>(data)[index]) BSDistantObjectInstanceRenderer_InstanceBlock(item);
    }
    return index;
}
}   // namespace f4m_1428311c0

// @f4 0x1428312f0
namespace f4m_1428312f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_1428312f0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1428312f0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 48);
}
}   // namespace f4m_1428312f0

// @f4 0x142831330
namespace f4m_142831330 {
struct BSDistantObjectInstanceRenderer_InstancedGeom;  // BSDistantObjectInstanceRenderer::InstancedGeom

// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstancedGeomArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDistantObjectInstanceRenderer_InstancedGeomArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSDistantObjectInstanceRenderer::InstancedGeom) */);
}
}   // namespace f4m_142831330

// @f4 0x142831370
namespace f4m_142831370 {
struct BSDistantObjectInstanceRenderer_InstanceBlock;  // BSDistantObjectInstanceRenderer::InstanceBlock

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSDistantObjectInstanceRenderer_InstanceBlockArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142831370

// @f4 0x1428313a0
namespace f4m_1428313a0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        NiRefObject* p = m_pObject;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    T* m_pObject;
};

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T, class A>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
    void Clear(bool abFreeMemory);
};

namespace BSDistantObjectInstanceRenderer
{
    struct InstancedGeom
    {
        void* pad00;                    // 0x00
        NiPointer<NiRefObject> spRef;   // 0x08
        BSTArray<void*, BSTArrayHeapAllocator> kList;   // 0x10
    };
}

// src: PC_PDB_2019 0x1428313a0
template <>
void BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    typedef BSDistantObjectInstanceRenderer::InstancedGeom Elem;
    if (data)
    {
        uint32_t n = size;
        if (n != 0)
        {
            Elem* e = (Elem*)data;
            uint64_t i = n;
            do
            {
                e->~Elem();
                ++e;
                --i;
            } while (i != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1428313a0

// @f4 0x1428314e0
namespace f4m_1428314e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1428314e0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1428314e0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 48);
}
}   // namespace f4m_1428314e0

// @f4 0x142831520
namespace f4m_142831520 {
struct BSDistantObjectInstanceRenderer_InstanceBlock;  // BSDistantObjectInstanceRenderer::InstanceBlock

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSDistantObjectInstanceRenderer_InstanceBlockArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(BSDistantObjectInstanceRenderer::InstanceBlock) */);
}
}   // namespace f4m_142831520

// @f4 0x142831590
namespace f4m_142831590 {
void FUN_142831590(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x0) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x0), index, index + count, base->size - index - count, 0x30);
        base->size -= count;
    }
}
}   // namespace f4m_142831590

// @f4 0x1428316e0
namespace f4m_1428316e0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

// src: RTTI for the class; reasoned names for shader state and clone fields.
class BSWaterShaderProperty {
public:
    void* virtualTable;
    uint32_t referenceCount;
    uint32_t objectFlags;
    const char* name;
    void* controller;
    void* extraData;
    uint16_t extraDataCount;
    uint16_t extraDataCapacity;
    uint32_t shadeFlags;
    uint64_t shaderFlags;
    uint64_t shaderFeatures;
    float alpha;
    uint32_t renderFlags;
    void* effectData;
    void* material;
    void* renderPasses;
    void* debugRenderPasses;
    uint32_t renderPassState;
    uint32_t shaderType;
    uint32_t waterFlags;
    uint32_t waterType;

    BSWaterShaderProperty* CreateClone(void* cloneContext);
};

extern BSWaterShaderProperty* FUN_142831a00(void* storage);
extern void FUN_1427bb730(BSWaterShaderProperty* source,
                         BSWaterShaderProperty* destination, void* cloneContext);

// src: reasoned name, allocates and copies a water shader property.
BSWaterShaderProperty* BSWaterShaderProperty::CreateClone(void* cloneContext)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = DAT_1438cc980.Allocate(0xc0, 0, false);
    BSWaterShaderProperty* clone = storage ? FUN_142831a00(storage) : 0;
    FUN_1427bb730(this, clone, cloneContext);
    clone->waterFlags = waterFlags;
    clone->waterType = waterType;
    return clone;
}
}   // namespace f4m_1428316e0

// @f4 0x142831770
namespace f4m_142831770 {
struct Object_142831770 {
    char pad00[0x70];
    uint32_t a;  // 70
    uint32_t b;  // 74
};
void FUN_1427bb730(Object_142831770* object, Object_142831770* other);

// Copies through FUN_1427bb730, then the two values at +0x70.
void FUN_142831770(Object_142831770* object, Object_142831770* other)
{
    FUN_1427bb730(object, other);
    other->a = object->a;
    other->b = object->b;
}
}   // namespace f4m_142831770

// @f4 0x1428317b0
namespace f4m_1428317b0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, uint32_t size, uint32_t align);
extern "C" void* FUN_142889dc0(void* mem);
extern "C" void FUN_1427bc560(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_1427bb860(void* self, void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1428317b0 {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[0x10];
    uint8_t unk70[0x10];
};

struct Src_1428317b0 {
    uint8_t unk00[0x398];
    void* unk398;
};

extern "C" void FUN_1428317b0(Cls_1428317b0* self, Src_1428317b0* src)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* mem = FUN_141b13f70(heap, 0x168, 8);
    void* obj;
    if (mem != nullptr) {
        obj = FUN_142889dc0(mem);
    } else {
        obj = nullptr;
    }
    FUN_1427bc560(self, 0, 0);
    self->unk58 = obj;
    FUN_1427bb860(self, src, obj);
    void* rbx = src->unk398;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    uint64_t r = reinterpret_cast<uint64_t(*)(void*, void*, uint32_t)>(vtbl[5])(rbx, &self->unk70, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += r;
}
}   // namespace f4m_1428317b0

// @f4 0x142831870
namespace f4m_142831870 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_1427bb7c0();
void FUN_1427bc560(uint64_t, uint64_t, uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0e470(uint64_t);
void FUN_141b14580(uint64_t, uint64_t);

void FUN_142831870(int64_t argument1)

{
  uint64_t *value1;
  uint64_t value2;
  
  FUN_1427bb7c0();
  value1 = *(uint64_t **)(argument1 + 0x58);
  *(uint64_t *)(argument1 + 0x58) = 0;
  FUN_1427bc560((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(0));
  if (value1 != (uint64_t *)0x0) {
    (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(0));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    value2 = FUN_141b0e470((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
    FUN_141b14580((uint64_t)(value2),(uint64_t)(value1));
  }
  return;
}
}   // namespace f4m_142831870

// @f4 0x1428318f0
namespace f4m_1428318f0 {
// src: PC_PDB_2019 0x1428318f0
class NiStream;

class BSWaterShaderProperty
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

extern bool FUN_1427bb7d0(BSWaterShaderProperty* property, NiStream& kStream);

// src: PC_PDB_2019 0x1428318f0
bool BSWaterShaderProperty::RegisterStreamables(NiStream& kStream)
{
    return FUN_1427bb7d0(this, kStream);
}
}   // namespace f4m_1428318f0

// @f4 0x142831900
namespace f4m_142831900 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x70.  src: reasoned name
struct Record {
    char unknown000[0x70];
    uint32_t value;

    void FUN_142831900(File* file);
};

void FUN_1427bb7e0(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_142831900(File* file)
{
    FUN_1427bb7e0(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_142831900

// @f4 0x142831950
namespace f4m_142831950 {
class BSWaterShaderProperty;

bool FUN_142831950(const BSWaterShaderProperty*)
{
    return false;
}
}   // namespace f4m_142831950

// @f4 0x142831960
namespace f4m_142831960 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_142831a00(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_142831960 {
    uint32_t prev;

    AutoTag_142831960(uint32_t v)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }

    ~AutoTag_142831960()
    {
        DAT_146a8c9c0 = prev;
    }
};

static inline void* GetMemMgr_142831960()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0xc0-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag_142831960()
{
    AutoTag_142831960 guard(0x3b);
    void* obj = FUN_141b0efd0(GetMemMgr_142831960(), 0xc0, 0, false);
    if (obj) {
        return FUN_142831a00(obj);
    }
    return 0;
}
}   // namespace f4m_142831960

// @f4 0x1428319f0
namespace f4m_1428319f0 {
void FUN_141b97e60();

void FUN_1428319f0(void)
{
    FUN_141b97e60();
    return;
}
}   // namespace f4m_1428319f0

// @f4 0x142831a80
namespace f4m_142831a80 {
struct Handle {
    uint64_t unk00;
};

void FUN_1427bba60(Handle* handle) throw();
void FUN_141b10fc0(uint32_t* size) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

struct WaterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Release() throw()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(&size);
        FUN_141b11250(this);
    }
};

class BSShaderProperty_FUN_1427bb9d0 {
public:
    virtual ~BSShaderProperty_FUN_1427bb9d0() throw();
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
    uint64_t unk80;
};

// src: RTTI (class name)
class BSWaterShaderProperty : public BSShaderProperty_FUN_1427bb9d0 {
public:
    virtual ~BSWaterShaderProperty() throw();
    Handle first;
    Handle second;
    uint64_t unk98;
    uint64_t unkA0;
    WaterArray array;
};

BSWaterShaderProperty::~BSWaterShaderProperty() throw()
{
    array.Release();
    FUN_1427bba60(&second);
    FUN_1427bba60(&first);
}
}   // namespace f4m_142831a80

// @f4 0x142831b00
namespace f4m_142831b00 {
class BSWaterShaderProperty;

unsigned int FUN_142831b00(const BSWaterShaderProperty*)
{
    return 10u;
}
}   // namespace f4m_142831b00

// @f4 0x142831b10
namespace f4m_142831b10 {
// BSWaterShaderProperty, virtual function slot 43 (src: RTTI owner).
// Builds the water render pass list for one geometry and render mode.

class BSLight;

struct BSRenderPass
{
    uint8_t pad00[0x4c];
    uint8_t passGroup;  // 4c

    void SetLights(uint8_t numLights, BSLight** lights);
};

struct BSShaderPropertyLightData
{
    uint32_t pad00;
    uint32_t lightCount;  // 04
    uint32_t frame;       // 08
};

struct ShaderLightOwner
{
    uint8_t pad000[0x140];
    BSShaderPropertyLightData lightData;  // 140

    BSShaderPropertyLightData* GetLightData() { return this ? &lightData : 0; }
};

struct WaterParams
{
    uint8_t pad000[0x162];
    uint8_t reflections;  // 162
};

struct BSShaderAccumulatorW
{
    uint8_t pad000[0x558];
    void* lightContext;  // 558
};

struct BSRenderPassList
{
    BSRenderPass* head;
};

struct BSWaterShaderProperty
{
    uint8_t pad00[0x2c];
    uint32_t lastKey;            // 2c
    uint8_t pad30[0x08];
    BSRenderPassList passes;     // 38
    uint8_t pad40[0x08];
    ShaderLightOwner* lightOwner;  // 48
    uint8_t pad50[0x08];
    WaterParams* params;         // 58
    uint32_t lightFrame;         // 60
    uint8_t pad64[0x0c];
    uint32_t flags;              // 70

    BSRenderPassList* FUN_142831b10(void* geometry, int renderMode, BSShaderAccumulatorW* accumulator);
};

extern uint8_t DAT_1438c8270;
extern uint8_t DAT_146723030;
extern bool DAT_146732cf8;
extern uint8_t DAT_146721bc4;
extern uint8_t DAT_146721bd1;
extern void* DAT_146721d28;
extern void* DAT_146732cf0;

BSRenderPassList* FUN_142832370(BSWaterShaderProperty* self, void* geometry, int renderMode, BSShaderAccumulatorW* accumulator);
uint64_t FUN_141bb1620(void* geometry);
void FUN_1427bc4c0(BSWaterShaderProperty* self);
BSRenderPass* FUN_1427bbb70(BSRenderPassList* list, void* shader, BSWaterShaderProperty* property, void* geometry,
    uint32_t technique, uint8_t a5, void* a6, void* a7, void* a8, void* a9);
uint32_t FUN_1428b9bf0(BSShaderPropertyLightData* data, BSWaterShaderProperty* property);
uint32_t FUN_1428b9ba0(BSShaderPropertyLightData* data);
uint32_t FUN_1428b9cf0(BSShaderPropertyLightData* data, BSLight** lights, uint32_t maxLights, void* context, uint8_t a4);

BSRenderPassList* BSWaterShaderProperty::FUN_142831b10(void* geometry, int renderMode, BSShaderAccumulatorW* accumulator)
{
    if (!DAT_1438c8270)
        return 0;
    if ((uint32_t)(renderMode - 13) <= 4)
        return 0;
    if (DAT_146723030)
        return FUN_142832370(this, geometry, renderMode, accumulator);

    uint32_t f = flags;
    bool b20 = (f & 0x20) > 0;
    bool b40 = (f & 0x40) > 0;
    bool b80 = (f & 0x80) > 0;
    bool b04 = (f & 4) > 0;
    bool b02 = (f & 2) > 0;
    bool b01 = (f & 1) > 0;
    bool b200 = (f & 0x200) > 0;
    bool b100 = (f & 0x100) > 0;
    bool either = b100 | b200;
    bool hasF00 = (FUN_141bb1620(geometry) & 0xf00) != 0;

    if (DAT_146732cf8 != b20)
    {
        FUN_1427bc4c0(this);
        b20 = DAT_146732cf8;
        if (b20)
            flags |= 0x20;
        else
            flags &= ~0x20u;
    }

    BSShaderPropertyLightData* data = lightOwner->GetLightData();
    uint32_t key = (renderMode << 8) | (data ? data->lightCount : 0);
    if (!((passes.head && lightOwner->GetLightData()->frame < lightFrame && !(lightOwner->GetLightData()->lightCount > 0) && lastKey == key)))
    {
    lastKey = key;
    FUN_1427bc4c0(this);

    uint32_t technique = 0;
    if (either)
        technique = 1;
    if (b01 || hasF00)
        technique |= 2;
    if (b40)
        technique |= 4;
    if (b80)
        technique |= 8;
    if (DAT_146721bc4)
        technique |= 0x20;
    if (b01)
        technique |= 0x40;
    if (b200)
        technique |= 0x80;
    if (b20)
        technique |= 0x1800;
    else if (b04)
        technique |= 0x10;
    if (DAT_146721bd1 && params && params->reflections)
        technique |= 0x200;
    uint32_t high = 0;
    if (b02)
    {
        technique = 0;
        if (b40)
        {
            technique = 4;
            if (DAT_146721bd1 && params && params->reflections)
                technique = 0x204;
        }
        high = 8;
        if (DAT_146721d28)
            technique |= 0x400;
    }
    FUN_1427bbb70(&passes, DAT_146732cf0, this, geometry, (high << 13) | technique, 0, 0, 0, 0, 0);

    if (DAT_146721bd1 && !b20 && params && params->reflections)
    {
        uint32_t t;
        if (b02)
            t = 0x10200;
        else
            t = b01 ? 0x242 : 0x200;
        BSRenderPass* pass = FUN_1427bbb70(&passes, DAT_146732cf0, this, geometry, t, 0, 0, 0, 0, 0);
        pass->passGroup = (b01 ? 1 : 0) + 14;
    }

    if (!b02)
    {
        uint32_t t;
        if (!b01)
        {
            t = 0x18000;
            if (either)
                t = 0x18001;
            if (b20)
                t |= 0x1000;
            t |= 0x10;
            BSRenderPass* pass = FUN_1427bbb70(&passes, DAT_146732cf0, this, geometry, t, 0, 0, 0, 0, 0);
            pass->passGroup = 13;
            pass = FUN_1427bbb70(&passes, DAT_146732cf0, this, geometry, 0x800, 0, 0, 0, 0, 0);
            pass->passGroup = 29;
            t = 0x12000;
        }
        else
            t = 0x14040;
        BSRenderPass* pass = FUN_1427bbb70(&passes, DAT_146732cf0, this, geometry, t, 0, 0, 0, 0, 0);
        pass->passGroup = (b01 ? 0 : 1) + 27;
    }

    BSShaderPropertyLightData* lights = lightOwner->GetLightData();
    if (FUN_1428b9bf0(lightOwner->GetLightData(), this) + FUN_1428b9ba0(lights) != 0 && !b20)
    {
        BSLight* lightList[7];
        uint32_t count = FUN_1428b9cf0(lightOwner->GetLightData(), lightList, 7, accumulator->lightContext, 0);
        uint32_t t = 0;
        if (either)
            t = 1;
        t |= 2;
        uint32_t n = count - 1;
        if (n > 7)
            n = 7;
        t |= n << 13;
        if (b01)
            t |= 0x40;
        BSRenderPass* pass = FUN_1427bbb70(&passes, DAT_146732cf0, this, geometry, t, 0, 0, 0, 0, 0);
        pass->SetLights((uint8_t)count, lightList);
    }
    }
    return &passes;
}
}   // namespace f4m_142831b10
