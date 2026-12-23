// src/f4staging/f4blk_142220000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1422273d0
namespace f4m_1422273d0 {
struct Record_1422273d0
{
    unsigned char unknown[0x68];
    unsigned value;
};

void FUN_1422273d0(const Record_1422273d0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422273d0

// @f4 0x1422273e0
namespace f4m_1422273e0 {
struct Record_1422273e0
{
    unsigned char unknown[0x58];
    unsigned value;
};

void FUN_1422273e0(const Record_1422273e0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422273e0

// @f4 0x142227a80
namespace f4m_142227a80 {
struct Record_142227a80
{
    unsigned char unknown[0x90];
    unsigned __int64 value;
};

void FUN_142227a80(const Record_142227a80* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142227a80

// @f4 0x142227a90
namespace f4m_142227a90 {
struct Source_142227a90 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_142227a90 { unsigned char unknown[0x90]; uint64_t value; };

void FUN_142227a90(Target_142227a90* target, const Source_142227a90* source)
{
    target->value = source->value;
}
}   // namespace f4m_142227a90

// @f4 0x142227aa0
namespace f4m_142227aa0 {
struct Record_142227aa0
{
    unsigned char unknown[0x78];
    unsigned __int64 value;
};

void FUN_142227aa0(const Record_142227aa0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142227aa0

// @f4 0x142227ab0
namespace f4m_142227ab0 {
struct Source_142227ab0 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_142227ab0 { unsigned char unknown[0x78]; uint64_t value; };

void FUN_142227ab0(Target_142227ab0* target, const Source_142227ab0* source)
{
    target->value = source->value;
}
}   // namespace f4m_142227ab0

// @f4 0x142227ac0
namespace f4m_142227ac0 {
namespace Scaleform
{
// src: PC_PDB_2019 Pickable
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

namespace GFx
{

// src: reasoned names for the string node data and reference count
class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode() throw();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node)
    {
        ++pNode->RefCount;
    }

    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* text) throw();

    ASString CreateString(const char* text)
    {
        return ASString(CreateStringNode(text));
    }
};

namespace AS3
{

// src: PC_PDB_2019 RefCountBaseGC, Pickable and SPtr
template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void AddRef() const
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }

    void Release() const
    {
        if (RefCount & 0x003FFFFF)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const throw();

    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    void* pCollector;
    mutable unsigned RefCount;
};

template <class T>
class SPtr
{
public:
    SPtr(Pickable<T> other) : pObject(other.GetPtr()) {}
    ~SPtr() { Release(); }

    T* operator->() const { return pObject; }

    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }

private:
    void Release()
    {
        if (pObject)
        {
            const uintptr_t tagged = reinterpret_cast<uintptr_t>(pObject);
            if (tagged & 1)
                pObject = reinterpret_cast<T*>(tagged - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class Value;
extern "C" void FUN_1420c6890(Value* value);

// src: PC_PDB_2019 Value; reasoned names for the ownership flags and value payload
class Value
{
public:
    Value(const ASString& value) throw();
    ~Value()
    {
        if (GetKind() > kNumber)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

private:
    enum Kind { kNumber = 9 };

    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1F); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void ReleaseWeakRef() throw();

    unsigned Flags;
    uintptr_t Bonus;
    uintptr_t ValueData;
    uintptr_t ClosureData;
};

// src: PC_PDB_2019 SlotInfo, Traits and Object
class SlotInfo
{
public:
    enum Attribute { aNone = 0 };
};

class VM;
class Traits : public RefCountBaseGC<328>
{
public:
    VM& GetVM() const { return *pVM; }

private:
    std::aligned_storage<0x58, 8>::type SlotStorage;
    VM* pVM;
};

class Object : public RefCountBaseGC<328>
{
public:
    void AddDynamicSlotValuePair(const ASString& name, const Value& value, SlotInfo::Attribute attr) throw();

    VM& GetVM() const { return pTraits->GetVM(); }

private:
    Traits* pTraits;

protected:
    std::aligned_storage<0x18, 8>::type DynamicSlots;
};

namespace Instances
{
namespace fl
{

class Object : public AS3::Object {};

} // namespace fl
} // namespace Instances

// src: PC_PDB_2019 StringManager and VM; reasoned names for the builtin strings
class StringManager
{
public:
    ASStringNode* CreateStringNode(const char* text) const { return pManager->CreateStringNode(text); }

private:
    ASStringNode* BuiltinStrings[65];
    ASStringManager* pManager;
};

class FlashUI;

class VM
{
public:
    virtual ~VM();
    Pickable<Instances::fl::Object> MakeObject() const throw();
    StringManager& GetStringManager() const { return *pStringManager; }

private:
    FlashUI* pUI;
    StringManager* pStringManager;
};

namespace Instances
{
namespace fl_events
{

// src: PC_PDB_2019 Event and NetStatusEvent
class Event : public fl::Object
{
protected:
    std::aligned_storage<0x18, 8>::type EventState;
};

class NetStatusEvent : public Event
{
public:
    void infoGet(SPtr<fl::Object>& result);

private:
    ASString Code;
    ASString Level;
};

// src: PC_PDB_2019 0x142227ac0
void NetStatusEvent::infoGet(SPtr<fl::Object>& result)
{
    SPtr<fl::Object> pobj(GetVM().MakeObject());
    const StringManager& stringManager = GetVM().GetStringManager();
    {
        Value code(Code);
        pobj->AddDynamicSlotValuePair(ASString(stringManager.CreateStringNode("code")), code, SlotInfo::aNone);
    }
    {
        Value level(Level);
        pobj->AddDynamicSlotValuePair(ASString(stringManager.CreateStringNode("level")), level, SlotInfo::aNone);
    }
    result = pobj;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142227ac0

// @f4 0x142227ed0
namespace f4m_142227ed0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class Event
{
public:
    enum { Flag_IsDefaultPreventedValue = 0x04 };

    void isDefaultPrevented(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    uint32_t unk58;
    uint8_t flags;
};

// src: STRING "isDefaultPrevented" (method of the ActionScript class flash.events.Event)
void Event::isDefaultPrevented(bool& result)
{
    result = (flags & Flag_IsDefaultPreventedValue) != 0;
}

}
}
}
}
}
}   // namespace f4m_142227ed0

// @f4 0x142227ee0
namespace f4m_142227ee0 {
struct Record_142227ee0
{
    unsigned char unknown[0xac];
    unsigned char value;
};

void FUN_142227ee0(const Record_142227ee0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142227ee0

// @f4 0x142227ef0
namespace f4m_142227ef0 {
struct Record_142227ef0
{
    unsigned char unknown[0xac];
    unsigned char value;
};

void FUN_142227ef0(Record_142227ef0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142227ef0

// @f4 0x142227f00
namespace f4m_142227f00 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class TouchEvent
{
public:
    void isRelatedObjectInaccessibleGet(bool& result);
};

// src: STRING "isRelatedObjectInaccessible" (property getter of the ActionScript class flash.events.TouchEvent)
void TouchEvent::isRelatedObjectInaccessibleGet(bool& result)
{
    result = false;
}

}
}
}
}
}
}   // namespace f4m_142227f00

// @f4 0x142227f10
namespace f4m_142227f10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142227f10()
{
}
}   // namespace f4m_142227f10

// @f4 0x142227f20
namespace f4m_142227f20 {
struct Record_142227f20
{
    unsigned char unknown[0x64];
    unsigned value;
};

void FUN_142227f20(const Record_142227f20* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142227f20

// @f4 0x142227f30
namespace f4m_142227f30 {
struct Record_142227f30
{
    unsigned char unknown[0x68];
    unsigned value;
};

void FUN_142227f30(const Record_142227f30* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142227f30

// @f4 0x142227f40
namespace f4m_142227f40 {
struct Record_142227f40
{
    unsigned char unknown[0x64];
    unsigned value;
};

void FUN_142227f40(Record_142227f40* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142227f40

// @f4 0x142227f50
namespace f4m_142227f50 {
struct Record_142227f50
{
    unsigned char unknown[0x68];
    unsigned value;
};

void FUN_142227f50(Record_142227f50* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142227f50

// @f4 0x142227f60
namespace f4m_142227f60 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Key_Shift = 0x01, Key_Ctrl = 0x02, Key_Alt = 0x04, Key_Extended = 0x40 };
    enum { Location_Standard, Location_Left, Location_Right };

    void keyLocationGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t modifiers;
    uint8_t unk73;
    SInt32 location;
};

// src: STRING "keyLocation" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::keyLocationGet(UInt32& result)
{
    if (location < 0)
    {
        // not asked for yet: derived from the modifier keys
        if (modifiers & (Key_Shift | Key_Ctrl | Key_Alt))
            location = (modifiers & Key_Extended) ? Location_Right : Location_Left;
        else
            location = Location_Standard;
    }
    result = location;
}

}
}
}
}
}
}   // namespace f4m_142227f60

// @f4 0x142227f90
namespace f4m_142227f90 {
struct Record_142227f90
{
    unsigned char unknown[0x74];
    unsigned value;
};

void FUN_142227f90(Record_142227f90* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142227f90

// @f4 0x142227fa0
namespace f4m_142227fa0 {
struct Record_142227fa0
{
    unsigned char unknown[0x60];
    unsigned __int64 value;
};

void FUN_142227fa0(const Record_142227fa0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142227fa0

// @f4 0x142227fb0
namespace f4m_142227fb0 {
struct Source_142227fb0 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_142227fb0 { unsigned char unknown[0x60]; uint64_t value; };

void FUN_142227fb0(Target_142227fb0* target, const Source_142227fb0* source)
{
    target->value = source->value;
}
}   // namespace f4m_142227fb0

// @f4 0x142227fc0
namespace f4m_142227fc0 {
// src: PC_PDB_2019 0x142227fc0
namespace Scaleform { namespace GFx {
struct ASStringNode { int pad[6]; int RefCount; void ReleaseNode(); };
struct ASString { ASStringNode* pNode; };
namespace AS3 { namespace Instances { namespace fl_events {
struct Event { char b[96]; };
struct StatusEvent : Event {
    ASString Code;
    ASString Level;
    void levelGet(ASString& result);
};
void StatusEvent::levelGet(ASString& result) {
    ASStringNode* n = Level.pNode;
    n->RefCount++;
    ASStringNode* old = result.pNode;
    if (--old->RefCount == 0) old->ReleaseNode();
    result.pNode = n;
}
}}}}}
}   // namespace f4m_142227fc0
