// src/f4staging/f4blk_140c80000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140c81400
namespace f4m_140c81400 {
class NiAVObject;
class NiTexture;
class NiNode;
class TESObjectCELL;
class TESObjectREFR;
class TESEffectShader;
class BSEffectShaderData;
class ReferenceEffectController;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

template <class T> class NiPointer {
    T* object;
};

namespace BSTextureDB { struct DBTraits; }
namespace BSModelDB { struct DBTraits; }

namespace BSResource {
struct EntryBase;
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry);
};

template <class T, class Args> class Entry;
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };

template <class E> class EntryQueue {
public:
    void Push(E* entry);

private:
    long lock;
    E* head;
    E** tail;
};

typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef EntryDB<BSModelDB::DBTraits> ModelDB;
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

template <> class EntryDB<BSTextureDB::DBTraits> {
public:
    enum { kReleaseQueueCount = 64 };
    void Release(TextureEntry* entry) {
        if (EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<EntryBase*>(entry))) {
            const unsigned int previous = readQueue + kReleaseQueueCount - 1;
            releaseQueues[previous % kReleaseQueueCount].Push(entry);
        }
    }

private:
    unsigned char stateBeforeReleaseQueues[0x22700];
    EntryQueue<TextureEntry> releaseQueues[kReleaseQueueCount];
    unsigned int readQueue;
};
}

extern BSResource::TextureDB* DAT_1458d0800;

namespace BSResource {
template <class E, class DB> class RHandleType {
public:
    ~RHandleType() {
        if (entry)
            DAT_1458d0800->Release(entry);
    }

    void Reset() {
        E* previous = entry;
        if (previous) {
            entry = 0;
            DAT_1458d0800->Release(previous);
        }
    }

private:
    E* entry;
};
}

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return this->size; }
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }

    void Clear() {
        T* item = static_cast<T*>(this->data);
        if (item) {
            for (unsigned int remaining = this->size; remaining; --remaining, ++item)
                item->~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class BSTempEffect : public NiRefObject {
public:
    enum Type { kShaderReferenceEffect = 10 };
    Type GetType() const {
        return (*reinterpret_cast<const Dispatch* const*>(this))->getType(this);
    }

private:
    struct Dispatch {
        void (*priorSlots[47])();
        Type (*getType)(const BSTempEffect*);
    };

    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    unsigned int effectID;
};

class ReferenceEffect : public BSTempEffect {
protected:
    ReferenceEffectController* controller;
    ObjectRefHandle target;
    ObjectRefHandle aimTarget;
    uint16_t referenceFlags;
};

class BSMagicShaderParticles {
    unsigned char particleState[0x20];
};

class ShaderReferenceEffect : public ReferenceEffect {
public:
    virtual bool GetStackableMatch(BSTempEffect* effect) const;

private:
    typedef BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> TextureHandle;
    typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::ModelDB> ModelHandle;
    typedef BSTTuple<TextureHandle, NiPointer<NiTexture>*> TextureRequest;
    enum { kNonStackable = 1 << 6 };

    void ClearTextureRequests();

    BSMagicShaderParticles particles;
    BSTArray<TextureRequest> textureRequests;
    BSTArray<NiPointer<NiAVObject> > attachedNodes;
    BSTArray<ModelHandle> modelRequests;
    BSTArray<NiPointer<NiAVObject> > modelNodes;
    uint32_t particleHandle;
    uint16_t particleHandleFlags;
    NiPointer<NiTexture> fillTexture;
    NiPointer<NiTexture> particleTexture;
    NiPointer<NiTexture> holesTexture;
    void* textureState;
    TESEffectShader* effectShader;
    BSEffectShaderData* effectShaderData;
    NiPointer<NiAVObject> attachRoot;
    float shaderTimesAndScales[4];
    unsigned int shaderFlags;
};

static_assert(sizeof(ReferenceEffect) == 0x48, "Reference effect layout");
static_assert(sizeof(ShaderReferenceEffect) == 0x120, "Shader reference effect layout");

class TESEffectShader {
public:
    bool LacksMembraneShader() const { return (flags & kNoMembraneShader) == kNoMembraneShader; }
    enum { kNoMembraneShader = 1 };

private:
    unsigned char stateBeforeShaderFlags[0xe8];
    unsigned int flags;
};

class TESFileArray;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    enum FormType { kActorReference = 0x41 };
    FormType GetFormType() const { return static_cast<FormType>(formType); }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class TESRace {
public:
    bool BlocksShaderStacking() const { return (flags >> 29) & 1; }

private:
    unsigned char stateBeforeFlags[0x1a0];
    uint32_t flags;
};

class Actor : public TESObjectREFR {
public:
    TESRace* GetRace() const { return race; }

private:
    unsigned char stateBeforeRace[0x418 - sizeof(TESObjectREFR)];
    TESRace* race;
};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : object(0) {}
    ~SmartPtr_14000ac90() { if (object) object->DecRefCount(); }

    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& result);

// src: PC_PDB_2019 0x140c81400
bool ShaderReferenceEffect::GetStackableMatch(BSTempEffect* effect) const
{
    if (!effect || effect == this || effect->GetType() != kShaderReferenceEffect)
        return false;

    const ShaderReferenceEffect* other = static_cast<ShaderReferenceEffect*>(effect);
    const TESEffectShader* shader = other->effectShader;
    const bool hasMembrane = shader && !shader->LacksMembraneShader();
    const bool nonStackable = static_cast<unsigned char>(other->shaderFlags >> 6) & 1;
    if (nonStackable || !hasMembrane || target.value != other->target.value)
        return false;

    bool match = true;
    const ObjectRefHandle targetHandle = target;
    SmartPtr_14000ac90 reference;
    ResolveHandle_14000ac90(&targetHandle.value, reference);
    const Actor* actor = reference.object
        ? (reference.object->GetFormType() == TESForm::kActorReference ? static_cast<Actor*>(reference.object) : 0)
        : 0;
    const TESRace* race = actor ? actor->GetRace() : 0;
    if (race && race->BlocksShaderStacking())
        match = false;
    return match;
}
}   // namespace f4m_140c81400

