// src/f4staging/f4blk_140320000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>

// @f4 0x14032d5d0
namespace f4m_14032d5d0 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    void __fastcall FUN_140154520(void* form, void* file);
    int32_t __fastcall FUN_1401316e0(void* file);
    void __fastcall FUN_1401600f0(void* modl, void* file);
    void __fastcall FUN_140154230(void* form, void* file);
    void __fastcall FUN_1401317f0(void* file, void* dst, uint32_t sz);
    void* __fastcall FUN_141b0ecc0(void* outBuf, uint32_t sz, uint32_t align);
    void __fastcall FUN_141b0ed40(void* buf);
    void __fastcall FUN_1401544d0(void* form, void* file);
    void __fastcall FUN_140051400(void* obj, void* file);
    bool __fastcall FUN_140131730(void* file);
    char __fastcall FUN_1401312a0(void* file);
    void* __fastcall FUN_141b41d40(void* s, const char* txt);
    void __fastcall FUN_141b41fc0(void* dst, void* s);
    void __fastcall FUN_141b41e60(void* s);
}

struct _14032d5d0_Model {
    uint8_t pad00[0x30];
    uint64_t f30;
    float f38;
    uint32_t pad3C;
};

struct _14032d5d0_File {
    uint8_t pad00[0x2b8];
    uint32_t chunkSize;
};

struct _14032d5d0_TlsGuard {
    uint32_t saved;
    _14032d5d0_TlsGuard(uint32_t v) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~_14032d5d0_TlsGuard() { DAT_146a8c9c0 = saved; }
};

struct _14032d5d0_Buf {
    void* p;
    _14032d5d0_Buf(uint32_t sz) { FUN_141b0ecc0(this, sz, 8); }
    ~_14032d5d0_Buf() { FUN_141b0ed40(this); }
};
struct _14032d5d0_BSFS {
    void* p;
    ~_14032d5d0_BSFS() { FUN_141b41e60(this); }
};

struct _14032d5d0_Form {
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual void v138() {}
    virtual void v140() {}
    virtual void v148() {}
    virtual void v150() {}
    virtual void __fastcall Call158(void* f) {}
    virtual void v160() {}
    virtual void __fastcall Call168(void* f) {}
    virtual void v170() {}
    virtual void v178() {}
    virtual void v180() {}
    virtual void v188() {}
    virtual void v190() {}
    virtual void v198() {}
    virtual void v1a0() {}
    virtual void v1a8() {}
    virtual void v1b0() {}
    virtual void v1b8() {}
    virtual void v1c0() {}
    virtual void v1c8() {}
    virtual void v1d0() {}
    virtual void __fastcall Call1D8(void* edid) {}
    virtual void v1e0() {}
    virtual void v1e8() {}
    virtual void v1f0() {}
    virtual void v1f8() {}
    virtual void v200() {}
    virtual void v208() {}
    virtual void v210() {}
    virtual void v218() {}
    virtual void* __fastcall Call220() { return 0; }
    uint8_t pad08[24];
    _14032d5d0_Model modl;
    uint8_t f60[0x10];

    // src: reasoned name
    bool __fastcall Load(_14032d5d0_File* file);
};

bool __fastcall _14032d5d0_Form::Load(_14032d5d0_File* file) {
    if (FUN_1401312a0(file) != 'V') return false;
    FUN_140154520(this, file);
    for (int32_t tag = FUN_1401316e0(file); tag != 0; tag = FUN_140131730(file) ? FUN_1401316e0(file) : 0) {
        switch (tag) {
        case 0x44444f4d:
        case 0x44534f4d:
        case 0x4c444f4d:
        case 0x54444f4d:
            FUN_1401600f0(this ? &modl : 0, file);
            break;
        case 0x44414d56:
            FUN_140154230(this, file);
            break;
        case 0x43444f4d: {
            float v = 0.0f;
            FUN_1401317f0(file, &v, 4);
            _14032d5d0_Model* m = this ? &modl : 0;
            m->f38 = v;
            break;
        }
        case 0x44494445: {
            _14032d5d0_TlsGuard guard(0x62);
            _14032d5d0_Buf buf(file->chunkSize);
            void* p = buf.p;
            FUN_1401317f0(file, p, file->chunkSize);
            Call1D8(p);
            break;
        }
        case 0x444e424f:
            Call158(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f: {
            void* o = Call220();
            if (o) FUN_140051400(o, file);
            break;
        }
        case 0x4e525450:
            Call168(file);
            break;
        case 0x50435453:
            FUN_1401544d0(this, file);
            break;
        case 0x53444f4d: {
            uint32_t v = 0;
            FUN_1401317f0(file, &v, 4);
            _14032d5d0_Model* m = this ? &modl : 0;
            m->f30 = v;
            break;
        }
        case 0x4d414e42: {
            char buf[0x104];
            buf[0] = 0;
            FUN_1401317f0(file, buf, 0x104);
            if (buf[0]) {
                _14032d5d0_BSFS s;
                FUN_141b41fc0(f60 + 8, FUN_141b41d40(&s, buf));
            }
            break;
        }
        }
    }
    return true;
}
}   // namespace f4m_14032d5d0

// @f4 0x14032d920
namespace f4m_14032d920 {
class BSFixedString
{
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 size, unsigned __int64 alignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unk08[0x20 - 0x8];
};

class BGSModelMaterialSwap
{
public:
    virtual ~BGSModelMaterialSwap();

