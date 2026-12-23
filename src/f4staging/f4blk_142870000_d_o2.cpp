// src/f4staging/f4blk_142870000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14287d040
namespace f4m_14287d040 {
struct ArraySlot24_14287d040 { char bytes[0x18]; };
void FUN_141b10fd0(void* p); void FUN_141b10d00(void* p);
struct ArraySlotArray_14287d040 { ArraySlot24_14287d040* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray_14287d040::ConstructRange(uint32_t index, uint32_t count) { ArraySlot24_14287d040* p = data + index; for (uint32_t i = 0; i < count; i++) { ArraySlot24_14287d040* e = &p[i]; if (e) { FUN_141b10fd0(e); FUN_141b10d00(e->bytes + 0x10); } } }
}   // namespace f4m_14287d040

// @f4 0x14287d0a0
namespace f4m_14287d0a0 {
class ImageSpaceEffectRainSplash {
public:
    struct SplashSize;
};

extern void FUN_141b111f0(BSTArrayHeapAllocator*);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            FUN_141b111f0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator> SplashSizes;

template <>
// src: PC_PDB_2019 0x14287d0a0
void BSTArray<SplashSizes, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    SplashSizes* next = static_cast<SplashSizes*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~SplashSizes();
}
}   // namespace f4m_14287d0a0

// @f4 0x14287d110
namespace f4m_14287d110 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_14287d110 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_14287d110(PointerArray_14287d110* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_14287d110

// @f4 0x14287d1a0
namespace f4m_14287d1a0 {
namespace ImageSpaceEffectRainSplash { struct SplashSize { float v[2]; }; }

void FUN_141b10fc0(BSTArrayBase* a);
void FUN_141b11250(BSTArrayHeapAllocator* a);
bool FUN_141b10ff0(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> SplashArray;

// src: PC_PDB_2019 0x14287d1a0
template <>
bool BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    typedef BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator> Inner;
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            Inner* it = (Inner*)data;
            uint32_t n = size;
            if (n) {
                for (size_t i = n; i; --i, ++it)
                    it->~Inner();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = FUN_141b10ff0(this, aiNewSize, sizeof(Inner));
            else
                ok = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(Inner));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_14287d1a0

// @f4 0x14287d2a0
namespace f4m_14287d2a0 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned char u50;
};


Object* FUN_14287d2a0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	return apThis;
}
}   // namespace f4m_14287d2a0

// @f4 0x14287d2e0
namespace f4m_14287d2e0 {
class BSShader;
class BSShaderProperty;
class BSGeometry;
class BSLight;

class BSRenderPass
{
public:
    BSRenderPass(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry, uint32_t technique, uint8_t numLights, BSLight** lights);

    void SetLights(uint8_t numLights, BSLight** lights);

    void* unk00;
    BSShader* shader;
    BSShaderProperty* shaderProperty;
    BSGeometry* geometry;
    void* unk20;
    struct PassLinks
    {
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void Clear() { unk00 = 0; unk08 = 0; unk10 = 0; unk18 = 0; }
    } links;
    uint32_t technique;
    uint16_t unk4C;
    uint8_t unk4E;
    uint8_t unk4F;
    uint8_t numLights;
};

// src: reasoned (initialises every field of the pass and returns it; BSRenderPass::SetLights is named in the symbol map)
BSRenderPass::BSRenderPass(BSShader* newShader, BSShaderProperty* property, BSGeometry* newGeometry, uint32_t newTechnique, uint8_t count, BSLight** lights)
{
    shader = newShader;
    unk00 = 0;
    unk20 = 0;
    shaderProperty = property;
    geometry = newGeometry;
    links.Clear();
    unk4C = 0;
    unk4E = 3;
    unk4F = 0;
    numLights = count;
    technique = newTechnique;
    if (count)
        SetLights(count, lights);
}
}   // namespace f4m_14287d2e0

// @f4 0x14287d350
namespace f4m_14287d350 {
// src: PC_PDB_2019 0x14287d350 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146732b78;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern uint8_t DAT_1461e0900[];
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);
void FUN_141d14910(uint8_t*, uint8_t*);
void FUN_141d1ef60(uint8_t*, uint8_t*);

