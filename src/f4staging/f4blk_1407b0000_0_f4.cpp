// src/f4staging/f4blk_1407b0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>
#include <intrin.h>

// @f4 0x1407b00b0
namespace f4m_1407b00b0 {
class NiAVObject;
class NiNode;
class BSTriShape;
class BSGeometry;
class NiShadeProperty;
class NiExtraData;
class NiTimeController;
class NiStream;
class NiCloningProcess;
class NiCullingProcess;
class NiCollisionObject;
class BSFixedString;
struct NiRTTI;

// src: modding community, intrusive ownership of scene graph objects
template <class T>
class NiPointer
{
public:
    T* get() const { return object; }
    T* operator->() const { return object; }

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

private:
    T* object;
};

// src: modding community, scene object and streaming interface
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual NiObject* AsSwitchNode();
    virtual NiObject* AsFadeNode();
    virtual NiObject* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual NiObject* AsTriBasedGeom();
    virtual NiObject* AsTriStrips();
    virtual BSTriShape* AsTriShape();
    virtual NiObject* AsSegmentedTriShape();
    virtual NiObject* AsSubIndexTriShape();
    virtual NiObject* AsDynamicTriShape();
    virtual NiObject* AsParticles();
    virtual NiObject* AsParticleSystem();
    virtual NiObject* AsLight();
    virtual NiObject* AsBhkNiCollisionObject();
    virtual NiObject* AsBhkBlendCollisionObject();
    virtual NiObject* AsBhkAttachmentCollisionObject();
    virtual NiObject* AsBhkRigidBody();
    virtual NiObject* AsBhkLimitedHingeConstraint();
    virtual NiObject* AsBhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObject* GetGroup() const;
    virtual void SetGroup(NiObject*);
    virtual bool IsControllerManager() const;
};

class NiObjectNET : public NiObject
{
protected:
    const char* name;
    NiTimeController* controllers;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t extraDataCapacity;
};

struct NiMatrix3
{
    NiPoint3 row0;
    NiPoint3 row1;
    NiPoint3 row2;
};

struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound
{
    NiPoint3 center;
    float radius;
};

// src: reasoned from the scene update calls and their initialization
class NiUpdateData
{
public:
    void Reset()
    {
        time = 0.0f;
        firstObject = 0;
        lastObject = 0;
        flags = 0;
    }

    float time;
    NiAVObject* firstObject;
    NiAVObject* lastObject;
    unsigned int flags;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(void*);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetTreeRenderProperty(NiShadeProperty*);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateWorldBound();
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void DetachParent();
    virtual void UpdateUpwardPass();
    virtual void OnVisible(NiCullingProcess&);
    virtual void PurgeRendererData();
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);

    void Update(NiUpdateData&);

protected:
    NiNode* parent;
    unsigned int parentIndex;

public:
    NiTransform local;

protected:
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    void* userData;
    void* renderData;
    void* visibilityData;
    void* worldBoundData;
};

class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject*, bool);
};

class NiShadeProperty;

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    void* skinInstance;
    NiPointer<NiShadeProperty> alphaProperty;
    NiPointer<NiShadeProperty> shaderProperty;
};

class BSMultiStreamInstanceTriShape : public BSGeometry
{
public:
    BSMultiStreamInstanceTriShape(BSTriShape* prototype, unsigned int vertexFlags) throw(); // Q14: construction has no cleanup frame

    static void* operator new(size_t, unsigned int alignment) throw()
    {
        return MemoryManager::Instance().Allocate(0x1b0, alignment, true);
    }
};

class NiShadeProperty : public NiObjectNET
{
public:
    virtual unsigned int GetPropertyType() const;
    virtual void UpdateProperty(NiUpdateData&);
    virtual bool IsShaderProperty() const;
    virtual void* GetRenderPasses(BSGeometry*);
    virtual void* GetMaterial() const;
    virtual void SetupGeometry(BSGeometry*);
};

class BSShaderProperty : public NiShadeProperty
{
public:
    void SetFlag(unsigned int flag, bool enabled);
};