    uint8_t unk08[0x40 - 0x8];
};

class TESObjectANIO : public TESForm, public BGSModelMaterialSwap
{
public:
    virtual bool SetFormEditorID(const char* apEditorID);

    BSFixedString cFormEditorID;    // +0x60
    BSFixedString UnloadEventName;  // +0x68
};

// src: PC_PDB_2019 0x14032d920
bool TESObjectANIO::SetFormEditorID(const char* apEditorID)
{
    size_t size = strlen(apEditorID) + 1;
    MemoryManager::AutoScrapBuffer buffer(size, 8);
    char* pbuffer = static_cast<char*>(buffer.GetPtr());
    strcpy_s(pbuffer, size, apEditorID);
    bool changed;
    if (cFormEditorID == BSFixedString(pbuffer))
    {
        changed = false;
    }
    else
    {
        cFormEditorID = pbuffer;
        changed = true;
    }
    return changed;
}
}   // namespace f4m_14032d920

// @f4 0x14032d9f0
namespace f4m_14032d9f0 {
// The constructor of ConcreteObjectFormFactory<TESObjectANIO, 86, 28, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 86 (0x56); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectANIO;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14032d9f0 {
public:
    IFormFactory_14032d9f0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14032d9f0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_14032d9f0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14032d9f0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14032d9f0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESObjectANIO, 86, 28, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14032d9f0

// @f4 0x14032da60
namespace f4m_14032da60 {
// The destructor of ConcreteFormFactory<TESObjectANIO, 86>: clears the factory slot of form type 86 (0x56), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14032da60 {
public:
    virtual ~FormFactoryBase_14032da60() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectANIO;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14032da60 {
public:
    void FUN_14032da60();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14032da60()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectANIO, 86>::FUN_14032da60();
}   // namespace f4m_14032da60

// @f4 0x14032df20
namespace f4m_14032df20 {
// The base of every form and form component.  src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
    virtual void Unk01();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

class TESFile;

// src: PC_PDB_2019 TESForm
class TESForm : public BaseFormComponent {
public:
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 TESObject
class TESObject : public TESForm {
public:
    virtual ~TESObject();
};

class TESRace;

// src: PC_PDB_2019 TESRaceForm
class TESRaceForm : public BaseFormComponent {
public:
    TESRace* pFormRace;
};

// src: PC_PDB_2019 BGSBipedObjectForm
class BGSBipedObjectForm : public BaseFormComponent {
public:
    virtual ~BGSBipedObjectForm();

    uint32_t iBipedObjectSlots;
    uint32_t eArmorType;
};

// src: PC_PDB_2019 OBJ_ARMA
struct OBJ_ARMA {
    uint8_t cMalePriority;
    uint8_t cFemalePriority;
    uint8_t cMaleFaceMorphID;
    uint8_t cFemaleFaceMorphID;
    float fDetectionSoundValue;
    float fWeaponAdjust;
    uint32_t unkC;
};

class BGSMaterialSwap;

// src: PC_PDB_2019 TESModel
class TESModel : public BaseFormComponent {
public:
    const char* cModel;
    void* pTextures;
    void* pMaterials;
    void* pAddons;
    uint8_t cNumTextures;
    uint8_t cNumAddons;
};

// src: PC_PDB_2019 BGSModelMaterialSwap
class BGSModelMaterialSwap : public TESModel {
public:
    virtual ~BGSModelMaterialSwap();

    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

// src: PC_PDB_2019 0x141b10fc0 (BSTArrayBase::~BSTArrayBase)
void FUN_141b10fc0(BSTArrayBase* apBase);
// src: PC_PDB_2019 0x141b11250 (BSTArrayHeapAllocator::~BSTArrayHeapAllocator)
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 BSTArray<T,BSTArrayHeapAllocator>
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class BGSTextureSet;
class BGSListForm;
class BGSFootstepSet;
class BGSArtObject;

// An armor addon: the models a piece of armor shows on each race.  src: PC_PDB_2019 TESObjectARMA
class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm {
public:
    virtual ~TESObjectARMA();

    OBJ_ARMA data;  // +0x40
    BGSModelMaterialSwap bipedModel[2];  // +0x50
    BGSModelMaterialSwap bipedModelFacebones[2];  // +0xd0
    BGSModelMaterialSwap bipedModel1stPerson[2];  // +0x150
    BGSTextureSet* pSkinTexturesA[2];  // +0x1d0
    BGSListForm* pSkinTextureSwapListsA[2];  // +0x1e0
    BSTArray<TESRace*> AdditionalRaces;  // +0x1f0
    BGSFootstepSet* pFootstepSet;  // +0x208
    BGSArtObject* pArtObject;  // +0x210
    void* pScaleModifiers[2];  // +0x218  BSTHashMap<BSFixedString,NiPoint3>* (not touched here)
};

// src: PC_PDB_2019 0x14032df20
TESObjectARMA::~TESObjectARMA()
{
    bipedModel[0].ClearDataComponent();
    bipedModel[1].ClearDataComponent();
    bipedModelFacebones[0].ClearDataComponent();
    bipedModelFacebones[1].ClearDataComponent();
    bipedModel1stPerson[0].ClearDataComponent();
    bipedModel1stPerson[1].ClearDataComponent();
}
}   // namespace f4m_14032df20