void FUN_14287d350(uint8_t* a0)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    int32_t r4;
    t0 = *(uint64_t*)(a0 + 0x30);
    *(uint32_t*)(a0 + 0x48) = 0;
    if ((t0 != (uint64_t)0)) {
        if ((*(uint8_t*)(a0 + 0x50) <= (uint8_t)0x4)) {
            FUN_141d1ef60((uint8_t*)DAT_146732b78, (uint8_t*)t0);
        } else {
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t0, false);
        }
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t1 = *(uint64_t*)(a0);
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint8_t*)(a0 + 0x4d) = (uint8_t)0x0;
    if ((t1 != (uint64_t)0)) {
        FUN_141d14910(DAT_1461e0900, (uint8_t*)t1);
        t2 = *(uint64_t*)(a0);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t2, false);
        v1 = t2;
    } else {
        v1 = v0;
    }
    t3 = *(uint64_t*)(a0 + 0x28);
    *(uint64_t*)(a0) = (uint64_t)0;
    if ((t3 != (uint64_t)0)) {
        r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
        if ((r4 == 0)) {
            ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
        }
    }
}
}   // namespace f4m_14287d350

// @f4 0x14287d430
namespace f4m_14287d430 {
class BSLight;

struct BSRenderPass
{
    uint8_t unknown000[0x08];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x28];
    uint32_t unknown048;
    uint8_t unknown04c;
    uint8_t unknown04d;
    uint8_t unknown04e;
    uint8_t unknown04f;
};

void FUN_14287d480(BSRenderPass* object, uint8_t count, BSLight** lights);

void FUN_14287d430(BSRenderPass* object, uint64_t source, uint64_t value, uint64_t data, uint32_t flags, uint8_t count, BSLight** lights)
{
    object->unknown008 = source;
    object->unknown010 = value;
    object->unknown048 = flags;
    object->unknown018 = data;
    object->unknown04c = 0;
    FUN_14287d480(object, count, lights);
    object->unknown04d = 0;
    object->unknown04e = 3;
    object->unknown04f = 0;
}
}   // namespace f4m_14287d430

// @f4 0x14287d480
namespace f4m_14287d480 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton
extern void* DAT_146732b78;         // small block pool for short light lists

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141d1ef60(void* pool, void* block);

class BSLight;

class BSRenderPass
{
public:
    static BSLight** FUN_14287d7b0(unsigned int count);  // allocates a light list

    void SetLights(unsigned char numLights, BSLight** lights);

    char m_pad[0x30];
    BSLight** m_SceneLights;    // +0x30
    char m_pad2[0x18];
    unsigned char m_NumLights;  // +0x50
};

// src: reasoned name (Skyrim/Fallout 4 BSRenderPass keeps its scene light list at this spot; the
// render pass setup function stores its light count argument here).
// Reuses the light list when it is big enough, otherwise frees it and allocates one for numLights.
void BSRenderPass::SetLights(unsigned char numLights, BSLight** lights)
{
    BSLight** sceneLights = m_SceneLights;
    if (sceneLights && numLights > m_NumLights)
    {
        if (m_NumLights <= 4)
        {
            FUN_141d1ef60(DAT_146732b78, sceneLights);
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, sceneLights, false);
        }
        m_SceneLights = 0;
    }
    if (!m_SceneLights && numLights)
        m_SceneLights = FUN_14287d7b0(numLights);
    m_NumLights = numLights;
    for (unsigned char i = 0; i < numLights; ++i)
        m_SceneLights[i] = lights[i];
}
}   // namespace f4m_14287d480

// @f4 0x14287d570
namespace f4m_14287d570 {
struct RenderResource;

struct RenderState {
    uint64_t state[38];
    RenderResource* resource;
};

struct RenderContext {
    uint64_t contextState[3];
    RenderState* state;

    RenderResource* FUN_14287d570() const;
};

RenderResource* RenderContext::FUN_14287d570() const
{
    return state->resource;
}
}   // namespace f4m_14287d570

