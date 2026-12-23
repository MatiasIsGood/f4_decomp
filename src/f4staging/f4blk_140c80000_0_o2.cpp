// src/f4staging/f4blk_140c80000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140c80250
namespace f4m_140c80250 {
struct ShaderReferenceEffect;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct ShaderReferenceEffect
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    unsigned char m48; // +0x48
    uint8_t pad49[0x1f];
    unsigned char m68; // +0x68
    uint8_t pad69[0xf];
    unsigned char m78; // +0x78
    uint8_t pad79[0x7];
    unsigned char m80; // +0x80
    uint8_t pad81[0x17];
    unsigned char m98; // +0x98
    uint8_t pad99[0xf];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    unsigned char mb0; // +0xb0
    uint8_t padb1[0x1f];
    Object5* md0; // +0xd0
    Object4* md8; // +0xd8
    Object3* me0; // +0xe0
    uint8_t pade8[0x18];
    Object2* m100; // +0x100
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d31ed8[];
void* FUN_140173900(void*);
void* FUN_1401cc5b0(void*);
void* FUN_140304270(void*, unsigned char);
void FUN_140c7bb40(void*);
void* FUN_140c7c020(ShaderReferenceEffect*);
void* FUN_140c829e0(void*, unsigned char);
void* FUN_141b10fc0(void*);
void* FUN_141b11250(void*);

void FUN_140c80250(ShaderReferenceEffect* apThis)
{
    apThis->m0 = DAT_142d31ed8;
    FUN_140c7c020(apThis);
    if (apThis->m100 != 0)
    {
        Object2* value2 = apThis->m100;
        long count0 = _InterlockedDecrement((long*)&apThis->m100->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (apThis->me0 != 0)
    {
        Object3* value4 = apThis->me0;
        if (_InterlockedDecrement((long*)&apThis->me0->m8) == 0)
        {
            value4->vf1();
        }
    }
    if (apThis->md8 != 0)
    {
        Object4* value6 = apThis->md8;
        if (_InterlockedDecrement((long*)&apThis->md8->m8) == 0)
        {
            value6->vf1();
        }
    }
    if (apThis->md0 != 0)
    {
        Object5* value8 = apThis->md0;
        if (_InterlockedDecrement((long*)&apThis->md0->m8) == 0)
        {
            value8->vf1();
        }
    }
    FUN_140173900(&apThis->mb0);
    FUN_140304270(&apThis->m98, 1);
    FUN_141b10fc0(&apThis->ma8);
    FUN_141b11250(&apThis->m98);
    FUN_140173900(&apThis->m80);
    FUN_140c829e0(&apThis->m68, 1);
    FUN_141b10fc0(&apThis->m78);
    FUN_141b11250(&apThis->m68);
    FUN_1401cc5b0(&apThis->m48);
    FUN_140c7bb40(apThis);
}
}   // namespace f4m_140c80250

// @f4 0x140c80350
namespace f4m_140c80350 {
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


class NiAVObject;
class TESObjectREFR;
struct TESForm {
    struct Methods {
        void *formMethods[140];
        NiAVObject *(*Get3D)(TESObjectREFR *);
    };
    virtual ~TESForm();
    void *pSourceFiles;
    unsigned uiFormFlags;
    bool IsDisabled() const { return (static_cast<unsigned char>(uiFormFlags >> 14) & 1) != 0; }
    char remainingFormData[12];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceData[0xd0 - 0x30];
    NiPoint3 location;
    NiAVObject *Get3D() { return (*reinterpret_cast<Methods **>(this))->Get3D(this); }
};
struct ReferenceEffectController {
    struct Methods {
        void *baseMethods[2];
        float (*GetElapsedTime)(ReferenceEffectController*);
        void *effectMethods[4];
        bool (*GetNoInitialFlare)(ReferenceEffectController*);
        bool (*GetEffectPersists)(ReferenceEffectController*);
    } *methods;
};
class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
    struct ExtraResolutionData;
};
struct SoundFormBase { virtual ~SoundFormBase(); char formData[24]; };
class BGSSoundDescriptorForm : public SoundFormBase, public BSISoundDescriptor {
};
class TESModel {
public:
    struct Methods {
        void *componentMethods[7];
        const char *(*GetModel)(TESModel*);
    } *methods;
    const char *GetModel() { return methods->GetModel(this); }
};
class TESEffectShader {
public:
    char formData[32];
    TESModel Model;
    char shaderData[0xc0-0x28];
    BGSSoundDescriptorForm *pAmbientSound;
};
class BSSoundHandle {
public:
    unsigned uiID;
    bool bAssumeSuccess;
    unsigned char uiState;
    void SetObjectToFollow(NiAVObject*);
    bool Play();
};
class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3&) const;
    bool GetSoundHandle(BSSoundHandle&, const BSISoundDescriptor&, float, unsigned, BSISoundDescriptor::ExtraResolutionData*);
};
class BSAudio : public BSAudioManager {};
extern BSAudio &FUN_141ac9a70();
class BSMagicShaderParticles {
public:
    char particleState[32];
    void Load(const char*, bool);
};
struct ReferenceEffect {
    virtual ~ReferenceEffect();
    char effectState[24];
    float fAge;
    char tempEffectState[12];
    ReferenceEffectController *pController;
    BSPointerHandle<TESObjectREFR> hTarget, hAimAtTarget;
    bool bFinished, bOwnController;
};
template <typename T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {};
class ShaderReferenceEffect : public ReferenceEffect {
public:
    BSMagicShaderParticles Particles;
    BSTArray<void*> TextureRequestA, AddOnObjects, ModelHandlesA, TargetArray;
    BSSoundHandle hSoundHandle;
    void *spTextureShaderTexture, *spTextureBlockOutTexture, *spTexturePaletteTexture, *pWornObject;
    TESEffectShader *pEffectData;
    void *pEffectShaderData, *spLastRootNode;
    float fAlphaTimer;
    virtual bool Init() throw();
private:
    void RequestTextures();
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = next; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x140c80350
bool ShaderReferenceEffect::Init() throw() {
    MemoryContext context(92);
    if (pController) {
        fAge = pController->methods->GetElapsedTime(pController);
        bFinished = !pController->methods->GetEffectPersists(pController);
        if (pController->methods->GetNoInitialFlare(pController))
            fAlphaTimer = 100.0f;
    }
    bool initialized = false;
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget.pObject && pEffectData) {
        initialized = true;
        if (pEffectData->pAmbientSound && !sptarget.pObject->IsDisabled() && sptarget.pObject->Get3D()) {
            float distance = FUN_141ac9a70().GetListenerDistance(sptarget.pObject->location);
            FUN_141ac9a70().GetSoundHandle(hSoundHandle, *static_cast<BSISoundDescriptor*>(pEffectData->pAmbientSound), distance, 16, 0);
            hSoundHandle.SetObjectToFollow(sptarget.pObject->Get3D());
            hSoundHandle.Play();
        }
        RequestTextures();
        const char *model = pEffectData->Model.GetModel();
        if (model && *model)
            Particles.Load(pEffectData->Model.GetModel(), false);
    }
    return initialized;
}
}   // namespace f4m_140c80350

