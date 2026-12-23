// src/f4staging/f4blk_140af0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140afe630
namespace f4m_140afe630 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& a_crc, unsigned int a_val, unsigned int a_len);
}

namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VT_ManagedBit = 1 << 6,
        VT_TypeMask = 0x8F
    };

    class ObjectInterface {
    public:
        void ObjectAddRef(Value* pval, void* pobj);
        void ObjectRelease(Value* pval, void* pobj);
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        const char* pString;
        void* pData;
    };

    __forceinline Value() : pObjectInterface(0), Type(VT_Undefined) {}

    __forceinline Value(int v) : pObjectInterface(0), Type(VT_Int)
    {
        mValue.IValue = v;
    }

    __forceinline Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt)
    {
        mValue.UIValue = v;
    }

    __forceinline Value(const Value& src) : pObjectInterface(0), Type(src.Type)
    {
        mValue = src.mValue;
        mDataAux = src.mDataAux;
        if (src.IsManagedValue()) {
            pObjectInterface = src.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }

    __forceinline ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    __forceinline bool IsManagedValue() const
    {
        return (Type & VT_ManagedBit) != 0;
    }

    __forceinline bool IsDisplayObject() const
    {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    __forceinline bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    __forceinline bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 mDataAux;
};
}
}

void FUN_1420ff480(void* pMovieView, Scaleform::GFx::Value* pVal, unsigned int a2, unsigned int a3, unsigned int a4);
unsigned int* FUN_140411410(void* player, unsigned int* outHandle);  // TESObjectREFR::GetHandle
void FUN_140b010a0(const void* item, const void* wrap);

struct BarterEntryArg {
    unsigned int m_handleId;
    unsigned int m_pad04;
    unsigned int m_flags;
    unsigned int m_pad0c;
    const unsigned short* m_stackIds;
    unsigned int m_stackCount;
};

struct BarterData;

struct BarterMapEntry {
    unsigned int key;
    unsigned int pad04;
    BarterData* value;
    BarterMapEntry* next;
};

class BGSInventoryItem;

class BGSInventoryItem {
public:
    unsigned char pad00[0x08];
    void* stacks;

    template <class Func>
    __forceinline void ForEachStack(const BarterEntryArg* arEntry, const Func& func) const
    {
        unsigned int stackIdx = 0;
        unsigned int count = 0;
        struct LambdaWrap {
            const BarterEntryArg* entry;
            unsigned int* pIdx;
            unsigned int* pCount;
            const Func* pFunc;
        };
        LambdaWrap wrap;
        wrap.entry = arEntry;
        wrap.pIdx = &stackIdx;
        wrap.pCount = &count;
        wrap.pFunc = &func;
        FUN_140b010a0(this, &wrap);
    }
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& a_handleId) const;
};

extern BGSInventoryInterface* DAT_1458d4980;
extern void* DAT_145aa4388;

class BarterMenu {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void VFunc50();
    virtual void VFunc58();
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void VFunc70();
    virtual void VFunc78();
    virtual void VFunc80();
    virtual void VFunc88();
    virtual void VFunc90();
    virtual void VFunc98();
    virtual void VFuncA0();
    virtual void VFuncA8();
    virtual void VFuncB0();
    virtual void VFuncB8();
    virtual void VFuncC0();
    virtual void VFuncC8();
    virtual void VFuncD0();
    virtual void VFuncD8();
    virtual void PopulateItemObject(unsigned int* a_hash, const BarterEntryArg* a_entry, Scaleform::GFx::Value& a_obj);

    __forceinline BarterMapEntry* GetBucketEntry(unsigned int a_hash) const
    {
        return entries ? &entries[(bucketCapacity - 1) & a_hash] : 0;
    }

