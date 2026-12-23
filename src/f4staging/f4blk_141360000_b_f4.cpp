// src/f4staging/f4blk_141360000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14136bcc0
namespace f4m_14136bcc0 {
class BGSStoryEvent {public:unsigned int uiID,uiIndex;unsigned __int64 MemberArray[6];unsigned int QValue(unsigned int)const;};
namespace BSScript {
class IVirtualMachine;
class TypeInfo {
public:
 enum RawType { None=0,Object=1,String=2,Int=3,Bool=5 };
 union Data {unsigned __int64 uiRawData;RawType eRawType;Data():uiRawData(0){}}uData;
 TypeInfo(RawType raw){uData.eRawType=raw;}
 RawType GetRawType()const;
};
class Variable {
public:
 TypeInfo VarType;unsigned __int64 uiValue;
 explicit Variable(const TypeInfo& type):VarType(type),uiValue(0){}
 void SetBool(bool value){if(VarType.GetRawType()==TypeInfo::Bool)uiValue=value;}
 ~Variable(){Cleanup();}
 Variable& operator=(Variable&& other){std::swap(VarType.uData.uiRawData,other.VarType.uData.uiRawData);std::swap(uiValue,other.uiValue);return *this;}
private:void Cleanup();
};
}
namespace GameScript {namespace {
class StoryEventArgConverterBase {public:unsigned int uiIndex;};
class BoolStoryEventArgConverter:public StoryEventArgConverterBase {
public:void ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine& arVM,BSScript::Variable& arVariable)const;
};
// src: PC_PDB_2019 0x14136bcc0
void BoolStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine&,BSScript::Variable& arVariable)const {
 unsigned int value=aEvent.QValue(uiIndex);
 BSScript::TypeInfo type(BSScript::TypeInfo::Bool);
 BSScript::Variable converted(type);
 converted.SetBool(value!=0);
 arVariable=std::move(converted);
}
}}
}   // namespace f4m_14136bcc0

// @f4 0x14136be30
namespace f4m_14136be30 {
class BGSStoryEvent;
class TESForm;

namespace BSScript {

class IVirtualMachine;

// A value held by a script.  src: PC_PDB_2019
class Variable {
public:
    ~Variable() { Cleanup(); }

private:
    void Cleanup();

public:
    uint64_t varType;
    uint64_t value;
};

}

// The names below are the ones the binary's symbol map gives these calls.
struct _14135ccc0_Variable;
struct _14135ccc0_VM;
_14135ccc0_Variable* BindScriptObject_14135ccc0(_14135ccc0_Variable* apVariable, void* apObject, _14135ccc0_VM* apVM);

TESForm* FUN_1407ec720(const BGSStoryEvent& aEvent, uint32_t auiIndex);

// Converts one story event argument (a keyword) into a script variable.
// src: PC_PDB_2019 0x14136be30
namespace GameScript {
namespace {

struct KeywordStoryEventArgConverter {
    uint32_t uiIndex;

    void ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const;
};

void KeywordStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const
{
    BSScript::Variable var;
    BindScriptObject_14135ccc0((_14135ccc0_Variable*)&var, FUN_1407ec720(aEvent, uiIndex), (_14135ccc0_VM*)&arVM);
    uint64_t t = arVariable.varType; arVariable.varType = var.varType; var.varType = t;
    uint64_t v = var.value; var.value = arVariable.value; arVariable.value = v;
}

}
}
}   // namespace f4m_14136be30

// @f4 0x14136bf10
namespace f4m_14136bf10 {
// Variable payload move follows submitted UInt sibling sub_a1123b9062524d55831c,
// sol-1/clm_ff41e4c5692943f7b06c/candidate.cpp; adapted reference semantics below.
// Reconstructed using Library L0582 (measured, proposed), probe 0x140c7dc40.
// Current target 0x14136bf10 has its own packet and ownership semantics.

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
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
    typedef T Object;
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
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
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


template<class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::Object> {
public:
    typedef typename Interface::Object Object;
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<Object, BSUntypedPointerHandle<21,5> >& handle) {
        Interface::GetSmartPointer(handle, *this);
    }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;
class BGSStoryEvent {
public:
    unsigned int uiID,uiIndex;
    unsigned __int64 MemberArray[6];
    ObjectRefHandle QRef(unsigned int) const;
};
namespace BSScript {
class IVirtualMachine;
class TypeInfo { public: union Data { unsigned __int64 uiRawData; } uData; };
class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
    ~Variable() { Cleanup(); }
    Variable& operator=(Variable&& other) {
        std::swap(VarType.uData.uiRawData, other.VarType.uData.uiRawData);
        std::swap(other.uiValue, uiValue);
        return *this;
    }
private: void Cleanup();
};
}
// PDB identity: BSScript::Internal::CreateVarFromValue<TESObjectREFR>.
// This specialization's linkage name is not bound in the current shared map.
BSScript::Variable FUN_14135c630(TESObjectREFR*, BSScript::IVirtualMachine&);
namespace GameScript { namespace {
class StoryEventArgConverterBase { public: unsigned int uiIndex; };
class RefStoryEventArgConverter : public StoryEventArgConverterBase {
public: void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable&) const;
};
// src: PC_PDB_2019 0x14136bf10
void RefStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > pobj(aEvent.QRef(uiIndex));
    BSScript::Variable converted = FUN_14135c630(pobj.m_pObject, arVM);
    arVariable = std::move(converted);
}
} }
}   // namespace f4m_14136bf10

// @f4 0x14136bfc0
namespace f4m_14136bfc0 {
class BGSStoryEvent {public:unsigned int uiID,uiIndex;unsigned __int64 MemberArray[6];unsigned int QValue(unsigned int)const;};
namespace BSScript {
class IVirtualMachine;
class TypeInfo {
public:
 enum RawType { None=0,Object=1,String=2,Int=3 };
 union Data {unsigned __int64 uiRawData;RawType eRawType;Data():uiRawData(0){}}uData;
 TypeInfo(RawType raw){uData.eRawType=raw;}
 RawType GetRawType()const;
};
class Variable {
public:
 TypeInfo VarType;unsigned __int64 uiValue;
 explicit Variable(const TypeInfo& type):VarType(type),uiValue(0){}
 void SetUInt(unsigned int value){if(VarType.GetRawType()==TypeInfo::Int)uiValue=value;}
 ~Variable(){Cleanup();}
 Variable& operator=(Variable&& other){std::swap(VarType.uData.uiRawData,other.VarType.uData.uiRawData);std::swap(uiValue,other.uiValue);return *this;}
private:void Cleanup();
};
}
namespace GameScript {namespace {
class StoryEventArgConverterBase {public:unsigned int uiIndex;};
class UIntStoryEventArgConverter:public StoryEventArgConverterBase {
public:void ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine& arVM,BSScript::Variable& arVariable)const;
};
// src: PC_PDB_2019 0x14136bfc0
void UIntStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine&,BSScript::Variable& arVariable)const {
 unsigned int value=aEvent.QValue(uiIndex);
 BSScript::TypeInfo type(BSScript::TypeInfo::Int);
 BSScript::Variable converted(type);
 converted.SetUInt(value);
 arVariable=std::move(converted);
}
}}
}   // namespace f4m_14136bfc0