// @f4 0x14287d590
namespace f4m_14287d590 {
struct Node
{
    uint8_t unknown000[0x38];
    Node* next;
};

void FUN_14287d590(Node* object, Node* next)
{
    if (next != nullptr)
    {
        next->next = object->next;
    }
    object->next = next;
}
}   // namespace f4m_14287d590

// @f4 0x14287d5b0
namespace f4m_14287d5b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct Counter_14287d770 {
    char pad00[0x34];
    volatile long count;  // 34
};
extern Counter_14287d770* DAT_146732b70;
void FUN_141d4da80(Counter_14287d770* counter);

// Runs FUN_141d4da80 on the object at 0x146732b70 in allocation context 0x1c.
void FUN_14287d5b0()
{
    const uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x1C;
    FUN_141d4da80(DAT_146732b70);
    DAT_146a8c9c0 = savedContext;
}
}   // namespace f4m_14287d5b0

// @f4 0x14287d600
namespace f4m_14287d600 {
extern void* DAT_146732b70;
void FUN_141d4e130(void*, void*);

void FUN_14287d600(void* apArg1)
{
    FUN_141d4e130(DAT_146732b70, apArg1);
}
}   // namespace f4m_14287d600

// @f4 0x14287d620
namespace f4m_14287d620 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438ca048;
extern void* DAT_1438ccdb0;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

class __declspec(novtable) UserPoolBase_FUN_141b1be00
{
public:
    UserPoolBase_FUN_141b1be00(void* manager, uint32_t size, uint32_t count) throw();
    virtual void Dummy() = 0;
    char pad[0x30];
    uint32_t extra;
};

namespace BSSmallBlockAllocatorUtil
{
    template <int N, class A, class L>
    class TLockingUserPool : public UserPoolBase_FUN_141b1be00
    {
    public:
        TLockingUserPool(void* manager, uint32_t count) throw()
            : UserPoolBase_FUN_141b1be00(manager, N, count) { extra = 0; }
        virtual void Dummy();
    };
    template <int N, class A, class L>
    void TLockingUserPool<N, A, L>::Dummy() {}
}

typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x58, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool58;
typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x20, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool20;
template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x58, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;
template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x20, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;

extern uint8_t DAT_146732b80;
extern Pool58 DAT_146732b90;
extern Pool20 DAT_146732bd0;
extern Pool58* DAT_146732b70;
extern Pool20* DAT_146732b78;

void FUN_14287d620()
{
    if (!DAT_146732b80)
    {
        uint32_t count = DAT_1438ca048;
        DAT_146732b80 = 1;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        new (&DAT_146732b90) Pool58(DAT_1438ccdb0, count);
        DAT_146732b70 = &DAT_146732b90;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        new (&DAT_146732bd0) Pool20(DAT_1438ccdb0, 0x1000);
        DAT_146732b78 = &DAT_146732bd0;
    }
}
}   // namespace f4m_14287d620

// @f4 0x14287d710
namespace f4m_14287d710 {
struct Object_14287d710
{
    virtual ~Object_14287d710();
};

extern Object_14287d710* DAT_146732b70;
extern Object_14287d710* DAT_146732b78;
extern bool              DAT_146732b80; // set while the two objects exist

// Destroys the two objects in place, when they exist.
void FUN_14287d710()
{
    if (DAT_146732b80)
    {
        DAT_146732b70->~Object_14287d710();
        DAT_146732b70 = NULL;
        DAT_146732b78->~Object_14287d710();
        DAT_146732b78 = NULL;
        DAT_146732b80 = false;
    }
}
}   // namespace f4m_14287d710

// @f4 0x14287d770
namespace f4m_14287d770 {
struct RefCounted_14287d770
{
    char pad00[0x34];
    long refCount;   
};

extern RefCounted_14287d770* DAT_146732b70;
extern RefCounted_14287d770* DAT_146732b78;

void FUN_14287d770(bool enable)
{
    if (enable)
    {
        _InterlockedIncrement(&DAT_146732b70->refCount);
        _InterlockedIncrement(&DAT_146732b78->refCount);
    }
    else
    {
        _InterlockedDecrement(&DAT_146732b78->refCount);
        _InterlockedDecrement(&DAT_146732b70->refCount);
    }
}
}   // namespace f4m_14287d770

