// src/f4staging/f4blk_140bf0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x140bf9040
namespace f4m_140bf9040 {
namespace BSStringPool { class Entry; }

class BSFixedStringCS
{
public:
    const char* QString() const;
private:
    BSStringPool::Entry* pData;
};

namespace BSContainer
{
    enum ForEachResult { Stop = 0, Continue = 1 };   // value names are guesses
}

namespace Scaleform {
template <class T> class Ptr
{
public:
    T* GetPtr() const { return pObject; }
private:
    T* pObject;
};

namespace GFx {
class Movie;

class Value
{
public:
    enum ValueType {
        VT_Undefined = 0, VT_Boolean = 2, VT_Int = 4, VT_String = 6, VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool PushBack(void* pdata, const Value& value);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    void SetString(const char* pstr)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstr;
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool PushBack(const Value& val)
    {
        return pObjectInterface->PushBack(mValue.pData, val);
    }

private:
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    union ValueUnion {
        int IValue;
        bool BValue;
        const char* pString;
        void* pData;
    };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

// Movie::CreateObject(Value*, const char* className, const Value* args, unsigned nargs)
void FUN_1420ff480(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName,
                   const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);

namespace Private
{
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};
}

class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;   // slot 7
    virtual const char* GetFullName() const;          // slot 8
    BSFixedString strFullName;
};

class TESDescription : public BaseFormComponent
{
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    unsigned int uiDescriptionText;   // meaning unknown
};

class TESIcon : public BaseFormComponent
{
public:
    BSFixedString strTextureName;
};

class BGSPerk;

class Actor
{
public:
    unsigned char GetPerkRank(const BGSPerk* apPerk);
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter* DAT_145aa4388;

class BGSPerk : public TESForm, public TESFullName, public TESDescription, public TESIcon
{
public:
    struct Data
    {
        bool bTrait;
        signed char cLevel;
        signed char cNumRanks;
        bool bPlayable;
        bool bHidden;
    };
    Data data;
    void* pConditions;          // TESCondition, layout not needed
    Private::BSTArray<void*> perkEntries;  // BGSPerkEntry*
    BGSPerk* pNextPerk;
    void* pSound;               // BGSSoundDescriptorForm*
    BSFixedStringCS strSWFFile;
};

class WorkshopMenu
{
public:
    char pad00[0x40];
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
};

struct lambda_2aeb1de86f17743bd64d1ff2035c6686
{
    WorkshopMenu* __this;
    Scaleform::GFx::Value* perkArray;
    BSContainer::ForEachResult operator()(BGSPerk* apPerk) const;
};

// src: PC_PDB_2019 0x140bf9040
BSContainer::ForEachResult lambda_2aeb1de86f17743bd64d1ff2035c6686::operator()(BGSPerk* apPerk) const
{
    Scaleform::GFx::Value tmpVal;
    FUN_1420ff480(__this->uiMovie.GetPtr(), &tmpVal, 0, 0, 0);
    Scaleform::GFx::Value perkInfo;

    BGSPerk* pFirstRank = 0;
    for (BGSPerk* pPerk = apPerk; pPerk && pPerk->pNextPerk && !pFirstRank; ) {
        // Q14: the game reads this rank's level before stepping to the next rank
        signed char cLevel = pPerk->data.cLevel;
        pPerk = pPerk->pNextPerk;
        if (cLevel > pPerk->data.cLevel)
            pFirstRank = pPerk;
    }
    if (!pFirstRank)
        pFirstRank = apPerk;

    if (pFirstRank) {
        perkInfo.SetString(static_cast<TESFullName*>(pFirstRank)->GetFullName());
        tmpVal.SetMember("perkName", perkInfo);
        tmpVal.SetMember("perkLocked", Scaleform::GFx::Value(DAT_145aa4388->GetPerkRank(apPerk) == 0));
        tmpVal.SetMember("perkID", Scaleform::GFx::Value(static_cast<int>(pFirstRank->iFormID)));
        tmpVal.SetMember("swfName", Scaleform::GFx::Value(apPerk->strSWFFile.QString()));

        int iRank = 1;
        for (BGSPerk* pPerk = pFirstRank; pPerk && pPerk->pNextPerk && pPerk != apPerk; pPerk = pPerk->pNextPerk)
            ++iRank;
        tmpVal.SetMember("perkRank", Scaleform::GFx::Value(iRank));
        perkArray->PushBack(tmpVal);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140bf9040
