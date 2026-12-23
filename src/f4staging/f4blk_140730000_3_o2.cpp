// src/f4staging/f4blk_140730000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1407332b0
namespace f4m_1407332b0 {
struct Uint16Table_1407332b0 {
    uint16_t* entries;                     
};

struct BufferRef_1407332b0 {
    uint8_t* data;                         
};

struct RecordRef_1407332b0 {
    uint8_t* records;                      
};

struct ModeConfig_1407332b0 {
    uint8_t unk00[0xc8];                   
    uint8_t mode;                          
};

struct RemapState_1407332b0 {
    Uint16Table_1407332b0* volatile sourceTable;
    Uint16Table_1407332b0* destTable;      
    uint32_t* outputCount;                 
    BufferRef_1407332b0* destBuffer;       
    uint16_t* nextIndex;                   
    uint32_t* recordSize;                  
    BufferRef_1407332b0* srcBuffer;        
    uint32_t* elementSize;                 
    uint32_t* extraOffset;                 
    ModeConfig_1407332b0* config;          
    RecordRef_1407332b0* recordRef;        
};

extern "C" const __declspec(align(16)) __m128 DAT_142cfd7a0;
extern "C" const __declspec(align(16)) __m128 DAT_142cfd7b0;
extern "C" const __declspec(align(16)) __m128 DAT_142cfd7c0;
extern "C" const __declspec(align(16)) __m128 DAT_142cfd7d0;

extern "C" uint16_t FUN_1403aa990(float value);
// src: PC_PDB_2019 0x1407332b0

// src: PC_PDB_2019 0x1407332b0
void FUN_1407332b0(RemapState_1407332b0* state, uint16_t index)
{
    size_t byteOffset = (size_t)index * 2;
    uint16_t mapped = *(uint16_t*)((uint8_t*)state->sourceTable->entries + byteOffset);
    if (mapped != 0xffff)
    {
        state->destTable->entries[*state->outputCount] = mapped;
        ++*state->outputCount;
        return;
    }

    memcpy_s(state->destBuffer->data + (*state->nextIndex) * (*state->recordSize),
             *state->recordSize,
             state->srcBuffer->data + (*state->elementSize) * index,
             *state->recordSize);

    uint8_t* output = state->destBuffer->data + *state->extraOffset + (*state->nextIndex) * (*state->recordSize);

    uint8_t mode = state->config->mode;

    if (mode > 3)
    {
        const __m128* first = (const __m128*)(state->recordRef->records + (size_t)index * 16);
        *(uint16_t*)output = FUN_1403aa990(_mm_cvtss_f32(*first));
        uint16_t result = FUN_1403aa990(_mm_cvtss_f32(
            _mm_load_ss((const float*)((const uint8_t*)first + 4))));
        *(uint16_t*)(output + 2) = result;
    }
    else
    {
        const uint64_t* recs = (const uint64_t*)state->recordRef->records;
        __m128 values = *(__m128*)(recs + (size_t)index * 2);
        values = _mm_mul_ps(values, DAT_142cfd7a0);
        switch (mode)
        {
        case 1:
            values = _mm_add_ps(values, DAT_142cfd7b0);
            break;
        case 2:
            values = _mm_add_ps(values, DAT_142cfd7c0);
            break;
        case 3:
            values = _mm_add_ps(values, DAT_142cfd7d0);
            break;
        }
        *(uint16_t*)output = FUN_1403aa990(_mm_cvtss_f32(values));
        values = _mm_shuffle_ps(values, values, 0x55);
        *(uint16_t*)(output + 2) = FUN_1403aa990(_mm_cvtss_f32(values));
    }

    uint16_t* sourceEntries = state->sourceTable->entries;
    uint16_t current = *state->nextIndex;
    *((uint16_t*)((uintptr_t)sourceEntries + byteOffset)) = current;
    state->destTable->entries[*state->outputCount] = current;
    ++*state->outputCount;
    ++*state->nextIndex;
}
}   // namespace f4m_1407332b0

