// src/f4staging/f4blk_142830000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <functional>

// @f4 0x1428350f0
namespace f4m_1428350f0 {
class NiRTTI;
class NiCloningProcess;

class NiRefObject {
public:
  virtual ~NiRefObject() throw();
  virtual void DeleteThis() throw();
  long m_uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() throw() {
    unsigned int uiRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (uiRefCount == 0)
      DeleteThis();
  }
};

class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const throw();
  NiObject *Clone(NiCloningProcess &kCloning) throw();
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() throw() : m_pObject(0) {}
  NiPointer &operator=(T *pObject) throw() {
    T *previous = m_pObject;
    if (previous != pObject) {
      if (pObject)
        pObject->IncRefCount();
      m_pObject = pObject;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return m_pObject; }
  T *operator->() const throw() { return m_pObject; }
};

class BSShaderProperty : public NiObject {
public:
  char pad10[0xe2 - 0x10];
  unsigned short usInstanced;
};
extern NiRTTI DAT_146721908;

class BSGeometry : public NiObject {
public:
  char pad10[0x138 - 0x10];
  NiPointer<BSShaderProperty> spShaderProperty;
};

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &other) throw() {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};

extern void FUN_1401952f0(void *self) throw();
extern void FUN_140195230(void *self) throw();
extern char DAT_1436d8ca8;
extern char DAT_1436d8cac;
extern unsigned DAT_145c08ea0;
extern unsigned char DAT_1438488fc;
extern const NiPoint3 DAT_1438487d0;
struct CloneMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  CloneMap() throw() : size(0), free(0), good(0), sentinel(&DAT_1436d8ca8), entries(0) {}
  ~CloneMap() throw() { FUN_140195230(this); }
};
struct ProcessedMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  ProcessedMap() throw()
      : size(0), free(0), good(0), sentinel(&DAT_1436d8cac), entries(0) {}
  ~ProcessedMap() throw() { FUN_1401952f0(this); }
};
class NiCloningProcess {
public:
  void *pad;
  CloneMap cloneMap;
  void *pad2;
  ProcessedMap processMap;
  unsigned copyType;
  unsigned char appendChar;
  NiPoint3 scale;
  NiCloningProcess() throw() : copyType(DAT_145c08ea0), appendChar(DAT_1438488fc) {
    scale = DAT_1438487d0;
  }
};

extern void FUN_141b10fd0(BSTArrayHeapAllocator *self) throw();
extern void FUN_141b10d00(BSTArrayBase *self) throw();

namespace NVFlex {
class DebrisInstanceData;
class DebrisInstanceNode;

class DebrisInstanceDataOwner {
public:
  DebrisInstanceDataOwner() throw();
  virtual ~DebrisInstanceDataOwner() throw();
  char pad8[0x138 - 8];
  NiPointer<BSShaderProperty> spShaderProperty;
  char pad140[0x158 - 0x140];
  unsigned char ucType;
  char pad159[0x180 - 0x159];
};

struct InstanceNodeArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
  InstanceNodeArray() throw() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
  }
};

class DebrisInstanceGroup : public DebrisInstanceDataOwner {
public:
  DebrisInstanceGroup(BSGeometry *geom);
  virtual ~DebrisInstanceGroup() throw();
  NiPointer<DebrisInstanceData> m_visibleInstances;
  NiPointer<BSGeometry> m_geometry;
  InstanceNodeArray m_instanceNodes;
};

// src: PC_PDB_2019 0x1428350f0
DebrisInstanceGroup::DebrisInstanceGroup(BSGeometry *geom) {
  ucType = 14;
  NiCloningProcess cloningProcess;
  m_geometry = static_cast<BSGeometry *>(geom->Clone(cloningProcess));
  BSShaderProperty *property = m_geometry->spShaderProperty;
  spShaderProperty = property;
  if (property && property->GetRTTI() == &DAT_146721908)
    property->usInstanced = 1;
}
}
}   // namespace f4m_1428350f0

