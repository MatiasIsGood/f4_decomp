// src/f4staging/f4blk_140c70000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <float.h>

// @f4 0x140c7c0f0
namespace f4m_140c7c0f0 {
class ModelReferenceEffect;

// src: RTTI (slot 59 of ModelReferenceEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c7c0f0(ModelReferenceEffect* object)
{
}
}   // namespace f4m_140c7c0f0

// @f4 0x140c7c100
namespace f4m_140c7c100 {
class ModelReferenceEffect;

// src: RTTI (slot 60 of ModelReferenceEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c7c100(ModelReferenceEffect* object)
{
}
}   // namespace f4m_140c7c100

// @f4 0x140c7c110
namespace f4m_140c7c110 {
class ModelReferenceEffect;

// src: RTTI (slot 61 of ModelReferenceEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c7c110(ModelReferenceEffect* object)
{
}
}   // namespace f4m_140c7c110

// @f4 0x140c7c120
namespace f4m_140c7c120 {
// Clears the effect's target: sets the handle at +0x38 to the null handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// Handles after CommonLibF4 BSPointerHandle.h.
class TESObjectREFR;

class BSUntypedPointerHandle
{
public:
    uint32_t _handle;
};

template <class T>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle other)
    {
        _handle = other._handle;
        return *this;
    }

    BSUntypedPointerHandle _handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern ObjectRefHandle DAT_1438cce04;   // the null handle

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (ReferenceEffect; base BSTempEffect)
class ReferenceEffect : public NiObject
{
public:
    void FUN_140c7c120();

    unsigned char unknown010[0x28];
    ObjectRefHandle unknown038;   // 038
};

void ReferenceEffect::FUN_140c7c120()
{
    unknown038 = DAT_1438cce04;
}
}   // namespace f4m_140c7c120

// @f4 0x140c7c280
namespace f4m_140c7c280 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (vtable slots from the code)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void vc01();
    virtual void vc02();
    virtual void vc03();
    virtual void vc04();
    virtual void vc05();
    virtual void vc06();
    virtual void vc07();
    virtual void vc08();
    virtual void vc09();
    virtual void vc10();
    virtual void vc11();
    virtual void vc12();
    virtual void vc13();
    virtual void vc14();
    virtual void vc15();
    virtual void vc16();
    virtual void vc17();
    virtual void vc18();
    virtual void vc19();
    virtual void vc20();
    virtual void vc21();
    virtual void vc22();
    virtual void vc23();
    virtual void vc24();
    virtual void vc25();
    virtual bool GetIsOwnedType();     // slot 26 (reasoned name)
    virtual void vc27();
    virtual void vc28();
    virtual void vc29();
    virtual void vc30();
    virtual void vc31();
    virtual void vc32();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 33
};

// src: PC_PDB_2019 (vtable slots from the code)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    ReferenceEffectController* pController;     // 30
    ObjectRefHandle hTarget;                    // 38
    ObjectRefHandle hAimAtTarget;               // 3c
    bool bFinished;                             // 40
    bool bOwnController;                        // 41
};

// src: PC_PDB_2019 0x140c7c280
void ReferenceEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BSTempEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bFinished);
    HandlePointer<TESObjectREFR> sptarget = LookupHandle(hTarget);
    apSaveGameBuffer->SaveFormID(sptarget.m_pointer, 0);
    if (sptarget.m_pointer)
        sptarget.m_pointer->DecRefHandle();
    bool bsaveController;
    char cownedControllerType;
    if (bOwnController && pController) {
        bsaveController = true;
        cownedControllerType = pController->GetIsOwnedType() ? 2 : 1;
    } else {
        bsaveController = false;
        cownedControllerType = 0;
    }
    apSaveGameBuffer->Write(cownedControllerType);
    if (bsaveController)
        pController->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140c7c280

// @f4 0x140c7c390
namespace f4m_140c7c390 {
// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    uint32_t m_uiRefCount;      // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    BSPointerHandle& operator=(const BSPointerHandle& other) { m_handle = other.m_handle; return *this; }

