// src/f4staging/f4blk_142850000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142859010
namespace f4m_142859010 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ImageSpaceEffectParam, vtable slot 0 is its scalar deleting destructor)
class ImageSpaceEffectParam
{
public:
	virtual ~ImageSpaceEffectParam() {}

	void* FUN_142859010(unsigned int flags);
};

void* ImageSpaceEffectParam::FUN_142859010(unsigned int flags)
{
	this->ImageSpaceEffectParam::~ImageSpaceEffectParam();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142859010

// @f4 0x142859070
namespace f4m_142859070 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_142859070(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_142859070

// @f4 0x1428590d0
namespace f4m_1428590d0 {
extern const void* const DAT_142c6b140[];
extern void FUN_142859320(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultAlignedEntryOfSize170(uint8_t* fields) {
    const void* callback[] = {DAT_142c6b140, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x8);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x170);
    if (index != UINT32_MAX) {
        FUN_142859320(fields, index, 1);
    }
    return index;
}
}   // namespace f4m_1428590d0

// @f4 0x142859130
namespace f4m_142859130 {
struct BSDeferredDecal_BSDFDecal;  // BSDeferredDecal::BSDFDecal
class ScrapHeap;

// BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>
struct BSDeferredDecal_BSDFDecalPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDeferredDecal_BSDFDecalPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSDeferredDecal_BSDFDecal*));
}
}   // namespace f4m_142859130

// @f4 0x142859170
namespace f4m_142859170 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize170(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x170);
}
}   // namespace f4m_142859170

// @f4 0x142859200
namespace f4m_142859200 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142859200(bool enable);
};