// @f4 0x140c80ae0
namespace f4m_140c80ae0 {
struct ShaderReferenceEffect;
struct Object2;
struct Object3;
struct Object4;

struct ShaderReferenceEffect
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void* vf65();
    uint8_t pad8[0x30];
    int m38; // +0x38
    uint8_t pad3c[0xc];
    unsigned char m48; // +0x48
    uint8_t pad49[0xf];
    unsigned char m58; // +0x58
    uint8_t pad59[0x97];
    void* pEffectData; // +0xf0
    void* pEffectShaderData; // +0xf8
    uint8_t pad100[0x18];
    unsigned int uiFlags; // +0x118
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_14000ac90(void*, void*);
void* FUN_1401cc960(void*);
void* FUN_140311cc0(void*, void*, void*);

void FUN_140c80ae0(ShaderReferenceEffect* apThis)
{
    Object2* tmp;
    int tmp2;
    if ((((uint8_t)(apThis->uiFlags >> 5) & 1)) == 0)
    {
        apThis->uiFlags = apThis->uiFlags | 0x20;
        if (apThis->pEffectData != 0 && apThis->pEffectShaderData != 0)
        {
            int value2 = apThis->m38;
            tmp = 0;
            tmp2 = value2;
            FUN_14000ac90(&tmp2, &tmp);
            Object3* value9 = (Object3*)tmp;
            if (tmp != 0)
            {
                void* value8 = tmp;
                if ((((uint8_t)(tmp->m10 >> 11) & 1)) == 0)
                {
                    void* value7 = tmp;
                    if ((((uint8_t)(tmp->m10 >> 5) & 1)) == 0)
                    {
                        void* value4 = tmp;
                        void* result2 = apThis->vf65();
                        FUN_140311cc0(apThis->pEffectData, result2, apThis->pEffectShaderData);
                        value7 = value4;
                    }
                    value8 = value7;
                }
                value9 = (Object3*)value8;
            }
            if (apThis->m58 != 0)
            {
                FUN_1401cc960(&apThis->m48);
            }
            if (value9 != 0)
            {
                Object4* sub = (Object4*)&value9->m20;
                long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result5 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
            }
        }
    }
}
}   // namespace f4m_140c80ae0

