// src/f4staging/f4blk_141da0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x141daf340
namespace f4m_141daf340 {
struct Source_141daf340
{
    uint8_t unk000[0x170];
    __m128 value;                 
};

struct Dest_141daf340
{
    __m128 field00;               
    __m128 field10;               
    __m128 field20;               
};

extern const __m128 DAT_146544240;
extern const __m128 DAT_142c49380;
extern const __m128 DAT_143828650;
extern const float DAT_146544238;

void FUN_141daf340(Source_141daf340* source, Dest_141daf340* dest)
{
    __m128 value = source->value;
    __m128 broadcast = _mm_set1_ps(DAT_146544238);
    __m128 scaled = _mm_mul_ps(value, DAT_146544240);
    dest->field00 = _mm_and_ps(scaled, DAT_142c49380);
    __m128 other = DAT_143828650;
    dest->field20 = broadcast;
    dest->field10 = other;
}
}   // namespace f4m_141daf340

// @f4 0x141daf380
namespace f4m_141daf380 {
extern char DAT_145c08db0;  // the default entry

// Returns the part at +0x70 of the object's current entry (index at +0x188 into the table at +0x88), or the default
// DAT_145c08db0 without one.
char* FUN_141daf380(const char* object)
{
    uint32_t index = *reinterpret_cast<const uint32_t*>(object + 0x188);
    if (index != 0xFFFFFFFF) {
        return (*reinterpret_cast<char* const* const*>(object + 0x88))[index] + 0x70;
    }
    return &DAT_145c08db0;
}
}   // namespace f4m_141daf380

// @f4 0x141daf3b0
namespace f4m_141daf3b0 {
// One entry of the object under test.
struct Object
{
    unsigned char m_pad000[0x198];  // 0x000
    int m_field198;                 // 0x198
    int m_field19c;                 // 0x19c
};

extern "C" unsigned char DAT_143853860;

// True while both tracked handles are set and the feature is enabled.
bool FUN_141daf3b0(Object* self)
{
    return self->m_field19c != -1 && self->m_field198 != -1 && DAT_143853860 != 0;
}
}   // namespace f4m_141daf3b0

// @f4 0x141daf3e0
namespace f4m_141daf3e0 {
// src: RTTI and reference counting through NiRefObject
class NiAVObject : public NiRefObject
{
};

class NiNode;
class hkaSkeleton;

// src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    bool operator!() const { return !m_pObject; }

private:
    T* m_pObject; // src: reasoned name for the referenced object
};

// src: PC_PDB_2019 0x140df2780
struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
public:
    // src: reasoned name for reserving and constructing one arena element
    void Append(T item)
    {
        if (void* slot = Reserve())
            new (slot) T(item);
    }

private:
    void* Reserve() throw(); // Q14: Reserve reports allocation failure by returning null.
};

// src: Havok bit field storage and bit lookup
class hkBitField
{
public:
    int get(int index) const
    {
        return (m_words[index >> 5] >> (index & 31)) & 1;
    }

private:
    hkArray<hkUint32> m_words;
    int m_numBits;
};

// src: PC_PDB_2019 hclTransformSet layout
class hclTransformSet : public hkReferencedObject
{
    hkArray<hkTransformf> m_transforms;
    hkArray<hkRotationf> m_inverseTransposes;
};

namespace BSClothUtils
{

// src: PC_PDB_2019 BSTransformSet layout
class BSTransformSet : public hclTransformSet
{
public:
    void GatherDeformationBones(BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>& arClothDeformedBones);

private:
    // src: PC_PDB_2019 DeformationBone, with reasoned member names
    struct DeformationBone
    {
        hkQsTransformf transform;
        unsigned int boneIndex;
    };