class BSDistantTreeShaderProperty : public BSShaderProperty
{
public:
    BSDistantTreeShaderProperty() throw(); // Q14: construction has no cleanup frame

    static void* operator new(size_t) throw()
    {
        return MemoryManager::Instance().Allocate(0x88, 0, false);
    }
};

class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
class BGSTerrainChunk;
class BGSTerrainManager;

// src: reasoned from terrain nodes' child links and tile coordinates
class BGSTerrainNode
{
    BGSTerrainNode* parent;
    BGSTerrainNode* southwest;
    BGSTerrainNode* southeast;
    BGSTerrainNode* northwest;
    BGSTerrainNode* northeast;
    BGSTerrainManager* manager;
    BGSTerrainChunk* terrainChunk;
    BGSDistantObjectBlock* objectBlock;
    BGSDistantTreeBlock* treeBlock;

public:
    int16_t cellX;
    int16_t cellY;
};

// src: PC_PDB_2019 BSTArray allocator and count layout
template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 map fields of the distant tree block
template <class Key, class Value>
struct DistantTreeMap
{
    struct Entry;
    Entry* entries;
    Entry* sentinel;
    Entry* freeEntry;
    uint64_t capacity;
    uint64_t freeCount;
    uint64_t nextFreeIndex;
};

// src: PC_PDB_2019 0x1407b00b0
class BGSDistantTreeBlock
{
public:
    void Attach();

private:
    struct InstanceData;
    struct TreeGroup
    {
        NiPointer<BSMultiStreamInstanceTriShape> shape;
        BSTArray<InstanceData> instances;
        unsigned int visibleCount;
        bool visible;
        uint8_t typeIndex;
    };

    struct TreeType
    {
        const char* modelPath;
        const char* texturePath;
        NiBound modelBound;
        BSTriShape* shape;
    };

    static TreeType* GetTreeType(unsigned int index);

    void SetupInstanceVB(TreeGroup& group);

    BSTArray<TreeGroup*> TreeGroups;
    DistantTreeMap<unsigned int, InstanceData*> InstanceMap;
    DistantTreeMap<unsigned int, TreeGroup*> NextGroup;
    BGSTerrainNode* pNode;
    bool bDoneLoading;
    bool bAttached;
    bool bAllVisible;

    static TreeType* DAT_145a1cbf0;
};

extern unsigned int DAT_145a1cc00;
extern const float DAT_142c86928;
extern NiShadeProperty* DAT_145a1cbe8;
extern NiNode* DAT_145a544b8;
extern NiAVObject* DAT_145a544c8;

inline BGSDistantTreeBlock::TreeType* BGSDistantTreeBlock::GetTreeType(unsigned int index)
{
    if (index >= DAT_145a1cc00)
        return DAT_145a1cbf0;
    return &DAT_145a1cbf0[index];
}

// src: reasoned from the thread-local allocation context
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedMemoryContext()
    {
        DAT_146a8c9c0 = previous;
    }

private:
    unsigned int previous;
};

// src: PC_PDB_2019 0x1407b00b0
void BGSDistantTreeBlock::Attach()
{
    NiUpdateData foobar, bar, foo;
    ScopedMemoryContext context(0x53);
    if (bDoneLoading && !bAttached)
    {
        for (unsigned int index = 0; index < TreeGroups.GetSize(); ++index)
        {
            TreeGroup& group = *TreeGroups[index];
            const TreeType* type = GetTreeType(group.typeIndex);
            BSMultiStreamInstanceTriShape* shape = new (16u) BSMultiStreamInstanceTriShape(type->shape, 0xe1);
            group.shape = shape;

            BGSTerrainNode* terrain = pNode;
            NiPoint3 translation;
            translation.x = static_cast<float>(terrain->cellX) * DAT_142c86928;
            translation.y = static_cast<float>(terrain->cellY) * DAT_142c86928;
            translation.z = 0.0f;
            shape = group.shape.get();
            shape->local.translate.x = translation.x;
            shape->local.translate.z = translation.z;
            shape->local.translate.y = translation.y;

            BSShaderProperty* shader = new BSDistantTreeShaderProperty;
            shader->SetFlag(0x24, true);
            SetupInstanceVB(group);

            shape = group.shape.get();
            if (shader)
                shader->SetupGeometry(shape);
            shape->shaderProperty = shader;
            group.shape->SetTreeRenderProperty(DAT_145a1cbe8);
            DAT_145a544b8->AttachChild(group.shape.get(), true);

            foobar.Reset();
            group.shape->Update(foobar);
            bar.Reset();
            DAT_145a544c8->Update(bar);
            foo.Reset();
            group.shape->Update(foo);
        }
        bAttached = true;
    }
}
}   // namespace f4m_1407b00b0

