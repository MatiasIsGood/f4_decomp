// src/f4staging/f4blk_140a80000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a8b020
namespace f4m_140a8b020 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d18788[];
extern const void* DAT_142c496c8[];

namespace Scaleform {
namespace GFx {

// A user-interface value: an interface, a type whose bit 6 marks managed data, the data and one more field.
// src: f4decomp_symbols.json (Scaleform::GFx::Value::ObjectInterface)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* val, void* pobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value(const Value& src) : pObjectInterface(nullptr), Type(src.Type), pData(src.pData), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};

}
}

// A user-interface object built on a value.  src: f4decomp_symbols.json (BSGFxObject)
class BSGFxObject {
public:
    BSGFxObject(const Scaleform::GFx::Value& arValue);

    Scaleform::GFx::Value value;
    void* unk20;
    void* unk28;
    void* unk30;
};

// The bytes of one BSGFxObject, as the local storage holds them.
struct Unknown140a8b020Slot {
    void* unk00;
    uint32_t unk08;
    void* unk10;
    uint64_t unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

// The allocator of a BSTSmallArray with 280 bytes of local storage: the top bit of the capacity says the items sit
// in the local storage.  src: RTTI (BSTSmallArrayHeapAllocator<280>)
struct Unknown140a8b020Allocator {
    uint32_t capacity;
    union {
        void* data;
        Unknown140a8b020Slot local[5];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280> >, its vtable set by hand.
struct Unknown140a8b020Functor {
    const void* const* vtable;
    Unknown140a8b020Allocator* allocator;
};

// A BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280> >.
struct Unknown140a8b020Array {
    BSGFxObject* Data()
    {
        BSGFxObject* items;
        if (allocator.capacity & 0x80000000) {
            items = reinterpret_cast<BSGFxObject*>(allocator.local);
        } else {
            items = static_cast<BSGFxObject*>(allocator.data);
        }
        return items;
    }

    uint32_t FUN_140a8b020(Scaleform::GFx::Value aP0);

    Unknown140a8b020Allocator allocator;
    BSTArrayBase base;
};

// Appends an object built on the value; returns its index, or -1 when there is no room.  src: PC_PDB_2019 0x140a8b020
uint32_t Unknown140a8b020Array::FUN_140a8b020(Scaleform::GFx::Value aP0)
{
    Unknown140a8b020Functor functor;
    functor.vtable = DAT_142d18788;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(BSGFxObject));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        Scaleform::GFx::Value value(aP0);
        new (&Data()[index]) BSGFxObject(value);
    }
    return index;
}
}   // namespace f4m_140a8b020

// @f4 0x140a8b700
namespace f4m_140a8b700 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject {
public:
    // BSGFxObject::Invoke  // src: modding community (Buffout 4 PDB)
    bool FUN_1420f0a60(const char* name, Scaleform::GFx::Value* result, Scaleform::GFx::Value* args, uint32_t count);

    // BSGFxObject::InvokeT<int32_t>  // src: modding community (Buffout 4 PDB)
    void FUN_140a8b700(const char* name, int32_t arg);
};

// Calls a function of the object with one argument and no result.  src: modding community (Buffout 4 PDB)
void BSGFxObject::FUN_140a8b700(const char* name, int32_t arg)
{
    Scaleform::GFx::Value args(arg);
    FUN_1420f0a60(name, 0, &args, 1);
}
}   // namespace f4m_140a8b700