// @f4 0x14287d7b0
namespace f4m_14287d7b0 {
void* FUN_141b0efd0(void* pool, size_t size, size_t alignment, int flags);
void FUN_141b0f450(void* pool, void* flag);
void* FUN_141d1e5c0(void* heap);

extern void* DAT_146732b78;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct PoolSlot {
    void* value;

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, 0);
    }
};

// Returns a shared small-array block for counts up to four, otherwise allocates count pointer slots from the pool.
void* FUN_14287d7b0(unsigned int count)
{
    if (count <= 4) {
        return FUN_141d1e5c0(DAT_146732b78);
    }
    return new PoolSlot[count];
}
}   // namespace f4m_14287d7b0

// @f4 0x14287d830
namespace f4m_14287d830 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_146732b78;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d1ef60(void*, void*);

void FUN_14287d830(void* object, uint32_t value)
{
    if (value <= 4) {
        FUN_141d1ef60(DAT_146732b78, object);
        return;
    }
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, object, 0);
}
}   // namespace f4m_14287d830

// @f4 0x14287daf0
namespace f4m_14287daf0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(HeapManager*, unsigned*) throw();
void* FUN_141b0efd0(HeapManager*, size_t, unsigned, bool) throw();
void FUN_141b10fd0(BSTArrayHeapAllocator*) throw();
void FUN_141b10d00(BSTArrayBase*) throw();
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern __declspec(thread) unsigned DAT_146a8d564;
extern unsigned DAT_146541f88;

// Geometry and render-pass allocations share a thread-local heap category.
struct RenderHeapScope {
    unsigned previous;
    RenderHeapScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 30; }
    ~RenderHeapScope() { DAT_146a8c9c0 = previous; }
};

struct BSRenderPass;
struct PassEntry {
    BSRenderPass* head;
    BSRenderPass* tail;
    PassEntry() : head(0), tail(0) {}
};

struct PassIterator {
    PassEntry* position;
    PassIterator(PassEntry* value) : position(value) {}
    PassEntry& operator*() const { return *position; }
    PassIterator& operator++() {
        ++position;
        return *this;
    }
    bool operator!=(const PassIterator& rhs) const { return position != rhs.position; }
};

struct PassArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    PassArray() {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&count);
    }
    bool empty() const { return count.size == 0; }
    PassIterator begin() const { return empty() ? 0 : static_cast<PassEntry*>(storage.data); }
    PassIterator end() const { return empty() ? 0 : static_cast<PassEntry*>(storage.data) + count.size; }
};

struct PassIndexEntry;
extern PassIndexEntry DAT_143845978;
struct PassIndex {
    void* allocator;
    PassIndexEntry* entries;
    unsigned capacity;
    unsigned mask;
    unsigned freeCount;
    unsigned freeIndex;
    PassIndex() : entries(&DAT_143845978), capacity(2), mask(1), freeCount(0), freeIndex(0) {}
};

class BSBatchRenderer;
struct GeometryGroup {
    BSBatchRenderer* renderer;
    PassEntry passList;
    float depth;
    unsigned passCount;
    unsigned char flags;
    unsigned char group;
    GeometryGroup(unsigned char index = 255) throw() : passList(), flags(0), group(index) {
        renderer = 0;
        depth = 0.0f;
        passCount = 0;
    }

    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
};

// The allocation stores its element count immediately before the first group.
struct AlphaGeometryPool {
    unsigned count;
    GeometryGroup groups[512];
    AlphaGeometryPool() : count(512) {}
    static void* operator new(size_t size) throw() { return GeometryGroup::operator new(size); }
};

struct PassIndexRange {
    unsigned first, last;
};

