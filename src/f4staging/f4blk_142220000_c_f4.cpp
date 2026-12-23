// src/f4staging/f4blk_142220000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14222c1e0
namespace f4m_14222c1e0 {
extern "C" void FUN_1420c6890(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222c1e0 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222c1e0 {
    uint8_t pad00[0x10];
    StringManager_14222c1e0* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222c1e0 {
    uint8_t pad00[0x80];
    VM_14222c1e0* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222c1e0* pTraits;
    uint8_t pad30[0x30];

    VM_14222c1e0& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class TextEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats TextEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222c1e0
void TextEvent::toString(ASString& result) {
    Value res;
    VM_14222c1e0& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("TextEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("text"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222c1e0

// @f4 0x14222c470
namespace f4m_14222c470 {
extern "C" void FUN_1420c6890(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222c470 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222c470 {
    uint8_t pad00[0x10];
    StringManager_14222c470* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222c470 {
    uint8_t pad00[0x80];
    VM_14222c470* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222c470* pTraits;
    uint8_t pad30[0x30];

    VM_14222c470& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class TouchEvent : public Event {
public:
    bool AltKey;
    bool CtrlKey;
    bool ShiftKey;
    bool CommandKey;
    bool ControlKey;
    uint8_t pad65[3];
    void* RelatedObj;
    double LocalX;
    double LocalY;
    double SizeX;
    double SizeY;
    double StageX;
    double StageY;
    double Pressure;
    long TouchPointID;
    bool PrimaryPoint;
    bool LocalInitialized;

    void toString(ASString& result);
};

// Formats TouchEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222c470
void TouchEvent::toString(ASString& result) {
    Value res;
    VM_14222c470& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("TouchEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("touchPointID")),
        Value(vm.GetStringManager().CreateConstString("isPrimaryTouchPoint")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("sizeX")),
        Value(vm.GetStringManager().CreateConstString("sizeY")),
        Value(vm.GetStringManager().CreateConstString("relatedObject")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222c470

// @f4 0x14222ca80
namespace f4m_14222ca80 {
extern "C" void FUN_1420c6890(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222ca80 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222ca80 {
    uint8_t pad00[0x10];
    StringManager_14222ca80* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222ca80 {
    uint8_t pad00[0x80];
    VM_14222ca80* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222ca80* pTraits;
    uint8_t pad30[0x30];

    VM_14222ca80& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class TransformGestureEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats TransformGestureEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222ca80
void TransformGestureEvent::toString(ASString& result) {
    Value res;
    VM_14222ca80& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("TransformGestureEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("phase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("scaleX")),
        Value(vm.GetStringManager().CreateConstString("scaleY")),
        Value(vm.GetStringManager().CreateConstString("rotation")),
        Value(vm.GetStringManager().CreateConstString("offsetX")),
        Value(vm.GetStringManager().CreateConstString("offsetY")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222ca80