// @f4 0x1407334a0
namespace f4m_1407334a0 {
extern const __m128 DAT_142c49380;

struct BSGeometrySegmentData
{
    uint32_t GetStartIndex(uint32_t, uint32_t) const;
    uint32_t GetNumPrimitives(uint32_t, uint32_t) const;
};

struct GeometryDecalSegment_1407334a0
{
    BSGeometrySegmentData* segmentData;
};

struct GeometryDecalLambda_1407334a0
{
    GeometryDecalSegment_1407334a0* segment;
    const uint16_t** indices;
    const __m128** vertices;
    const __m128* normals;
    void* shouldAddContext;
    void* markContext;
    uint32_t** output;
    uint32_t* outputCount;

    void operator()(uint32_t aSegment, uint32_t aSubSegment) const;
};

bool FUN_140732f40(const float*, const float*, const float*);
void FUN_1407332b0(void*, uint16_t);

inline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 mul = _mm_mul_ps(a, b);
    __m128 shuf = _mm_shuffle_ps(mul, mul, 0x99);
    mul = _mm_add_ss(mul, shuf);
    shuf = _mm_shuffle_ps(shuf, shuf, 0x55);
    mul = _mm_add_ss(mul, shuf);
    return _mm_shuffle_ps(mul, mul, 0);
}