// @f4 0x142835e10
namespace f4m_142835e10 {
// BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c6b140[];
extern const void* DAT_142c496c8[];

struct NiMatrix3 {
    float entry[3][4];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiProperty;

// A scene graph object: reference counted, named, placed.  src: PC_PDB_2019 (NiAVObject layout)
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// The children of a node.  src: PC_PDB_2019 (NiTObjectArray layout)
class Unknown142835e10ChildArray {
public:
    virtual ~Unknown142835e10ChildArray();

    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// A piece of debris to draw.  src: PC_PDB_2019 (NVFlex::DebrisData layout)
struct Unknown142835e10Debris {
    NiMatrix3 transform;
    NiMatrix3 previousTransform;
    float uvOffset[2];
    float uvScale[2];
    float specular[4];
    float emissive[4];
};

// A node of one piece of debris.  src: PC_PDB_2019 (NVFlex::DebrisInstanceNode layout)
class Unknown142835e10Node : public NiAVObject {
public:
    Unknown142835e10ChildArray m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
    uint64_t m_key;
    NiAVObject* m_geom;
    Unknown142835e10Debris m_data;
    bool m_initialUpdate;
};

// Holds a reference to a node.
class Unknown142835e10Ptr {
public:
    Unknown142835e10Ptr(Unknown142835e10Node* object) : object(object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~Unknown142835e10Ptr()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    Unknown142835e10Node* object;
};

// A position in a BSTArray of node references, kept in memory.
class Unknown142835e10Iterator {
public:
    explicit Unknown142835e10Iterator(Unknown142835e10Node** item) : item(item) {}
    Unknown142835e10Node*& operator*() const { return *item; }
    Unknown142835e10Node**& Get() { return item; }
    Unknown142835e10Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown142835e10Iterator& other) const { return item != other.item; }

    Unknown142835e10Node** item;
};

// A BSTArray of node references on the heap allocator.
class Unknown142835e10NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown142835e10Iterator begin()
    {
        Unknown142835e10Node** first = nullptr;
        if (size) {
            first = static_cast<Unknown142835e10Node**>(data);
        }
        return Unknown142835e10Iterator(first);
    }
    Unknown142835e10Iterator end()
    {
        Unknown142835e10Node** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown142835e10Node**>(data) + size;
        }
        return Unknown142835e10Iterator(last);
    }
};

// The heap block of an aligned BSTArray.  src: RTTI (BSTAlignedHeapArrayAllocator<16>::Allocator)
class Unknown142835e10Allocator {
public:
    void* data;
    uint32_t capacity;
};

// A BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor, its vtable set by hand.
struct Unknown142835e10Functor {
    const void* const* vtable;
    Unknown142835e10Allocator* allocator;
};

class Unknown142835e10DebrisArray;

// BSTArray<NVFlex::DebrisData, ...>::ConstructItems  src: f4decomp_symbols.json
void FUN_142836970(Unknown142835e10DebrisArray* array, uint32_t index, uint32_t count, const Unknown142835e10Debris& item);

// A BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>.
class Unknown142835e10DebrisArray : public Unknown142835e10Allocator, public BSTArrayBase {
public:
    void Add(const Unknown142835e10Debris& item)
    {
        Unknown142835e10Functor functor;
        functor.vtable = DAT_142c6b140;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown142835e10Debris));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            FUN_142836970(this, index, 1, item);
        }
    }
};

// A geometry that owns a pool of debris instance data.
// src: PC_PDB_2019 (BSGeometry, NVFlex::DebrisInstanceDataOwner layouts: 384 bytes)
class Unknown142835e10DataOwner : public NiAVObject {
public:
    NiBound kModelBound;
    NiProperty* spProperties[2];
    void* spSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    uint8_t ucType;
    bool Registered;
    Unknown142835e10NodeArray m_instanceDataPool;
};

// A group of debris pieces drawn together.  src: PC_PDB_2019 (NVFlex::DebrisInstanceGroup layout)
class Unknown142835e10Group : public Unknown142835e10DataOwner {
public:
    // The owner part is 16-byte aligned (384 bytes), so this starts at 0x180.
    __declspec(align(16)) NiAVObject* m_visibleInstances;
    NiAVObject* m_geometry;
    Unknown142835e10NodeArray m_instanceNodes;
};

// A lambda of the group: collects the debris data of every node the filter accepts.
struct Unknown142835e10Lambda {
    Unknown142835e10Group* group;
    const std::function<bool(Unknown142835e10Node&)>* filter;

    void FUN_142835e10(Unknown142835e10DebrisArray& instances) const;
};

void Unknown142835e10Lambda::FUN_142835e10(Unknown142835e10DebrisArray& instances) const
{
    for (auto& node : group->m_instanceNodes) {
        Unknown142835e10Ptr held(node);
        if (held.object) {
            if ((*filter)(*held.object)) {
                instances.Add(held.object->m_data);
            }
        }
    }
}
}   // namespace f4m_142835e10