// @f4 0x140c80bd0
namespace f4m_140c80bd0 {
namespace {

class SREBD0_Node;
class SREBD0_AVObject {
public:
    virtual void n0();
    virtual void n1();
    virtual void n2();
    virtual void n3();
    virtual SREBD0_Node* GetAsSREBD0_Node();
};
class SREBD0_ShaderData;
class SREBD0_Cell;

static __forceinline bool SREBD0_TestFlagBit(uint32_t value, uint32_t bit) { return (value >> bit) & 1; }

class SREBD0_HandleObj {
public:
    virtual void Reserved0();
    virtual void DeleteThis();
    volatile long refCount;
};

class SREBD0_Refr {
public:
    char pad0[0x10];
    uint32_t flags;
    bool IsDeleted() const { return (flags >> 5) & 1; }
    bool IsDisabled() const { return (flags >> 11) & 1; }
    char pad1[0xc];
    SREBD0_HandleObj refObject;
    char pad2[0x88];
    SREBD0_Cell* parentCell;
};

class SREBD0_EffectShader {
public:
    char pad[0xf4];
    uint8_t flagsByte;
    uint32_t StartEffectShader(SREBD0_AVObject* target, SREBD0_ShaderData* data, bool unused);
};

class SREBD0_Particles {
public:
    char pad[0x10];
    bool active;
    char padTail[0xf];
    void Apply(SREBD0_Node* node, uint32_t flags);
};

struct SREBD0_SmartRef {
    SREBD0_Refr* ptr;
};

bool __declspec(noalias) FUN_14000ac90(const uint32_t* handle, SREBD0_SmartRef& out);
void FUN_1403e0090(SREBD0_Cell* cell, SREBD0_Refr* ref, bool a, bool b);
void FUN_140311af0(SREBD0_EffectShader* shader, SREBD0_AVObject* target, SREBD0_ShaderData* data, bool unused);
void FUN_1401cc790(SREBD0_Particles* particles, SREBD0_Node* node, uint32_t flags);

class SREBD0_Base {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void Resume();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual SREBD0_AVObject* GetRootNode();

    char pad0[0x30];
    uint32_t hTarget;
    char pad1[0xc];
};

struct SREBD0_Owner : SREBD0_Base {

