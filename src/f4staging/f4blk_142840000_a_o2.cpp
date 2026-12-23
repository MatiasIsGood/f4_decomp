// src/f4staging/f4blk_142840000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>

// @f4 0x14284a0b0
namespace f4m_14284a0b0 {
struct HashMap_14284a0b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_142848740(HashMap_14284a0b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_142849a10(HashMap_14284a0b0* map);

void FUN_14284a0b0(HashMap_14284a0b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142848740(map, map->entries, keyHash, key, value, &result))
        FUN_142849a10(map);
}
}   // namespace f4m_14284a0b0

// @f4 0x14284a140
namespace f4m_14284a140 {
struct HashMap_14284a140
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1428488b0(HashMap_14284a140* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_142849b20(HashMap_14284a140* map);

void FUN_14284a140(HashMap_14284a140* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1428488b0(map, map->entries, keyHash, key, value, &result))
        FUN_142849b20(map);
}
}   // namespace f4m_14284a140

// @f4 0x14284a1d0
namespace f4m_14284a1d0 {
// Heap block of a BSTArray with aligned storage.  src: RTTI (class key)
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    // Lets BSTArrayBase grow or free the block.  src: RTTI (vtable)
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                        uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;
    uint32_t capacity;  // 0x08
};

// BSTArray of 16-byte aligned elements.
// The element count with the shared resize code.
struct ResizableArrayBase : BSTArrayBase
{
    void FUN_141b10f40(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);
};

struct AlignedArray : BSTAlignedHeapArrayAllocator<16>, ResizableArrayBase
{
    void SetSize(uint32_t newSize)
    {
        AllocatorFunctor allocator(this);
        FUN_141b10f40(allocator, capacity, newSize, 0x10);
    }
};

// Owner of a 16-byte element array at 0x180.
struct AlignedArrayOwner
{
    uint8_t pad000[0x180];
    AlignedArray items;  // 0x180

    void FUN_14284a1d0(uint32_t newSize);
};

// Resizes the element array.
void AlignedArrayOwner::FUN_14284a1d0(uint32_t newSize)
{
    items.SetSize(newSize);
}
}   // namespace f4m_14284a1d0