// src: PC_PDB_2019 0x1407334a0
void GeometryDecalLambda_1407334a0::operator()(uint32_t aSegment, uint32_t aSubSegment) const
{
    uint32_t start = segment->segmentData->GetStartIndex(aSegment, aSubSegment);
    uint32_t count = segment->segmentData->GetNumPrimitives(aSegment, aSubSegment);
    if (count != 0)
    {
        uint64_t remaining = count;
        __m128 zero = _mm_setzero_ps();
        uint32_t cursor = start;

        do
        {
            uint32_t first = (*indices)[cursor++];
            uint32_t second = (*indices)[cursor++];
            uint32_t third = (*indices)[cursor++];

            __m128 ab = _mm_sub_ps((*vertices)[second], (*vertices)[first]);
            __m128 ac = _mm_sub_ps((*vertices)[third], (*vertices)[first]);

            __m128 ab1 = _mm_shuffle_ps(ab, ab, 0xc9);
            __m128 ac1 = _mm_shuffle_ps(ac, ac, 0xd2);
            __m128 ab2 = _mm_shuffle_ps(ab1, ab1, 0xc9);
            __m128 ac2 = _mm_shuffle_ps(ac1, ac1, 0xd2);

            __m128 cross = _mm_mul_ps(ac1, ab1);
            cross = _mm_sub_ps(cross, _mm_mul_ps(ac2, ab2));
            cross = _mm_and_ps(cross, DAT_142c49380);
            __m128 dot = Dot3(cross, *normals);
            __m128 mask = _mm_cmplt_ps(dot, zero);

            if ((_mm_movemask_ps(mask) & 7) == 7)
            {
                const __m128* triVerts = *(const __m128**)shouldAddContext;
                if (FUN_140732f40((const float*)&triVerts[first],
                                  (const float*)&triVerts[second],
                                  (const float*)&triVerts[third]))
                {
                    FUN_1407332b0(markContext, (uint16_t)first);
                    FUN_1407332b0(markContext, (uint16_t)second);
                    FUN_1407332b0(markContext, (uint16_t)third);

                    uint32_t packed = (uint32_t)(uint8_t)aSubSegment;
                    packed |= (uint32_t)(uint8_t)aSegment << 8;
                    packed <<= 8;

                    uint32_t* out = *output;
                    out[*outputCount] = packed;
                    ++*outputCount;
                }
            }
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace f4m_1407334a0

// @f4 0x140733650
namespace f4m_140733650 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140733650(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140733650

// @f4 0x1407336d0
namespace f4m_1407336d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407336d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407336d0

// @f4 0x140733760
namespace f4m_140733760 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140733760(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140733760

// @f4 0x1407337b0
namespace f4m_1407337b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407337b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407337b0

// @f4 0x140733830
namespace f4m_140733830 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140733830(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140733830

// @f4 0x140733850
namespace f4m_140733850 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140733850(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140733850

// @f4 0x1407338c0
namespace f4m_1407338c0 {
class NiAVObject
{
public:
    virtual ~NiAVObject();
};

class BSGeometry : public NiAVObject
{
public:
    virtual ~BSGeometry();
};

class BSTriShape : public BSGeometry
{
public:
    virtual ~BSTriShape();
};

bool FUN_140ce84e0(void* source, NiAVObject** object);

// Looks up an object and returns it as a BSTriShape when it is one.
bool FUN_1407338c0(void* source, BSTriShape** shape)
{
    NiAVObject* object = 0;
    bool result = FUN_140ce84e0(source, &object);
    *shape = dynamic_cast<BSTriShape*>(object);
    return result;
}
}   // namespace f4m_1407338c0

// @f4 0x140733920
namespace f4m_140733920 {
// Loads a scene object from a save-game buffer through the untyped loader and keeps it in the caller's smart pointer
// only when it is a BSTriShape (an object of another type leaves the pointer empty); answers the loader's result.
// Names from the PDB (src: PDB 1.10.155): BSLoadGameAVObject (the template and the untyped overload, in a comment),
// BGSLoadGameBuffer, NiPointer with m_pObject, NiRefObject with m_uiRefCount and DeleteThis; class names also from
// RTTI. The Ni types are private stand-ins until include/ has them.

class BGSLoadGameBuffer;   // src: RTTI

// src: RTTI; members and slots from PDB 1.10.155
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

class NiObject : public NiRefObject {};      // src: RTTI
class NiObjectNET : public NiObject {};      // src: RTTI
class NiAVObject : public NiObjectNET {};    // src: RTTI
class BSGeometry : public NiAVObject {};     // src: RTTI
class BSTriShape : public BSGeometry {};     // src: RTTI

// src: PDB 1.10.155 (member name)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object)
        {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// BSLoadGameAVObject, the untyped loader (src: PDB 1.10.155)
bool FUN_140ce84e0(BGSLoadGameBuffer* buffer, NiAVObject*& object, bool ignoreDecal, bool ignoreSkinnedDecal);

// src: PDB 1.10.155 (function template name)
template <class T>
bool BSLoadGameAVObject(BGSLoadGameBuffer* buffer, NiPointer<T>& object, bool ignoreDecal, bool ignoreSkinnedDecal)
{
    NiAVObject* loaded = 0;
    bool result = FUN_140ce84e0(buffer, loaded, ignoreDecal, ignoreSkinnedDecal);
    object = dynamic_cast<T*>(loaded);
    return result;
}

template bool BSLoadGameAVObject<BSTriShape>(BGSLoadGameBuffer* buffer, NiPointer<BSTriShape>& object, bool ignoreDecal,
                                             bool ignoreSkinnedDecal);
}   // namespace f4m_140733920

// @f4 0x1407339a0
namespace f4m_1407339a0 {
extern "C" void* DAT_1436d8a40;
extern "C" void* DAT_1436d89f0;
extern "C" void* FUN_142936c62(void* obj, void* typeSrc, void* typeDst, void* typeNiNode, int flags);
extern "C" bool FUN_140ce84e0(void* self, void** out);

extern "C" bool FUN_1407339a0(void* self, void** out)
{
    void* obj = nullptr;
    bool result = FUN_140ce84e0(self, &obj);
    void* casted = FUN_142936c62(obj, nullptr, &DAT_1436d89f0, &DAT_1436d8a40, 0);
    *out = casted;
    return result;
}
}   // namespace f4m_1407339a0

// @f4 0x140733a00
namespace f4m_140733a00 {
// Reference-counted engine object.  src: RTTI
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;  // 0x08
};

class NiObject : public NiRefObject
{
};

// Scene graph object.  src: RTTI
class NiAVObject : public NiObject
{
};

// Scene graph node.  src: RTTI
class NiNode : public NiAVObject
{
};

// Counted pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other)
        {
            if (other)
                other->IncRefCount();
            object = other;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* object;
};

struct ModelSource;

bool FUN_140ce84e0(ModelSource* source, NiAVObject** object);

// Loads the source's 3D and keeps it when it is a node; returns whether loading worked.
bool FUN_140733a00(ModelSource* source, NiPointer<NiNode>* node)
{
    NiAVObject* object = 0;
    bool loaded = FUN_140ce84e0(source, &object);
    *node = dynamic_cast<NiNode*>(object);
    return loaded;
}
}   // namespace f4m_140733a00

// @f4 0x140733a80
namespace f4m_140733a80 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct Holder_140733a80
{
    void* block;
};

Holder_140733a80* FUN_140733a80(Holder_140733a80* self, uint32_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    self->block = FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), size, 0x10);
    return self;
}
}   // namespace f4m_140733a80

// @f4 0x140733ae0
namespace f4m_140733ae0 {
class MemoryManager;
class ScrapHeap;
uint8_t * FUN_140733ae0(uint8_t *self,uint32_t a1);
class MemoryManager {
    friend uint8_t * FUN_140733ae0(uint8_t *self,uint32_t a1);
public:
    ScrapHeap * GetThreadScrapHeap();
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class ScrapHeap {
public:
    void * Allocate(unsigned __int64, unsigned __int64);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

uint8_t * FUN_140733ae0(uint8_t *self,uint32_t a1)
{
    uint8_t *v1;

    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v1 = ((uint8_t *)(((ScrapHeap *)((((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->GetThreadScrapHeap())))))->Allocate((uint64_t)a1 * 2, 0x10)));
    *(uint8_t **)self = v1;
    return self;
}
}   // namespace f4m_140733ae0

// @f4 0x140733b40
namespace f4m_140733b40 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t alignment);

struct Holder_140733b40
{
    void* block;
};

Holder_140733b40* FUN_140733b40(Holder_140733b40* self, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    self->block = FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count << 2, 0x10);
    return self;
}
}   // namespace f4m_140733b40

// @f4 0x140733ba0
namespace f4m_140733ba0 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t alignment);

struct Holder_140733ba0
{
    void* block;
};

Holder_140733ba0* FUN_140733ba0(Holder_140733ba0* self, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    self->block = FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count << 4, 0x10);
    return self;
}
}   // namespace f4m_140733ba0

