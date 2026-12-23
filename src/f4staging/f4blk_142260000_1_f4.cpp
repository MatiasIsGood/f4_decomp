// src/f4staging/f4blk_142260000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142261ed0
namespace f4m_142261ed0 {
namespace Scaleform { namespace GFx {
class ASStringNode {
    char StringData[0x18];
    unsigned RefCount;
public:
    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};
class ASString {
    ASStringNode* Node;
public:
    ~ASString() { Node->Release(); }
};
class AvmDisplayObjContainerBase;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmTextFieldBase;
class AvmButtonBase;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual AvmSpriteBase* ToAvmSpriteBase();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
    virtual AvmButtonBase* ToAvmButtonBase();
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
};
class DisplayObjectBase {};
class DisplayObject : public DisplayObjectBase {
    char DisplayState[0x6d];
    unsigned char AvmOffset;
public:
    AvmDisplayObjBase* GetAvmObj() {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + sizeof(uint32_t) * AvmOffset);
    }
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eNullArgumentError = 2007 };
    class Error {
        ErrorID Id;
        ASString Message;
    public:
        Error(ErrorID id, VM& vm);
    };
    void ThrowUninitializedError(const Error& error);
};
class Traits {
    char TraitState[0x70];
    unsigned char TraitFlags;
    char TraitStateTail[7];
    unsigned Type;
    VM* Vm;
public:
    bool IsInstanceTraits() const { return (static_cast<unsigned char>(~(TraitFlags >> 5)) & 1) != 0; }
    bool IsDisplayObject() const { return Type - 17 < 12 && IsInstanceTraits(); }
    VM& GetVM() const { return *Vm; }
};
class Object {
    char GCState[0x28];
protected:
    Traits* pTraits;
public:
    Traits& GetTraits() const { return *pTraits; }
};
class Value {
    unsigned long Flags;
    uint64_t Bonus;
    union { Object* pObject; uint64_t Data[2]; } value;
public:
    enum Kind : unsigned { kUndefined = 0, kString = 10, kObject = 12, kLastObject = 15 };
    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1f); }
    bool IsObject() const { return GetKind() >= kObject && GetKind() <= kLastObject; }
    bool IsNullOrUndefined() const {
        const Kind kind = GetKind();
        return kind == kUndefined || (((kind >= kObject && kind <= kLastObject) || kind == kString) && !value.pObject);
    }
    Object* GetObject() const { return value.pObject; }
    void Assign(Object* object);
    void SetUndefined();
};
class AvmDisplayObjContainer {
public:
    static AvmDisplayObjContainer* FromBase(AvmDisplayObjContainerBase* base) {
        return base ? reinterpret_cast<AvmDisplayObjContainer*>(reinterpret_cast<char*>(base) - 0x48) : nullptr;
    }
    DisplayObjectBase* RemoveChild(DisplayObjectBase* child);
};
namespace Instances { namespace fl_display {
class DisplayObject : public AS3::Object {
    char InstanceState[0x30];
public:
    GFx::DisplayObject* pDispObj;
private:
    void* pReleaseProxy;
};
class InteractiveObject : public DisplayObject {
    void* InteractiveState;
};
class DisplayObjectContainer : public InteractiveObject {
public:
    void removeChild(Value& result, unsigned argc, const Value* const argv);
};

// src: PC_PDB_2019 0x142261ed0
void DisplayObjectContainer::removeChild(Value& result, unsigned argc, const Value* const argv)
{
    if (argc < 1 || argv[0].IsNullOrUndefined() || !argv[0].IsObject()) {
        VM& vm = GetTraits().GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    Object* object = argv[0].GetObject();
    if (object && object->GetTraits().IsDisplayObject()) {
        DisplayObject* child = static_cast<DisplayObject*>(object);
        GFx::DisplayObject* display = pDispObj;
        if (child->pDispObj) {
            AvmDisplayObjContainer* container = display
                ? AvmDisplayObjContainer::FromBase(display->GetAvmObj()->ToAvmDispContainerBase()) : nullptr;
            container->RemoveChild(child->pDispObj);
        }
        return result.Assign(child);
    } else {
        return result.SetUndefined();
    }
}
}}}}}
}   // namespace f4m_142261ed0