// @f4 0x14284a2e0
namespace f4m_14284a2e0 {
struct Page
{
    unsigned char data[0x2000];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x2000 && page->next)
            where = page->next->data;
        return where;
    }

    Position* FUN_14284a2e0(Position* result) const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::FUN_14284a2e0(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_14284a2e0

// @f4 0x14284a840
namespace f4m_14284a840 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c842d8;
extern "C" void* DAT_142c4cc38;
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" volatile long DAT_145c08e70;

struct BSParticleShaderEmitter_14284a840 {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
};

extern "C" void FUN_14284a840(BSParticleShaderEmitter_14284a840* self)
{
    void* rdi = self->unk28;
    self->vtable = &DAT_142c842d8;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_14284a840

// @f4 0x14284a8b0
namespace f4m_14284a8b0 {
class BSParticleShaderEmitter;

int FUN_14284a8b0(const BSParticleShaderEmitter*)
{
    return 0;
}
}   // namespace f4m_14284a8b0

// @f4 0x14284a8c0
namespace f4m_14284a8c0 {
struct Obj {
    char m_pad_0x0[0xed0];
    void* m_value;
};

void* FUN_14284a8c0(Obj* self) { return self->m_value; }
}   // namespace f4m_14284a8c0

// @f4 0x14284a8d0
namespace f4m_14284a8d0 {
class BSGeometry;
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
struct NiRTTI;

// src: modding community
template <class T>
class NiPointer
{
public:
    NiPointer() : object(nullptr) {}
    NiPointer(const NiPointer& other)
    {
        T* retained = other.object;
        if (retained)
            retained->IncRefCount();
        object = retained;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRefCount();
    }
    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement)
        {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* get() const { return object; }
    void ReplaceRetained(T* retained) { object = retained; }

private:
    T* object;
};

// src: PC_PDB_2019, array allocator and member names
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    unsigned int GetSize() const { return this->size; }

    unsigned int Add();
    template <class First, class Second>
    unsigned int Add(First first, Second second) throw(); // Q14: No unwind state for the argument copies.
    bool SetAllocSize(unsigned int count);
};

// src: modding community, scene graph classes and transform components
struct NiMatrix3
{
    float entries[3][4];
};
struct NiTransform
{
    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};
struct NiBound
{
    NiPoint3 center;
    float radius;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiAVObject* IsAVObject();
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtraData;
};

// src: PC_PDB_2019, NiAVObject layout
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: modding community
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    unsigned int uiDirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019, flattened bone tree and reference class names
class BSFlattenedBoneTree : public NiNode
{
public:
    struct FlattenedBone
    {
        NiTransform local;
        NiTransform world;
        short parentIndex;
        short childIndex;
        unsigned int flags;
        NiPointer<NiNode> node;
        BSFixedString name;
        NiTransform* skinTransform;
    };

    unsigned int boneCount;
    unsigned int expandedBoneCount;
    FlattenedBone* bones;
};

class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() {}
    explicit BSFlattenedBoneRef(int boneIndex) : index(boneIndex) {}

    NiPointer<NiAVObject> object;
    int index;
};

// src: PC_PDB_2019, BSSkin member signature and BoundTransform type
namespace BSSkin
{
    struct BoundTransform;
    class BoneData;
    class Instance : public NiRefObject
    {
    public:
        bool GetFlattenedBoneReference(unsigned int index, BSFlattenedBoneRef& bone) const throw(); // Q14: No unwind state for the output reference.

        BSTArray<NiAVObject*, BSTArrayHeapAllocator> bones;
        BSTArray<BoundTransform, BSTArrayHeapAllocator> transforms;
    };
}

// src: reasoned names for geometry properties and the effect shader eligibility flag
class NiProperty : public NiObjectNET
{};
class BSShaderProperty : public NiProperty
{
public:
    float fAlpha;
    int iLastRenderPassState;
    uint64_t shaderFlags;
};
class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<NiProperty> alphaProperty;
    NiPointer<BSShaderProperty> shaderProperty;
    NiPointer<BSSkin::Instance> skinInstance;
};

extern const NiRTTI DAT_146721908;
extern const NiRTTI DAT_1467218f8;
extern const char DAT_143097f60[];
const char* FUN_141b41fe0(const BSFixedString* name);

// src: PC_PDB_2019, emitter classes and geometry source array
class BSParticleShaderObjectEmitter
{
public:
    virtual ~BSParticleShaderObjectEmitter();
    virtual void UpdateParticles(float elapsed);
    virtual NiAVObject* GetBoundsObject();
    virtual bool Generate(bool worldSpace, NiPoint3& position, NiPoint3& velocity);
    virtual void CollectObjects(NiAVObject*, unsigned short, unsigned short,
                                bool (*)(const BSFixedString&));

private:
    std::aligned_storage<0xed8, 8>::type particleState;
};

class BSParticleShaderGeometryEmitter : public BSParticleShaderObjectEmitter
{
public:
    struct BonePair
    {
        BSFlattenedBoneRef parent;
        BSFlattenedBoneRef bone;
    };
    struct EmissionSource
    {
        NiPointer<BSGeometry> geometry;
        BSTArray<BonePair, BSTArrayHeapAllocator> bones;
    };

    virtual void CollectObjects(NiAVObject* apObject, unsigned short ausDepthLimit,
                                unsigned short ausCurrentDepth, bool (*apFilterFn)(const BSFixedString&));

    BSTArray<EmissionSource, BSTArrayHeapAllocator> Objects;
};