// @f4 0x140733c00
namespace f4m_140733c00 {
uint64_t FUN_14072e470(uint8_t, uint64_t);

extern unsigned char DAT_142cfd788[];

uint64_t FUN_140733c00(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfd788);
    FUN_14072e470(3, arg1);
    return arg1;
}
}   // namespace f4m_140733c00

// @f4 0x140733c30
namespace f4m_140733c30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140733c30(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, *storage);
}
}   // namespace f4m_140733c30

// @f4 0x140733c80
namespace f4m_140733c80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140733c80(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, *storage);
}
}   // namespace f4m_140733c80

// @f4 0x140733cd0
namespace f4m_140733cd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140733cd0(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, *storage);
}
}   // namespace f4m_140733cd0

// @f4 0x140733d20
namespace f4m_140733d20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140733d20(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, *storage);
}
}   // namespace f4m_140733d20

// @f4 0x140733d70
namespace f4m_140733d70 {
uint64_t FUN_14072e4d0(uint8_t);

extern unsigned char DAT_142cfd788[];
extern unsigned char DAT_142c5afb8[];

uint64_t FUN_140733d70(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfd788);
    FUN_14072e4d0(3);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140733d70

// @f4 0x140733e10
namespace f4m_140733e10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfd788[];
extern unsigned char DAT_1438cc980[];
void* FUN_14072e4d0(unsigned char, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140733e10(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfd788;
    FUN_14072e4d0(3, apArg2);
    apArg1->m0 = DAT_142c5afb8;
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
}   // namespace f4m_140733e10

// @f4 0x140733e80
namespace f4m_140733e80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140730ab0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140733e80(void* apArg1, int apArg2)
{
    FUN_140730ab0(apArg1, apArg2);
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
}   // namespace f4m_140733e80

// @f4 0x140733ee0
namespace f4m_140733ee0 {
class MemoryManager;
class BSTempEffectGeometryDecal;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSTempEffectGeometryDecal* FUN_1407306a0(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<BSTempEffectGeometryDecal, static_cast<TEMP_EFFECT_TYPE>(3)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual BSTempEffectGeometryDecal* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
BSTempEffectGeometryDecal* ConcreteTempEffectFactory<BSTempEffectGeometryDecal, static_cast<TEMP_EFFECT_TYPE>(3)>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xd0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1407306a0(storage);
    }
    return nullptr;
}
}   // namespace f4m_140733ee0

// @f4 0x140733f40
namespace f4m_140733f40 {
struct NiRTTI;
extern const NiRTTI DAT_145a05ea8;

class BSTempEffectGeometryDecal {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectGeometryDecal::GetRTTI() const
{
    return &DAT_145a05ea8;
}
}   // namespace f4m_140733f40

// @f4 0x140733f50
namespace f4m_140733f50 {
// src: RTTI .?AVBSTempEffectGeometryDecal@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectGeometryDecal {
public:
    virtual uint32_t FUN_140733f50();  // vtable slot 47
};

// Returns the constant 3 for this class.
uint32_t BSTempEffectGeometryDecal::FUN_140733f50()
{
    return 3;
}
}   // namespace f4m_140733f50

// @f4 0x140733f60
namespace f4m_140733f60 {
// src: reasoned name

extern unsigned char DAT_1458d4f58[];

void* FUN_140733f60()
{
    return DAT_1458d4f58;
}
}   // namespace f4m_140733f60

// @f4 0x140733f70
namespace f4m_140733f70 {
struct Inner_140733f70 {
    char pad[0xb4];
    uint8_t value;
};

struct Obj_140733f70 {
    char pad[0x58];
    Inner_140733f70* inner;
    void FUN_140733f70(uint8_t v);
};

void Obj_140733f70::FUN_140733f70(uint8_t v) {
    inner->value = v;
}
}   // namespace f4m_140733f70

// @f4 0x140733f80
namespace f4m_140733f80 {
void FUN_140733f80(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xac) = value;
}
}   // namespace f4m_140733f80