    SREBD0_Particles Particles;
    char pad2[0x88];
    SREBD0_EffectShader* pEffectData;
    SREBD0_ShaderData* pEffectShaderData;
    char pad3[0x18];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140c80bd0
void FUN_140c80bd0(SREBD0_Owner* self)
{
    uint32_t flags = self->uiFlags;
    if (!SREBD0_TestFlagBit(flags, 5))
        return;
    flags &= ~0x20u;
    self->uiFlags = flags;
    if (!self->pEffectData || !self->pEffectShaderData)
        return;

    SREBD0_AVObject* root = self->GetRootNode();
    SREBD0_SmartRef target = { 0 };
    uint32_t handle = self->hTarget;
    FUN_14000ac90(&handle, target);
    SREBD0_Refr* ref = target.ptr;
    if (ref && !ref->IsDisabled() && !ref->IsDeleted())
        FUN_140311af0(self->pEffectData, root, self->pEffectShaderData, false);

    if (self->Particles.active && root) {
        uint32_t shaderFlags = self->pEffectData->flagsByte;
        FUN_1401cc790(&self->Particles, root->GetAsSREBD0_Node(), shaderFlags);
        if (ref && ref->parentCell)
            FUN_1403e0090(ref->parentCell, ref, false, true);
    }
    if (ref) {
        SREBD0_HandleObj* object = &ref->refObject;
        if (((_InterlockedExchangeAdd(&object->refCount, -1) - 1) & 0x3ff) == 0)
            object->DeleteThis();
    }
}

} // namespace
}   // namespace f4m_140c80bd0

// @f4 0x140c80f70
namespace f4m_140c80f70 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

void FUN_1401cca70(void*);

void FUN_140c80f70(Object* apArg1)
{
    FUN_1401cca70(&apArg1->m48);
}
}   // namespace f4m_140c80f70

// @f4 0x140c80f80
namespace f4m_140c80f80 {
class ChildObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void* GetTarget();
};

struct TargetOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    ChildObject* child;   // 0x30
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    uint32_t flags;   // 0x118

    bool IsDetached() const { return (flags >> 6) & 1; }

    void* FUN_140c7c630();
    void* FUN_140c80f80();
};

// The child's target if it has one; otherwise the owner's own lookup unless detached.
void* TargetOwner::FUN_140c80f80()
{
    void* result = child ? child->GetTarget() : 0;
    if (!result && !IsDetached())
        result = FUN_140c7c630();
    return result;
}
}   // namespace f4m_140c80f80

// @f4 0x140c80fe0
namespace f4m_140c80fe0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class TESBoundObject : public TESForm
{
};

class TESEffectShader : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: RTTI (ReferenceEffect)
class ReferenceEffect
{
public:
    virtual ~ReferenceEffect();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48

    uint8_t pad08[0x48 - 0x08];
};

// src: PC_PDB_2019 (ShaderReferenceEffect)
class ShaderReferenceEffect : public ReferenceEffect
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad48[0xe8 - 0x48];
    TESBoundObject* pWornObject;        // e8
    TESEffectShader* pEffectData;       // f0
    void* pEffectShaderData;            // f8
    void* spLastRootNode;               // 100
    float fAlphaTimer;                  // 108
    float fAddonAlpha;                  // 10c
    float fAddonScale;                  // 110
    float fEffectShaderAge;             // 114
    uint32_t uiFlags;                   // 118
    uint32_t uiPushCount;               // 11c
};

// src: PC_PDB_2019 0x140c80fe0
void ShaderReferenceEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    ReferenceEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fAlphaTimer);
    apSaveGameBuffer->Write(fAddonAlpha);
    apSaveGameBuffer->Write(fAddonScale);
    apSaveGameBuffer->Write(fEffectShaderAge);
    apSaveGameBuffer->Write(uiFlags);
    apSaveGameBuffer->SaveFormID(pWornObject, 0);
    apSaveGameBuffer->SaveFormID(pEffectData, 0);
    apSaveGameBuffer->Write(uiPushCount);
}
}   // namespace f4m_140c80fe0
