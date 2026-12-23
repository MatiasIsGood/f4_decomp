// src/f4staging/f4blk_1404b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1404b23c0
namespace f4m_1404b23c0 {
// The constructor of ConcreteObjectFormFactory<BGSMaterialObject, 130, 85, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 130 (0x82); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMaterialObject;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404b23c0 {
public:
    IFormFactory_1404b23c0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404b23c0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1404b23c0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404b23c0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404b23c0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSMaterialObject, 130, 85, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404b23c0

// @f4 0x1404b2640
namespace f4m_1404b2640 {
// The destructor of ConcreteFormFactory<BGSMaterialObject, 130>: clears the factory slot of form type 130 (0x82), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404b2640 {
public:
    virtual ~FormFactoryBase_1404b2640() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMaterialObject;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404b2640 {
public:
    void FUN_1404b2640();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1404b2640()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMaterialObject, 130>::FUN_1404b2640();
}   // namespace f4m_1404b2640

// @f4 0x1404b2eb0
namespace f4m_1404b2eb0 {
// src: PC_PDB_2019 0x1404b2eb0
// virtual BGSMaterialType::~BGSMaterialType() (Shared/TESForms/Gameplay/BGSMaterialType.cpp): drops the material from
// the material-ID map, clears the breakable FX model, then the members and the TESForm base go.

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* _Dst, size_t _DstSize, const void* _Src, size_t _MaxCount);

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;   // 00
};

// src: PC_PDB_2019 (BaseFormComponent: slot 3 is ClearDataComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void VirtualSlot01();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

// src: PC_PDB_2019 (TESModel)
class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel();

    BSFixedString cModel;          // 08
    unsigned int* pTextures;       // 10
    unsigned int* pMaterials;      // 18
    unsigned int* pAddons;         // 20
    char cNumTextures;             // 28
    char cNumAddons;               // 29
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    void* pSourceFiles;            // 08
    unsigned int iFormFlags;       // 10
    unsigned int iFormID;          // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;       // 1a
};

// src: PC_PDB_2019 (NiColor)
struct NiColor
{
    float r, g, b;
};

class BGSImpactDataSet;

// src: PC_PDB_2019
class BGSMaterialType : public TESForm
{
public:
    virtual ~BGSMaterialType();

    TESModel BreakableFXModel;                // 20
    BGSMaterialType* pParentType;             // 50
    BGSImpactDataSet* pHavokImpactDataSet;    // 58
    BSFixedString MaterialName;               // 60
    unsigned int uiMaterialID;                // 68
    NiColor MaterialColor;                    // 6c
    float fBuoyancy;                          // 78
    unsigned int uiFlags;                     // 7c
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, BGSMaterialType*>, the scatter table of materials by ID)
struct MaterialTypeMap
{
    struct Entry
    {
        unsigned int uiKey;           // 00
        BGSMaterialType* pValue;      // 08
        Entry* pNext;                 // 10
    };

    __forceinline bool Remove(unsigned int auiKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry->pNext)
            {
                Entry* pPrev = 0;
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        Entry* pNextEntry = pEntry->pNext;
                        if (pNextEntry == pEOL)
                        {
                            if (pPrev)
                                pPrev->pNext = pEOL;
                            pEntry->pNext = 0;
                        }
                        else
                        {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(Entry), pNextEntry, sizeof(Entry));
                            pNextEntry->pNext = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != pEOL);
            }
        }
        return false;
    }

    unsigned int uiPad00;   // 00
    unsigned int uiSize;    // 04
    unsigned int uiFree;    // 08
    unsigned int uiLastFree;    // 0c
    Entry* pEOL;            // 10
    void* pAllocPad;        // 18
    Entry* pEntries;        // 20
};

extern MaterialTypeMap DAT_1436ef340;   // the materials by ID

BGSMaterialType::~BGSMaterialType()
{
    DAT_1436ef340.Remove(uiMaterialID);
    BaseFormComponent* pModel = &BreakableFXModel;
    pModel->ClearDataComponent();
}
}   // namespace f4m_1404b2eb0

// @f4 0x1404b2fa0
namespace f4m_1404b2fa0 {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();

    const char* data;
};

void FUN_141b41fc0(BSFixedString* destination, const BSFixedString& source);

extern const NiPoint3 DAT_143848c20;

class Resettable {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Reset();
};

struct SoundState {
    uint8_t unk00[0x20];
    Resettable output;
    uint8_t unk28[0x28];
    void* handle;
    void* source;
    BSFixedString name;
    uint32_t flags;
    NiPoint3 position;
    float volume;
    uint32_t state;
};

// Clears the state back to its defaults and resets the output.
void FUN_1404b2fa0(SoundState* state) {
    FUN_141b41fc0(&state->name, BSFixedString(0));
    state->handle = 0;
    state->flags = 0;
    state->state = 0;
    state->position = DAT_143848c20;
    state->source = 0;
    state->volume = 1.0f;
    state->output.Reset();
}
}   // namespace f4m_1404b2fa0
