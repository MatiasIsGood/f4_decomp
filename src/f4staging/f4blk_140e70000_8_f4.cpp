// src/f4staging/f4blk_140e70000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x140e78250
namespace f4m_140e78250 {
// A reference-counted object (count at 8; slot 1 destroys it).
struct RefCounted_140e78250
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
    uint8_t       unk0C[0x28 - 0xc];
    void*         value;    // 0x28
};

// A smart pointer released on destruction.
struct Pointer_140e78250
{
    Pointer_140e78250() : object(NULL) {}
    ~Pointer_140e78250()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
    }

    RefCounted_140e78250* object;
};

struct Object_140e78250;
bool FUN_140e8d8b0(Object_140e78250* object, void* key, Pointer_140e78250* result);

struct Object_140e78250
{
    void* FUN_140e78250(void* key, void* unused);
};

void* Object_140e78250::FUN_140e78250(void* key, void* unused)
{
    void* value = NULL;
    Pointer_140e78250 result;
    if (FUN_140e8d8b0(this, key, &result))
    {
        value = result.object->value;
    }
    return value;
}
}   // namespace f4m_140e78250

// @f4 0x140e78370
namespace f4m_140e78370 {
// A reference-counted object (count at 8; slot 1 destroys it).
struct RefCounted_140e78370
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
    uint8_t       unk0C[0x20 - 0xc];
    void*         value;    // 0x20
};

// A smart pointer released on destruction.
struct Pointer_140e78370
{
    Pointer_140e78370() : object(NULL) {}
    ~Pointer_140e78370()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
    }

    RefCounted_140e78370* object;
};

struct Object_140e78370;
bool FUN_140e8d8b0(Object_140e78370* object, void* key, Pointer_140e78370* result);

struct Object_140e78370
{
    void* FUN_140e78370(void* key, void* unused);
};

void* Object_140e78370::FUN_140e78370(void* key, void* unused)
{
    void* value = NULL;
    Pointer_140e78370 result;
    if (FUN_140e8d8b0(this, key, &result))
    {
        value = result.object->value;
    }
    return value;
}
}   // namespace f4m_140e78370

// @f4 0x140e78a30
namespace f4m_140e78a30 {
// src: PC_PDB_2019 0x140e78a30 (function name)
// src: PDB 1.10.155 (class, base, member, method, parameter names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, destructor, the conversion to the pointer; the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    operator T*() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the base chain, shortened to NiRefObject, which holds the reference count; the size, 0x2e8)
class BSFaceGenAnimationData : public NiRefObject
{
    uint8_t unknown010[0x2d8];
};

// src: PDB 1.10.155 (member; the size, 0x190)
class BSFaceGenNiNode
{
public:
    uint8_t unknown000[0x170];
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    uint8_t unknown178[0x18];
};

// src: PDB 1.10.155 (members; the size, 0x4c0)
class MiddleHighProcessData
{
public:
    uint8_t unknown000[0x210];
    BSFaceGenNiNode* pFaceNodeSkinned;
    uint8_t unknown218[0x1b0];
    BSFaceGenAnimationData* pFaceAnimationData;
    uint8_t unknown3d0[0xf0];
};

class MiddleLowProcessData;

// src: PDB 1.10.155 (members, SetFaceSkinnedNode and its parameter; the size, 0xe8)
class AIProcess
{
public:
    void SetFaceSkinnedNode(BSFaceGenNiNode* apNode);

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unknown010[0xd8];
};

// Sets the actor's skinned face node and the face animation data it carries (none without a node).
void AIProcess::SetFaceSkinnedNode(BSFaceGenNiNode* apNode)
{
    if (pMiddleHigh)
    {
        pMiddleHigh->pFaceNodeSkinned = apNode;
        pMiddleHigh->pFaceAnimationData = apNode ? apNode->spAnimationData : NiPointer<BSFaceGenAnimationData>();
    }
}
}   // namespace f4m_140e78a30

// @f4 0x140e78eb0
namespace f4m_140e78eb0 {
// src: PC_PDB_2019 0x140e78eb0 (function name)
// src: PDB 1.10.155 (class, base, member, method names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, destructor, the conversion to the pointer; the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    operator T*() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the base chain, shortened to NiRefObject, which holds the reference count; the size, 0x30)
class bhkNPCollisionObject : public NiRefObject
{
    uint8_t unknown010[0x20];
};

class MiddleLowProcessData;

// src: PDB 1.10.155 (members; the size, 0x4c0)
class MiddleHighProcessData
{
public:
    uint8_t unknown000[0x58];
    NiPointer<bhkNPCollisionObject> spPoseBound;
    uint8_t unknown060[0x460];
};

// src: PDB 1.10.155 (members, GetPoseBound; the size, 0xe8)
class AIProcess
{
public:
    bhkNPCollisionObject* GetPoseBound() const;

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unknown010[0xd8];
};

// The pose bound of the actor's middle-high process data (none without the data).
bhkNPCollisionObject* AIProcess::GetPoseBound() const
{
    return pMiddleHigh ? pMiddleHigh->spPoseBound : NiPointer<bhkNPCollisionObject>();
}
}   // namespace f4m_140e78eb0