// src: RTTI
class BSBatchRenderer {
  public:
    BSBatchRenderer(unsigned mode);
    virtual ~BSBatchRenderer();
    PassArray passes[13];
    PassIndex indices[13];
    PassIndexRange ranges[13];
    BSRenderPass* activePass;
    bool enabled;
    GeometryGroup* groups[24];
    unsigned alphaCount;
    GeometryGroup* alphaGroups;
    PassArray pending;
    PassIndex pendingIndex;
    BSRenderPass* current;
    BSRenderPass* head;
    BSRenderPass** tail;
    unsigned passLimit;
};

BSBatchRenderer::BSBatchRenderer(unsigned mode)
    : enabled(true), pendingIndex(), current(0), head(0), tail(&head), passLimit(DAT_146541f88) {
    RenderHeapScope heap;
    activePass = 0;
    DAT_146a8d564 = 0;
    alphaGroups = 0;
    {
        RenderHeapScope clearHeap;
        for (unsigned index = 0; index < 13; ++index) {
            for (auto& entry : passes[index])
                entry.head = 0;
            ranges[index].last = 0xffff;
            ranges[index].first = 0xffff;
        }
    }
    switch (mode) {
    case 99:
        groups[0] = new GeometryGroup(0);
        groups[0]->flags |= 1;
        groups[1] = new GeometryGroup(1);
        groups[2] = new GeometryGroup(2);
        groups[3] = new GeometryGroup(3);
        groups[4] = new GeometryGroup(4);
        groups[5] = new GeometryGroup(5);
        groups[6] = new GeometryGroup(6);
        groups[7] = new GeometryGroup(7);
        groups[8] = new GeometryGroup(8);
        groups[9] = new GeometryGroup(9);
        groups[10] = new GeometryGroup(10);
        groups[11] = new GeometryGroup(11);
        groups[12] = new GeometryGroup(12);
        groups[13] = new GeometryGroup(13);
        groups[14] = new GeometryGroup(14);
        groups[14]->flags |= 1;
        groups[15] = new GeometryGroup(15);
        groups[16] = new GeometryGroup(16);
        groups[17] = new GeometryGroup(17);
        groups[18] = new GeometryGroup(18);
        groups[19] = new GeometryGroup(19);
        groups[20] = new GeometryGroup(20);
        groups[21] = new GeometryGroup(21);
        groups[22] = new GeometryGroup(22);
        groups[23] = new GeometryGroup(255);
        groups[23]->flags |= 1;
        {
            AlphaGeometryPool* pool = new AlphaGeometryPool;
            alphaGroups = pool ? pool->groups : 0;
        }
        break;
    case 100:
        groups[0] = 0;
        groups[1] = 0;
        groups[2] = 0;
        groups[3] = 0;
        groups[4] = 0;
        groups[5] = 0;
        groups[6] = 0;
        groups[7] = 0;
        groups[8] = 0;
        groups[9] = 0;
        groups[10] = 0;
        groups[11] = 0;
        groups[12] = 0;
        groups[13] = 0;
        groups[14] = 0;
        groups[15] = 0;
        groups[16] = 0;
        groups[17] = 0;
        groups[18] = 0;
        groups[19] = 0;
        groups[20] = 0;
        groups[21] = 0;
        groups[22] = 0;
        groups[23] = 0;
        break;
    case 101:
        groups[0] = 0;
        groups[1] = 0;
        groups[2] = 0;
        groups[3] = 0;
        groups[4] = 0;
        groups[5] = 0;
        groups[6] = 0;
        groups[7] = new GeometryGroup(7);
        groups[8] = new GeometryGroup(8);
        groups[9] = 0;
        groups[10] = 0;
        groups[11] = 0;
        groups[12] = new GeometryGroup(12);
        groups[13] = 0;
        groups[14] = 0;
        groups[15] = 0;
        groups[16] = 0;
        groups[17] = 0;
        groups[18] = 0;
        groups[19] = 0;
        groups[20] = 0;
        groups[21] = 0;
        groups[22] = 0;
        groups[23] = new GeometryGroup(255);
        groups[23]->flags |= 1;
        break;
    }
    alphaCount = 0;
}
}   // namespace f4m_14287daf0