    hkRefPtr<const hkaSkeleton> spSkeleton;
    NiPointer<NiNode> spUnparentedClothNode;
    hkBitField TransformsWritten;
    hkBitField TransformsNeededForScaling;
    hkBitField TransformsToPredict;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
    BSTArray<NiPoint3A, BSTArrayHeapAllocator> SkinBoneScales;
    BSTArray<unsigned short, BSTArrayHeapAllocator> SkinBoneScalesIndices;
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> DeformationBoneChainA;
    BSTArray<DeformationBone, BSTArrayHeapAllocator> DeformationBoneA;
};

// src: PC_PDB_2019 0x141daf3e0
void BSTransformSet::GatherDeformationBones(BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>& arClothDeformedBones)
{
    unsigned int boneCount = DeformationBoneA.size;
    const DeformationBone* end = nullptr;
    const DeformationBone* bones = nullptr;
    if (boneCount)
    {
        bones = static_cast<const DeformationBone*>(DeformationBoneA.data);
        end = bones + boneCount;
    }
    for (const DeformationBone* bone = bones; bone != end; ++bone)
    {
        const unsigned int boneIndex = bone->boneIndex;
        const NiPointer<NiAVObject>* entry = &static_cast<NiPointer<NiAVObject>*>(BoneMap.data)[boneIndex];
        const bool hasBone = !(!*entry);
        if (!*entry)
            continue;
        const NiPointer<NiAVObject>* object = hasBone ? entry : nullptr;
        if (TransformsWritten.get(static_cast<int>(bone->boneIndex)))
        {
            const NiPointer<NiAVObject> heldBone(*object);
            arClothDeformedBones.Append(heldBone);
        }
    }
}

}
}   // namespace f4m_141daf3e0

// @f4 0x141daf4b0
namespace f4m_141daf4b0 {
extern "C" void FUN_141db0a40(void* key, void** args);
struct Args { void** target; uint64_t* result; };
uint64_t FUN_141daf4b0(void* target, void* key)
{
    uint64_t result = 0;
    if (target) {
        Args args = { &target, &result };
        FUN_141db0a40(key, (void**)&args);
        return result;
    }
    return 0;
}
}   // namespace f4m_141daf4b0

// @f4 0x141daf520
namespace f4m_141daf520 {
// Pooled string handle (one pointer).
struct FixedString {
    const char* data;
};

int FUN_141b42170(const FixedString* string);                     // nonzero when the string is set
void FUN_141b41d70(FixedString* string, const FixedString* source); // copy-construct
void FUN_141b41ed0(FixedString* string, const FixedString* source); // assign
const char* FUN_141b41fe0(const FixedString* string);             // text
void FUN_141b41e60(FixedString* string);                          // release

struct SceneObject;

// Extra data carrying a string at +0x18.
struct StringExtraData {
    uint8_t pad00[0x18];
    FixedString value;    // 18
};

StringExtraData* FUN_141b97a10(SceneObject* object, const void* key);

extern const uint8_t DAT_146544230;

struct SceneObject {
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void* Unk_50();           // 50: nonzero for the kind of object searched

    uint8_t pad08[0x8];
    FixedString name;                 // 10
    uint8_t pad18[0x10];
    SceneObject* parent;              // 28
};

// Visitor that looks for an object whose name (or name override from extra data)
// starts with the wanted text; stops once a result is set.
struct FindNamedObjectVisitor {
    const char** wanted;              // 00
    SceneObject** result;             // 08

    bool FUN_141daf520(SceneObject* object);
};

// An exact name match gives the object itself; a prefix-only match gives its parent.
bool FindNamedObjectVisitor::FUN_141daf520(SceneObject* object)
{
    if (object->Unk_50() && FUN_141b42170(&object->name))
    {
        FixedString name;
        FUN_141b41d70(&name, &object->name);
        StringExtraData* extra = FUN_141b97a10(object, &DAT_146544230);
        if (extra)
            FUN_141b41ed0(&name, &extra->value);
        size_t wantedLength = strlen(*wanted);
        if (strncmp(*wanted, FUN_141b41fe0(&name), wantedLength) == 0)
        {
            if (wantedLength == strlen(FUN_141b41fe0(&name)))
                *result = object;
            else
                *result = object->parent;
        }
        FUN_141b41e60(&name);
    }
    return *result != 0;
}
}   // namespace f4m_141daf520

