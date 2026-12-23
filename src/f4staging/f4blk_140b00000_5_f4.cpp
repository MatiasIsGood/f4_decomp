// src/f4staging/f4blk_140b00000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x140b05150
namespace f4m_140b05150 {
namespace Scaleform { namespace GFx {
class Value {
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };
    enum ValueType : unsigned { VT_Undefined = 0, VT_String = 6 };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    union { void* Object; const char* String; } Data;
    uint64_t DataAux;
    bool IsManagedValue() const { return (static_cast<unsigned char>(Type >> 6) & 1) != 0; }
public:
    Value(const char* text) : pObjectInterface(nullptr), Type(VT_String) { Data.String = text; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, Data.Object);
            pObjectInterface = nullptr;
        }
        Type = VT_Undefined;
    }
};
}}
class BSFixedStringCS {
    const char* data;
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& rhs);
    const char* QString() const;
};
class BSGFxObject {
    char ObjectState[0x38];
public:
    bool Invoke(const char* method, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, unsigned argc);
};
class ButtonHintData : public BSGFxObject {
    BSFixedStringCS pcKey;
    BSFixedStringCS buttonText;
    BSFixedStringCS xenonButton;
    BSFixedStringCS psnButton;
public:
    void SetButtonIcons(const BSFixedStringCS& pc, const BSFixedStringCS& psn, const BSFixedStringCS& xenon);
};

// src: reasoned from the registered method and the SetButtons movie call
void ButtonHintData::SetButtonIcons(const BSFixedStringCS& pc, const BSFixedStringCS& psn, const BSFixedStringCS& xenon)
{
    pcKey = pc;
    psnButton = psn;
    xenonButton = xenon;
    Scaleform::GFx::Value buttons[] = {pc.QString(), psn.QString(), xenon.QString()};
    Invoke("SetButtons", nullptr, buttons, 3);
}
}   // namespace f4m_140b05150

// @f4 0x140b05270
namespace f4m_140b05270 {
namespace Scaleform {
namespace GFx {
class Movie;
class FunctionHandler {
public:
    struct Params;
};

class Value {
public:
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.object);
            pObjectInterface = nullptr;
        }
        Type = VT_Undefined;
    }

private:
    enum ValueType { VT_Undefined = 0, VTC_ManagedBit = 1 << 6 };

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* text);
    ~BSFixedStringCS();

private:
    const char* data;
};

class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
public:
    template <class Owner>
    void AddFunction(Owner& owner, void (Owner::*callback)(const Scaleform::GFx::FunctionHandler::Params&),
                     const BSFixedStringCS& name);
    template <class Owner>
    void AddFunction(Owner& owner, void (Owner::*callback)(const Scaleform::GFx::FunctionHandler::Params&),
                     const BSFixedStringCS& name, const Scaleform::GFx::Value& target);

private:
    BSTArray<std::unique_ptr<BSGFxFunctionBase>> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {};

class ButtonHintData : public BSGFxObject {
public:
    explicit ButtonHintData(const Scaleform::GFx::Value& object);
    ~ButtonHintData();

private:
    BSFixedStringCS pcKey;
    BSFixedStringCS buttonText;
    BSFixedStringCS xenonButton;
    BSFixedStringCS psnButton;
    BSFixedStringCS secondaryPCKey;
    BSFixedStringCS secondaryXenonButton;
    BSFixedStringCS secondaryPSNButton;
    unsigned int justification;
    BSFixedStringCS buttonDisplayText;
    BSFixedStringCS secondaryButtonDisplayText;
    BSFixedStringCS dynamicMovieClipName;
    bool hasSecondaryButton;
    bool buttonDisabled;
    bool secondaryButtonDisabled;
    bool buttonVisible;
    bool buttonFlashing;
};

class ButtonHintDataWithClone : public ButtonHintData {
public:
    ButtonHintDataWithClone(const Scaleform::GFx::Value& object, Scaleform::GFx::Movie& movie);

private:
    Scaleform::GFx::Value CreateClone(Scaleform::GFx::Movie& movie);
    void onAnnounceDataChange(const Scaleform::GFx::FunctionHandler::Params& params);
    void DAT_140b053c0(const Scaleform::GFx::FunctionHandler::Params& params);