// src: PC_PDB_2019 0x14284a8d0
void BSParticleShaderGeometryEmitter::CollectObjects(NiAVObject* apObject, unsigned short ausDepthLimit,
                                                     unsigned short ausCurrentDepth,
                                                     bool (*apFilterFn)(const BSFixedString&))
{
    if (!apObject)
        return;
    if (ausDepthLimit && ausCurrentDepth >= ausDepthLimit)
        return;

    BSGeometry* geometry = apObject->IsGeometry();
    if (geometry)
    {
        BSShaderProperty* shader = geometry->shaderProperty.get();
        if (!shader || (shader->GetRTTI() != &DAT_146721908 &&
                        (shader->GetRTTI() != &DAT_1467218f8 ||
                         (shader->shaderFlags & 0x4000000ull) <= 0)))
            return;

        unsigned int sourceIndex = Objects.Add();
        EmissionSource& source = Objects[sourceIndex];
        BSGeometry* previous = source.geometry.get();
        if (previous != geometry)
        {
            geometry->IncRefCount();
            source.geometry.ReplaceRetained(geometry);
            if (previous)
                previous->DecRefCount();
        }

        BSSkin::Instance* skin = geometry->skinInstance.get();
        if (!skin)
            return;

        unsigned int boneCount = skin->transforms.GetSize();
        if (!boneCount)
            return;

        source.bones.SetAllocSize(boneCount);
        for (unsigned int boneIndex = 0; boneIndex < boneCount; ++boneIndex)
        {
            BSFlattenedBoneRef bone(-1);
            BSFlattenedBoneRef parent;
            if (skin->GetFlattenedBoneReference(boneIndex, bone))
            {
                if (!bone.object.get())
                    continue;

                bool hasParent;
                if (bone.index >= 0)
                {
                    NiAVObject* boneObject = bone.object.get();
                    parent.index = static_cast<BSFlattenedBoneTree*>(boneObject)
                                       ->bones[bone.index].parentIndex;
                    boneObject->IncRefCount();
                    parent.object.ReplaceRetained(boneObject);
                    hasParent = true;
                }
                else
                {
                    NiNode* parentNode = bone.object.get()->m_pkParent;
                    parent.index = -1;
                    if (parentNode)
                    {
                        parentNode->IncRefCount();
                        parent.object.ReplaceRetained(parentNode);
                    }
                    hasParent = parent.object.get() != nullptr;
                }

                if (hasParent)
                    source.bones.Add(parent, bone);
            }
        }
    }
    else
    {
        NiNode* node = apObject->IsNode();
        if (!node)
            return;

        const char* name = FUN_141b41fe0(&node->m_kName);
        if (name && strncmp(name, DAT_143097f60, 3) == 0)
            return;
        if (apFilterFn && apFilterFn(node->m_kName))
            return;

        unsigned int childIndex = 0;
        if (childIndex < node->m_kChildren.m_usSize)
        {
            ++ausCurrentDepth;
            do
            {
                CollectObjects(node->m_kChildren.m_pBase[childIndex].get(), ausDepthLimit,
                               ausCurrentDepth, apFilterFn);
                ++childIndex;
            } while (childIndex < node->m_kChildren.m_usSize);
        }
    }
}
}   // namespace f4m_14284a8d0

// @f4 0x14284abf0
namespace f4m_14284abf0 {
// src: PC_PDB_2019 0x14284abf0

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float initX, float initY, float initZ) : x(initX), y(initY), z(initZ) {}

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    friend NiPoint3 operator*(float scale, const NiPoint3& point) { return NiPoint3(scale * point.x, scale * point.y, scale * point.z); }
    void Unitize();
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x, y, z;
};

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

// Row vector times matrix.
inline NiPoint3 operator*(const NiPoint3& point, const NiMatrix3& matrix)
{
    return NiPoint3(point.x * matrix.m_pEntry[0][0] + point.y * matrix.m_pEntry[1][0] + point.z * matrix.m_pEntry[2][0],
                    point.x * matrix.m_pEntry[0][1] + point.y * matrix.m_pEntry[1][1] + point.z * matrix.m_pEntry[2][1],
                    point.x * matrix.m_pEntry[0][2] + point.y * matrix.m_pEntry[1][2] + point.z * matrix.m_pEntry[2][2]);
}

namespace BSRandom {
unsigned int UnsignedInt(unsigned int max);
float Float0To1();
float Float(float min, float max);
}

class NiAVObject {
public:
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
    bool IsHidden() const { return ((m_uFlags >> 39) & 1) != 0; }

    void* pVtable;
    uint32_t m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* m_pExtra;
    NiAVObject* m_pkParent;
    unsigned char transformData[0xd8];
    uint64_t m_uFlags;
};

class BSFlattenedBoneSmartRef {
public:
    const NiPoint3& GetWorldTranslate() const;
    const NiMatrix3& GetWorldRotate() const;

