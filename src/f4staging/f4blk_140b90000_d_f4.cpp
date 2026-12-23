// src/f4staging/f4blk_140b90000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <cstring>
#include "MemoryManager.h"

// @f4 0x140b9d860
namespace f4m_140b9d860 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b42900() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<char>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<char>* FUN_140b9d7d0(const BSFixedString& name);
};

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
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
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

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->FUN_1420b9c80(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<unsigned long, char>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<char>* member = object->FUN_140b9d7d0(memberName);
    out.SetMember(fieldName.FUN_141b42900(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
}
}   // namespace f4m_140b9d860

// @f4 0x140b9d8f0
namespace f4m_140b9d8f0 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b42900() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<int>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<int32_t>* FUN_140b856d0(const BSFixedString& name);
};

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
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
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

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->FUN_1420b9c80(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<unsigned long, int32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<int32_t>* member = object->FUN_140b856d0(memberName);
    out.SetMember(fieldName.FUN_141b42900(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
}
}   // namespace f4m_140b9d8f0

// @f4 0x140b9d980
namespace f4m_140b9d980 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b42900() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<float>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<float>* FUN_1409fc280(const BSFixedString& name);
};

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
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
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

    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->FUN_1420b9c80(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// PipboySubMenu::UpdateSimpleDataEntry<double,float>: copies a primitive member of the Pipboy data into a field of the menu's object.
// src: modding community (Buffout 4 PDB)
void FUN_140b9d980(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<float>* member = object->FUN_1409fc280(memberName);
    out.SetMember(fieldName.FUN_141b42900(), Scaleform::GFx::Value(static_cast<double>(member->value)));
}
}   // namespace f4m_140b9d980

// @f4 0x140b9dbc0
namespace f4m_140b9dbc0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType { kUndefined = 0, kArray = 9, kDisplayObject = 10 };

    Value() : objectInterface(nullptr), type(kUndefined) {}
    ~Value() {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, data);
            objectInterface = nullptr;
        }
        type = kUndefined;
    }

    ValueType GetType() const { return static_cast<ValueType>(type & 0x8f); }

    bool GetMember(const char* name, Value* result) const {
        return objectInterface->GetMember(data, name, result, GetType() == kDisplayObject);
    }

private:
    bool IsManaged() const {
        struct TypeBits {
            unsigned tagAndFlags : 6;
            unsigned managed : 1;
            unsigned remainingFlags : 25;
        };
        TypeBits bits;
        std::memcpy(&bits, &type, sizeof(bits));
        return bits.managed != 0;
    }

    class ObjectInterface {
    public:
        bool GetMember(void*, const char*, Value*, bool) const;
        void ObjectRelease(Value*, void*);
    };

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
    uintptr_t auxiliaryData;
};
}
}

using Scaleform::GFx::Value;

class PipboyObject;
class PipboyArray {
public:
    unsigned GetSize() const;
    const PipboyObject* operator[](unsigned index) const { return entries[index]; }

private:
    void* valueStorage[3];
    PipboyObject** entries;
};

class PipboySpecialData {
public:
    void* groupStorage[0xa0 / sizeof(void*)];
    PipboyArray* entries;
};

class PipboyDataManager {
public:
    void* precedingGroups[0x1d8 / sizeof(void*)];
    PipboySpecialData special;
};

class PipboySubMenu {
public:
    virtual ~PipboySubMenu();
    virtual void UpdateData();

protected:
    Value* menuObject;
    Value* movieRoot;
};

class PipboySpecialMenu : public PipboySubMenu {
public:
    void UpdateData() override;
};

struct UpdateSpecialEntry {
    Value& list;
    unsigned& index;
    Value& item;
    void FUN_140b9dd50(const PipboyObject* entry) const;  // Copy one SPECIAL entry to the movie.
};

extern PipboyDataManager* DAT_1458d0af0;

class ScopedSpecialHeap {
public:
    ScopedSpecialHeap() : previousHeap(DAT_146a8c9c0) { DAT_146a8c9c0 = kPipboyHeap; }
    ~ScopedSpecialHeap() { DAT_146a8c9c0 = previousHeap; }

private:
    enum { kPipboyHeap = 0x42 };
    unsigned previousHeap;
};

