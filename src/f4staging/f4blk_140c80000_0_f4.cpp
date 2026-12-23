// src/f4staging/f4blk_140c80000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140c800b0
namespace f4m_140c800b0 {
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() throw() {
    if (_InterlockedDecrement(&m_uiRefCount) == 0)
      DeleteThis();
  }
};
class NiTexture : public NiRefObject {};
class NiAVObject : public NiRefObject {
public:
  char objectData[0x108 - 0x10];
  unsigned flags;
  bool GetAppCulled() const throw() { return (flags & 1) != 0; }
};

class TESObjectREFR;
struct RefMethods {
  void *methods[139];
  NiAVObject *(*Get3D)(const TESObjectREFR *, bool);
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x20 - 8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  NiAVObject *Get3D(bool abFirstPerson) const throw() {
    return (*reinterpret_cast<RefMethods *const *>(this))->Get3D(this, abFirstPerson);
  }
};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter *DAT_145aa4388;

class TESEffectShader;
class TESBoundObject;
class BSEffectShaderData;

class ReferenceEffectController;
struct ControllerMethods {
  void *methods[13];
  TESEffectShader *(*GetEffectShader)(ReferenceEffectController *);
  void *methods2[28 - 14];
  bool (*GetAllowTargetRoot)(ReferenceEffectController *);
};
class ReferenceEffectController {
public:
  ControllerMethods *methods;
  TESEffectShader *GetEffectShader() throw() { return methods->GetEffectShader(this); }
  bool GetAllowTargetRoot() throw() { return methods->GetAllowTargetRoot(this); }
};

extern void FUN_141b10fd0(BSTArrayHeapAllocator *self) throw();
extern void FUN_141b10d00(BSTArrayBase *self) throw();
struct ArrayAllocation : BSTArrayHeapAllocator {
  ArrayAllocation() throw() { FUN_141b10fd0(this); }
};
struct ArrayCount : BSTArrayBase {
  ArrayCount() throw() { FUN_141b10d00(this); }
};
template <class T> struct BSTArray : ArrayAllocation, ArrayCount {};

class BSMagicShaderParticles {
public:
  BSMagicShaderParticles() throw();
  char particleState[0x20];
};

class BSSoundHandle {
public:
  BSSoundHandle() throw() : uiID(0xffffffff), bAssumeSuccess(false), uiState(0) {}
  unsigned uiID;
  bool bAssumeSuccess;
  unsigned char uiState;
};

struct TextureRequest {
  void *handle;
  NiPointer<NiTexture> *pTexture;
};

class ReferenceEffect {
public:
  ReferenceEffect(ReferenceEffectController &arController) throw();
  virtual ~ReferenceEffect();
  char effectState[0x38 - 8];
  BSPointerHandle<TESObjectREFR> hTarget;
  char effectState2[0x48 - 0x3c];
};

class ShaderReferenceEffect : public ReferenceEffect {
public:
  ShaderReferenceEffect(ReferenceEffectController &arController);

  BSMagicShaderParticles Particles;
  BSTArray<TextureRequest> TextureRequestA;
  BSTArray<NiPointer<NiAVObject> > AddOnObjects;
  BSTArray<void *> ModelHandlesA;
  BSTArray<NiPointer<NiAVObject> > TargetArray;
  BSSoundHandle hSoundHandle;
  NiPointer<NiTexture> spTextureShaderTexture;
  NiPointer<NiTexture> spTextureBlockOutTexture;
  NiPointer<NiTexture> spTexturePaletteTexture;
  TESBoundObject *pWornObject;
  TESEffectShader *pEffectData;
  BSEffectShaderData *pEffectShaderData;
  NiPointer<NiAVObject> spLastRootNode;
  float fAlphaTimer;
  float fAddonAlpha;
  float fAddonScale;
  float fEffectShaderAge;
  unsigned uiFlags;
  unsigned uiPushCount;
};