// @f4 0x141daf630
namespace f4m_141daf630 {
// Turns a packed triangle shape into a dynamic one: unpacks positions, UVs,
// normals, tangents and bitangents from the shared vertex block into scrap
// buffers, builds the new shape from them, moves it into the old shape's
// parent with the old shape's properties, then frees the buffers.

class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

class BSShaderProperty
{
public:
    void SetFlag(uint32_t flag, bool on);
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;      // +0x08
};

class NiProperty : public NiRefObject
{
public:
    void* owner;        // +0x10
};

class NiNode;

class BSGeometry : public NiRefObject
{
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void* GetSkinData();          // slot 0x1d8
    virtual void SetSkinData(void* data); // slot 0x1e0

    void* name;                     // +0x10
    uint64_t unk18[2];
    NiNode* parent;                 // +0x28
    uint64_t unk30[26];
    NiProperty* property;           // +0x100
    void* unk108;                   // +0x108
    uint64_t unk110[4];
    void* unk130;                   // +0x130
    BSShaderProperty* shader;       // +0x138
    uint64_t unk140;
    void* vertexBlock;              // +0x148
    uint64_t vertexDesc;            // +0x150
    uint8_t type;                   // +0x158
    uint8_t unk159;
    uint16_t unk15a;
    uint32_t unk15c;
    uint32_t triangleCount;         // +0x160
    uint16_t vertexCount;           // +0x164
};

struct VertexLock
{
    void* owned;            // +0x00
    uint64_t unk08[3];
    uint32_t indexOffset;   // +0x20
    uint32_t unk24;
    uint8_t* vertices;      // +0x28
    uint8_t* indices;       // +0x30
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1461e0900;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);
void FUN_141b14580(ScrapHeap* heap, void* mem);
MemoryManager* FUN_1400048a0();
uint64_t FUN_141bb1620(BSGeometry* shape);
VertexLock* FUN_141d0dd30(void* table, void* block, bool lock);
void FUN_141d0dec0(void* table, VertexLock* entry);
void FUN_1406945c0(float* dst, int32_t dstStride, const uint8_t* src, uint64_t srcStride, uint64_t count);
void FUN_141d27f50(float* dst, int32_t dstStride, const uint8_t* src, uint32_t srcStride, uint32_t count, float low, float high, void* unused);
BSGeometry* FUN_141d26d40(uint32_t flags, uint32_t triangles, uint8_t* indices, uint32_t count, float* positions, float* uvs, void* a,
    float* normals, float* tangents, float* bitangents, void* b, void* c, void* d, void* e, void* f, void* g);
void FUN_141bc3820(BSGeometry* shape, float* positions, float* normals, float* tangents, float* bitangents, void* a, bool b);
void FUN_141ba4470(BSGeometry* dst, BSGeometry* src);
void FUN_141b97810(BSGeometry* dst, void** name);
void FUN_140196590(BSGeometry* dst, BSShaderProperty* shader);

static inline void* VCall(void* obj, uint32_t offset)
{
    return (*(void***)obj)[offset / 8];
}

static inline BSGeometry* AsDynamicShape(BSGeometry* geom)
{
    return geom && geom->type == 4 ? geom : 0;
}

BSGeometry* FUN_141daf630(BSGeometry* src)
{
    if (BSGeometry* dynamic = AsDynamicShape(src))
        return dynamic;
    void** srcName = &src->name;
    if (src)
    {

    uint32_t count = src->vertexCount;
    uint64_t desc = FUN_141bb1620(src);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    float* positions = (float*)FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count * 12, 8);
    float* normals;
    if (desc & 0x200800000000000)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        normals = (float*)FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count * 12, 8);
    }
    else
        normals = 0;
    float* tangents;
    if (desc & 0x401000000000000)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        tangents = (float*)FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count * 12, 8);
    }
    else
        tangents = 0;
    float* bitangents = (normals && tangents) ? (float*)FUN_141b13f70(FUN_1400048a0()->GetThreadScrapHeap(), (uint64_t)count * 12, 8) : 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    float* uvs = (float*)FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count * 8, 8);
    VertexLock* lock = FUN_141d0dd30(&DAT_1461e0900, src->vertexBlock, true);
    uint8_t* vertices = lock->vertices;
    uint8_t* indices;
    if (lock->owned)
        indices = vertices + lock->indexOffset;
    else
        indices = lock->indices;

    uint32_t stride = (uint32_t)(src->vertexDesc << 2) & 0x3c;
    uint32_t flags = 1;
    FUN_1406945c0(positions, 12, vertices, stride, count);
    FUN_1406945c0(positions + 1, 12, vertices + 2, stride, count);
    FUN_1406945c0(positions + 2, 12, vertices + 4, stride, count);
    if (bitangents)
        FUN_1406945c0(bitangents, 12, vertices + 6, stride, count);
    uint32_t uvOffset = (uint32_t)(src->vertexDesc >> 6) & 0x3c;
    FUN_1406945c0(uvs, 8, vertices + uvOffset, stride, count);
    FUN_1406945c0(uvs + 1, 8, vertices + uvOffset + 2, stride, count);

    if (normals)
    {
        uint32_t normalOffset = (uint32_t)(src->vertexDesc >> 14) & 0x3c;
        flags |= 8;
        FUN_141d27f50(normals, 3, vertices + normalOffset, stride, count, -1.0f, 1.0f, 0);
        FUN_141d27f50(normals + 1, 3, vertices + normalOffset + 1, stride, count, -1.0f, 1.0f, 0);
        FUN_141d27f50(normals + 2, 3, vertices + normalOffset + 2, stride, count, -1.0f, 1.0f, 0);
        if (bitangents)
            FUN_141d27f50(bitangents + 1, 3, vertices + normalOffset + 3, stride, count, -1.0f, 1.0f, 0);
    }
    if (tangents)
    {
        uint32_t tangentOffset = (uint32_t)(src->vertexDesc >> 18) & 0x3c;
        flags |= 0x10;
        FUN_141d27f50(tangents, 3, vertices + tangentOffset, stride, count, -1.0f, 1.0f, 0);
        FUN_141d27f50(tangents + 1, 3, vertices + tangentOffset + 1, stride, count, -1.0f, 1.0f, 0);
        FUN_141d27f50(tangents + 2, 3, vertices + tangentOffset + 2, stride, count, -1.0f, 1.0f, 0);
        if (bitangents)
            FUN_141d27f50(bitangents + 2, 3, vertices + tangentOffset + 3, stride, count, -1.0f, 1.0f, 0);
    }

    BSGeometry* shape = FUN_141d26d40(flags, src->triangleCount, indices, count, positions, uvs, 0,
        normals, tangents, bitangents, 0, 0, 0, 0, 0, 0);
    FUN_141bc3820(shape, positions, normals, tangents, bitangents, 0, false);
    if (shape && src->parent)
    {
        _InterlockedIncrement(&src->refCount);
        NiNode* parent = src->parent;
        ((void (*)(NiNode*, BSGeometry*))VCall(parent, 0x1e8))(parent, src);
        ((void (*)(NiNode*, BSGeometry*, bool))VCall(parent, 0x1d0))(parent, shape, true);
        FUN_141ba4470(shape, src);
        FUN_141b97810(shape, srcName);
        NiProperty* prop = src->property;
        NiProperty* old = shape->property;
        if (old != prop)
        {
            if (prop)
                _InterlockedIncrement(&prop->refCount);
            shape->property = prop;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        NiProperty* own = shape->property;
        if (own && own->owner != shape)
            ((void (*)(NiProperty*, BSGeometry*))VCall(own, 0x140))(own, shape);
        shape->unk108 = src->unk108;
        ((void (*)(BSGeometry*, void*))VCall(shape, 0x150))(shape, src->unk130);
        FUN_140196590(shape, src->shader);
        shape->shader->SetFlag(1, false);
        shape->SetSkinData(src->GetSkinData());
        if (_InterlockedDecrement(&src->refCount) == 0)
            src->DeleteThis();
    }
    FUN_141d0dec0(&DAT_1461e0900, lock);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b14580(DAT_1438cc980.GetThreadScrapHeap(), positions);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b14580(DAT_1438cc980.GetThreadScrapHeap(), normals);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b14580(DAT_1438cc980.GetThreadScrapHeap(), tangents);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b14580(DAT_1438cc980.GetThreadScrapHeap(), bitangents);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b14580(DAT_1438cc980.GetThreadScrapHeap(), uvs);
    return shape;
    }
    return 0;
}
}   // namespace f4m_141daf630
