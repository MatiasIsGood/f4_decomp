// src/f4staging/f4blk_1401d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>

// @f4 0x1401dc830
namespace f4m_1401dc830 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
class NiMemObject {
public:
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
};

class NiRefObject : public NiMemObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer &operator=(T *rhs) {
    if (ptr != rhs) {
      T *old = ptr;
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

class NiCamera : public NiRefObject {
public:
  NiCamera();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 16, true);
  }
  char cameraData[0x1a0 - 0x10];
};
class NiNode : public NiRefObject {
public:
  NiNode(unsigned);
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 16, true);
  }

  char nodeData[0x140 - sizeof(NiRefObject)];
  void AttachChild(NiCamera *camera, bool first) {
    typedef void (*Attach)(NiNode *, NiCamera *, bool);
    (*reinterpret_cast<Attach **>(this))[58](this, camera, first);
  }
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 DAT_145c08da0;
class TESCamera;
class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  bool inputEventHandlingEnabled;
  BSInputEventUser() : inputEventHandlingEnabled(true) {}
};

struct BSIntrusiveRefCounted {
  long refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
  TESCamera *camera;
  unsigned id;
  TESCameraState(TESCamera *owner, unsigned state) : camera(owner), id(state) {}
};
class TESCamera {
public:
  TESCamera();
  virtual ~TESCamera();
  char cameraTransform[0x18];
  NiPointer<NiNode> spCameraRoot;
  char cameraState[0x10];
  void SetCameraState(TESCameraState *);
};
class LocalMapCamera : public TESCamera {
public:
  LocalMapCamera();
  virtual ~LocalMapCamera();
  void SetZRotation(float);
  class DefaultState : public TESCameraState, public NiMemObject {
  public:
    virtual ~DefaultState();
    NiPoint3 InitialPosition, Translation;
    float fZoom, fMinFrustumHalfWidth, fMinFrustumHalfHeight;
    DefaultState(TESCamera *c)
        : TESCameraState(c, 0), InitialPosition(DAT_145c08da0),
          Translation(DAT_145c08da0), fZoom(1), fMinFrustumHalfWidth(0),
          fMinFrustumHalfHeight(0) {}
  };
  NiPoint3 MaxExtent, MinExtent;
  struct StatePtr {
    DefaultState *ptr;
    StatePtr() : ptr(0) {}
  } spDefaultState;
  NiPointer<NiCamera> spCamera;
  float fZRotation;
};
// src: PC_PDB_2019 0x1401dc830
LocalMapCamera::LocalMapCamera()
    : MaxExtent(DAT_145c08da0), MinExtent(DAT_145c08da0), fZRotation(0) {

  spCamera = new NiCamera;
  spCameraRoot = new NiNode(1);
  spCameraRoot->AttachChild(spCamera.ptr, true);
  SetZRotation(fZRotation);
  DefaultState *state = new DefaultState(this);
  DefaultState *old = spDefaultState.ptr;
  if (state != old) {
    if (state)
      _InterlockedIncrement(&state->refCount);
    spDefaultState.ptr = state;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  SetCameraState(spDefaultState.ptr);
}
}   // namespace f4m_1401dc830

// @f4 0x1401dcab0
namespace f4m_1401dcab0 {
// Gamebryo's reference-counted base: a vtable and a count.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

// A counted pointer to a Gamebryo object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            long count = _InterlockedDecrement(&held->refCount);
            if (count == 0) {
                held->DeleteThis();
            }
        }
    }
    T* object;
};

// An object counted by the engine's intrusive count at +0x10.  src: reasoned
class RefCountedObject {
public:
    virtual ~RefCountedObject();
    void* unk08;
    long refCount;
};

// A pointer that holds one count of a RefCountedObject.  src: reasoned
template <class T>
class CountedPointer {
public:
    ~CountedPointer()
    {
        T* held = object;
        if (held) {
            long count = _InterlockedDecrement(&held->refCount);
            if (count == 0) {
                delete held;
            }
        }
    }
    T* object;
};

class NiCamera;

// A camera that the game drives.  src: RTTI
class TESCamera {
public:
    // TESCamera::~TESCamera  // src: PC_PDB_2019 0x14082e6b0
    virtual ~TESCamera();
    uint8_t pad008[0x48];  // src: reasoned (the base's fields)
};

// The camera of the Pip-Boy's local map.  src: RTTI
class LocalMapCamera : public TESCamera {
public:
    // src: PC_PDB_2019 0x1401dcab0
    ~LocalMapCamera();

    CountedPointer<RefCountedObject> unk50;  // src: reasoned (+0x50)
    NiPointer<NiCamera> camera;              // src: reasoned (+0x58)
};