// @f4 0x140c81520
namespace f4m_140c81520 {
extern unsigned DAT_1438cce04;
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
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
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

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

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

protected:
  virtual void DetachImpl();

private:
  void ClearTextureRequests() throw();
};

// src: PC_PDB_2019 0x140c81520
void ShaderReferenceEffect::DetachImpl() {
  ClearTextureRequests();
  BSPointerHandleSmartPointer<TESObjectREFR> sptarget(hTarget);
  if (sptarget && !sptarget->IsDisabled() && !sptarget->IsDeleted()) {
    NiAVObject *root = GetAttachRoot();
    pEffectData->StopEffectShader(root, pEffectShaderData);
    if (spLastRootNode != root)
      pEffectData->StopEffectShader(spLastRootNode, pEffectShaderData);
    if (root == DAT_145aa4388->Get3D(false))
      pEffectData->StopEffectShader(DAT_145aa4388->Get3D(true),
                                    pEffectShaderData);
    else if (root == DAT_145aa4388->Get3D(true))
      pEffectData->StopEffectShader(DAT_145aa4388->Get3D(false),
                                    pEffectShaderData);
  }
  spLastRootNode = 0;
  if (Particles.bEnabled) {
    Particles.Remove();
    if (sptarget && !sptarget->IsDisabled() && !sptarget->IsDeleted() &&
        sptarget->parentCell)
      sptarget->parentCell->AttachReference3D(sptarget, false, true);
  }
  if (FUN_141ac81f0(&hSoundHandle))
    FUN_141ac8110(&hSoundHandle);
  if (pEffectShaderData) {
    unsigned uiCount = _InterlockedDecrement(&pEffectShaderData->uiRefCount);
    if (uiCount == 0)
      if (pEffectShaderData)
        FUN_1401d1940(pEffectShaderData, 1);
  }
  pEffectShaderData = 0;
}
}   // namespace f4m_140c81520

// @f4 0x140c81cf0
namespace f4m_140c81cf0 {
class HandleManager;
class NiAVObject;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}

    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
    bool operator!=(const BSPointerHandle& other) const { return this->handle != other.handle; }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
public:
    bool IsInitiallyDisabled() const { return initiallyDisabled != 0; }

protected:
    virtual ~TESForm();

private:
    uint8_t precedingFlags[8];
    unsigned int : 11;
    unsigned int initiallyDisabled : 1;
    uint8_t followingFlags[0xc];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    NiAVObject* Get3D() const
    {
        return GetVirtuals()->getCurrent3D(this);
    }

    NiAVObject* Get3D(bool firstPerson) const
    {
        return GetVirtuals()->get3D(this, firstPerson);
    }

private:
    struct ReferenceVirtuals {
        void* precedingSlots[0x458 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*, bool);
        NiAVObject* (*getCurrent3D)(const TESObjectREFR*);
    };

    const ReferenceVirtuals* GetVirtuals() const
    {
        return *reinterpret_cast<const ReferenceVirtuals* const*>(this);
    }
};

class PlayerCharacter : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class NiTexture : public NiRefObject {};

class BSIntrusiveRefCounted {
public:
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

class BSEffectShaderData : public BSIntrusiveRefCounted {
public:
    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

private:
    uint8_t precedingTextures[0xc];
    NiPointer<NiTexture> spBaseTexture;
    NiPointer<NiTexture> spPaletteTexture;
    NiPointer<NiTexture> spBlockOutTexture;
};

class TESEffectShader {
public:
    void StopEffectShader(NiAVObject* apRoot, BSEffectShaderData* apData);
};

extern PlayerCharacter* g_playerCharacter_DAT_145aa4388;
extern BSPointerHandle<TESObjectREFR> g_playerHandle_DAT_145aa4390;
extern const BSPointerHandle<TESObjectREFR> g_invalidHandle_DAT_1438cce04;

class ShaderReferenceEffect {
    static void ClearEffectShaderData(BSPointerHandle<TESObjectREFR> ahTarget,
        BSEffectShaderData* apData, TESEffectShader* apShader, NiAVObject* apAttachRoot);
};

// src: PC_PDB_2019 0x140c81cf0
void ShaderReferenceEffect::ClearEffectShaderData(BSPointerHandle<TESObjectREFR> ahTarget,
    BSEffectShaderData* apData, TESEffectShader* apShader, NiAVObject* apAttachRoot)
{
    if (apData) {
        if (apShader) {
            if (ahTarget == g_playerHandle_DAT_145aa4390 && g_playerCharacter_DAT_145aa4388) {
                NiAVObject* root = g_playerCharacter_DAT_145aa4388->Get3D(true);
                if (root)
                    apShader->StopEffectShader(root, apData);

                root = g_playerCharacter_DAT_145aa4388->Get3D(false);
                if (root)
                    apShader->StopEffectShader(root, apData);
            } else if (ahTarget != g_invalidHandle_DAT_1438cce04) {
                NiPointer<TESObjectREFR> sptarget;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTarget, sptarget);
                if (sptarget.get()) {
                    NiAVObject* root = sptarget.get()->Get3D();
                    if (!root && !sptarget.get()->IsInitiallyDisabled())
                        root = apAttachRoot;
                    if (root)
                        apShader->StopEffectShader(root, apData);
                }
            }
        }

        if (apData->DecRef() == 0)
            delete apData;
    }
}
}   // namespace f4m_140c81cf0