    struct FindRes { BarterMapEntry* entry; bool ok; };
    __forceinline void FindEntry(const unsigned int& a_key, unsigned int a_hash, FindRes& out) const
    {
        BarterMapEntry* found = 0;
        if (entries) {
            BarterMapEntry* entry = GetBucketEntry(a_hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        out.entry = found; out.ok = (found != 0);
    }

    unsigned char pad08[0x38];
    void* movieView;
    unsigned char pad48[0x3e0];
    unsigned int unk428;
    unsigned int unk42c;
    unsigned char unk430[0x0c];
    unsigned int bucketCapacity;
    unsigned char unk440[0x08];
    BarterMapEntry* sentinel;
    void* unk450;
    BarterMapEntry* entries;
};

struct lambda_b0379038355059498a6c3c9008eeed6b {
    BarterMenu* menu;
    unsigned int* pIndex;
    Scaleform::GFx::Value* pArray;

    int operator()(const BarterEntryArg* arEntry);
};

struct StackClosure {
    BarterData** ppData;
    int* pQuantity;
};

// src: PC_PDB_2019 0x140afe630
int lambda_b0379038355059498a6c3c9008eeed6b::operator()(const BarterEntryArg* arEntry)
{
    Scaleform::GFx::Value newItemObj;
    FUN_1420ff480(menu->movieView, &newItemObj, 0, 0, 0);

    BarterMenu::FindRes foundRes;
    BarterData* pbarterData;
    {
        unsigned int hash;
        menu->PopulateItemObject(FUN_140411410(DAT_145aa4388, &hash), arEntry, newItemObj);
        pbarterData = 0;
        BarterMenu* m = menu;
        BSCRC32::GenerateCRC(hash, arEntry->m_handleId, 0);
        m->FindEntry(arEntry->m_handleId, hash, foundRes);
    }

    if (foundRes.ok) {
        pbarterData = foundRes.entry->value;
        int barterQuantity = 0;

        {
            StackClosure stackClosure;
            stackClosure.ppData = &pbarterData;
            stackClosure.pQuantity = &barterQuantity;

            const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEntry->m_handleId);
            if (item) {
                item->ForEachStack(arEntry, stackClosure);
            }
        }

        const int iBarterCount = barterQuantity;
        newItemObj.SetMember("count", Scaleform::GFx::Value(0U));
        newItemObj.SetMember("barterCount", Scaleform::GFx::Value(iBarterCount));
    }

    unsigned int idx = (*pIndex)++;
    Scaleform::GFx::Value spliceParams[3] = {
        Scaleform::GFx::Value(idx),
        Scaleform::GFx::Value(0U),
        newItemObj
    };
    pArray->Invoke("splice", 0, spliceParams, 3);

    return 1;
}
}   // namespace f4m_140afe630

// @f4 0x140afe940
namespace f4m_140afe940 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& a_crc, unsigned int a_val, unsigned int a_len);
}

namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VT_ManagedBit = 1 << 6,
        VT_TypeMask = 0x8F
    };

    class ObjectInterface {
    public:
        void ObjectAddRef(Value* pval, void* pobj);
        void ObjectRelease(Value* pval, void* pobj);
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        const char* pString;
        void* pData;
    };

    __forceinline Value() : pObjectInterface(0), Type(VT_Undefined) {}

    __forceinline Value(int v) : pObjectInterface(0), Type(VT_Int)
    {
        mValue.IValue = v;
    }

    __forceinline Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt)
    {
        mValue.UIValue = v;
    }

    __forceinline Value(const Value& src) : pObjectInterface(0), Type(src.Type)
    {
        mValue = src.mValue;
        mDataAux = src.mDataAux;
        if (src.IsManagedValue()) {
            pObjectInterface = src.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }

    __forceinline ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    __forceinline bool IsManagedValue() const
    {
        return (Type & VT_ManagedBit) != 0;
    }

    __forceinline bool IsDisplayObject() const
    {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    __forceinline bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    __forceinline bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 mDataAux;
};
}
}

void FUN_1420ff480(void* pMovieView, Scaleform::GFx::Value* pVal, unsigned int a2, unsigned int a3, unsigned int a4);

struct BarterEntryArg {
    unsigned int m_handleId;
    unsigned int m_pad04;
    unsigned int m_flags;
    unsigned int m_pad0c;
    const unsigned short* m_stackIds;
    unsigned int m_stackCount;
};

struct BarterData;

struct BarterMapEntry {
    unsigned int key;
    unsigned int pad04;
    BarterData* value;
    BarterMapEntry* next;
};

class BGSInventoryItem;
void FUN_140b01150(const BGSInventoryItem* item, const void* wrap);

class BGSInventoryItem {
public:
    unsigned char pad00[0x08];
    void* stacks;

