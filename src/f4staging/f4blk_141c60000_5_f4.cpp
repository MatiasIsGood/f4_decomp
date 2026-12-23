// src/f4staging/f4blk_141c60000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "NiPoint3.h"

// @f4 0x141c65420
namespace f4m_141c65420 {
class NiCloningProcess;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            long lCount = _InterlockedDecrement(&m_pObject->m_uiRefCount);
            if (lCount == 0)
                m_pObject->DeleteThis();
        }
    }

    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiObjectNET : public NiObject {
};

class NiAVObject : public NiObjectNET {
};

// Gamebryo array: vtable, element block, max size, size, first empty slot, grow-by.
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiPSysModifier : public NiObject {
public:
    void CopyMembers(NiPSysModifier* pkDest, NiCloningProcess& kCloning);

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
};

class NiPSysMeshUpdateModifier : public NiPSysModifier {
public:
    void CopyMembers(NiPSysMeshUpdateModifier* pkDest, NiCloningProcess& kCloning);
    void SetMeshAt(unsigned int uiIndex, NiAVObject* pkMesh, NiPointer<NiAVObject>& spOldMesh);

    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

// src: PC_PDB_2019 0x141c65420
void NiPSysMeshUpdateModifier::CopyMembers(NiPSysMeshUpdateModifier* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifier::CopyMembers(pkDest, kCloning);

    for (unsigned int ui = 0; ui < m_kMeshes.GetSize(); ui++) {
        NiAVObject* pkMesh = m_kMeshes.GetAt(ui).m_pObject;
        if (pkMesh) {
            NiAVObject* pkClone = static_cast<NiAVObject*>(pkMesh->CreateClone(kCloning));
            NiPointer<NiAVObject> spobject;
            pkDest->SetMeshAt(ui, pkClone, spobject);
        }
    }
}
}   // namespace f4m_141c65420

// @f4 0x141c65500
namespace f4m_141c65500 {
// src: PDB 1.10.155 (NiPointer: the member m_pObject and the member Acquire; the constructors, assignment and destructor are the library's usual bodies)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject) {
            T* pkPrevious = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            if (pkPrevious)
                pkPrevious->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }

    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }

    T* m_pObject;
};

// src: RTTI (NiObject)
class NiObject : public NiRefObject {
};
// src: RTTI (NiAVObject)
class NiAVObject : public NiObject {
};

// src: RTTI (NiTNewInterface)
template <class T>
class NiTNewInterface {
};