// @f4 0x1407b04b0
namespace f4m_1407b04b0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryScope {
  unsigned saved;
  MemoryScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 83; }
  ~MemoryScope() { DAT_146a8c9c0 = saved; }
};
class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual operator bool() const;
  virtual void Seek(ptrdiff_t);
  virtual size_t GetPosition() const;
  struct BufferInfo;
  virtual void GetBufferInfo(BufferInfo &);
  virtual size_t DoRead(void *, size_t);
  size_t m_uiAbsoluteCurrentPos;
  template <class T> void read(T &value) {
    m_uiAbsoluteCurrentPos += DoRead(&value, sizeof(value));
  }
};
struct NiPoint2 {
  float x, y;
  NiPoint2() {}
  NiPoint2(float fX, float fY) : x(fX), y(fY) {}
  NiPoint2 &operator-=(const NiPoint2 &r) { x -= r.x; y -= r.y; return *this; }
};
class BGSTerrainNode {
public:
  char pad00[0x48];
  short sCellX;
  short sCellY;
};
extern unsigned short FUN_141c94510(float afValue);
class BGSDistantTreeBlock {
public:
  struct InstanceData {
    unsigned uiFormID;
    unsigned short usX, usY, usZ;
    unsigned short usRotZ;
    unsigned short usScale;
    unsigned char ucFlags;
  };
  struct StoredInstanceData {
    NiPoint2 kPos;
    float fZ;
    float fRotZ;
    float fScale;
    unsigned uiFormID;
    unsigned uiPad;
    unsigned char ucFlags;
  };
  char pad00[0x78];
  BGSTerrainNode *pNode;
  void ClearTrees();
  void AddTree(unsigned uiType, const InstanceData &arInstance);
  void Read(NiBinaryStream &arInputFile);
};

static const float fCELL_SIZE = 4096.0f;
// src: PC_PDB_2019 0x1407b04b0
void BGSDistantTreeBlock::Read(NiBinaryStream &arInputFile) {
  MemoryScope scope;
  ClearTrees();
  unsigned uinumGroups = 0;
  arInputFile.read(uinumGroups);
  for (unsigned i = 0; i < uinumGroups; ++i) {
    unsigned uitype;
    arInputFile.read(uitype);
    unsigned uisize;
    arInputFile.read(uisize);
    for (unsigned j = 0; j < uisize; ++j) {
      StoredInstanceData stored_instance;
      arInputFile.read(stored_instance);
      stored_instance.kPos -= NiPoint2(pNode->sCellX * fCELL_SIZE, pNode->sCellY * fCELL_SIZE);
      InstanceData instance;
      instance.usX = FUN_141c94510(stored_instance.kPos.x);
      instance.usY = FUN_141c94510(stored_instance.kPos.y);
      instance.usZ = FUN_141c94510(stored_instance.fZ);
      instance.usScale = FUN_141c94510(stored_instance.fScale);
      instance.usRotZ = FUN_141c94510(stored_instance.fRotZ);
      instance.uiFormID = stored_instance.uiFormID;
      instance.ucFlags = stored_instance.ucFlags;
      AddTree(uitype, instance);
    }
  }
}
}   // namespace f4m_1407b04b0

// @f4 0x1407b0bb0
namespace f4m_1407b0bb0 {
// src: modding community, the intrusive scene object pointer.
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    operator T*() const { return object; }

    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement)
        {
            object = replacement;
            if (previous)
                previous->DecRefCount();
            if (replacement)
                replacement->IncRefCount();
        }
        return *this;
    }

private:
    T* object;
};

