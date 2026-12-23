// src/f4staging/f4blk_140b30000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b31640
namespace f4m_140b31640 {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);
void FUN_140b306c0(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        FUN_1400244d0(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool FUN_140b31640(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        FUN_140b306c0(object);
    }
    return changed;
}
}   // namespace f4m_140b31640

// @f4 0x140b31f00
namespace f4m_140b31f00 {
namespace Scaleform {
namespace GFx {

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_UInt = 0x04,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool GetElement(void* pdata, unsigned int idx, Value* pval) const;
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(NULL), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool GetElement(unsigned int idx, Value* pval) const
    {
        return pObjectInterface->GetElement(mValue.pData, idx, pval);
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = NULL;
    }

    union ValueUnion
    {
        double NValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        void* pData;
        bool BValue;
    };

    ObjectInterface* pObjectInterface;  // +0x00
    ValueType Type;                     // +0x08
    ValueUnion mValue;                  // +0x10
    size_t DataAux;                     // +0x18
};

}  // namespace GFx
}  // namespace Scaleform

// The menu-side state the entries are counted against.
struct InventoryCountState
{
    uint8_t pad00[8];
    Scaleform::GFx::Value Root;      // +0x08
    Scaleform::GFx::Value ItemList;  // +0x28
    uint8_t pad48[4];
    uint32_t uReturnedCount;         // +0x4c
    uint32_t uFilterFlags;           // +0x50
};

void FUN_140b31f00(InventoryCountState* state, unsigned int index, Scaleform::GFx::Value* entry)
{
    Scaleform::GFx::Value filterFlag;
    if (entry->GetMember("filterFlag", &filterFlag) && (state->uFilterFlags & filterFlag.GetUInt()))
    {
        Scaleform::GFx::Value invCount;
        Scaleform::GFx::Value usedCount;
        Scaleform::GFx::Value accountedFor;
        Scaleform::GFx::Value element;
        state->ItemList.GetElement(index, &element);
        entry->GetMember("invCount", &invCount);
        entry->GetMember("usedCount", &usedCount);
        invCount.SetUInt(invCount.GetUInt() + usedCount.GetUInt());
        usedCount.SetUInt(0);
        state->Root.GetMember("accountedFor", &accountedFor);
        accountedFor.SetUInt(accountedFor.GetUInt() - state->uReturnedCount);
        element.SetMember("usedCount", usedCount);
        element.SetMember("invCount", invCount);
        state->Root.SetMember("accountedFor", accountedFor);
    }
}
}   // namespace f4m_140b31f00