// src: PDB 1.10.155 (NiTArray: m_pBase, m_usMaxSize, m_usSize, m_usESize, m_usGrowBy and the methods SetSize, SetAt, AddFirstEmpty; bodies are the library's usual ones)
template <class T, class Interface>
class NiTArray {
public:
    virtual ~NiTArray();
    void SetSize(unsigned int auiMaxSize);                 // 0x141c5c390 (BSTriShape instance)
    void SetAt(unsigned int auiIndex, const T& arElement)
    {
        static const T kNull(0);
        if (auiIndex >= m_usSize) {
            m_usSize = auiIndex + 1;
            if (arElement != kNull)
                m_usESize++;
        } else if (arElement != kNull) {
            if (m_pBase[auiIndex] == kNull)
                m_usESize++;
        } else {
            if (m_pBase[auiIndex] != kNull)
                m_usESize--;
        }
        m_pBase[auiIndex] = arElement;
    }
    unsigned int AddFirstEmpty(const T& arElement)
    {
        if (arElement == T(0))
            return 0xffffffff;
        for (unsigned short i = 0; i < m_usSize; i++) {
            if (m_pBase[i] == T(0)) {
                m_pBase[i] = arElement;
                m_usESize++;
                return i;
            }
        }
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(m_usGrowBy + uiIndex);
        SetAt(uiIndex, arElement);
        return uiIndex;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (NiTObjectArray: NiTArray's derived array)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

// src: PDB 1.10.155 (BSStreamHeader: uiVersion first; size 0x1c8)
struct BSStreamHeader {
    unsigned int uiVersion;
    unsigned char unknown004[0x1c4];
};

// src: PDB 1.10.155 (NiStream: m_BSStreamHeader at +0x8)
class NiStream {
public:
    virtual ~NiStream();
    unsigned int GetNumberOfLinkIDs();
    NiObject* GetObjectFromLinkID();

    BSStreamHeader m_BSStreamHeader;
};

extern unsigned int DAT_145c08ed8;
extern NiPointer<NiAVObject> DAT_145c08ed0;
void FUN_142bfdfb0();
extern "C" int atexit(void (*)(void));

// src: PDB 1.10.155 (NiTArray::SetAt, the instance for NiPointer<NiAVObject>: the template's body, its static written out)
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
template <>
inline void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::SetAt(unsigned int auiIndex, const NiPointer<NiAVObject>& arElement)
{
    if (!(DAT_145c08ed8 & 1)) {
        unsigned int uiGuard = DAT_145c08ed8 | 1;
        DAT_145c08ed0.m_pObject = 0;
        DAT_145c08ed8 = uiGuard;
        atexit(FUN_142bfdfb0);
    }
    if (auiIndex >= m_usSize) {
        m_usSize = auiIndex + 1;
        if (arElement != DAT_145c08ed0)
            m_usESize++;
    } else if (arElement != DAT_145c08ed0) {
        if (m_pBase[auiIndex] == DAT_145c08ed0)
            m_usESize++;
    } else {
        if (m_pBase[auiIndex] != DAT_145c08ed0)
            m_usESize--;
    }
    m_pBase[auiIndex] = arElement;
}

// src: PDB 1.10.155 (NiPSysModifier: size 0x30)
class NiPSysModifier {
public:
    virtual ~NiPSysModifier();
    virtual void LinkObject(NiStream& kStream);
    unsigned char unknown08[0x28];
};

// src: PDB 1.10.155 (NiPSysMeshUpdateModifier: m_kMeshes at +0x30)
class NiPSysMeshUpdateModifier : public NiPSysModifier {
public:
    void FUN_141c65500(NiStream& kStream);   // LinkObject (src: PDB 1.10.155); the shared map has no name for this address

    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

// src: PC_PDB_2019 0x141c65500
void NiPSysMeshUpdateModifier::FUN_141c65500(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);
    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    m_kMeshes.SetSize(uiSize);
    for (unsigned int i = 0; i < uiSize; i++)
        m_kMeshes.SetAt(i, static_cast<NiAVObject*>(kStream.GetObjectFromLinkID()));
}
}   // namespace f4m_141c65500

// @f4 0x141c65800
namespace f4m_141c65800 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// Inferred name for the thread's allocation context guard.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
private:
    uint32_t previous;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
private:
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject {};
class NiParticleSystem;
class NiPSysModifier : public NiObject
{
protected:
    NiPSysModifier();
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiAVObject;
template<class T> class NiPointer { T* m_pObject; };

template<class T> class NiTNewInterface
{
public:
    static T* Allocate(unsigned int count);
};

template<class T, class Allocator> class NiTArray
{
public:
    NiTArray(unsigned int maxSize, unsigned int growBy)
        : m_usMaxSize(static_cast<unsigned short>(maxSize)), m_usSize(0), m_usESize(0), m_usGrowBy(static_cast<unsigned short>(growBy))
    {
        m_pBase = m_usMaxSize ? Allocator::Allocate(m_usMaxSize) : 0;
    }
    virtual ~NiTArray();
private:
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
public:
    NiTObjectArray(unsigned int maxSize = 0, unsigned int growBy = 1)
        : NiTArray<T, NiTNewInterface<T> >(maxSize, growBy) {}
    virtual ~NiTObjectArray();
};

class NiPSysMeshUpdateModifier : public NiPSysModifier
{
public:
    static NiObject* CreateObject();
private:
    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

// src: PC_PDB_2019 0x141c65800
NiObject* NiPSysMeshUpdateModifier::CreateObject()
{
    MemoryContextScope context(62);
    return new NiPSysMeshUpdateModifier;
}
}   // namespace f4m_141c65800

// @f4 0x141c658d0
namespace f4m_141c658d0 {
struct Object;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	void** pVtable30;
	unsigned __int64 u38;
	unsigned int u40;
	unsigned int u44;
};

extern void* DAT_142e27ab8[];
extern void* DAT_142e14800[];
void FUN_141c651d0(Object*, const BSFixedString&, unsigned int);

Object* FUN_141c658d0(Object* apThis, const char* apArg1)
{
	FUN_141c651d0(apThis, BSFixedString(apArg1), 0x1964);
	apThis->pVtable = DAT_142e27ab8;
	apThis->u40 = 0;
	apThis->pVtable30 = DAT_142e14800;
	apThis->u44 = 0x10000;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_141c658d0

// @f4 0x141c65b30
namespace f4m_141c65b30 {
class NiObject;
extern void FUN_1401952f0(void *table);
extern void FUN_140195230(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  FUN_140195230(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  FUN_1401952f0(this);
}

extern const unsigned char DAT_1436d8ca8[];
extern const unsigned char DAT_1436d8cac[];
extern unsigned DAT_145c08ea0;
extern unsigned char DAT_1438488fc;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(DAT_1436d8ca8), m_kProcessMap(DAT_1436d8cac),
        m_eCopyType(DAT_145c08ea0), m_cAppendChar(DAT_1438488fc) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

class NiNode;
class BSFadeNode;
class BSDynamicTriShape;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
struct PerformOpFunc;
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *old = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (m_pObject != rhs.m_pObject) {
      T *old = m_pObject;
      m_pObject = rhs.m_pObject;
      if (m_pObject)
        m_pObject->IncRefCount();
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  bool operator!() const { return m_pObject == 0; }
  T *operator->() const { return m_pObject; }
};
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody();
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &a_cloning);
  virtual void PostLinkObject(NiStream &a_stream);
  virtual bool StreamCanSkip();
  virtual const NiRTTI *GetStreamableRTTI();
  virtual unsigned GetBlockAllocationSize() const;
  virtual NiObjectGroup *GetGroup() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiControllerManager *IsNiControllerManager();
  NiObject *Clone(NiCloningProcess &);
};
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &a_data);
  virtual void PerformOp(PerformOpFunc &a_operation);
  virtual void AttachProperty(NiAlphaProperty *a_prop);
  virtual void SetMaterialNeedsUpdate(bool);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void SetAppCulled(bool a_appCulled);
  virtual NiAVObject *GetObjectByName(const BSFixedString &a_name);
  virtual void SetSelectiveUpdateFlags(bool &a_selectiveUpdate,
                                       bool a_selectiveUpdateTransforms,
                                       bool &a_rigid);
  virtual void UpdateDownwardPass(NiUpdateData &a_data, unsigned a_flags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &a_data,
                                          unsigned a_flags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &a_data, unsigned a_flags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *a_data);
  virtual void UpdateTransformAndBounds(NiUpdateData &a_data);
  virtual void UpdateTransforms(NiUpdateData &a_data);
  virtual void PreAttachUpdate(NiNode *a_eventualParent, NiUpdateData &a_data);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &a_culler);
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *a_child, bool a_firstAvail);
  virtual void InsertChildAt(unsigned index, NiAVObject *a_child);
  virtual void DetachChild(NiAVObject *a_child);
  virtual void DetachChild(NiAVObject *a_child,
                           NiPointer<NiAVObject> &a_avObject);
  virtual void DetachChildAt(unsigned index);
  virtual void DetachChildAt(unsigned index, NiPointer<NiAVObject> &a_avObject);
  virtual void SetAt(unsigned index, NiAVObject *a_child);
  virtual void SetAt(unsigned index, NiAVObject *a_child,
                     NiPointer<NiAVObject> &a_avObject);
  virtual void UpdateUpwardPass(NiUpdateData &a_data);
};

