// src/f4staging/f4blk_140320000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140322320
namespace f4m_140322320 {
class NiNode;
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};
extern const NiRTTI DAT_145c0a148;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

struct NiMatrix3 { float m_pEntry[3][4]; };  // three four-float rows
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};


class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class NiLight : public NiAVObject {};

// src: PC_PDB_2019 0x140322320
NiLight* FindLight(NiNode* apNode)
{
    NiLight* light = 0;
    if (!apNode)
        return 0;
    for (unsigned int i = 0; i < apNode->m_kChildren.m_usSize && !light; ++i)
    {
        NiAVObject* child = apNode->m_kChildren.m_pBase[i];
        if (child)
        {
            NiPointer<NiAVObject> keepAlive(child);
            if (child->IsNode())
                light = FindLight(static_cast<NiNode*>(child));
            else
            {
                for (const NiRTTI* type = child->GetRTTI(); type; type = type->m_pkBaseRTTI)
                    if (type == &DAT_145c0a148)
                        return static_cast<NiLight*>(child);
            }
        }
    }
    return light;
}
}   // namespace f4m_140322320

// @f4 0x140322c10
namespace f4m_140322c10 {
// The constructor of ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 34 (0x22); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectLIGH;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140322c10 {
public:
    IFormFactory_140322c10(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140322c10();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_140322c10* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140322c10 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140322c10(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140322c10

// @f4 0x140322d20
namespace f4m_140322d20 {
// The destructor of ConcreteFormFactory<TESObjectLIGH, 34>: clears the factory slot of form type 34 (0x22), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140322d20 {
public:
    virtual ~FormFactoryBase_140322d20() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectLIGH;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140322d20 {
public:
    void FUN_140322d20();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_140322d20()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectLIGH, 34>::FUN_140322d20();
}   // namespace f4m_140322d20