class NiCamera : public NiRefObject {
};

LocalMapCamera::~LocalMapCamera()
{
}
}   // namespace f4m_1401dcab0

// @f4 0x1401dcde0
namespace f4m_1401dcde0 {
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
    NiPlane();
};
class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
    NiFrustum(float,float,float,float,float,float,bool);
};
class NiFrustumPlanes {
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes, m_uiBasePlaneStates;
    unsigned int m_Pad[2];
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
};
class NiVisibleArray;
class NiCamera;
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
    NiFrustumPlanes kCustomCullPlanes;
    bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess, bCustomCullPlanes;
    NiCullingProcess(NiVisibleArray* pkVisibleSet);
};
class NiAccumulator {
public:
 virtual ~NiAccumulator();virtual void DeleteThis();long m_uiRefCount;
 void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
 void DecRefCount() { unsigned int refs=_InterlockedDecrement(&m_uiRefCount);if(refs==0)DeleteThis(); }
};
template<class T> class NiPointer {
public:
 T* pObject;
 NiPointer():pObject(0) {}
 ~NiPointer() { T* object=pObject;if(object)object->DecRefCount(); }
 NiPointer& operator=(T* object) { T* old=pObject;if(old!=object) { if(object)object->IncRefCount();pObject=object;if(old)old->DecRefCount(); }return *this; }
 T* operator->() const { return pObject; }
};
class NiNode;class NiTexture;
struct MapTraits {};struct MapHashPolicy {};
class RoomMapKernel : public MapTraits,public MapHashPolicy {public: unsigned int uiSize,uiFree,uiLastFree;void* pTerminator;};
struct RoomMapAllocator {};
class RoomScatterTable : public RoomMapKernel,public RoomMapAllocator {public:void* pTable;};
struct RoomHashMapTraits {};
class RoomMap : public RoomHashMapTraits,public RoomScatterTable {};
class BSPortalGraphEntry;class BSCompoundFrustum;
class BSCullingProcess : public NiCullingProcess {
public:
 enum BSCPCullingType { CULLTYPE_MAP=3 };
 RoomMap kRoomSharedMap;
 BSPortalGraphEntry* pPortalGraphEntry;
 BSCPCullingType kCullMode,eTypeStackA[10];
 unsigned int iCTStackIndex;
 BSCompoundFrustum* pCompoundFrustum;
 NiPointer<NiAccumulator> spAccumulator;
 bool bRecurseToGeometry;
 BSCullingProcess(NiVisibleArray*);
 virtual ~BSCullingProcess();
 void SetAccumulator(NiAccumulator*);
};
class TESCameraState;
template<class T> struct MapSmartPointer {T* pObject;};
class TESCamera {
public:
 virtual ~TESCamera();
 float RotationInput[2];NiPoint3 TranslationInput;float fZoomInput;
 MapSmartPointer<NiNode> spCameraRoot;
 MapSmartPointer<TESCameraState> spCurrentState;
 bool bEnabled;
};
class LocalMapCamera : public TESCamera {
public:
 class DefaultState;
 NiPoint3 MaxExtent,MinExtent;
 MapSmartPointer<DefaultState> spDefaultState;
 MapSmartPointer<NiCamera> spCamera;
 float fZRotation;
 LocalMapCamera();virtual ~LocalMapCamera();
};
class NiColor { public:float r,g,b; };
class NiColorA {
public:
 float r,g,b,a;
 NiColorA(const NiColor& color,float alpha):r(color.r),g(color.g),b(color.b),a(alpha) {}
};
template<class T> class MapInputArray {public:virtual ~MapInputArray();T* data;unsigned short maxSize,size,effectiveSize,growBy;};
class ImageSpaceEffectParam {public:virtual ~ImageSpaceEffectParam();};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
 int iFiltermode;bool bClear;
 NiColorA fClearColor;
 bool bStencil;int eDepthStencilStencilMode;
 unsigned int uiStencilTestRef;
 float fDOFBlurRadius;
 float* pfVertexConstantGroup;int iVSize;
 float* pfPixelConstantGroup;int iPSize;
 MapInputArray<MapSmartPointer<NiTexture> > pInputTextures;
 MapInputArray<int> pInputFilterModes;
 unsigned int uiDispatchX,uiDispatchY,uiSlice;
 ImageSpaceShaderParam();virtual ~ImageSpaceShaderParam();void ResizeConstantGroup(int,int);
};
class ShadowSceneNode;
enum BATCHRENDERER_CREATION_MODE { BATCH_LOCAL_MAP=99 };
class BSShaderAccumulator : public NiAccumulator {
public:
 BSShaderAccumulator(BATCHRENDERER_CREATION_MODE);
 bool& ZPrePass() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this)+177); }
 ShadowSceneNode*& ActiveShadowScene() { return *reinterpret_cast<ShadowSceneNode**>(reinterpret_cast<char*>(this)+1368); }
 NiColorA& SilhouetteColor() { return *reinterpret_cast<NiColorA*>(reinterpret_cast<char*>(this)+180); }
};
extern ShadowSceneNode* DAT_146721b70;
extern NiColor DAT_1458de3d8;
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
class MemoryManager {
protected:static void UpdateInitState(char*,unsigned int*);
public:
 static MemoryManager* GetInstance() { if(DAT_1438cce00!=2)UpdateInitState(DAT_1438cc980,&DAT_1438cce00);return reinterpret_cast<MemoryManager*>(DAT_1438cc980); }
 void* Allocate(uint64_t,unsigned int,bool);
};
class LocalMapRenderer {
public:
 BSCullingProcess Culler;
 LocalMapCamera Camera;
 NiPointer<BSShaderAccumulator> spAccumulator;
 ImageSpaceShaderParam ImageSpaceParam;
 int iRenderTarget,iRenderMode;
 MapSmartPointer<NiNode> spFogOfWarOverlay;
 LocalMapRenderer(bool);
};
static_assert(sizeof(BSCullingProcess)==416,"culler layout");
static_assert(sizeof(LocalMapCamera)==104,"camera layout");
static_assert(sizeof(ImageSpaceShaderParam)==144,"shader param layout");
static_assert(sizeof(LocalMapRenderer)==688,"renderer layout");
// src: PC_PDB_2019 0x1401dcde0
LocalMapRenderer::LocalMapRenderer(bool companion):Culler(0)
{
 spFogOfWarOverlay.pObject=0;
 void* memory=MemoryManager::GetInstance()->Allocate(1424,0,false);
 spAccumulator=memory ? new(memory) BSShaderAccumulator(BATCH_LOCAL_MAP) : 0;
 spAccumulator->ZPrePass()=true;
 spAccumulator->ActiveShadowScene()=DAT_146721b70;
 spAccumulator->SilhouetteColor()=NiColorA(DAT_1458de3d8,1.0f);
 Culler.SetAccumulator(spAccumulator.pObject);
 Culler.kCullMode=BSCullingProcess::CULLTYPE_MAP;
 Culler.m_bCameraRelatedUpdates=false;
 ImageSpaceParam.ResizeConstantGroup(0,1);
 iRenderMode=18;
 iRenderTarget=companion ? 20 : 19;
}
}   // namespace f4m_1401dcde0

