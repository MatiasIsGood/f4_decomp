// src/f4staging/f4blk_142220000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x14222b2b0
namespace f4m_14222b2b0 {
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

struct EventStringMgrRef {
    uint8_t pad00[0x208];
    ASStringManager* pManager;

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(pManager->CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

struct EventVM {
    uint8_t pad00[0x10];
    EventStringMgrRef* StringManagerRef;

    EventStringMgrRef& GetStringManager() const {
        return *StringManagerRef;
    }
};

struct EventTraits {
    uint8_t pad00[0x80];
    EventVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual const char* GetEventName() const;

    uint8_t pad08[0x20];
    EventTraits* pTraits;
    uint8_t pad30[0x30];

    EventVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class NetStatusEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats NetStatusEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222b2b0
void NetStatusEvent::toString(ASString& result) {
    EventStringMgrRef& sm = GetVM().GetStringManager();
    Value params[] = {
        Value(sm.CreateConstString(GetEventName())),
        Value(sm.CreateConstString("type")),
        Value(sm.CreateConstString("bubbles")),
        Value(sm.CreateConstString("cancelable")),
        Value(sm.CreateConstString("info")),
        Value(sm.CreateConstString("target"))
    };
    Value res;
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222b2b0

// @f4 0x14222b530
namespace f4m_14222b530 {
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

struct StringManager_14222b530 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222b530 {
    uint8_t pad00[0x10];
    StringManager_14222b530* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222b530 {
    uint8_t pad00[0x80];
    VM_14222b530* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222b530* pTraits;
    uint8_t pad30[0x30];

    VM_14222b530& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class PressAndTapGestureEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats PressAndTapGestureEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222b530
void PressAndTapGestureEvent::toString(ASString& result) {
    Value res;
    VM_14222b530& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("PressAndTapGestureEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("phase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("tapLocalX")),
        Value(vm.GetStringManager().CreateConstString("tapLocalY")),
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
}   // namespace f4m_14222b530

// @f4 0x14222b9e0
namespace f4m_14222b9e0 {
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

struct StringManager_14222b9e0 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222b9e0 {
    uint8_t pad00[0x10];
    StringManager_14222b9e0* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222b9e0 {
    uint8_t pad00[0x80];
    VM_14222b9e0* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222b9e0* pTraits;
    uint8_t pad30[0x30];

    VM_14222b9e0& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class ProgressEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats ProgressEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222b9e0
void ProgressEvent::toString(ASString& result) {
    Value res;
    VM_14222b9e0& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("ProgressEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("bytesLoaded")),
        Value(vm.GetStringManager().CreateConstString("bytesTotal"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222b9e0

// @f4 0x14222bca0
namespace f4m_14222bca0 {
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

struct StringManager_14222bca0 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222bca0 {
    uint8_t pad00[0x10];
    StringManager_14222bca0* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222bca0 {
    uint8_t pad00[0x80];
    VM_14222bca0* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222bca0* pTraits;
    uint8_t pad30[0x30];

    VM_14222bca0& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class StageOrientationEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats StageOrientationEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222bca0
void StageOrientationEvent::toString(ASString& result) {
    Value res;
    VM_14222bca0& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("StageOrientationEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("beforeOrientation")),
        Value(vm.GetStringManager().CreateConstString("afterOrientation"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222bca0

// @f4 0x14222bf20
namespace f4m_14222bf20 {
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

struct StringManager_14222bf20 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222bf20 {
    uint8_t pad00[0x10];
    StringManager_14222bf20* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222bf20 {
    uint8_t pad00[0x80];
    VM_14222bf20* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222bf20* pTraits;
    uint8_t pad30[0x30];

    VM_14222bf20& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class StatusEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats StatusEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222bf20
void StatusEvent::toString(ASString& result) {
    Value res;
    VM_14222bf20& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("StatusEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("code")),
        Value(vm.GetStringManager().CreateConstString("level"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222bf20