// src: modding community, the engine's resizable array.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t GetSize() const { return this->size; }

    void Clear()
    {
        T* items = static_cast<T*>(this->data);
        if (items)
        {
            if (this->size)
                DestructItems(items, this->size);

            this->Deallocate();
            this->size = 0;
        }
    }

private:
    static void DestructItems(T* items, uint32_t count)
    {
        size_t remaining = count;
        do
        {
            items->~T();
            ++items;
        } while (--remaining);
    }
};

// src: PC_PDB_2019 0x1407b0bb0
class BGSDistantTreeBlock
{
public:
    struct TreeType;
    static void DeallocateStaticData();
};

// src: PC_PDB_2019, the element type used by AddType.
struct BGSDistantTreeBlock::TreeType
{
    const char* modelPath;
    float width;
    float height;
    float centerX;
    float centerY;
    float textureWidth;
    float textureHeight;
    NiPointer<NiRefObject> renderResource;
};

class TESWorldSpace;

extern BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator> DAT_145a1cbf0;
extern NiPointer<NiRefObject> DAT_145a1cbe8;
extern NiPointer<NiRefObject> DAT_145a1cbe0;
extern TESWorldSpace* DAT_146732cd0;
extern bool DAT_145a1cbd4;

// src: reasoned name, restores the thread's allocation context on scope exit.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedMemoryContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x1407b0bb0
void BGSDistantTreeBlock::DeallocateStaticData()
{
    {
        const uint32_t distantTreeContext = 0x53;
        ScopedMemoryContext context(distantTreeContext);

        for (uint32_t index = 0; index < DAT_145a1cbf0.GetSize(); ++index)
            DAT_145a1cbf0[index].renderResource = nullptr;

        DAT_145a1cbf0.Clear();
        DAT_145a1cbe8 = nullptr;
        DAT_145a1cbe0 = nullptr;
    }

    DAT_146732cd0 = nullptr;
    DAT_145a1cbd4 = false;
}
}   // namespace f4m_1407b0bb0

// @f4 0x1407b0cf0
namespace f4m_1407b0cf0 {
extern __declspec(thread) int DAT_146a8c9c0;        // thread-local load marker

extern "C" unsigned char DAT_1438cc980[];          // MemoryManager cbuffer
extern "C" unsigned DAT_1438cce00;                 // MemoryManager uiinitFence
extern "C" unsigned char DAT_145a1cbd4;            // BGSDistantTreeBlock::bStaticDataLoaded

// NiTFlags<unsigned short>  // src: PDB 1.10.155
struct NiTFlagsU16
{
    NiTFlagsU16() {}
    NiTFlagsU16(unsigned short a) : Flags(a) {}
    unsigned short Flags;
};

class NiTexture : public NiRefObject
{
};

extern "C" NiTexture* DAT_146732cd0;               // BSDistantTreeShader::spTextureAtlas

// NiObjectNET  // src: PDB 1.10.155
class NiObjectNET : public NiRefObject
{
protected:
    NiObjectNET();
    char pad10[0x18];
};

class NiProperty : public NiObjectNET
{
};

// NiAlphaProperty  // src: PDB 1.10.155
class NiAlphaProperty : public NiProperty
{
public:
    __forceinline NiAlphaProperty() : m_uFlags(0xec), m_ucAlphaTestRef(0) {}

    NiTFlagsU16 m_uFlags;               // +0x28
     unsigned char  m_ucAlphaTestRef;     // +0x2a
};

// NiPointer<T>  // src: PDB 1.10.155
template <typename T>
struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}

    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pNew = rhs.m_pObject;
        if (m_pObject != pNew)
        {
            T* pOld = m_pObject;
            if (pNew != nullptr)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld != nullptr)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject != nullptr)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld != nullptr)
                pOld->DecRefCount();
        }
        return *this;
    }
};

extern "C" NiPointer<NiTexture> DAT_145a1cbe0;        // BGSDistantTreeBlock::spAtlasTexture
extern "C" NiPointer<NiAlphaProperty> DAT_145a1cbe8;   // BGSDistantTreeBlock::spSharedAlpha

