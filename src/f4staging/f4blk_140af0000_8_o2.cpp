// src/f4staging/f4blk_140af0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x140af8010
namespace f4m_140af8010 {
void FUN_140af1700(void* owner, const uint32_t* event);  // handles the event

// src: reasoned name. Passes events of type 2 to 0x140af1700; returns 0.
uint32_t FUN_140af8010(void* owner, const uint32_t* event)
{
    if (*event == 2) {
        FUN_140af1700(owner, event);
    }
    return 0;
}
}   // namespace f4m_140af8010

// @f4 0x140af8060
namespace f4m_140af8060 {
// src: reasoned name. What the getter returns: a record whose word at +0x2f8 is wanted.
struct GotRecord2f8 {
    char unk00[0x2f8];
    void* field;  // 2f8
};

GotRecord2f8* FUN_14006b1f0(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x2f8 of the source's record.
void* FUN_140af8060(void* source)
{
    return FUN_14006b1f0(source)->field;
}
}   // namespace f4m_140af8060

// @f4 0x140af81c0
namespace f4m_140af81c0 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class InventoryUserUIInterfaceEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140af81c0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<InventoryUserUIInterfaceEntry> BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<InventoryUserUIInterfaceEntry>);
}   // namespace f4m_140af81c0

// @f4 0x140af8250
namespace f4m_140af8250 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class InventoryUserUIInterfaceEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void RemoveFast(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140af8250
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveFast(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    RemoveFast(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<InventoryUserUIInterfaceEntry> BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<InventoryUserUIInterfaceEntry>);
}   // namespace f4m_140af8250

// @f4 0x140af82c0
namespace f4m_140af82c0 {
extern void FUN_140aa1c90(void* self, uint32_t index, uint32_t count);

void FUN_140af82c0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_140aa1c90(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x20);
    base->size -= count;
}
}   // namespace f4m_140af82c0

// @f4 0x140af8340
namespace f4m_140af8340 {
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

    // Scaleform::GFx::Value::SetInt  // src: modding community (Buffout 4 PDB)
    void FUN_140af8340(int32_t v);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// src: modding community (Buffout 4 PDB)
void Scaleform::GFx::Value::FUN_140af8340(int32_t v)
{
    if (IsManagedValue()) {
        ReleaseManagedValue();
    }
    Type = VT_Int;
    mValue.IValue = v;
}
}   // namespace f4m_140af8340

// @f4 0x140af83a0
namespace f4m_140af83a0 {
struct ObjectInterface;
struct ScriptValue
{
    ObjectInterface* objectInterface;
    enum ValueType { DisplayObject = 10, TypeMask = 0x8f } type;
    void* objectData;
};

bool FUN_1420d05e0(ObjectInterface* objectInterface, void* objectData,
                   const char* name, ScriptValue* result, bool displayObject);

bool FUN_140af83a0(const ScriptValue* object, const char* name, ScriptValue* result)
{
    const uint32_t type = object->type;
    return FUN_1420d05e0(object->objectInterface, object->objectData, name, result,
                         (type & ScriptValue::TypeMask) == ScriptValue::DisplayObject);
}
}   // namespace f4m_140af83a0

// @f4 0x140af83d0
namespace f4m_140af83d0 {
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

    // Scaleform::GFx::Value::SetNumber  // src: modding community (Buffout 4 PDB)
    void FUN_140af83d0(double v);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// src: modding community (Buffout 4 PDB)
void Scaleform::GFx::Value::FUN_140af83d0(double v)
{
    if (IsManagedValue()) {
        ReleaseManagedValue();
    }
    Type = VT_Number;
    mValue.NValue = v;
}
}   // namespace f4m_140af83d0

// @f4 0x140af8430
namespace f4m_140af8430 {
// The same machine code as BSTArray<BSTTuple<BGSKeyword*,bool>,BSTArrayHeapAllocator>::SetSize(uint) (0x1400dd3a0); the declarations below are named after that copy's types.

struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool FUN_140af8430(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSKeywordBoolArray::FUN_140af8430(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140af8430

// @f4 0x140af84c0
namespace f4m_140af84c0 {
uint64_t FUN_1420b9c80(uint64_t, uint64_t, uint64_t);

void FUN_140af84c0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if (!((static_cast<uint8_t>((value1 >> 6)) & 1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        FUN_1420b9c80(value3, arg1, value2);
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 6;
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 6;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    return;
}
}   // namespace f4m_140af84c0

// @f4 0x140af8520
namespace f4m_140af8520 {
struct TESForm;
struct InstanceData;
struct ObjectInstance
{
    TESForm* form;
    InstanceData* data;
};

void FUN_1402f7bf0(ObjectInstance* destination, const ObjectInstance& source);
void FUN_1402f7c20(ObjectInstance* destination, const ObjectInstance& source);

struct OptionalObjectInstance
{
    ObjectInstance instance;
    bool engaged;

    void FUN_140af8520(const ObjectInstance& source);
};

void OptionalObjectInstance::FUN_140af8520(const ObjectInstance& source)
{
    if (engaged)
        return FUN_1402f7c20(&instance, source);

    FUN_1402f7bf0(&instance, source);
    engaged = true;
}
}   // namespace f4m_140af8520

// @f4 0x140af86f0
namespace f4m_140af86f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140af86f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140af86f0

// @f4 0x140af8740
namespace f4m_140af8740 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void FUN_14000e040(AssetRegistry* registry, Asset* asset);

bool FUN_140af8740(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_14000e040(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140af8740