// @f4 0x140733f90
namespace f4m_140733f90 {
// src: PC_PDB_2019 0x140733f90, DirectXMath (DirectXMathConvert.inl), XMConvertVectorUIntToFloat

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

extern const __m128 DAT_142cebc90;   // g_XMNegativeZero
extern const __m128 DAT_142cfd530;   // g_XMFixUnsigned

namespace DirectX
{
    XMVECTOR XMConvertVectorUIntToFloat(FXMVECTOR VUInt, unsigned int DivExponent)
    {
        // For the values that are higher than 0x7FFFFFFF, a fixup is needed
        XMVECTOR vMask = _mm_and_ps(VUInt, DAT_142cebc90);
        // Force all values positive
        XMVECTOR vResult = _mm_xor_ps(VUInt, vMask);
        // Convert to floats
        vResult = _mm_cvtepi32_ps(_mm_castps_si128(vResult));
        // Convert 0x80000000 -> 0xFFFFFFFF
        __m128i iMask = _mm_srai_epi32(_mm_castps_si128(vMask), 31);
        // For only the ones that are too big, add the fixup
        vMask = _mm_and_ps(_mm_castsi128_ps(iMask), DAT_142cfd530);
        vResult = _mm_add_ps(vResult, vMask);
        // Apply the divisor 2^-DivExponent
        unsigned int uScale = 0x3F800000U - (DivExponent << 23);
        // Splat
        iMask = _mm_set1_epi32(uScale);
        vResult = _mm_mul_ps(vResult, _mm_castsi128_ps(iMask));
        return vResult;
    }
}
}   // namespace f4m_140733f90

// @f4 0x140733fd0
namespace f4m_140733fd0 {
// src: Gamebryo NiPoint3
struct NiPoint3_140733fd0
{
    float x, y, z;
};

// Reasoned: a point loaded into a vector (x, y, z, 0).
__m128 FUN_140733fd0(const NiPoint3_140733fd0& p)
{
    __m128 xy = _mm_unpacklo_ps(_mm_load_ss(&p.x), _mm_load_ss(&p.y));
    return _mm_movelh_ps(xy, _mm_load_ss(&p.z));
}
}   // namespace f4m_140733fd0