// BSResource::Stream  // src: PDB 1.10.155
namespace BSResource
{
struct Stream;

// Slot 0 of the stream's vtable is its ref-count release.
struct StreamVTable
{
    void (__fastcall *release)(Stream* self, __int64 flags);
};

struct Stream
{
    StreamVTable* vtable;   // 0x00
    char pad0008[4];        // 0x08
    unsigned int uiFlags;   // 0x0C
};
}

// BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointerStream
{
    BSResource::Stream* pPtr;

    BSTSmartPointerStream() : pPtr(nullptr) {}
};

struct BSResourceNiBinaryStream
{
    char data[0x30];
};

// TESWorldSpace vtable order through slot 58  // src: PDB 1.10.155
class TESWorldSpace
{
public:
    virtual void v00() = 0; // +0x000
    virtual void v01() = 0; // +0x008
    virtual void v02() = 0; // +0x010
    virtual void v03() = 0; // +0x018
    virtual void v04() = 0; // +0x020
    virtual void v05() = 0; // +0x028
    virtual void v06() = 0; // +0x030
    virtual void v07() = 0; // +0x038
    virtual void v08() = 0; // +0x040
    virtual void v09() = 0; // +0x048
    virtual void v10() = 0; // +0x050
    virtual void v11() = 0; // +0x058
    virtual void v12() = 0; // +0x060
    virtual void v13() = 0; // +0x068
    virtual void v14() = 0; // +0x070
    virtual void v15() = 0; // +0x078
    virtual void v16() = 0; // +0x080
    virtual void v17() = 0; // +0x088
    virtual void v18() = 0; // +0x090
    virtual void v19() = 0; // +0x098
    virtual void v20() = 0; // +0x0a0
    virtual void v21() = 0; // +0x0a8
    virtual void v22() = 0; // +0x0b0
    virtual void v23() = 0; // +0x0b8
    virtual void v24() = 0; // +0x0c0
    virtual void v25() = 0; // +0x0c8
    virtual void v26() = 0; // +0x0d0
    virtual void v27() = 0; // +0x0d8
    virtual void v28() = 0; // +0x0e0
    virtual void v29() = 0; // +0x0e8
    virtual void v30() = 0; // +0x0f0
    virtual void v31() = 0; // +0x0f8
    virtual void v32() = 0; // +0x100
    virtual void v33() = 0; // +0x108
    virtual void v34() = 0; // +0x110
    virtual void v35() = 0; // +0x118
    virtual void v36() = 0; // +0x120
    virtual void v37() = 0; // +0x128
    virtual void v38() = 0; // +0x130
    virtual void v39() = 0; // +0x138
    virtual void v40() = 0; // +0x140
    virtual void v41() = 0; // +0x148
    virtual void v42() = 0; // +0x150
    virtual void v43() = 0; // +0x158
    virtual void v44() = 0; // +0x160
    virtual void v45() = 0; // +0x168
    virtual void v46() = 0; // +0x170
    virtual void v47() = 0; // +0x178
    virtual void v48() = 0; // +0x180
    virtual void v49() = 0; // +0x188
    virtual void v50() = 0; // +0x190
    virtual void v51() = 0; // +0x198
    virtual void v52() = 0; // +0x1a0
    virtual void v53() = 0; // +0x1a8
    virtual void v54() = 0; // +0x1b0
    virtual void v55() = 0; // +0x1b8
    virtual void v56() = 0; // +0x1c0
    virtual unsigned int GetFormEditorIDLength() = 0; // +0x1d0 - 8 = slot 57
    virtual const char* GetFormEditorID() = 0;         // +0x1d0 slot 58
};

// BGSDistantTreeBlock  // src: PDB 1.10.155
class BGSDistantTreeBlock
{
public:
    static void AllocateStaticData(TESWorldSpace* apWorld);  // src: PC_PDB_2019 0x1407b0cf0
};