    Handle m_handle;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// src: PC_PDB_2019 (vtable slots from the code)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void vc01();
    virtual void vc02();
    virtual void vc03();
    virtual void vc04();
    virtual void vc05();
    virtual void vc06();
    virtual void vc07();
    virtual void vc08();
    virtual void vc09();
    virtual void vc10();
    virtual void vc11();
    virtual void vc12();
    virtual void vc13();
    virtual void vc14();
    virtual void vc15();
    virtual void vc16();
    virtual void vc17();
    virtual void vc18();
    virtual void vc19();
    virtual void vc20();
    virtual void vc21();
    virtual void vc22();
    virtual bool GetUseAimAtTarget();                 // slot 23 (reasoned name)
    virtual TESObjectREFR* GetAimAtTarget();          // slot 24 (reasoned name)
    virtual void vc25();
    virtual void vc26();
    virtual void vc27();
    virtual void vc28();
    virtual void vc29();
    virtual void vc30();
    virtual void vc31();
    virtual void vc32();
    virtual void vc33();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);    // slot 34
};

// src: PC_PDB_2019 (`anonymous namespace'::CreateOwnedController)
ReferenceEffectController* FUN_140c7c840(uint32_t acType);

// src: PC_PDB_2019 (vtable slots from the code)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void SaveGame(void*);                     // slot 48
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);    // slot 49

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    ReferenceEffectController* pController;     // 30
    ObjectRefHandle hTarget;                    // 38
    ObjectRefHandle hAimAtTarget;               // 3c
    bool bFinished;                             // 40
    bool bOwnController;                        // 41
};

// src: PC_PDB_2019 0x140c7c390
void ReferenceEffect::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BSTempEffect::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&bFinished, sizeof(bFinished), sizeof(bFinished));
    apLoadGameBuffer->LoadFormID(hTarget);
    uint8_t cownedControllerType;
    apLoadGameBuffer->LoadDataEndian(&cownedControllerType, sizeof(cownedControllerType), sizeof(cownedControllerType));
    if (cownedControllerType) {
        bOwnController = true;
        pController = FUN_140c7c840(cownedControllerType);
        if (pController) {
            pController->LoadGame(apLoadGameBuffer);
            if (pController->GetUseAimAtTarget())
                hAimAtTarget = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pController->GetAimAtTarget());
        }
    } else {
        bOwnController = false;
    }
}
}   // namespace f4m_140c7c390

// @f4 0x140c7c700
namespace f4m_140c7c700 {
class ReferenceEffect;

bool FUN_140c7c700(const ReferenceEffect*)
{
    return true;
}
}   // namespace f4m_140c7c700

// @f4 0x140c7c710
namespace f4m_140c7c710 {
// src: PC_PDB_2019 0x140c7c710
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
};

extern const float DAT_142c4b1a0; // 0.5f

class NiAVObject
{
public:
    char pad[0xb0];
    NiPoint3 m_kWorldTranslate; // +0xb0
};

class TESObjectREFR
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual NiAVObject* Get3D() const;     // slot 140 (+0x460)
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual bool IsSlot192(bool abFlag);   // slot 192 (+0x600)
    char pad08[0x12];
    unsigned char cFormType;               // +0x1a
    char pad1b[0xd0 - 0x1b];
    NiPoint3 kPosition;                    // +0xd0
};

class Actor : public TESObjectREFR
{
public:
    float GetHeight() const;
};

class ReferenceEffect
{
public:
    static void GetAimVectorEndpoint(TESObjectREFR* apReference, NiPoint3& arEndPointOut);
};

void ReferenceEffect::GetAimVectorEndpoint(TESObjectREFR* apReference, NiPoint3& arEndPointOut)
{
    if (apReference)
    {
        arEndPointOut = apReference->kPosition;
        Actor* pActor = apReference->cFormType == 0x41 ? (Actor*)apReference : 0;
        if (!pActor)
        {
            NiAVObject* p3D = apReference->Get3D();
            if (p3D)
                arEndPointOut = p3D->m_kWorldTranslate;
        }
        else if (!pActor->IsSlot192(false))
        {
            arEndPointOut.z += pActor->GetHeight() * DAT_142c4b1a0;
        }
    }
}
}   // namespace f4m_140c7c710