// src: PC_PDB_2019 0x140c800b0
ShaderReferenceEffect::ShaderReferenceEffect(ReferenceEffectController &arController)
    : ReferenceEffect(arController), pWornObject(0), pEffectData(0), pEffectShaderData(0),
      fAlphaTimer(0.0f), fAddonAlpha(1.0f), fAddonScale(1.0f), fEffectShaderAge(0.0f), uiFlags(0), uiPushCount(0) {
  pEffectData = arController.GetEffectShader();
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
  NiAVObject *p3D;
  if (sptarget.pObject == DAT_145aa4388 && (p3D = DAT_145aa4388->Get3D(false)) != 0 && !p3D->GetAppCulled())
    uiFlags |= 1;
  else
    uiFlags &= ~1u;
  if (!arController.GetAllowTargetRoot())
    uiFlags |= 0x40;
}
}   // namespace f4m_140c800b0

// @f4 0x140c80900
namespace f4m_140c80900 {
class NiNode;
class NiRTTI;
class TESObjectCELL;
class BSEffectShaderData;
class TESBoundObject;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        long lNewCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (lNewCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// src: RTTI (NiObject)
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// src: RTTI (NiAVObject)
class NiAVObject : public NiObject {
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        long lNewCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if ((lNewCount & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFile;

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm : public BaseFormComponent {
public:
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

// A placed reference; only the members used here are named.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004();
    virtual void Unk005(); virtual void Unk006(); virtual void Unk007(); virtual void Unk008();
    virtual void Unk009(); virtual void Unk00A(); virtual void Unk00B(); virtual void Unk00C();
    virtual void Unk00D(); virtual void Unk00E(); virtual void Unk00F(); virtual void Unk010();
    virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014();
    virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018();
    virtual void Unk019(); virtual void Unk01A(); virtual void Unk01B(); virtual void Unk01C();
    virtual void Unk01D(); virtual void Unk01E(); virtual void Unk01F(); virtual void Unk020();
    virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028();
    virtual void Unk029(); virtual void Unk02A(); virtual void Unk02B(); virtual void Unk02C();
    virtual void Unk02D(); virtual void Unk02E(); virtual void Unk02F(); virtual void Unk030();
    virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034();
    virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038();
    virtual void Unk039(); virtual void Unk03A(); virtual void Unk03B(); virtual void Unk03C();
    virtual void Unk03D(); virtual void Unk03E(); virtual void Unk03F(); virtual void Unk040();
    virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044();
    virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048();
    virtual void Unk049(); virtual void Unk04A(); virtual void Unk04B(); virtual void Unk04C();
    virtual void Unk04D(); virtual void Unk04E(); virtual void Unk04F(); virtual void Unk050();
    virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058();
    virtual void Unk059(); virtual void Unk05A(); virtual void Unk05B(); virtual void Unk05C();
    virtual void Unk05D(); virtual void Unk05E(); virtual void Unk05F(); virtual void Unk060();
    virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064();
    virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068();
    virtual void Unk069(); virtual void Unk06A(); virtual void Unk06B(); virtual void Unk06C();
    virtual void Unk06D(); virtual void Unk06E(); virtual void Unk06F(); virtual void Unk070();
    virtual void Unk071(); virtual void Unk072(); virtual void Unk073(); virtual void Unk074();
    virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078();
    virtual void Unk079(); virtual void Unk07A(); virtual void Unk07B(); virtual void Unk07C();
    virtual void Unk07D(); virtual void Unk07E(); virtual void Unk07F(); virtual void Unk080();
    virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088();
    virtual void Unk089(); virtual void Unk08A(); virtual void Unk08B(); virtual void Unk08C();
    virtual void Unk08D();

    virtual bool Unk08E();

    // Fields of the other bases, not used here.
    uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0;
    TESObjectCELL* pParentCell;  // +0xb8
};

// src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x1403e0090
    void AttachReference3D(TESObjectREFR* apRef, bool abQueueAttach, bool abSkipUpdateTree);
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

// The player.
extern TESObjectREFR* DAT_1459d6fd0;

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};
// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 TESEffectShader
class TESEffectShader {
public:
    // src: PC_PDB_2019 0x140311cc0
    void StopEffectShader(NiAVObject* apObj, BSEffectShaderData* apShaderData);
    // src: PC_PDB_2019 0x140311af0
    unsigned int StartEffectShader(NiAVObject* apObj, BSEffectShaderData* apShaderData, bool abFirstPerson);

    // Fields before +0xf4 are not used here.
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint32_t unkf0;
    uint8_t ucParticleFlags;  // +0xf4
};

// Particles spawned over an object's geometry.  src: PC_PDB_2019 BSMagicShaderParticles
class BSMagicShaderParticles {
public:
    // src: PC_PDB_2019 0x1401cc960
    void Remove();
    // src: PC_PDB_2019 0x1401cc790
    void Apply(NiNode* apNode, unsigned int auiFlags);

    uint64_t unk00;
    uint64_t unk08;
    bool bApplied;  // +0x10
    uint64_t unk18;
};

// A temporary effect attached to a reference.  src: RTTI (ReferenceEffect)
class ReferenceEffect : public NiObject {
public:
    virtual void Unk005(); virtual void Unk006(); virtual void Unk007(); virtual void Unk008();
    virtual void Unk009(); virtual void Unk00A(); virtual void Unk00B(); virtual void Unk00C();
    virtual void Unk00D(); virtual void Unk00E(); virtual void Unk00F(); virtual void Unk010();
    virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014();
    virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018();
    virtual void Unk019(); virtual void Unk01A(); virtual void Unk01B(); virtual void Unk01C();
    virtual void Unk01D(); virtual void Unk01E(); virtual void Unk01F(); virtual void Unk020();
    virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028();
    virtual void Unk029(); virtual void Unk02A(); virtual void Unk02B(); virtual void Unk02C();
    virtual void Unk02D(); virtual void Unk02E(); virtual void Unk02F(); virtual void Unk030();
    virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034();
    virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038();
    virtual void Unk039(); virtual void Unk03A(); virtual void Unk03B(); virtual void Unk03C();
    virtual void Unk03D(); virtual void Unk03E(); virtual void Unk03F();
    virtual void UpdatePosition();
    virtual NiAVObject* GetAttachRoot();

    float fLifetime;  // +0x10
    TESObjectCELL* pCell;  // +0x18
    float fAge;  // +0x20
    bool bInitialized;  // +0x24
    uint32_t uiEffectID;  // +0x28
    void* pController;  // +0x30
    BSPointerHandle<TESObjectREFR> hTarget;  // +0x38
    BSPointerHandle<TESObjectREFR> hAimAtTarget;  // +0x3c
    bool bFinished;  // +0x40
    bool bOwnController;  // +0x41
};

// PDB layout of ShaderReferenceEffect (members used here).
class ShaderReferenceEffect : public ReferenceEffect {
public:
    void UpdatePosition();

    BSMagicShaderParticles Particles;  // +0x48
    // +0x68..+0xe8: texture requests, add-on objects, model handles, target array, sound handle, textures (unused here).
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    TESBoundObject* pWornObject;  // +0xe8
    TESEffectShader* pEffectData;  // +0xf0
    BSEffectShaderData* pEffectShaderData;  // +0xf8
    NiPointer<NiAVObject> spLastRootNode;  // +0x100
    float fAlphaTimer;  // +0x108
    float fAddonAlpha;  // +0x10c
    float fAddonScale;  // +0x110
    float fEffectShaderAge;  // +0x114
    uint32_t uiFlags;  // +0x118
    uint32_t uiPushCount;  // +0x11c
};

// Moves the shader to the target's current 3D when its root has changed or a refresh was asked for.
// src: PC_PDB_2019 0x140c80900
void ShaderReferenceEffect::UpdatePosition()
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    NiAVObject* pRoot = GetAttachRoot();
    const bool bRootChanged = spLastRootNode != pRoot;
    if (!bRootChanged && !((uint8_t)(uiFlags >> 2) & 1)) {
        return;
    }
    if (!bFinished && spLastRootNode && pEffectData && pEffectShaderData && !uiPushCount) {
        pEffectData->StopEffectShader(spLastRootNode, pEffectShaderData);
        pEffectData->StartEffectShader(pRoot, pEffectShaderData, false);
    }
    uiFlags &= ~4;
    if (bRootChanged && spLastRootNode) {
        if (sptarget && sptarget == DAT_1459d6fd0 && sptarget->Unk08E()) {
            uiFlags |= 1;
        } else {
            uiFlags &= ~1;
        }
        if (Particles.bApplied && pRoot) {
            Particles.Remove();
            Particles.Apply(pRoot->IsNode(), pEffectData->ucParticleFlags);
            if (sptarget && sptarget->pParentCell) {
                sptarget->pParentCell->AttachReference3D(sptarget, false, true);
            }
        }
    }
    spLastRootNode = pRoot;
}
}   // namespace f4m_140c80900

// @f4 0x140c80d20
namespace f4m_140c80d20 {
// addr: 0x140c80d20

class NiAVObject;
class NiNode;
class BSEffectShaderData;

struct Handle_140c80d20
{
    Handle_140c80d20() : handle(0) {}
    Handle_140c80d20(const Handle_140c80d20& o) : handle(o.handle) {}
    const uint32_t* Get() const { return &handle; }
    uint32_t handle;
};

struct HandleRefObject_140c80d20
{
    virtual void v0();
    virtual void DeleteThis() throw();
    volatile long count;
};

class NiObject_140c80d20
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode() throw();
};

class TESObjectREFR_140c80d20
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiObject_140c80d20* Get3D() throw();
    char pad08[8];
    uint32_t formFlags;
    char pad14[0x20 - 0x14];
    HandleRefObject_140c80d20 handleRefObject;
    bool IsDeleted() const { return (formFlags >> 11) & 1; }
    bool IsDisabled() const { return (formFlags >> 5) & 1; }
};

struct SmartPtr_140c80d20
{
    TESObjectREFR_140c80d20* ptr;
};

struct RefPtr_140c80d20
{
    TESObjectREFR_140c80d20* ptr;
    ~RefPtr_140c80d20() throw()
    {
        if (ptr)
        {
            HandleRefObject_140c80d20* o = &ptr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    operator TESObjectREFR_140c80d20*() const { return ptr; }
    TESObjectREFR_140c80d20* operator->() const { return ptr; }
};

bool FUN_14000ac90(const uint32_t* handle, SmartPtr_140c80d20& smartPtr) throw();


class BSMagicShaderParticles_140c80d20
{
public:
    void FUN_1401cc8c0(NiNode& node) throw();
};

class TESEffectShader_140c80d20
{
public:
    uint32_t FUN_140311af0(NiAVObject* target, BSEffectShaderData* data, bool flag) throw();
};

class ShaderReferenceEffect_140c80d20
{
public:
    virtual void e000();
    virtual void e001();
    virtual void e002();
    virtual void e003();
    virtual void e004();
    virtual void e005();
    virtual void e006();
    virtual void e007();
    virtual void e008();
    virtual void e009();
    virtual void e010();
    virtual void e011();
    virtual void e012();
    virtual void e013();
    virtual void e014();
    virtual void e015();
    virtual void e016();
    virtual void e017();
    virtual void e018();
    virtual void e019();
    virtual void e020();
    virtual void e021();
    virtual void e022();
    virtual void e023();
    virtual void e024();
    virtual void e025();
    virtual void e026();
    virtual void e027();
    virtual void e028();
    virtual void e029();
    virtual void e030();
    virtual void e031();
    virtual void e032();
    virtual void e033();
    virtual void e034();
    virtual void e035();
    virtual void e036();
    virtual void e037();
    virtual void e038();
    virtual void e039();
    virtual void e040();
    virtual void e041();
    virtual void e042();
    virtual void e043();
    virtual void e044();
    virtual void e045();
    virtual void e046();
    virtual void e047();
    virtual void e048();
    virtual void e049();
    virtual void e050();
    virtual void e051();
    virtual void e052();
    virtual void e053();
    virtual void e054();
    virtual void e055();
    virtual void e056();
    virtual void e057();
    virtual void e058();
    virtual void e059();
    virtual void e060();
    virtual void e061();
    virtual void e062();
    virtual void e063();
    virtual void e064();
    virtual NiAVObject* GetAttachRoot() throw();
    char pad08[0x38 - 0x08];
    Handle_140c80d20 target;
    char pad3C[0x48 - 0x3c];
    BSMagicShaderParticles_140c80d20 Particles;
    char pad49[0x58 - 0x49];
    bool bParticles;
    char pad59[0xf0 - 0x59];
    TESEffectShader_140c80d20* pEffectShader;
    BSEffectShaderData* pEffectShaderData;

    void FUN_140c80d20();
};

// src: public symbol name, PC_PDB_2019 0x140c80d20
void ShaderReferenceEffect_140c80d20::FUN_140c80d20()
{
    if (!pEffectShader || !pEffectShaderData)
        return;

    SmartPtr_140c80d20 resolved;
    resolved.ptr = 0;
    FUN_14000ac90(Handle_140c80d20(target).Get(), resolved);
    RefPtr_140c80d20 sptarget;
    sptarget.ptr = resolved.ptr;

    if (sptarget && !sptarget->IsDeleted() && !sptarget->IsDisabled())
        pEffectShader->FUN_140311af0(GetAttachRoot(), pEffectShaderData, false);

    if (bParticles)
        Particles.FUN_1401cc8c0(*sptarget->Get3D()->IsNode());
}
}   // namespace f4m_140c80d20

// @f4 0x140c80e10
namespace f4m_140c80e10 {
extern unsigned DAT_1438cce04;
extern unsigned DAT_145aa4390;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() throw() {
    if (_InterlockedDecrement(&m_uiRefCount) == 0)
      DeleteThis();
  }
};
class NiAVObject : public NiRefObject {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}


class TESObjectREFR;
class TESForm {
public:
  virtual ~TESForm();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void Unk07();
  virtual void Unk08();
  virtual void Unk09();
  virtual void Unk0a();
  virtual void Unk0b();
  virtual void Unk0c();
  virtual void Unk0d();
  virtual void Unk0e();
  virtual void Unk0f();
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
  virtual void Unk1a();
  virtual void Unk1b();
  virtual void Unk1c();
  virtual void Unk1d();
  virtual void Unk1e();
  virtual void Unk1f();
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
  virtual void Unk2a();
  virtual void Unk2b();
  virtual void Unk2c();
  virtual void Unk2d();
  virtual void Unk2e();
  virtual void Unk2f();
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
  virtual void Unk3a();
  virtual void Unk3b();
  virtual void Unk3c();
  virtual void Unk3d();
  virtual void Unk3e();
  virtual void Unk3f();
  virtual void Unk40();
  virtual void Unk41();
  virtual void Unk42();
  virtual void Unk43();
  virtual void Unk44();
  virtual void Unk45();
  virtual void Unk46();
  virtual void Unk47();
  virtual void Unk48();
  virtual void Unk49();
  virtual void Unk4a();
  virtual void Unk4b();
  virtual void Unk4c();
  virtual void Unk4d();
  virtual void Unk4e();
  virtual void Unk4f();
  virtual void Unk50();
  virtual void Unk51();
  virtual void Unk52();
  virtual void Unk53();
  virtual void Unk54();
  virtual void Unk55();
  virtual void Unk56();
  virtual void Unk57();
  virtual void Unk58();
  virtual void Unk59();
  virtual void Unk5a();
  virtual void Unk5b();
  virtual void Unk5c();
  virtual void Unk5d();
  virtual void Unk5e();
  virtual void Unk5f();
  virtual void Unk60();
  virtual void Unk61();
  virtual void Unk62();
  virtual void Unk63();
  virtual void Unk64();
  virtual void Unk65();
  virtual void Unk66();
  virtual void Unk67();
  virtual void Unk68();
  virtual void Unk69();
  virtual void Unk6a();
  virtual void Unk6b();
  virtual void Unk6c();
  virtual void Unk6d();
  virtual void Unk6e();
  virtual void Unk6f();
  virtual void Unk70();
  virtual void Unk71();
  virtual void Unk72();
  virtual void Unk73();
  virtual void Unk74();
  virtual void Unk75();
  virtual void Unk76();
  virtual void Unk77();
  virtual void Unk78();
  virtual void Unk79();
  virtual void Unk7a();
  virtual void Unk7b();
  virtual void Unk7c();
  virtual void Unk7d();
  virtual void Unk7e();
  virtual void Unk7f();
  virtual void Unk80();
  virtual void Unk81();
  virtual void Unk82();
  virtual void Unk83();
  virtual void Unk84();
  virtual void Unk85();
  virtual void Unk86();
  virtual void Unk87();
  virtual void Unk88();
  virtual void Unk89();
  virtual void Unk8a();
  virtual NiAVObject *Get3D() const;
  virtual NiAVObject *Get3D(bool abFirstPerson) const;
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  char formState[8];
  bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
  bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};
class TESObjectCELL {
public:
  void AttachReference3D(TESObjectREFR *apRef, bool abOnTop,
                         bool abQueueAttach) throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter *DAT_145aa4388;

class BSEffectShaderData {
public:
  volatile long uiRefCount;
};
class TESEffectShader {
public:
  void StopEffectShader(NiAVObject *apObject,
                        BSEffectShaderData *apEffectShaderData) throw();
};
class BSMagicShaderParticles {
public:
  char particleState[0x10];
  bool bEnabled;
  char particleState2[0x20 - 0x11];
  void Remove() throw();
};
class BSSoundHandle {
public:
  unsigned uiID;
  bool bAssumeSuccess;
  int iState;
};
extern void *FUN_1401d1940(BSEffectShaderData *self, unsigned int) throw();
extern bool FUN_141ac81f0(const BSSoundHandle *) throw();
extern bool FUN_141ac8110(BSSoundHandle *) throw();

class ReferenceEffect {
public:
  virtual ~ReferenceEffect();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void Unk07();
  virtual void Unk08();
  virtual void Unk09();
  virtual void Unk0a();
  virtual void Unk0b();
  virtual void Unk0c();
  virtual void Unk0d();
  virtual void Unk0e();
  virtual void Unk0f();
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
  virtual void Unk1a();
  virtual void Unk1b();
  virtual void Unk1c();
  virtual void Unk1d();
  virtual void Unk1e();
  virtual void Unk1f();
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
  virtual void Unk2a();
  virtual void Unk2b();
  virtual void Unk2c();
  virtual void Unk2d();
  virtual void Unk2e();
  virtual void Unk2f();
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
  virtual void Unk3a();
  virtual void Unk3b();
  virtual void Unk3c();
  virtual void Unk3d();
  virtual void Unk3e();
  virtual void Unk3f();
  virtual void Unk40();
  virtual NiAVObject *GetAttachRoot();
  char tempEffectState[0x38 - 8];
  BSPointerHandle<TESObjectREFR> hTarget;
  char effectState[0x48 - 0x3c];
};
class ShaderReferenceEffect : public ReferenceEffect {
public:
  BSMagicShaderParticles Particles;
  char textureAndAddOns[0xc8 - 0x68];
  BSSoundHandle hSoundHandle;
  char textures[0xf0 - 0xd4];
  TESEffectShader *pEffectData;
  BSEffectShaderData *pEffectShaderData;
  NiPointer<NiAVObject> spLastRootNode;

  virtual void ClearTarget();
};

// src: PC_PDB_2019 0x140c80e10
void ShaderReferenceEffect::ClearTarget() {
  if (FUN_141ac81f0(&hSoundHandle))
    FUN_141ac8110(&hSoundHandle);
  if (hTarget.uiHandle == DAT_145aa4390) {
    NiAVObject *p = DAT_145aa4388->Get3D(true);
    if (p)
      pEffectData->StopEffectShader(p, pEffectShaderData);
    p = DAT_145aa4388->Get3D(false);
    if (p)
      pEffectData->StopEffectShader(p, pEffectShaderData);
  } else {
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget) {
      NiAVObject *root = sptarget->Get3D();
      if (!root)
        root = GetAttachRoot();
      if (root)
        pEffectData->StopEffectShader(root, pEffectShaderData);
    }
  }
  unsigned uiCount = _InterlockedDecrement(&pEffectShaderData->uiRefCount);
  if (uiCount == 0)
    if (pEffectShaderData)
      FUN_1401d1940(pEffectShaderData, 1);
  pEffectShaderData = 0;
  hTarget = BSPointerHandle<TESObjectREFR>();
}
}   // namespace f4m_140c80e10