    ButtonHintData clone;
};

// src: PC_PDB_2019 0x140b05270
ButtonHintDataWithClone::ButtonHintDataWithClone(const Scaleform::GFx::Value& object, Scaleform::GFx::Movie& movie)
    : ButtonHintData(object), clone(CreateClone(movie)) {
    AddFunction(*this, &ButtonHintDataWithClone::onAnnounceDataChange, BSFixedStringCS("onAnnounceDataChange"));
    AddFunction(*this, &ButtonHintDataWithClone::DAT_140b053c0, BSFixedStringCS("onTextClick"), clone);
}
}   // namespace f4m_140b05270

// @f4 0x140b053e0
namespace f4m_140b053e0 {
class BSFixedStringCS {
public:
    const char* QString() const;
    unsigned int QLength() const;

    const char* pData;
};

namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* val, void* pobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Int = 0x04,
        VT_String = 0x06,
        VT_ManagedBit = 0x40
    };

    union ValueUnion {
        int iVal;
        const char* pString;
        void* pData;
        uint64_t uVal;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

    bool IsManagedValue() const {
        return (Type & VT_ManagedBit) != 0;
    }

    Value() : pObjectInterface(0), Type(VT_Null) {
        mValue.uVal = 0;
    }

    Value(const char* ps) : pObjectInterface(0), Type(VT_String) {
        mValue.pString = ps;
    }

    Value(int v) : pObjectInterface(0), Type(VT_Int) {
        mValue.iVal = v;
    }

    Value(const Value& src)
        : pObjectInterface(0), Type(src.Type) {
        mValue = src.mValue;
        DataAux = src.DataAux;
        if (IsManagedValue()) {
            pObjectInterface = src.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }

    __forceinline ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
};

} // namespace GFx
} // namespace Scaleform

class BSGFxFunctionBase;

extern "C" {
    void FUN_140a41b80(void* apArray);
}

class BSGFxObject : public Scaleform::GFx::Value {
public:
    BSGFxObject();
    __forceinline ~BSGFxObject() {
        FUN_140a41b80(&functionsAlloc);
    }
    bool Invoke(const char* apMemberName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);
    void SetMemberString(const char* apMemberName, const char* apValue);
    void SetMemberBool(const char* apMemberName, bool abValue);

    BSTArrayHeapAllocator functionsAlloc;
    BSTArrayBase functionsBase;
};

extern "C" {
    void FUN_1420ff480(Scaleform::GFx::Movie* apMovie, BSGFxObject* apResult, const char* apClassName, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);
}

class ButtonHintData {
public:
    uint8_t pad00[0x38];
    BSFixedStringCS str38;
    BSFixedStringCS str40;
    BSFixedStringCS str48;
    BSFixedStringCS str50;
    BSFixedStringCS str58;
    BSFixedStringCS str60;
    BSFixedStringCS str68;
    int val70;
    uint8_t pad74[0x14];
    BSFixedStringCS dynamicMovieClipName;
    bool hasSecondary;
    bool buttonDisabled;
    bool secondaryButtonDisabled;
    bool buttonVisible;
    bool buttonFlashing;
    uint8_t pad95[3];
};

class ButtonHintDataWithClone : public ButtonHintData {
public:
    ButtonHintData ClonedButton;

private:
    Scaleform::GFx::Value CreateClone(Scaleform::GFx::Movie& arParentMovie);
};