// @f4 0x140e78fb0
namespace f4m_140e78fb0 {
class Actor;
class BSClothExtraData;
class ScrapHeap;
class NiExtraData {
    unsigned char extraDataHeader[0x18];
};
class NiObjectNET {
public:
    bool AddExtraData(NiExtraData* data);
};
class NiAVObject : public NiObjectNET {};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear() {
        if (data) {
            this->Deallocate();
            size = 0;
        }
    }
};

typedef BSTArray<BSClothExtraData*> ClothCache;
class EditorDeadClothCacheExtraData : public NiExtraData {
public:
    ClothCache cache;
};

void* AllocateDefaultAlignedBytes(size_t size);
extern "C" EditorDeadClothCacheExtraData* FUN_140e8b800(EditorDeadClothCacheExtraData* data);

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();
private:
    ScrapHeap* heap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena : public Allocator {
public:
    BSTObjectArena() : firstBlock(0), tailLink(&firstBlock), lastBlock(0), freeBlock(0), write(0), read(0), size(0) {}
    ~BSTObjectArena();
    template <class ArrayAllocator> bool CopyTo(BSTArray<T, ArrayAllocator>& destination) const;
    bool Empty() const { return size == 0; }
private:
    struct Block;
    Block* firstBlock;
    Block** tailLink;
    Block* lastBlock;
    Block* freeBlock;
    T* write;
    T* read;
    unsigned int size;
};

typedef BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32> ClothArena;
class AIProcess {
public:
    void RefreshClothExtraDataCache(const Actor& actor);
private:
    ClothCache* AccessClothExtraDataCache(const Actor& actor) const;
};

struct CollectRootCloth {
    AIProcess& process;
    ClothArena& cloth;
};
struct CollectBipedCloth {
    ClothArena& cloth;
};
extern "C" void FUN_140e8b180(NiAVObject* root, const CollectRootCloth& visitor);
extern "C" void FUN_140e8b0b0(NiAVObject* part, const CollectBipedCloth& visitor);

struct BIPOBJECT {
    unsigned char beforePartClone[0x30];
    NiAVObject* partClone;
    unsigned char afterPartClone[0x20];
};
class BipedAnim {
    unsigned char beforeObjects[0x10];
public:
    BIPOBJECT objects[44];
};

template <class T> class BSTSmartPointer {
public:
    T* get() const { return pointer; }
private:
    T* pointer;
};

class TESObjectREFR {
public:
    bool GetEditorDead() const;
    NiAVObject* Get3D(bool firstPerson) const { return vtable->get3D(this, firstPerson); }
    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const { return vtable->getBiped(this, firstPerson); }
private:
    struct VTable {
        void* beforeGet3D[0x458 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*, bool);
        void* beforeGetBiped[(0x508 - 0x460) / sizeof(void*)];
        const BSTSmartPointer<BipedAnim>& (*getBiped)(const TESObjectREFR*, bool);
    };
    const VTable* vtable;
};
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x140e78fb0
void AIProcess::RefreshClothExtraDataCache(const Actor& actor) {
    if (ClothCache* cache = AccessClothExtraDataCache(actor))
        cache->Clear();

    ClothArena cloth;
    NiAVObject* root = actor.Get3D(false);
    if (root) {
        CollectRootCloth visitor = {*this, cloth};
        FUN_140e8b180(root, visitor);
    }
    if (BipedAnim* biped = actor.GetBiped(false).get()) {
        for (unsigned int slot = 0; slot < 44; ++slot) {
            CollectBipedCloth visitor = {cloth};
            FUN_140e8b0b0(biped->objects[slot].partClone, visitor);
        }
    }
    if (!cloth.Empty()) {
        ClothCache* cache = AccessClothExtraDataCache(actor);
        if (!cache && actor.GetEditorDead() && root) {
            EditorDeadClothCacheExtraData* extra = 0;
            if (void* memory = AllocateDefaultAlignedBytes(sizeof(EditorDeadClothCacheExtraData)))
                extra = FUN_140e8b800(static_cast<EditorDeadClothCacheExtraData*>(memory));
            root->AddExtraData(extra);
            cache = &extra->cache;
        }
        if (cache)
            cloth.CopyTo(*cache);
    }
}
}   // namespace f4m_140e78fb0