// @f4 0x140c7c7c0
namespace f4m_140c7c7c0 {
class ReferenceEffect;

// src: RTTI (slot 67 of ReferenceEffect's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c7c7c0(ReferenceEffect* object)
{
}
}   // namespace f4m_140c7c7c0

// @f4 0x140c7c7d0
namespace f4m_140c7c7d0 {
struct Owner140c7c7d0;

struct Listener140c7c7d0 {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void OnOwnerChanged(Owner140c7c7d0* owner);
};

struct Owner140c7c7d0 {
    uint8_t unk00[0x30];
    Listener140c7c7d0* listener;
};

// Tells the owner's listener, if it has one, that the owner changed.
void FUN_140c7c7d0(Owner140c7c7d0* owner)
{
    if (owner->listener)
        owner->listener->OnOwnerChanged(owner);
}
}   // namespace f4m_140c7c7d0

// @f4 0x140c7c7f0
namespace f4m_140c7c7f0 {
struct FUN_140c7c7f0_Sub {
    virtual void FUN_140c7c7f0_vt00(int flag);
    virtual void FUN_140c7c7f0_vt08();
    virtual void FUN_140c7c7f0_vt10();
    virtual void FUN_140c7c7f0_vt18();
    virtual void FUN_140c7c7f0_vt20();
    virtual void FUN_140c7c7f0_vt28();
    virtual void FUN_140c7c7f0_vt30();
    virtual void FUN_140c7c7f0_vt38();
    virtual void FUN_140c7c7f0_vt40();
    virtual void FUN_140c7c7f0_vt48();
    virtual void FUN_140c7c7f0_vt50(void* obj);
};

struct FUN_140c7c7f0_Struct {
    uint64_t unk00[6];
    FUN_140c7c7f0_Sub* unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
};

extern "C" void FUN_140c7c7f0(FUN_140c7c7f0_Struct* self)
{
    FUN_140c7c7f0_Sub* sub = self->unk30;
    if (sub != nullptr) {
        sub->FUN_140c7c7f0_vt50(self);
        if (self->unk41 != 0) {
            FUN_140c7c7f0_Sub* sub2 = self->unk30;
            if (sub2 != nullptr) {
                sub2->FUN_140c7c7f0_vt00(1);
            }
        }
    }
    self->unk30 = nullptr;
}
}   // namespace f4m_140c7c7f0