class NiTimeController {
public:
  static void StartAnimations(NiObjectNET *, float);
};
template <class T> class NiTNewInterface;
template <class T> class NiTMallocInterface;
template <class T, class Alloc> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usESize, m_usCount, m_usGrowBy;
  T RemoveEnd();
  T &operator[](unsigned index) { return m_pBase[index]; }
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T>> {};
class NiParticleInfo {
public:
  NiPoint3 m_kVelocity;
  float m_fAge, m_fLifeSpan, m_fLastUpdate;
  unsigned short m_usGeneration, m_usCode;
  short sSubTexFrame, sSubTexFrameCount;
};
class NiPSysData {
public:
  char m_particleData[0x90];
  NiParticleInfo *m_pkParticleInfo;
  float *m_pfRotationSpeeds;
  unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
  char m_particleState[12];
};
class NiMeshPSysData : public NiPSysData {
public:
  NiPointer<NiNode> m_spParticleMeshes;
  __forceinline void RemoveFromPool(unsigned uiGeneration,
                                    NiPointer<NiAVObject> &aspAVObject) {
    if (uiGeneration >= m_kPools.m_usESize || !m_kPools[uiGeneration]) {
      aspAVObject = static_cast<NiAVObject *>(0);
    } else {
      aspAVObject = m_kPools[uiGeneration]->RemoveEnd();
    }
  }
  bool m_bFillPoolsOnLoad;
  unsigned m_uiDefaultPoolSize;
  NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>> *> m_kPools;
};
class NiPSysMeshUpdateModifier {
public:
  virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
  char m_modifierState[0x28];
  NiTObjectArray<NiPointer<NiAVObject>> m_kMeshes;
};

// src: PC_PDB_2019 0x141c65b30
void NiPSysMeshUpdateModifier::Initialize(NiPSysData *pkData,
                                          unsigned short usNewParticle,
                                          NiPoint3 *) {
  NiMeshPSysData *meshData = static_cast<NiMeshPSysData *>(pkData);
  unsigned short generation =
      pkData->m_pkParticleInfo[usNewParticle].m_usGeneration;
  if (generation >= m_kMeshes.m_usESize)
    generation = m_kMeshes.m_usESize - 1;
  NiPointer<NiAVObject> mesh;
  meshData->RemoveFromPool(generation, mesh);
  if (!mesh) {
    NiCloningProcess cloningProcess(1.0f);
    mesh =
        static_cast<NiAVObject *>(m_kMeshes[generation]->Clone(cloningProcess));
  }
  mesh->SetAppCulled(true);
  NiTimeController::StartAnimations(mesh, 0.0f);
  meshData->m_spParticleMeshes->SetAt(usNewParticle, mesh);
}
}   // namespace f4m_141c65b30