// src: PC_PDB_2019 0x140b9dbc0
void PipboySpecialMenu::UpdateData()
{
    PipboyDataManager* const manager = DAT_1458d0af0;
    ScopedSpecialHeap heap;
    Value list;
    Value entry;
    menuObject->GetMember("SPECIALList", &list);
    if (list.GetType() == Value::kArray) {
        unsigned movieIndex = 0;
        UpdateSpecialEntry update = {list, movieIndex, entry};
        for (unsigned index = 0; index < manager->special.entries->GetSize(); ++index) {
            update.FUN_140b9dd50((*manager->special.entries)[index]);
        }
    }
}
}   // namespace f4m_140b9dbc0

// @f4 0x140b9dd50
namespace f4m_140b9dd50 {
// Fills the next element of a Scaleform array from one Pipboy entry
// (text, value, modifier, description) and advances the element index.

struct GFxValue;
void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

struct FixedText
{
    const char* data;
};

struct MemberValue
{
    void*    vtable;
    uint64_t unk08[2];
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    MemberValue* Find(const FixedText& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        FUN_141b10830(&hash, name.data, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.data, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};


void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);
const char* FUN_141b42900(const FixedText* text);
extern FixedText DAT_145a69b50;
extern FixedText DAT_145a69b58;
extern FixedText DAT_145a69b60;
extern FixedText DAT_145a69b68;
extern const char DAT_142c4bb83[];
extern char DAT_1438cc980[];
extern int DAT_1438cce00;

struct TextBuffer;
void FUN_141b0f450(void* heap, int* state);
bool FUN_140044040(TextBuffer* buffer, const char* text, uint32_t length);
bool FUN_1420a5b50(void* objInterface, void* data, uint32_t index, GFxValue* out);

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(memory, false);
}

struct TextBuffer
{
    char*    data;               // 00
    uint16_t length;             // 08
    uint16_t capacity;           // 0A

    const char* c_str() const { return data ? data : DAT_142c4bb83; }
};

struct OwnedText
{
    char* data;

    OwnedText(const TextBuffer& source)
    {
        const char* text = source.c_str();
        TextBuffer buffer;
        buffer.data = 0;
        buffer.length = 0;
        buffer.capacity = 0;
        FUN_140044040(&buffer, text, 0);
        data = buffer.data;
    }

    ~OwnedText()
    {
        if (data)
            HeapFree(data);
    }

    const char* c_str() const { return data ? data : DAT_142c4bb83; }
};


struct TextBase_FUN_141b427e0 : FixedText
{
    ~TextBase_FUN_141b427e0();
};

struct TextCopy_FUN_141b42770 : TextBase_FUN_141b427e0
{
    TextCopy_FUN_141b42770(const TextCopy_FUN_141b42770& source);
};

struct TextRef_FUN_141b427c0 : TextBase_FUN_141b427e0
{
    TextRef_FUN_141b427c0(const FixedText& source);
    const char* c_str() const { return FUN_141b42900(this); }
};
void FUN_1420ff480(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
void FUN_1420ff050(void* movie, GFxValue* out);
bool FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);
bool FUN_1420c2970(void* objInterface, void* data, const GFxValue* val);
ObjectWithValue28* FUN_140b85640(PipboyObject* object, FixedText* name);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    GFxValue(double v) : pObjectInterface(0), type(5) { value.nValue = v; }
    GFxValue(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return FUN_1420c2970(pObjectInterface, value.pData, &val);
    }
};

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct ElementContext
{
    GFxValue* list;              // 00
    uint32_t* index;             // 08
    GFxValue* element;           // 10
};

int FUN_140b9dd50(ElementContext* ctx, PipboyObject* object)
{
    FUN_1420a5b50(ctx->list->pObjectInterface, ctx->list->value.pData, *ctx->index, ctx->element);
    ctx->element->SetMember("text", TextRef_FUN_141b427c0(FindMember<TextCopy_FUN_141b42770>(object, DAT_145a69b50)->GetValue()).c_str());
    ctx->element->SetMember("value", FindMember<int32_t>(object, DAT_145a69b58)->value);
    ctx->element->SetMember("modifier", FindMember<int32_t>(object, DAT_145a69b60)->value);
    ctx->element->SetMember("description", OwnedText(FindMember<TextBuffer>(object, DAT_145a69b68)->value).c_str());
    ++*ctx->index;
    return 1;
}
}   // namespace f4m_140b9dd50
