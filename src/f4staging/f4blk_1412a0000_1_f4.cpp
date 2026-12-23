// src/f4staging/f4blk_1412a0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412a1020
namespace f4m_1412a1020 {
struct MovieInterface { void* methods; void* movie; };
struct MovieValue;
void FUN_1420d05e0(MovieInterface*, void*, const char*, const MovieValue*, bool);
void FUN_1420b9c80(MovieInterface*, MovieValue*, void*);
void FUN_1420b1d20(MovieInterface*, void*, MovieValue*, const char*, const MovieValue*, size_t, bool);
void FUN_1420c74f0(MovieInterface*, void*, uint32_t, int32_t);
void FUN_1420c2970(MovieInterface*, void*, const MovieValue*);
void FUN_1420a5b50(MovieInterface*, void*, uint32_t, MovieValue*);
void FUN_1420cfb60(MovieInterface*, void*, uint32_t, const MovieValue*);
struct MovieValue {
    MovieInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, Int = 3, UInt = 4, Number = 5, String = 6, Array = 9, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; bool boolean; const char* text; const char** managedText; } data;
    void* movieState;
    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit MovieValue(const char* v) : objectInterface(0), type(String) { data.text = v; }
    ~MovieValue() { Clear(); }
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    void Clear() {
        if (IsManaged()) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    Type GetType() const { return static_cast<Type>(type & Mask); }
    const char* GetString() const { return IsManaged() ? *data.managedText : data.text; }
    void Set(const char* name, const MovieValue& value) {
        FUN_1420d05e0(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
    void Invoke(const char* name, MovieValue* result, const MovieValue* args, size_t count) {
        FUN_1420b1d20(objectInterface, data.object, result, name, args, count, (type & Mask) == Display);
    }
    void RemoveElements(uint32_t index, int32_t count) { FUN_1420c74f0(objectInterface, data.object, index, count); }
    void PushBack(const MovieValue& value) { FUN_1420c2970(objectInterface, data.object, &value); }
    void GetElement(uint32_t index, MovieValue* value) { FUN_1420a5b50(objectInterface, data.object, index, value); }
    void SetElement(uint32_t index, const MovieValue& value) { FUN_1420cfb60(objectInterface, data.object, index, &value); }
};

struct CallParams {
    MovieValue* result;
    void* movie;
    MovieValue* self;
    MovieValue* argsWithSelf;
    MovieValue* args;
    uint32_t argCount;
    void* userData;
};

struct MainMenu {
    void* methods;
    uint8_t pad08[0x18];
    MovieValue menuObject;
    void* movie;
    uint8_t pad48[0x10];
    uint32_t flags;
    uint8_t pad5c[0x214];
    uint32_t selectedIndex;
    uint8_t pad274;
    bool b275;
    bool b276;
    bool b277;
    uint8_t pad278;
    bool b279;
    uint8_t pad27a;
    bool b27b;
};

void* AllocateDefaultAlignedBytes(size_t size);

struct RefCounted {
    uint32_t refCount;
    RefCounted() : refCount(0) {}
};
struct MessageCallback : RefCounted {
    virtual void Run(uint32_t button) = 0;
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
};
namespace nsMainMenu {
struct DLCChanged_ConfirmResetCallback : MessageCallback {
    MainMenu* menu;
    DLCChanged_ConfirmResetCallback(MainMenu* m) : menu(m) {}
    virtual void Run(uint32_t button);
};
}

struct LoginRequest {
    const char* text;
    void (*callback)();
    void* unk10;
    void* unk18;
    uint32_t size;
    uint32_t id;
    bool unk28;
    bool flag;
    LoginRequest() : text(0), callback(0), unk10(0), unk18(0), size(0x40), id(0), unk28(false), flag(false) {}
};
struct RequestSink {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void Send(LoginRequest* request);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct ContextScope {
    explicit ContextScope(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ContextScope() { DAT_146a8c9c0 = old; }
    uint32_t old;
};
extern void* DAT_1459da208;
extern void* DAT_143808b08;
extern uint32_t DAT_143782400;
extern bool DAT_145adbe0e;
extern void* DAT_146593be8;
extern void* DAT_1458d0ac8;
extern bool DAT_145adbfa6;
extern void* DAT_1458cf080;
extern void* DAT_1458d0ae8;
extern "C" const char DAT_142c4bb83[];
extern uint16_t DAT_143808a48;
extern void* DAT_143808b48;
extern void* DAT_143808a30;
extern void* DAT_145adbff0;
extern bool DAT_145adbf96;
extern uint16_t DAT_143808a60;
extern uint16_t DAT_145adbf98;
extern void* DAT_145a679f0;
extern void* DAT_145adc128;
extern void* DAT_1459da210;
extern void* DAT_145a5f668;

void FUN_140bbc5d0(MainMenu*, CallParams*);
void FUN_1412a22e0();
void FUN_1412bc200(void*, void (*)(), int);
void FUN_1412a1fe0(MainMenu*);
void FUN_1412a1f20(MainMenu*, bool);
void FUN_1412be490(void*, uint32_t);
void FUN_140d0cdc0();
void FUN_140bbcd50(MainMenu*, MovieValue*, uint8_t, bool);
void FUN_140bbd0e0(MainMenu*);
void FUN_14210ef40(MainMenu*);
void FUN_142484900(void*);
void* FUN_14204ad10();
void FUN_14204cb90(void*, void*, int);
const char* FUN_14292bca0(uint32_t);
void FUN_1420ff480(void*, MovieValue*, void*, void*, int);
void* FUN_1414813f0();
bool FUN_14292c770(void*, uint32_t);
bool FUN_14292c780(void*, uint32_t);
bool FUN_14292c760(void*, uint32_t);
void FUN_14292c740(void*, uint32_t);
void* FUN_140115390(void*, const char*);
void FUN_1412ada60(void*, const char*, const char*, MessageCallback*, int, bool, bool);
void FUN_1412a27c0(MainMenu*, bool);
void FUN_141ac8a60(void*, uint16_t);
void FUN_14003b0a0(void*, void*, int);
void FUN_142576c90(void*, int);
void FUN_1412a4190(MovieValue*, MovieValue*);
bool FUN_140b078a0(MovieValue*, void*);
void FUN_1412a3e90(const char*, const char*);
void FUN_1412a39c0();
void FUN_141b28970(void*, bool);
void FUN_1412a4420();
RequestSink* FUN_141b2c000(void*);
void FUN_1412a3c00(MovieValue*, bool, bool);
void FUN_1412a3ac0(uint32_t);

void FUN_1412a1020(MainMenu* menu, CallParams* params) {
    ContextScope scope(0x44);
    FUN_140bbc5d0(menu, params);
    switch (static_cast<int32_t>(reinterpret_cast<intptr_t>(params->userData))) {
    case 0:
        if (menu->b27b)
            menu->b27b = false;
        else
            FUN_1412bc200(DAT_1459da208, FUN_1412a22e0, 0);
        break;
    case 1:
        FUN_1412a1fe0(menu);
        break;
    case 2:
        menu->b276 = true;
        FUN_1412a1f20(menu, true);
        break;
    case 3:
        FUN_1412be490(DAT_143808b08, DAT_143782400);
        DAT_145adbe0e = true;
        FUN_1412a1f20(menu, true);
        FUN_140d0cdc0();
        menu->b275 = true;
        break;
    case 5:
        if (params->argCount == 2 && params->args[0].GetType() == MovieValue::Array && params->args[1].GetType() == MovieValue::UInt)
            FUN_140bbcd50(menu, &params->args[0], static_cast<uint8_t>(params->args[1].data.integer), true);
        break;
    case 8:
        if (params->argCount == 2 && params->args[0].GetType() == MovieValue::Array && params->args[1].GetType() == MovieValue::UInt)
            FUN_140bbcd50(menu, &params->args[0], static_cast<uint8_t>(params->args[1].data.integer), false);
        break;
    case 11:
        if (params->argCount == 1 && params->args[0].GetType() == MovieValue::Int) {
            FUN_1412a1f20(menu, true);
            menu->selectedIndex = params->args[0].data.integer;
        }
        break;
    case 15:
        FUN_140bbd0e0(menu);
        break;
    case 33:
        menu->flags |= 0x400;
        FUN_14210ef40(menu);
        if (!menu->b279)
            FUN_142484900(DAT_146593be8);
        break;
    case 53: {
        menu->b277 = true;
        menu->menuObject.Invoke("SetToCredits", 0, 0, 0);
        void* queue = DAT_1458d0ac8;
        FUN_14204cb90(queue, FUN_14204ad10(), 1);
        break;
    }
    case 10:
    case 57:
    {
        MovieValue* result = params->result;
        if (result->IsManaged()) {
            FUN_1420b9c80(result->objectInterface, result, result->data.object);
            result->objectInterface = 0;
        }
        result->type = MovieValue::Boolean;
        result->data.boolean = true;
        break;
    }
    case 58:
        if (params->argCount == 2 && params->args[0].GetType() == MovieValue::Array) {
            DAT_145adbfa6 = true;
            int32_t index = params->args[1].data.integer;
            if (index == -1) {
                params->args[0].RemoveElements(0, -1);
                MovieValue entry;
                for (uint32_t i = 0; i < 7; ++i) {
                    const char* name = FUN_14292bca0(i);
                    FUN_1420ff480(menu->movie, &entry, 0, 0, 0);
                    entry.Set("text", MovieValue(name));
                    bool installed = FUN_14292c770(FUN_1414813f0(), i + 1) || FUN_14292c780(FUN_1414813f0(), i + 1);
                    entry.Set("installed", MovieValue(installed));
                    entry.Set("available", MovieValue(FUN_14292c760(FUN_1414813f0(), i + 1)));
                    entry.Set("disabled", MovieValue(!installed));
                    params->args[0].PushBack(entry);
                }
            } else {
                MovieValue entry;
                params->args[0].GetElement(index, &entry);
                bool installed = FUN_14292c770(FUN_1414813f0(), index + 1) || FUN_14292c780(FUN_1414813f0(), index + 1);
                entry.Set("installed", MovieValue(installed));
                entry.Set("available", MovieValue(FUN_14292c760(FUN_1414813f0(), index + 1)));
                entry.Set("disabled", MovieValue(!installed));
                params->args[0].SetElement(index, entry);
            }
        }
        break;
    case 61: {
        DAT_145adbfa6 = false;
        bool changed = false;
        uint32_t i = 0;
        while (!changed) {
            if (i >= 7)
                break;
            bool known = FUN_140115390(DAT_1458cf080, FUN_14292bca0(i)) != 0;
            ++i;
            if (FUN_14292c770(FUN_1414813f0(), i))
                changed = !known ? true : changed;
        }        if (changed) {
            FUN_1412ada60(DAT_1458d0ae8, DAT_142c4bb83, "$ChangedDLC_ConfirmReset",
                          new nsMainMenu::DLCChanged_ConfirmResetCallback(menu), 0x14, false, false);
        }
        break;
    }    case 59:
        if (params->argCount == 1) {
            uint32_t index = params->args[0].data.integer;
            FUN_14292c740(FUN_1414813f0(), index + 1);
        }
        break;
    case 39:
        FUN_1412a27c0(menu, true);
        break;
    case 40:
        FUN_141ac8a60(&DAT_143808b48, DAT_143808a48);
        DAT_145adbf96 = false;
        FUN_14003b0a0(&DAT_145adbff0, DAT_143808a30, 0);
        DAT_145adbf98 = DAT_143808a60;
        FUN_142576c90(DAT_145a679f0, 0);
        break;
    case 62:
        FUN_1412a4190(&params->args[0], &params->args[1]);
        break;
    case 46:
        if (FUN_140b078a0(&params->args[2], &DAT_145adc128))
            FUN_1412a3e90(params->args[0].GetString(), params->args[1].GetString());
        break;
    case 47:
        if (FUN_140b078a0(&params->args[0], &DAT_145adc128))
            FUN_1412a39c0();
        break;
    case 48:
        if (FUN_140b078a0(&params->args[params->argCount - 1], &DAT_145adc128)) {
            FUN_141b28970(DAT_1459da210, true);
            uint32_t count = params->argCount;
            LoginRequest request;
            if (count >= 1 && params->args[0].GetType() == MovieValue::String)
                request.text = params->args[0].GetString();
            if (count >= 2 && params->args[1].GetType() == MovieValue::Boolean)
                request.flag = params->args[1].data.boolean;
            request.size = 0x40;
            request.callback = FUN_1412a4420;
            request.id = 0x15e;
            FUN_141b2c000(DAT_145a5f668)->Send(&request);
        }
        break;
    case 49:
        if (FUN_140b078a0(&params->args[0], &DAT_145adc128))
            FUN_141b28970(DAT_1459da210, false);
        break;
    case 50:
        if (FUN_140b078a0(&params->args[3], &DAT_145adc128))
            FUN_1412a3c00(&params->args[0], params->args[1].data.boolean, params->args[2].data.boolean);
        break;
    case 51:
        if (FUN_140b078a0(&params->args[1], &DAT_145adc128))
            FUN_1412a3ac0(params->args[0].data.integer);
        break;
    }
}
}   // namespace f4m_1412a1020

// @f4 0x1412a1f20
namespace f4m_1412a1f20 {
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
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a5b50(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->FUN_1420b1d20(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->FUN_1420a5b50(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The thread's memory context.  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// Files the thread's allocations under one memory context while it exists.  src: reasoned
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// Set while the main menu waits for something.  src: reasoned
extern bool DAT_145adbf97;

// The name of the movie function ("SetToLoading").  src: reasoned
extern const char DAT_142d8b420[];

// The main menu.  src: RTTI
class MainMenu {
public:
    // MainMenu::ShowLoading  // src: modding community (Buffout 4 PDB)
    void ShowLoading(bool loading);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
};

// Shows or hides the loading state of the menu movie.
void MainMenu::ShowLoading(bool loading)
{
    DAT_145adbf97 = false;
    ScopedMemoryContext context(0x44);
    Scaleform::GFx::Value arg(loading);
    menuObj.Invoke(DAT_142d8b420, 0, &arg, 1);
}
}   // namespace f4m_1412a1f20

// @f4 0x1412a1fe0
namespace f4m_1412a1fe0 {
namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019
        class Value {
        public:
            // src: PC_PDB_2019
            class ObjectInterface {
            public:
                // src: PC_PDB_2019 0x1420b9c80
                void ObjectRelease(Value* value, void* data);
                // src: PC_PDB_2019
                bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t numArgs,
                            bool isDisplayObject);
            };

            enum {
                kString = 6,
                kManagedBit = 0x40,
                kTypeMask = 0x8F,
                kDisplayObject = 10
            };

            Value(const char* text) : objectInterface(0), type(kString) { value.string = text; }
            ~Value()
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                type = 0;
            }

            Value& operator=(const char* text)
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                value.string = text;
                type = kString;
                return *this;
            }

            bool IsManaged() const { return (type & kManagedBit) != 0; }
            bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
            bool Invoke(const char* name, Value* result, const Value* args, uint64_t numArgs)
            {
                return objectInterface->Invoke(value.data, result, name, args, numArgs, IsDisplayObject());
            }

            ObjectInterface* objectInterface;
            uint32_t type;
            union {
                double number;
                const char* string;
                void* data;
            } value;
            uint64_t dataAux;
        };
    }
}

// src: PC_PDB_2019
enum DifficultyLevel {
    kDifficulty_VeryEasy,
    kDifficulty_Easy,
    kDifficulty_Normal,
    kDifficulty_Hard,
    kDifficulty_VeryHard,
    kDifficulty_Survival,
    kDifficulty_TrueSurvival  // src: modding community
};

// src: PC_PDB_2019
class TESDataHandler {
public:
    // src: PC_PDB_2019 0x140117d00
    bool CheckModsLoaded(bool everModded);
};

extern TESDataHandler* DAT_1458cf080;
extern uint32_t DAT_145a68afc;

// src: PC_PDB_2019
class StartMenuBase {
public:
    virtual ~StartMenuBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Scaleform::GFx::Value menuObj;

protected:
    // src: PC_PDB_2019 0x140bbd1e0
    DifficultyLevel GetMenuDifficultyLevel();
};

// src: PC_PDB_2019
class MainMenu : public StartMenuBase {
protected:
    void NotifyMenuOfNewGame();
};

// Asks the menu to confirm starting a new game, warning about survival difficulty and loaded mods.
// src: PC_PDB_2019 0x1412a1fe0
void MainMenu::NotifyMenuOfNewGame()
{
    if (DAT_145a68afc >= 1) {
        Scaleform::GFx::Value message(GetMenuDifficultyLevel() == kDifficulty_TrueSurvival ? "$ConfirmNew_HC"
                                                                                           : "$ConfirmNew");
        if (DAT_1458cf080 && DAT_1458cf080->CheckModsLoaded(false)) {
            message = GetMenuDifficultyLevel() == kDifficulty_TrueSurvival ? "$ConfirmNew_HC_Mods" : "$ConfirmNew_Mods";
        }
        menuObj.Invoke("ConfirmNewGame", 0, &message, 1);
    } else {
        menuObj.Invoke("ConfirmNewGame", 0, 0, 0);
    }
}
}   // namespace f4m_1412a1fe0