// @f4 0x140c7c960
namespace f4m_140c7c960 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7c960(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7c960

// @f4 0x140c7c9e0
namespace f4m_140c7c9e0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7c9e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7c9e0

// @f4 0x140c7ca70
namespace f4m_140c7ca70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7ca70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7ca70

// @f4 0x140c7cac0
namespace f4m_140c7cac0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7cac0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7cac0

// @f4 0x140c7cb40
namespace f4m_140c7cb40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c7cb40(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c7cb40

// @f4 0x140c7cb60
namespace f4m_140c7cb60 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c7cb60(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c7cb60

// @f4 0x140c7cbd0
namespace f4m_140c7cbd0 {
void FUN_14072e470(uint8_t kind, void* object);
extern char DAT_142d31840[];

// src: reasoned name (a constructor body written out: stores the vtable DAT_142d31840, then registers the object with
// FUN_14072e470 under kind 8).
void** FUN_140c7cbd0(void** object)
{
    object[0] = DAT_142d31840;
    FUN_14072e470(8, object);
    return object;
}
}   // namespace f4m_140c7cbd0

// @f4 0x140c7cc40
namespace f4m_140c7cc40 {
uint64_t FUN_14072e4d0(uint8_t);

extern unsigned char DAT_142d31840[];
extern unsigned char DAT_142c5afb8[];

uint64_t FUN_140c7cc40(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d31840);
    FUN_14072e4d0(8);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140c7cc40

// @f4 0x140c7cc70
namespace f4m_140c7cc70 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void FUN_141b0f2e0(void* manager, void* memory, bool aligned) throw();
void FUN_14072e4d0(uint8_t id) throw();

class ITempEffectFactory
{
public:
    virtual ~ITempEffectFactory() throw() {}

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
};

class ReferenceEffect;

template <class T, int Id>
class ConcreteTempEffectFactory : public ITempEffectFactory
{
public:
    virtual ~ConcreteTempEffectFactory() throw() { FUN_14072e4d0(Id); }
    void* FUN_140c7cc70(uint32_t flags);
};

template <class T, int Id>
void* ConcreteTempEffectFactory<T, Id>::FUN_140c7cc70(uint32_t flags)
{
    this->ConcreteTempEffectFactory<T, Id>::~ConcreteTempEffectFactory();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class ConcreteTempEffectFactory<ReferenceEffect, 8>;
}   // namespace f4m_140c7cc70

// @f4 0x140c7cce0
namespace f4m_140c7cce0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ReferenceEffect;

void FUN_140c7bb40(ReferenceEffect* object);  // ReferenceEffect's destructor

// src: RTTI (slot 0 of ReferenceEffect's vtable, .?AVReferenceEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReferenceEffect* object, unsigned int flags)
{
    FUN_140c7bb40(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c7cce0

// @f4 0x140c7cd40
namespace f4m_140c7cd40 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);


class TESObjectCELL;
class BSTempEffect;
extern void FUN_14072e570(BSTempEffect*, TESObjectCELL*, float) throw();

class __declspec(novtable) NiRefObject {
    unsigned refCount;
public:
    virtual ~NiRefObject();
};
class __declspec(novtable) NiObject : public NiRefObject {};

class __declspec(novtable) BSTempEffect : public NiObject {
public:
    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    unsigned effectID;
public:
    virtual ~BSTempEffect();
    BSTempEffect(TESObjectCELL* parent, float duration) { FUN_14072e570(this, parent, duration); }
};

class TESObjectREFR;
template <class T>
class BSPointerHandle {
    unsigned handle;
public:
    BSPointerHandle() : handle(0) {}
};
class ReferenceEffectController;
class ReferenceEffect : public BSTempEffect {
    ReferenceEffectController* controller;
    BSPointerHandle<TESObjectREFR> target, aimAtTarget;
    bool finished, ownController;
public:
    ReferenceEffect() : BSTempEffect(0, 0.0f), controller(0),
                        finished(false), ownController(false) { lifetime = FLT_MAX; }
    virtual ~ReferenceEffect();
};
class ITempEffectFactory {
public:
    virtual BSTempEffect* Create() = 0;
};

template <class Effect, int Type>
class ConcreteTempEffectFactory : public ITempEffectFactory {
public:
    virtual BSTempEffect* Create();
};

template <>
// src: PC_PDB_2019 0x140c7cd40
BSTempEffect* ConcreteTempEffectFactory<ReferenceEffect, 8>::Create() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(ReferenceEffect), 0, false);
    return new (storage) ReferenceEffect;
}
}   // namespace f4m_140c7cd40

// @f4 0x140c7cdc0
namespace f4m_140c7cdc0 {
struct NiRTTI;
extern const NiRTTI DAT_145a6ac98;

class ReferenceEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* ReferenceEffect::GetRTTI() const
{
    return &DAT_145a6ac98;
}
}   // namespace f4m_140c7cdc0

// @f4 0x140c7cdd0
namespace f4m_140c7cdd0 {
class ReferenceEffect;

unsigned int FUN_140c7cdd0(const ReferenceEffect*)
{
    return 0x8u;
}
}   // namespace f4m_140c7cdd0

// @f4 0x140c7cde0
namespace f4m_140c7cde0 {
class ReferenceEffect;

bool FUN_140c7cde0(const ReferenceEffect*)
{
    return false;
}
}   // namespace f4m_140c7cde0

// @f4 0x140c7cdf0
namespace f4m_140c7cdf0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
};

unsigned int FUN_140c7cdf0(UnkObject* self) {
    return self->unk41;
}
}   // namespace f4m_140c7cdf0