    void* pBoneTree;
    uint32_t uiBoneIndex;
};

template <class T>
class BSTArray {
public:
    struct HeapBlock {
        T* data;
        uint32_t capacity;
    };

    T& operator[](uint32_t index) { return block.data[index]; }
    uint32_t GetSize() const { return size; }

    HeapBlock block;
    uint32_t size;
};

class BSParticleShaderObjectEmitter {
public:
    virtual ~BSParticleShaderObjectEmitter();

    unsigned char emitterData[0xed8];
};

class BSParticleShaderGeometryEmitter : public BSParticleShaderObjectEmitter {
public:
    struct BonePair {
        BSFlattenedBoneSmartRef Start;
        BSFlattenedBoneSmartRef End;
    };
    struct EmissionSource {
        NiAVObject* pGeometry;
        BSTArray<BonePair> Bones;
    };

    virtual bool Generate(bool abWorldSpace, NiPoint3& arOutPosition, NiPoint3& arOutNormal);

    BSTArray<EmissionSource> Objects;
};

bool BSParticleShaderGeometryEmitter::Generate(bool abWorldSpace, NiPoint3& arOutPosition, NiPoint3& arOutNormal)
{
    if (Objects.GetSize() > 0) {
        unsigned int random = BSRandom::UnsignedInt(0xffffffff);
        EmissionSource& source = Objects[random % Objects.GetSize()];
        NiAVObject* pGeometry = source.pGeometry;
        if (pGeometry->m_pkParent && !pGeometry->IsHidden() && !pGeometry->GetAppCulled() && source.Bones.GetSize() > 0) {
            // Pick a point along a random bone segment.
            random = BSRandom::UnsignedInt(0xffffffff);
            BonePair& bones = source.Bones[random % source.Bones.GetSize()];
            float t = BSRandom::Float0To1();
            arOutPosition = t * bones.Start.GetWorldTranslate() + (1.0f - t) * bones.End.GetWorldTranslate();

            NiPoint3 randNormal(BSRandom::Float(-1.0f, 1.0f), 0.0f, BSRandom::Float(-1.0f, 1.0f));
            randNormal.Unitize();
            arOutNormal = randNormal * bones.Start.GetWorldRotate();
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_14284abf0

// @f4 0x14284ae30
namespace f4m_14284ae30 {
inline long AtomicDecrement(volatile long* v)
{
    return _InterlockedDecrement(v);
}

class Source_14284ae30;

class Node_14284ae30
{
public:
    virtual void Slot00();
    virtual void DeleteThis() throw();
    volatile long refCount;         // 0x08
    char pad0c[4];
    char payload[0x118];            // 0x10
    Source_14284ae30** children;    // 0x128
    char pad130[2];
    uint16_t childCount;            // 0x132
};

class Source_14284ae30
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual Node_14284ae30* GetNode();      // 0x20

    char pad08[0xf8];
    void* field100;                         // 0x100
};

struct NodeHandle_14284ae30
{
    Node_14284ae30* node;
};

void FUN_14284baa0(void* list, NodeHandle_14284ae30* handle) throw();

class Walker_14284ae30
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void FUN_14284ae30(Source_14284ae30* source, uint16_t minDepth, uint16_t depth, bool (*filter)(void*));

    char pad08[0xed8];
    char list[8];       // 0xee0
};

void Walker_14284ae30::FUN_14284ae30(Source_14284ae30* source, uint16_t minDepth, uint16_t depth, bool (*filter)(void*))
{
    if (!source)
        return;
    if (minDepth != 0 && depth >= minDepth)
        return;
    Node_14284ae30* node = source->GetNode();
    if (!node)
        return;
    if (source->field100)
    {
        NodeHandle_14284ae30 held;
        held.node = node;
        _InterlockedIncrement(&node->refCount);
        FUN_14284baa0(list, &held);
        if (AtomicDecrement(&node->refCount) == 0)
            node->DeleteThis();
    }
    if (filter && filter(node->payload))
        return;
    for (uint32_t i = 0; i < node->childCount; ++i)
        FUN_14284ae30(node->children[i], minDepth, depth + 1, filter);
}
}   // namespace f4m_14284ae30