// @f4 0x1401dcf80
namespace f4m_1401dcf80 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    static void DecRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->DecRefCount();
    }

    ~NiPointer()
    {
        T* pObject = m_pObject;
        DecRef(pObject);
    }

    T* m_pObject;
};

class BSShaderAccumulator : public NiRefObject
{
};

class NiNode : public NiRefObject
{
};

class NiCamera : public NiRefObject
{
};

class TESCameraState
{
public:
    virtual ~TESCameraState();

    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    void* pCamera;
    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pPtr;
        if (pTemp)
        {
            if (pTemp->DecRef() == 0)
                delete pTemp;
        }
    }

    T* pPtr;
};

class BSCullingProcess
{
public:
    virtual ~BSCullingProcess();

    char cullingState[0x198];
};

class TESCamera
{
public:
    virtual ~TESCamera();

    char cameraState[0x30];
};

class LocalMapCamera : public TESCamera
{
public:
    virtual ~LocalMapCamera() {}

    float kMaxExtent[3];
    float kMinExtent[3];
    BSTSmartPointer<TESCameraState> spDefaultState;
    NiPointer<NiCamera> spCamera;
    float fZRotation;
};

class ImageSpaceShaderParam
{
public:
    virtual ~ImageSpaceShaderParam();

    char paramState[0x88];
};

class LocalMapRenderer
{
public:
    ~LocalMapRenderer();

    BSCullingProcess Culler;
    LocalMapCamera Camera;
    NiPointer<BSShaderAccumulator> spAccumulator;
    ImageSpaceShaderParam ImageSpaceParam;
    int iRenderTarget;
    int iRenderMode;
    NiPointer<NiNode> spFogOfWarOverlay;
};

// src: PC_PDB_2019 0x1401dcf80
LocalMapRenderer::~LocalMapRenderer()
{
}
}   // namespace f4m_1401dcf80