// @f4 0x140c7ce00
namespace f4m_140c7ce00 {
// Stand-in for the object whose flag byte this setter writes.
struct FlagObject
{
    void *unk00;
    void *unk08;
    void *unk10;
    void *unk18;
    void *unk20;
    void *unk28;
    void *unk30;
    void *unk38;
    unsigned char unk40;
    unsigned char unk41;
};

void FUN_140c7ce00(FlagObject *self, unsigned char value)
{
    self->unk41 = value;
}
}   // namespace f4m_140c7ce00

// @f4 0x140c7ce10
namespace f4m_140c7ce10 {
class ReferenceEffect;

// src: RTTI (slot 64 of ReferenceEffect's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c7ce10(ReferenceEffect* object)
{
}
}   // namespace f4m_140c7ce10

// @f4 0x140c7ce20
namespace f4m_140c7ce20 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140c7ce20(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c7ce20

// @f4 0x140c7ce40
namespace f4m_140c7ce40 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140c7ce40(void **item);
};

bool HolderStub::FUN_140c7ce40(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c7ce40

// @f4 0x140c7ce80
namespace f4m_140c7ce80 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140c7ce80(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c7ce80

// @f4 0x140c7ce90
namespace f4m_140c7ce90 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7ce90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7ce90

// @f4 0x140c7cee0
namespace f4m_140c7cee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7cee0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7cee0

// @f4 0x140c7cf30
namespace f4m_140c7cf30 {
// src: RTTI
class ReferenceEffectController
{
public:
    ReferenceEffectController() {}
    virtual ~ReferenceEffectController();

    void FUN_140c7cf30();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void ReferenceEffectController::FUN_140c7cf30()
{
    this->ReferenceEffectController::ReferenceEffectController();
}
}   // namespace f4m_140c7cf30

// @f4 0x140c7cf50
namespace f4m_140c7cf50 {
class ReferenceEffectController;

// src: RTTI (slot 1 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c7cf50(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7cf50

// @f4 0x140c7cf60
namespace f4m_140c7cf60 {
// Returns a zero value.
float FUN_140c7cf60()
{
    return 0.0f;
}
}   // namespace f4m_140c7cf60

// @f4 0x140c7cf70
namespace f4m_140c7cf70 {
extern float DAT_142c48d60;

float FUN_140c7cf70()
{
    return DAT_142c48d60;
}
}   // namespace f4m_140c7cf70

// @f4 0x140c7cf80
namespace f4m_140c7cf80 {
class ReferenceEffectController;

// src: RTTI (slot 4 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c7cf80(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7cf80

// @f4 0x140c7cf90
namespace f4m_140c7cf90 {
extern char DAT_145c08da0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140c7cf90() const;
};

const void* BGSProcedureRangeExecState::FUN_140c7cf90() const
{
    return &DAT_145c08da0;
}
}   // namespace f4m_140c7cf90

// @f4 0x140c7cfa0
namespace f4m_140c7cfa0 {
class ReferenceEffectController;

bool FUN_140c7cfa0(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7cfa0

// @f4 0x140c7cfb0
namespace f4m_140c7cfb0 {
class ReferenceEffectController;

bool FUN_140c7cfb0(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7cfb0

// @f4 0x140c7cfc0
namespace f4m_140c7cfc0 {
class ReferenceEffectController;

bool FUN_140c7cfc0(const ReferenceEffectController*)
{
    return true;
}
}   // namespace f4m_140c7cfc0

// @f4 0x140c7cfd0
namespace f4m_140c7cfd0 {
class ReferenceEffectController;

bool FUN_140c7cfd0(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7cfd0

// @f4 0x140c7cfe0
namespace f4m_140c7cfe0 {
class ReferenceEffectController;

// src: RTTI (slot 10 of ReferenceEffectController's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c7cfe0(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7cfe0

// @f4 0x140c7cff0
namespace f4m_140c7cff0 {
class Reference_140c7cff0
{
public:
    virtual void Unknown000();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0A0();
    virtual void Unknown0A8();
    virtual void Unknown0B0();
    virtual void Unknown0B8();
    virtual void Unknown0C0();
    virtual void Unknown0C8();
    virtual void Unknown0D0();
    virtual void Unknown0D8();
    virtual void Unknown0E0();
    virtual void Unknown0E8();
    virtual void Unknown0F0();
    virtual void Unknown0F8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual void Unknown150();
    virtual void Unknown158();
    virtual void Unknown160();
    virtual void Unknown168();
    virtual void Unknown170();
    virtual void Unknown178();
    virtual void Unknown180();
    virtual void Unknown188();
    virtual void Unknown190();
    virtual void Unknown198();
    virtual void Unknown1A0();
    virtual void Unknown1A8();
    virtual void Unknown1B0();
    virtual void Unknown1B8();
    virtual void Unknown1C0();
    virtual void Unknown1C8();
    virtual void Unknown1D0();
    virtual void Unknown1D8();
    virtual void Unknown1E0();
    virtual void Unknown1E8();
    virtual void Unknown1F0();
    virtual void Unknown1F8();
    virtual void Unknown200();
    virtual void Unknown208();
    virtual void Unknown210();
    virtual void Unknown218();
    virtual void Unknown220();
    virtual void Unknown228();
    virtual void Unknown230();
    virtual void Unknown238();
    virtual void Unknown240();
    virtual void Unknown248();
    virtual void Unknown250();
    virtual void Unknown258();
    virtual void Unknown260();
    virtual void Unknown268();
    virtual void Unknown270();
    virtual void Unknown278();
    virtual void Unknown280();
    virtual void Unknown288();
    virtual void Unknown290();
    virtual void Unknown298();
    virtual void Unknown2A0();
    virtual void Unknown2A8();
    virtual void Unknown2B0();
    virtual void Unknown2B8();
    virtual void Unknown2C0();
    virtual void Unknown2C8();
    virtual void Unknown2D0();
    virtual void Unknown2D8();
    virtual void Unknown2E0();
    virtual void Unknown2E8();
    virtual void Unknown2F0();
    virtual void Unknown2F8();
    virtual void Unknown300();
    virtual void Unknown308();
    virtual void Unknown310();
    virtual void Unknown318();
    virtual void Unknown320();
    virtual void Unknown328();
    virtual void Unknown330();
    virtual void Unknown338();
    virtual void Unknown340();
    virtual void Unknown348();
    virtual void Unknown350();
    virtual void Unknown358();
    virtual void Unknown360();
    virtual void Unknown368();
    virtual void Unknown370();
    virtual void Unknown378();
    virtual void Unknown380();
    virtual void Unknown388();
    virtual void Unknown390();
    virtual void Unknown398();
    virtual void Unknown3A0();
    virtual void Unknown3A8();
    virtual void Unknown3B0();
    virtual void Unknown3B8();
    virtual void Unknown3C0();
    virtual void Unknown3C8();
    virtual void Unknown3D0();
    virtual void Unknown3D8();
    virtual void Unknown3E0();
    virtual void Unknown3E8();
    virtual void Unknown3F0();
    virtual void Unknown3F8();
    virtual void Unknown400();
    virtual void Unknown408();
    virtual void Unknown410();
    virtual void Unknown418();
    virtual void Unknown420();
    virtual void Unknown428();
    virtual void Unknown430();
    virtual void Unknown438();
    virtual void Unknown440();
    virtual void Unknown448();
    virtual void Unknown450();
    virtual void Unknown458();
    virtual void* Slot460();   // 0x460
};

// src: RTTI (ReferenceEffectController, virtual slot 15)
class ReferenceEffectController
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual Reference_140c7cff0* GetTargetReference();   // 0x58

    void* FUN_140c7cff0();
};

// Forwards to the target reference's slot-140 virtual, or returns null without a target.
void* ReferenceEffectController::FUN_140c7cff0()
{
    Reference_140c7cff0* target = GetTargetReference();
    return target ? target->Slot460() : 0;
}
}   // namespace f4m_140c7cff0