// src: PC_PDB_2019 0x140b053e0
Scaleform::GFx::Value ButtonHintDataWithClone::CreateClone(Scaleform::GFx::Movie& arParentMovie) {
    BSGFxObject gfxNewValue;

    Scaleform::GFx::Value gfxParamsA[6] = {
        Scaleform::GFx::Value(str40.QString()),
        Scaleform::GFx::Value(str38.QString()),
        Scaleform::GFx::Value(str50.QString()),
        Scaleform::GFx::Value(str48.QString()),
        Scaleform::GFx::Value(val70),
        Scaleform::GFx::Value()
    };

    FUN_1420ff480(&arParentMovie, &gfxNewValue, "Shared.AS3.BSButtonHintData", gfxParamsA, 6);

    if (hasSecondary) {
        Scaleform::GFx::Value gfxSecondaryParamsA[3] = {
            Scaleform::GFx::Value(str58.QString()),
            Scaleform::GFx::Value(str68.QString()),
            Scaleform::GFx::Value(str60.QString())
        };
        gfxNewValue.Invoke("SetSecondaryButtons", 0, gfxSecondaryParamsA, 3);
        gfxNewValue.SetMemberBool("SecondaryButtonDisabled", secondaryButtonDisabled);
    }

    if (dynamicMovieClipName.QLength()) {
        gfxNewValue.SetMemberString("DynamicMovieClipName", dynamicMovieClipName.QString());
    }

    gfxNewValue.SetMemberBool("ButtonDisabled", buttonDisabled);
    gfxNewValue.SetMemberBool("ButtonVisible", buttonVisible);
    gfxNewValue.SetMemberBool("ButtonFlashing", buttonFlashing);

    return gfxNewValue;
}
}   // namespace f4m_140b053e0

// @f4 0x140b05c90
namespace f4m_140b05c90 {
class BSFixedString {
public:
    ~BSFixedString();
private:
    const char* entry;
};
class BSFixedStringCS {
public:
    ~BSFixedStringCS();
private:
    const char* entry;
};

class ButtonBarMenuUpdateEvent;
class SaveLoadMessageStringEvent;

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};
template <class Event> class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);
};
namespace BSTGlobalEvent {
template <class Event> class EventSource {
public:
    char globalSourceState[0x10];
    BSTEventSource<Event> source;
};
}
extern BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>* DAT_145a67030;
extern BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>* DAT_145a64380;

template <class Value> class OptionalEventValue {
public:
    ~OptionalEventValue() {
        if (engaged) {
            reinterpret_cast<Value*>(&storage)->~Value();
            engaged = false;
        }
    }

private:
    typename std::aligned_storage<sizeof(Value), std::alignment_of<Value>::value>::type storage;
    bool engaged;
};
struct SaveLoadMessageValue {
    BSFixedStringCS messageId;
    BSFixedString message;
};
template <class Event> class BSTValueEventSink;
template <> class BSTValueEventSink<SaveLoadMessageStringEvent> : public BSTEventSink<SaveLoadMessageStringEvent> {
public:
    virtual ~BSTValueEventSink() {
        if (DAT_145a64380)
            DAT_145a64380->source.UnregisterSink(this);
    }

private:
    OptionalEventValue<SaveLoadMessageValue> value;
    bool changed;
    BSSpinLock lock;
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void*, bool);

protected:
    static void UpdateInitState(char*, unsigned*);
};
class ButtonHintDataVector {
public:
    ~ButtonHintDataVector();
    static void operator delete(void* address) { MemoryManager::GetSingleton()->Deallocate(address, false); }
};
class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
};
class BSGFxShaderFXTarget : public BSGFxDisplayObject {};

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
private:
    unsigned refCount;
};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
private:
    bool inputEnabled;
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {};
class GameMenuBase : public IMenu {
protected:
    virtual ~GameMenuBase();
private:
    char menuState[0xc0];
};
class ButtonBarMenu : public GameMenuBase, public BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    virtual ~ButtonBarMenu();

private:
    std::unique_ptr<ButtonHintDataVector> hints;
    std::unique_ptr<BSGFxShaderFXTarget> messageHolder;
    std::unique_ptr<BSGFxDisplayObject> messageText;
    BSTValueEventSink<SaveLoadMessageStringEvent> messageSink;
};

// src: PC_PDB_2019 0x140b05c90
ButtonBarMenu::~ButtonBarMenu() {
    if (DAT_145a67030)
        DAT_145a67030->source.UnregisterSink(this);
}
}   // namespace f4m_140b05c90