void FUN_1407cad80(char* apFileName, unsigned aSize, const char* apEditorID);  // BGSTerrainUtils::BuildTreeTypeListFileName
void FUN_1407cad50(char* apFileName, unsigned aSize, const char* apEditorID);  // BGSTerrainUtils::BuildTreeTextureFileName
int FUN_141b7d440(const char* apName, BSTSmartPointerStream* arStream, bool abFlag, void* apExtra);  // BSResource::GetOrCreateStream
void FUN_141c963b0(const char* apName, NiPointer<NiTexture>* arTexture, bool abA, bool abB, int aiReadLevel, bool abC, bool abD, bool abE);  // BSTextureDB::Demand
void FUN_141b93840(BSResourceNiBinaryStream* self, BSTSmartPointerStream* stream, bool abA, bool abB);  // BSResourceNiBinaryStream::BSResourceNiBinaryStream
void FUN_1407b0670(BSResourceNiBinaryStream* stream);  // BGSDistantTreeBlock::ReadTypes
void FUN_141b0f450(void* buffer, void* fence);  // MemoryManager::UpdateInitState
void* FUN_141b0efd0(void* pool, unsigned size, int align, bool clear);  // MemoryManager::Allocate
void FUN_141b93a00(BSResourceNiBinaryStream* stream);  // BSResourceNiBinaryStream::~BSResourceNiBinaryStream

// Saves the thread-local allocation tag on construction.
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int aTag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aTag; }
};

void BGSDistantTreeBlock::AllocateStaticData(TESWorldSpace* apWorld)  // src: PC_PDB_2019 0x1407b0cf0
{
    AllocationTagScope scope(0x53);

    char ptypesFile[272];
    FUN_1407cad80(ptypesFile, 0x104, apWorld->GetFormEditorID());

    BSTSmartPointerStream spstream;
    if (FUN_141b7d440(ptypesFile + 5, &spstream, false, nullptr) == 0)
    {
        char ptextureAtlas[272];
        FUN_1407cad50(ptextureAtlas, 0x104, apWorld->GetFormEditorID());

        NiPointer<NiTexture> sptex;
        FUN_141c963b0(ptextureAtlas, &sptex, true, false, 3, false, true, true);

        DAT_145a1cbe0 = sptex;
        DAT_146732cd0 = DAT_145a1cbe0.m_pObject;
        if (DAT_145a1cbe0.m_pObject != nullptr)
        {
            BSResourceNiBinaryStream nibinaryStream;
            FUN_141b93840(&nibinaryStream, &spstream, true, false);
            FUN_1407b0670(&nibinaryStream);

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

            void* pMem = FUN_141b0efd0(DAT_1438cc980, 0x30, 0, false);
            NiAlphaProperty* pAlpha;
            if (pMem != nullptr)
                pAlpha = new (pMem) NiAlphaProperty;
            else
                pAlpha = nullptr;

            DAT_145a1cbe8 = pAlpha;
            DAT_145a1cbe8.m_pObject->m_uFlags.Flags |= 0x200;
            DAT_145a1cbe8.m_pObject->m_uFlags.Flags &= ~1u;
            DAT_145a1cbe8.m_pObject->m_ucAlphaTestRef = 0x80;
            NiAlphaProperty* pSharedAlpha = DAT_145a1cbe8.m_pObject;
            pSharedAlpha->m_uFlags.Flags &= 0xf3ff;
            pSharedAlpha->m_uFlags.Flags |= 0x1000;

            FUN_141b93a00(&nibinaryStream);
        }

        NiTexture* pRelease = sptex.m_pObject;
        if (pRelease != nullptr)
            pRelease->DecRefCount();
    }

    BSResource::Stream* pStream = spstream.pPtr;
    DAT_145a1cbd4 = 1;
    if (pStream != nullptr)
    {
        unsigned int flags = pStream->uiFlags;
        unsigned int expected;
        unsigned int desired;
        do
        {
            expected = flags;
            desired = flags - 0x1000u;
            flags = (unsigned int)_InterlockedCompareExchange(
                (long*)&pStream->uiFlags, (long)desired, (long)expected);
        } while (flags != expected);

        if ((desired & 0xFFFFF000u) == 0)
            pStream->vtable->release(pStream, 1);
    }

    DAT_146a8c9c0 = scope.saved;
}
}   // namespace f4m_1407b0cf0
