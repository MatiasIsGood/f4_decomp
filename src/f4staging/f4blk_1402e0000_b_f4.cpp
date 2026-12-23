// src/f4staging/f4blk_1402e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x1402eb140
namespace f4m_1402eb140 {
// src: PC_PDB_2019 0x1402eb140

// One record in the debris form's data list.
struct BGSDebrisData
{
    uint64_t unk00;        // 0x00
    uint64_t unk08;        // 0x08
    uint64_t unk10;        // 0x10
    uint64_t unk18;        // 0x18
    uint64_t unk20;        // 0x20
    uint64_t unk28;        // 0x28
    uint64_t unk30;        // 0x30
    uint64_t unk38;        // 0x38
    uint64_t unk40;        // 0x40
    const char* pszModelPath; // 0x48
};

// Base form type; only its size matters here.
class TESForm
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();

    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
};

// Preloadable base; one vtable pointer.
class BGSPreloadable
{
public:
    virtual void Unused0();
};

class BGSDebris : public TESForm, public BGSPreloadable
{
public:
    void TestHavokLayer();

    BSSimpleList<BGSDebrisData*> DataList; // 0x28
};

// Reference-counted scene object.
class NiRefObject
{
public:
    virtual void Unused0();
    void DeleteThis();
    virtual void Delete();

    long refCount; // 0x08
};

class NiNode : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();

    T* m_pObject; // 0x00
};

template <class T>
NiPointer<T>::~NiPointer()
{
    if (m_pObject)
        m_pObject->DeleteThis();
}

void NiRefObject::DeleteThis()
{
    if (_InterlockedDecrement(&refCount) == 0)
        Delete();
}

namespace BSResource
{
enum ErrorCode
{
    kErrorCode_None
};
}

namespace BSModelDB
{
namespace DBTraits
{
struct ArgsType
{
    uint64_t unk00;      // 0x00
    uint8_t unk08_0 : 1; // 0x08
    uint8_t unk08_1 : 1;
    uint8_t unk08_2 : 1;
    uint8_t unk08_3 : 1;
    uint8_t unk08_4 : 1;
    uint8_t unk08_5 : 1;
    uint8_t unk08_6 : 2;
};
}

BSResource::ErrorCode Demand(const char* pszPath, NiPointer<NiNode>& spModel, const DBTraits::ArgsType& kArgs);
}

// Visitor handed to the scene-graph walk; the walk calls it for each object.
struct HavokLayerVisitor
{
    bool* pbFound; // 0x00
};

extern void FUN_1402ebd00(NiNode* pRoot, HavokLayerVisitor& rVisitor);

void BGSDebris::TestHavokLayer()
{
    for (BSSimpleList<BGSDebrisData*>* pNode = &DataList; pNode; pNode = pNode->m_pkNext)
    {
        BGSDebrisData* pData = pNode->m_item;
        if (!pData)
            continue;

        const char* pszModelPath = pData->pszModelPath;
        if (!pszModelPath)
            continue;
        if (strlen(pszModelPath) == 0)
            continue;

        NiPointer<NiNode> spModel;
        BSModelDB::DBTraits::ArgsType kArgs;
        kArgs.unk00 = 0;
        kArgs.unk08_0 = 1;
        kArgs.unk08_1 = 0;
        kArgs.unk08_2 = 1;
        kArgs.unk08_3 = 1;
        kArgs.unk08_4 = 0;
        kArgs.unk08_5 = 1;
        BSModelDB::Demand(pszModelPath, spModel, kArgs);

        bool bHasHavokLayer = false;
        if (spModel.m_pObject)
        {
            HavokLayerVisitor kVisitor;
            kVisitor.pbFound = &bHasHavokLayer;
            FUN_1402ebd00(spModel.m_pObject, kVisitor);
        }
    }
}
}   // namespace f4m_1402eb140

// @f4 0x1402ebe60
namespace f4m_1402ebe60 {
// The constructor of ConcreteObjectFormFactory<BGSDebris, 91, 36, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 91 (0x5b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSDebris;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402ebe60 {
public:
    IFormFactory_1402ebe60(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402ebe60();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1402ebe60* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402ebe60 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402ebe60(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSDebris, 91, 36, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402ebe60
