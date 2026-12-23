// src/f4staging/f4blk_140b10000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x140b15730
namespace f4m_140b15730 {
class TESForm;

class TESFullName {
public:
    static const char* GetFullName(const TESForm* form) throw();
};

class BSFixedStringCS {
public:
    const char* QString() const throw();
};

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* pthis, Value* presult, const char* pmethodName, const Value* pargs, size_t argCount,
                    bool isDObj) throw();
        void ObjectAddRef(Value* pval, void* pobj) throw();
        void ObjectRelease(Value* pval, void* pobj) throw();
    };

    Value() : pOI(0), Type(0) {}
    Value(const char* s) : pOI(0), Type(6) { String = s; }
    Value(uint32_t u) : pOI(0), Type(4) { UInt = u; }
    ~Value() {
        if (IsRefCounted()) {
            pOI->ObjectRelease(this, pObj);
            pOI = 0;
        }
        Type = 0;
    }

    Value& operator=(const Value& o) {
        if (IsRefCounted()) {
            pOI->ObjectRelease(this, pObj);
            pOI = 0;
        }
        Type = o.Type;
        pObj = o.pObj;
        extra = o.extra;
        if (o.IsRefCounted()) {
            pOI = o.pOI;
            pOI->ObjectAddRef(this, pObj);
        }
        return *this;
    }

    bool IsRefCounted() const { return ((Type >> 6) & 1) != 0; }

    ObjectInterface* pOI;
    uint32_t Type;
    union {
        const char* String;
        uint32_t UInt;
        void* pObj;
    };
    void* extra;
};

}  // namespace GFx
}  // namespace Scaleform

typedef Scaleform::GFx::Value GFxValue;

struct ExamineComponent {
    TESForm* form;
    uint32_t count;
};

// Lambda closure: outer is the captured pointer chain, owner holds the movie value at +0xe0.
struct ExamineConfirmClosure {
    char** outer;
    char* owner;

    int operator()(const ExamineComponent& aComponent) const;
};

// src: reasoned name; PC_PDB_2019 0x140b15730 names this the operator() of a lambda that adds a component source
int ExamineConfirmClosure::operator()(const ExamineComponent& aComponent) const {
    GFxValue args[4];
    args[0] = GFxValue(reinterpret_cast<const BSFixedStringCS*>(*outer + 0x20)->QString());
    args[1] = 1u;
    args[2] = GFxValue(TESFullName::GetFullName(aComponent.form));
    args[3] = aComponent.count;

    GFxValue& host = *reinterpret_cast<GFxValue*>(owner + 0xe0);
    const bool isObject = (host.Type & 0x8f) == 0x0a;
    host.pOI->Invoke(host.pObj, 0, "AddComponentSource", args, 4, isObject);
    return 1;
}
}   // namespace f4m_140b15730

// @f4 0x140b15a70
namespace f4m_140b15a70 {
extern const char DAT_142c4bb83[];

class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiStart);
}

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectAddRef(Value* apValue, void* apData);
        void ObjectRelease(Value* apValue, void* apData);
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs,
                    bool abIsDisplayObject);
    };

    enum ValueType
    {
        VT_Undefined = 0,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    union ValueUnion
    {
        unsigned int UInt;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UInt = auiValue; }
    Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }
    Value(const Value& arSource)
        : pObjectInterface(0), Type(arSource.Type), mValue(arSource.mValue), DataAux(arSource.DataAux)
    {
        if (arSource.IsManagedValue())
        {
            pObjectInterface = arSource.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    const Value& operator=(const Value& arSource)
    {
        if (this != &arSource)
        {
            if (IsManagedValue())
                ReleaseManagedValue();
            Type = arSource.Type;
            mValue = arSource.mValue;
            DataAux = arSource.DataAux;
            if (arSource.IsManagedValue())
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }
        }
        return *this;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiNumArgs)
    {
        return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiNumArgs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

// Hash map with the members this lookup reads; fields named uiUnknown are guesses.
template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned int uiUnknown08;       // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    unsigned __int64 uiAllocator;   // meaning unknown (allocator state)
    Entry* pTable;
};

struct ComponentSourceData   // src: reasoned
{
    unsigned __int64 uiUnknown00;
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    BSTHashMap<const TESForm*, unsigned int, BSTDefaultScatterTable> Counts;   // +0x28
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    bool bInputEventHandlingEnabled;
};

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    long RefCount;
};

namespace Scaleform
{
    template <class T> class Ptr { T* pObject; };
    namespace GFx { class Movie; }
}

// Menu member names are inferred from their use.
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value menuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
    BSFixedString customRendererName;
    BSFixedString menuName;
    unsigned int menuFlags;
    unsigned int uiUnknown5C;   // meaning unknown
    unsigned int uiUnknown60;   // meaning unknown
    unsigned char uiUnknown64;  // meaning unknown
    unsigned int uiUnknown68;   // meaning unknown
};

class BSGFxShaderFXTarget;
class ButtonHintBar;
struct UIShaderFXInfo;

class GameMenuBase : public IMenu
{
public:
    BSTArray<BSGFxShaderFXTarget*> shaderFXObjects;
    BSGFxShaderFXTarget* filterHolder;
    ButtonHintBar* buttonHintBar;
    BSTArray<UIShaderFXInfo> shaderFXInfos;
    BSTArray<UIShaderFXInfo> backgroundFXInfos;
    unsigned __int64 uiShaderFXLock;   // a BSReadWriteLock in the original
    BSFixedString hudMode;
    bool hasHUDMode;
};

class ExamineConfirmMenu : public GameMenuBase
{
public:
    Scaleform::GFx::Value ComponentList;   // +0xE0 // src: reasoned
};

namespace BSContainer
{
    enum ForEachResult   // src: reasoned
    {
        FER_Stop = 0,
        FER_Continue = 1
    };
}

struct lambda_fb438109b76026087756d29d044119a2   // src: PC_PDB_2019 0x140b15a70
{
    ComponentSourceData** ppData;
    ExamineConfirmMenu* pMenu;

    BSContainer::ForEachResult operator()(const TESForm* apForm, unsigned int aNeeded) const;
};

// src: PC_PDB_2019 0x140b15a70
BSContainer::ForEachResult lambda_fb438109b76026087756d29d044119a2::operator()(const TESForm* apForm, unsigned int aNeeded) const
{
    if (apForm->IsBoundObject())
    {
        Scaleform::GFx::Value args[5];
        args[0] = DAT_142c4bb83;
        args[1] = 1u;
        args[2] = TESFullName::GetFullName(apForm);
        args[3] = aNeeded;
        unsigned int uiCount = 0;
        (*ppData)->Counts.GetAtImpl(apForm, uiCount);
        args[4] = uiCount;
        pMenu->ComponentList.Invoke("AddComponentSource", 0, args, 5);
    }
    return BSContainer::FER_Continue;
}
}   // namespace f4m_140b15a70