void NiCamera::FUN_142859200(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142859200

// @f4 0x142859230
namespace f4m_142859230 {
struct NiBound;  // NiBound

// BSTArray<NiBound*, BSTArrayHeapAllocator>
struct NiBoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiBoundPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142859230

// @f4 0x142859260
namespace f4m_142859260 {
struct BigElement;
void FUN_141ccd6b0(BigElement* element, bool first, bool second);
void FUN_14064ad60(void* member);
void FUN_14064ac70(void* member);

struct BigElementArray : BSTArrayHeapAllocator, BSTArrayBase {
};

void FUN_141b11720(BigElementArray* array);

// Destroys one 0x170-byte element: its own cleanup, then its members from last to first.
inline void DestroyElement(char* element) {
    FUN_141ccd6b0(reinterpret_cast<BigElement*>(element), true, true);
    FUN_14064ad60(element + 0x118);
    FUN_14064ad60(element + 0xD8);
    FUN_14064ad60(element + 0x98);
    FUN_14064ac70(element + 0x60);
}

// Destroys every element; frees the block too when release is set.
void FUN_142859260(BigElementArray* array, bool release) {
    char* element = static_cast<char*>(array->data);
    if (element) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i) {
            DestroyElement(element);
            element += 0x170;
        }
        if (release) {
            FUN_141b11720(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_142859260

// @f4 0x142859320
namespace f4m_142859320 {
struct Sub_142859320 {
    uint64_t f00;
    uint64_t* f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    uint32_t unk34;

    Sub_142859320() : f00(0), f08(&f00), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};

struct Elem_142859320 {
    uint64_t unk00[12];
    Sub_142859320 s0;
    Sub_142859320 s1;
    uint64_t fd0;
    Sub_142859320 s2;
    uint64_t f110;
    Sub_142859320 s3;
    uint64_t f150;
    uint64_t f158;
    uint64_t f160;
    uint16_t f168;
    uint8_t f16a;
    uint8_t unk16b[5];

    Elem_142859320() : fd0(0), f110(0), f150(0), f158(0), f160(0), f168(0), f16a(0) {}
};

struct Arr_142859320 {
    Elem_142859320* data;
};

void FUN_142859320(Arr_142859320* arr, uint32_t start, uint32_t count) {
    Elem_142859320* p = arr->data + start;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            new (p) Elem_142859320();
        }
    }
}
}   // namespace f4m_142859320

// @f4 0x142859430
namespace f4m_142859430 {
// Does nothing (an empty override or callback).
void FUN_142859430()
{
}
}   // namespace f4m_142859430

// @f4 0x142859440
namespace f4m_142859440 {
// Does nothing (an empty override or callback).
void FUN_142859440()
{
}
}   // namespace f4m_142859440

// @f4 0x142859450
namespace f4m_142859450 {
template<unsigned Alignment>
struct BSTAlignedHeapArrayAllocator {
    struct Allocator {
        void* data;
        unsigned capacity;
    };
};

struct CullingQueueState {
    void* firstBlock;
    void** nextBlockLink;
    void* lastBlock;
    void* writeCursor;
    void* writeEnd;
    void* readCursor;
    unsigned count;
};

struct SmallRecordQueue : CullingQueueState {
    void FUN_14064ac70() throw();
    ~SmallRecordQueue() { FUN_14064ac70(); }
};

struct LargeRecordQueue : CullingQueueState {
    void FUN_14064ad60() throw();
    ~LargeRecordQueue() { FUN_14064ad60(); }
};

struct CullingBatch {
    LargeRecordQueue queue;
    void* current;
};

class BSCullingGroup {
    unsigned char cullingData[0x60];
    SmallRecordQueue smallRecords;
    CullingBatch firstPrimary;
    CullingBatch secondPrimary;
    CullingBatch secondary;
    void* firstPending;
    void* lastPending;
    unsigned short state;
    bool active;
    void FUN_141ccd6b0(bool clearPrimary, bool clearSecondary) throw();
public:
    ~BSCullingGroup() { FUN_141ccd6b0(true, true); }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x142859450
void BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSCullingGroup* next = static_cast<BSCullingGroup*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BSCullingGroup();
}
}   // namespace f4m_142859450

// @f4 0x142859510
namespace f4m_142859510 {
extern char DAT_1467362e0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142859510() const;
};

const void* BGSProcedureRangeExecState::FUN_142859510() const
{
    return &DAT_1467362e0;
}
}   // namespace f4m_142859510

// @f4 0x142859520
namespace f4m_142859520 {
class PointerScrapArray_142859520 : public BSScrapArrayAllocator
{
public:
    void FUN_142859520(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count pointers.
void PointerScrapArray_142859520::FUN_142859520(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(&base, functor, count, sizeof(void*));
}
}   // namespace f4m_142859520

// @f4 0x142859560
namespace f4m_142859560 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool FUN_142859560(ScrapArray* array, uint32_t position, void* const& entry)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = FUN_141b10e10(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, sizeof(void*));
    if (inserted)
    {
        void** slot = static_cast<void**>(array->items) + position;
        if (slot)
            *slot = entry;
    }
    return inserted;
}
}   // namespace f4m_142859560

// @f4 0x1428595e0
namespace f4m_1428595e0 {
struct Array_1428595e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

uint32_t FUN_141b10e10(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Adds count uninitialized 8-byte items to the scrap-heap array (FUN_141b10e10).
uint32_t FUN_1428595e0(Array_1428595e0* array, uint32_t count)
{
    uint32_t capacity = array->allocator.capacity;
    void* data = array->allocator.data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    return FUN_141b10e10(&array->base, functor, data, capacity, count, 8);
}
}   // namespace f4m_1428595e0

// @f4 0x142859790
namespace f4m_142859790 {
// When the global switch (DAT_1438c7b28) is on, appends the object to the global NiPointer array (taking a
// reference). Real name unknown.

class NiRefObject142859790
{
public:
    virtual ~NiRefObject142859790();

    volatile long m_uiRefCount;   // 08
};

template <class T>
struct NiPointer142859790
{
    NiPointer142859790(T* object) : m_pObject(object)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    T* m_pObject;
};

typedef NiPointer142859790<NiRefObject142859790> ObjectPtr142859790;

struct ObjectPtrArray142859790 : BSTArrayHeapAllocator, BSTArrayBase
{
    void push_back(NiRefObject142859790* object)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(ObjectPtr142859790));
        if (index != 0xffffffff)
            ::new ((void*)&((ObjectPtr142859790*)data)[index]) ObjectPtr142859790(object);
    }
};

extern bool DAT_1438c7b28;                       // switch
extern ObjectPtrArray142859790 DAT_146722bf0;    // registered objects

void FUN_142859790(NiRefObject142859790* object)
{
    if (DAT_1438c7b28)
        DAT_146722bf0.push_back(object);
}
}   // namespace f4m_142859790

// @f4 0x1428598a0
namespace f4m_1428598a0 {
// src: PC_PDB_2019 0x1428598a0

struct NiPoint3 {
	float x;
	float y;
	float z;

	NiPoint3& operator=(const NiPoint3& o)
	{
		x = o.x;
		y = o.y;
		z = o.z;
		return *this;
	}
};

struct NiPoint3A : NiPoint3 {
	float pad;
};

struct NiPoint4 {
	float x;
	float y;
	float z;
	float w;

	NiPoint4& operator=(const NiPoint4& o)
	{
		float l_x = o.x;
		float l_w = o.w;
		float l_z = o.z;
		float l_y = o.y;
		x = l_x;
		y = l_y;
		z = l_z;
		w = l_w;
		return *this;
	}
};

struct NiMatrix3 {
	NiPoint4 m_pEntry[3];

};

struct NiTransform {
	NiMatrix3 m_Rotate;
	NiPoint3 m_Translate;
	float m_fScale;

};

struct NiRefObject {
	const void* vfptr;
	unsigned int m_uiRefCount;
	unsigned int unk0c;
};

struct NiObjectNET : NiRefObject {
	const void* m_kName;
	void* m_spControllers;
	void* pExtra;
};

struct NiAVObject : NiObjectNET {
	void* m_pkParent;
	NiTransform m_kLocal;
	NiTransform m_kWorld;
};

struct ResourceEntry {
	unsigned int NameID0;
	unsigned int NameID1;
	unsigned int NameID2;
	unsigned int Ctrl;
};

struct TextureHandle {
	ResourceEntry* pEntry;
};

namespace BSDeferredDecal {

struct BSDFDecal : NiRefObject {
	TextureHandle hTextureHandles[10];
	NiAVObject* spDynamicObject;
	void* pMultibound;
	NiMatrix3 kProjection;
	NiPoint3A kOrigin;
	float fDecalWidth;
	float fDecalHeight;
	float fDecalDepth;
	float fParallaxOcclusionScale;
	float fAlpha;
	unsigned short uiStencilRef;
	unsigned char ucSubTex;
	unsigned char maxParralaxOcclusionSteps;
	bool bMultiplicative;
	bool bUseGBufferNormals;
	bool bIsFirstInstance;
	bool bIntersectFrustrum;
	bool bParallaxOcclusionShadows;
};

}

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern NiTransform DAT_145c08db0;
extern NiPoint3 FUN_1428518b0(const BSDeferredDecal::BSDFDecal* decal);

namespace DrawWorld {

struct ComputeShaderDecalsInput {
	NiTransform kObjXform;
	NiMatrix3 kProjection;
	NiPoint3 kOrigin;
	float fDecalWidth;
	float fDecalHeight;
	float fDecalDepth;
	float fAlpha;
	unsigned int uiStencilRef;
	unsigned int uiSubTex;
	NiPoint3 kWorldLightDir;

	void Set(const BSDeferredDecal::BSDFDecal* __restrict apDecalToCopy, bool aFindLightDir);
};

void ComputeShaderDecalsInput::Set(const BSDeferredDecal::BSDFDecal* __restrict apDecalToCopy, bool aFindLightDir)
{
	unsigned short stencil = apDecalToCopy->uiStencilRef;
	const NiTransform* world = stencil ? &apDecalToCopy->spDynamicObject->m_kWorld : &DAT_145c08db0;
	kObjXform = *world;
	kProjection = apDecalToCopy->kProjection;
	kOrigin = apDecalToCopy->kOrigin;
	fDecalWidth = apDecalToCopy->fDecalWidth;
	fDecalHeight = apDecalToCopy->fDecalHeight;
	fDecalDepth = apDecalToCopy->fDecalDepth;
	fAlpha = apDecalToCopy->fAlpha;
	uiStencilRef = stencil;
	uiSubTex = apDecalToCopy->ucSubTex;

	const ResourceEntry* entry = apDecalToCopy->hTextureHandles[3].pEntry;
	if (entry) {
		unsigned int state = entry->Ctrl & 0x70000000;
		if ((state == 0x30000000 || state == 0x40000000) && apDecalToCopy->bParallaxOcclusionShadows && aFindLightDir) {
			kWorldLightDir = FUN_1428518b0(apDecalToCopy);
			return;
		}
	}
	kWorldLightDir.x = DAT_145c08da0;
	kWorldLightDir.y = DAT_145c08da4;
	kWorldLightDir.z = DAT_145c08da8;
}

}
}   // namespace f4m_1428598a0

// @f4 0x142859aa0
namespace f4m_142859aa0 {
uint64_t FUN_141b10f40(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c6b140[];

uint64_t FUN_142859aa0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c6b140);
    const uint64_t callResult1 = FUN_141b10f40((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value1, static_cast<uint32_t>(arg2), 0x170);
    return callResult1;
}
}   // namespace f4m_142859aa0

// @f4 0x142859ae0
namespace f4m_142859ae0 {
// A texture: the GPU resource first, its address mode byte at +0x3c.  src: reasoned name
struct Texture {
    void* resource;
    char unknown008[0x34];
    uint8_t addressMode;
};

// The renderer's cached pipeline state (the part for one shader stage).  src: reasoned name
struct RendererState {
    char unknown000[0x1c];
    uint32_t dirtyTextures;
    uint32_t dirtyAddressModes;
    char unknown024[0x4fc];
    void* textures[16];
    uint32_t addressModes[16];
};

// src: reasoned name
struct RendererContext {
    char unknown000[0x1b70];
    RendererState state;
};

// The thread's renderer context, else the shared one.  src: reasoned name
extern __declspec(thread) RendererContext* DAT_146a8cb20;
extern RendererContext* DAT_1461ddc68;

// src: reasoned name
struct Renderer142859ae0 {
    void FUN_142859ae0(uint32_t slot, Texture* texture);
};

// Binds a texture to a slot, marking the slot dirty when the resource or address mode changes.
void Renderer142859ae0::FUN_142859ae0(uint32_t slot, Texture* texture)
{
    void* resource = texture ? texture->resource : nullptr;
    RendererContext* context = DAT_146a8cb20;
    RendererState* state = context ? &context->state : &DAT_1461ddc68->state;
    if (state->textures[slot] != resource) {
        state->textures[slot] = resource;
        uint32_t bit = 1 << slot;
        state->dirtyTextures |= bit;
        if (texture) {
            uint32_t mode = texture->addressMode;
            if (state->addressModes[slot] != mode) {
                state->addressModes[slot] = mode;
                state->dirtyAddressModes |= bit;
            }
        }
    }
}
}   // namespace f4m_142859ae0

// @f4 0x142859b60
namespace f4m_142859b60 {
struct CullingContext;
struct CullingWork {
    unsigned char frustumAndVisibility[0x3a60];
    CullingContext* context;
    unsigned count;
    unsigned workFlags;
};

template<class T, unsigned Capacity>
struct BlockQueue {
    struct Block { T items[Capacity]; Block* next; };
    struct Iterator {
        T* item;
        Block* block;
        Iterator(const Iterator& source) : item(source.item), block(source.block) {}
        Iterator(T* value, Block* owner) : item(value), block(owner) {}
        Iterator& operator++() {
            ++item;
            if (item >= block->items + Capacity) {
                block = block->next;
                if (block)
                    item = block->items;
            }
            return *this;
        }
        T& operator*() const { return *item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }
    };
    Block* first;
    Block** appendLink;
    Block* last;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned count;

    Iterator end() const {
        T* value = write;
        if (last && value >= last->items + Capacity && last->next)
            value = last->next->items;
        return Iterator(value, 0);
    }
    Iterator begin() const {
        return read == write ? end() : Iterator(first ? read : 0, first);
    }
};

struct WorkList {
    BlockQueue<CullingWork, 1> work;
    unsigned __int64 total;
};
struct CullingQueues {
    unsigned char state[0x60];
    BlockQueue<WorkList, 16> batches;
    WorkList lists[3];
    CullingContext* context;

    void FUN_142859b60(CullingContext* newContext);
};
void CullingQueues::FUN_142859b60(CullingContext* newContext) {
    context = newContext;
    for (CullingWork& item : lists[0].work)
        item.context = context;
    for (CullingWork& item : lists[1].work)
        item.context = context;
    for (WorkList& batch : batches)
        for (CullingWork& item : batch.work)
            item.context = context;
    for (CullingWork& item : lists[2].work)
        item.context = context;
}
}   // namespace f4m_142859b60