    template <class Func>
    __forceinline void ForEachStack(const BarterEntryArg* arEntry, const Func& func) const
    {
        unsigned int stackIdx = 0;
        unsigned int count = 0;
        struct LambdaWrap {
            const BarterEntryArg* entry;
            unsigned int* pIdx;
            unsigned int* pCount;
            const Func* pFunc;
        };
        LambdaWrap wrap;
        wrap.entry = arEntry;
        wrap.pIdx = &stackIdx;
        wrap.pCount = &count;
        wrap.pFunc = &func;
        FUN_140b01150(this, &wrap);
    }
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& a_handleId) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

class BarterMenu {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void VFunc50();
    virtual void VFunc58();
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void VFunc70();
    virtual void VFunc78();
    virtual void VFunc80();
    virtual void VFunc88();
    virtual void VFunc90();
    virtual void VFunc98();
    virtual void VFuncA0();
    virtual void VFuncA8();
    virtual void VFuncB0();
    virtual void VFuncB8();
    virtual void VFuncC0();
    virtual void VFuncC8();
    virtual void VFuncD0();
    virtual void VFuncD8();
    virtual void PopulateItemObject(unsigned int& a_hash, const BarterEntryArg* a_entry, Scaleform::GFx::Value& a_obj);

    __forceinline BarterMapEntry* GetBucketEntry(unsigned int a_hash) const
    {
        return entries ? &entries[(bucketCapacity - 1) & a_hash] : 0;
    }

    struct FindRes { BarterMapEntry* entry; bool ok; };
    __forceinline void FindEntry(const unsigned int& a_key, unsigned int a_hash, FindRes& out) const
    {
        BarterMapEntry* found = 0;
        if (entries) {
            BarterMapEntry* entry = GetBucketEntry(a_hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        out.entry = found; out.ok = (found != 0);
    }

    unsigned char pad08[0x38];
    void* movieView;
    unsigned char pad48[0x3e0];
    unsigned int unk428;
    unsigned int unk42c;
    unsigned char unk430[0x0c];
    unsigned int bucketCapacity;
    unsigned char unk440[0x08];
    BarterMapEntry* sentinel;
    void* unk450;
    BarterMapEntry* entries;
};

struct BarterListClosure {
    BarterMenu* menu;
    unsigned int* pIndex;
    Scaleform::GFx::Value* pArray;

    bool Call(const BarterEntryArg* arEntry);
};

struct StackClosure {
    BarterData** ppData;
    int* pQuantity;
};

// src: PC_PDB_2019 0x140afe940
int FUN_140afe940(BarterListClosure* closure, const BarterEntryArg* arEntry)
{
    Scaleform::GFx::Value newItemObj;
    FUN_1420ff480(closure->menu->movieView, &newItemObj, 0, 0, 0);

    BarterMenu::FindRes foundRes;
    BarterData* pbarterData;
    {
        unsigned int crc = closure->menu->unk428;
        closure->menu->PopulateItemObject(crc, arEntry, newItemObj);
        pbarterData = 0;
        BarterMenu* menu = closure->menu;
        BSCRC32::GenerateCRC(crc, arEntry->m_handleId, 0);
        menu->FindEntry(arEntry->m_handleId, crc, foundRes);
    }

    if (foundRes.ok) {
        pbarterData = foundRes.entry->value;
        int barterQuantity = 0;

        {
            StackClosure stackClosure;
            stackClosure.ppData = &pbarterData;
            stackClosure.pQuantity = &barterQuantity;

            const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEntry->m_handleId);
            if (item) {
                item->ForEachStack(arEntry, stackClosure);
            }
        }

        int negBarter = -barterQuantity;
        newItemObj.SetMember("count", Scaleform::GFx::Value(0U));
        newItemObj.SetMember("barterCount", Scaleform::GFx::Value(negBarter));
    }

    unsigned int idx = (*closure->pIndex)++;
    Scaleform::GFx::Value spliceParams[3] = {
        Scaleform::GFx::Value(idx),
        Scaleform::GFx::Value(0U),
        newItemObj
    };
    closure->pArray->Invoke("splice", 0, spliceParams, 3);

    return 1;
}
}   // namespace f4m_140afe940
