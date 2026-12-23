// src/f4staging/f4blk_141260000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14126a380
namespace f4m_14126a380 {
uint64_t FUN_14204b970();
uint64_t FUN_14204fb60(uint64_t, uint32_t, uint8_t);
uint64_t FUN_140b325a0(uint64_t);
class DispatchInterface14126a380_5a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14126a380_44 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d86798[];
extern unsigned char DAT_142d86848[];

uint64_t FUN_14126a380(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d86798);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d86848);
    const uint64_t callResult1 = FUN_14204b970();
    FUN_14204fb60(callResult1, 0, 1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    if (value5 == 0) {
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
        if (value6 == 0) {
            return FUN_140b325a0(arg1);
        }
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface14126a380_5a*>(value6)->Invoke(1);
        return FUN_140b325a0(arg1);
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface14126a380_44*>(value5)->Invoke(1);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    if (value8 == 0) {
        return FUN_140b325a0(arg1);
    }
    reinterpret_cast<DispatchInterface14126a380_5a*>(value8)->Invoke(1);
    return FUN_140b325a0(arg1);
}
}   // namespace f4m_14126a380

// @f4 0x14126a3f0
namespace f4m_14126a3f0 {
struct EventState
{
	uint32_t m_code;  // 00
};

struct EventData
{
	void* unk00;            // 00
	void* unk08;            // 08
	void* unk10;            // 10
	EventState* m_state;    // 18
};

struct InputEvent
{
	virtual ~InputEvent();
	virtual void Unk01();
	virtual EventData* GetData();

	void* unk08;        // 08
	uint32_t m_type;    // 10
};

struct EventHandler;
uint32_t FUN_14210ee50(EventHandler* a_handler, InputEvent* a_event);

struct EventHandler
{
	uint32_t FUN_14126a3f0(InputEvent* a_event);
};

// Passes every event on to FUN_14210ee50; for an event of type 5 whose state code is 3 the result is 2, for other
// events of type 5 it is 0, and other events return what FUN_14210ee50 returns.
uint32_t EventHandler::FUN_14126a3f0(InputEvent* a_event)
{
	uint32_t result = 0;
	if (a_event->m_type != 5) {
		return FUN_14210ee50(this, a_event);
	}
	if (a_event->GetData()->m_state->m_code == 3) {
		result = 2;
	}
	FUN_14210ee50(this, a_event);
	return result;
}
}   // namespace f4m_14126a3f0

// @f4 0x14126a460
namespace f4m_14126a460 {
void FUN_142110390(void*, const char*, int);

void FUN_14126a460(void* apArg1)
{
    FUN_142110390(apArg1, "requestCredits", 0);
    FUN_142110390(apArg1, "getScrollSpeed", 1);
    FUN_142110390(apArg1, "closeMenu", 2);
}
}   // namespace f4m_14126a460

// @f4 0x14126a4b0
namespace f4m_14126a4b0 {
struct ValueHolder_14126a4b0
{
    void* handle;                            
    uint32_t flags;                          
    uint32_t unk0c;                          
    double value;                            
};

struct Object_14126a4b0
{
    ValueHolder_14126a4b0* holder;           
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    uint64_t unk28;                          
    uint32_t kind;                           
};

extern void* DAT_1458d0ac8;
extern float DAT_1437314f8;
extern void* DAT_143805e30;

void FUN_14126a560(void* object, void* fallback);
void* FUN_14204ad10(void* object, Object_14126a4b0* config);
void FUN_14204cb90(void* target, void* result, uint32_t value);
void FUN_1420b9c80(void* handle, ValueHolder_14126a4b0* holder, uint64_t bits);

void FUN_14126a4b0(void* object, Object_14126a4b0* config)
{
    switch (config->kind)
    {
    case 0:
        return FUN_14126a560(object, DAT_143805e30);
    case 1:
        {
            ValueHolder_14126a4b0* holder = config->holder;
            double unit = DAT_1437314f8;
            if (((uint8_t)(holder->flags >> 6) & 1) != 0)
            {
                FUN_1420b9c80(holder->handle, holder, *(uint64_t*)&holder->value);
                holder->handle = 0;
            }
            holder->value = unit;
            holder->flags = 5;
        }
        return;
    case 2:
        {
            void* target = DAT_1458d0ac8;
            void* result = FUN_14204ad10(object, config);
            FUN_14204cb90(target, result, 3);
        }
        return;
    }
}
}   // namespace f4m_14126a4b0

// @f4 0x14126a560
namespace f4m_14126a560 {
struct CreditContext_14126a560
{
    uint64_t unk00;               
    uint64_t unk08;               
    uint64_t unk10;               
    uint64_t unk18;               
    void* unk20;                  
    uint32_t unk28;               
    uint32_t unk2c;               
    void* unk30;                  
};

struct ParseState_14126a560
{
    void* result;                 
    uint32_t flags;               
    uint32_t unk0c;               
    char* line;                   
    uint64_t unk18;               
};

struct FileReader_14126a560
{
    virtual void unk00();
    virtual bool IsReady();
    uint64_t unk08;               
    uint64_t unk10;               
    uint64_t unk18;               
    uint64_t unk20;               
    uint64_t unk28;               
};

extern "C" void FUN_141b93740(FileReader_14126a560* reader, void* source, uint32_t arg3, uint32_t arg4, bool arg5);
extern "C" void FUN_141b93a00(FileReader_14126a560* reader);
extern "C" uint32_t FUN_141b93c40(FileReader_14126a560* reader, char* buffer, uint32_t size, uint32_t delimiter);
struct ValueHolder_14126a4b0;
void FUN_1420b9c80(void* handle, ValueHolder_14126a4b0* holder, uint64_t bits);
extern "C" void FUN_1420b1d20(void* arg1, void* arg2, uint32_t mode, const char* command, ParseState_14126a560* state, uint64_t count, bool flag);

static inline FileReader_14126a560* ReaderPtr_14126a560(uint64_t* storage)
{
    return reinterpret_cast<FileReader_14126a560*>(storage);
}

static inline void ReleaseResult_14126a560(ParseState_14126a560& state)
{
    uint32_t bits = state.flags;
    bits >>= 6;
    uint8_t owned = static_cast<uint8_t>(bits & 1);
    if (owned)
        FUN_1420b9c80(state.result, reinterpret_cast<ValueHolder_14126a4b0*>(&state), reinterpret_cast<uint64_t>(state.line));
}

static inline void ReleaseAndClear_14126a560(ParseState_14126a560& state)
{
    uint32_t bits = state.flags;
    bits >>= 6;
    uint8_t owned = static_cast<uint8_t>(bits & 1);
    if (owned)
    {
        FUN_1420b9c80(state.result, reinterpret_cast<ValueHolder_14126a4b0*>(&state), reinterpret_cast<uint64_t>(state.line));
        state.result = 0;
    }
}

void FUN_14126a560(CreditContext_14126a560* context, void* source)
{
    ParseState_14126a560 state;
    uint64_t readerStorage[6];
    char line[0x104];

    FUN_141b93740(ReaderPtr_14126a560(readerStorage), source, 0, 0, false);

    if (ReaderPtr_14126a560(readerStorage)->IsReady())
    {
        line[0] = 0;
        memset(line + 1, 0, sizeof(line) - 1);

        state.result = 0;
        state.flags = 0;

        if (FUN_141b93c40(ReaderPtr_14126a560(readerStorage), line, sizeof(line), 10) != 0)
        {
            do
            {
                ReleaseAndClear_14126a560(state);

                void* arg1 = context->unk20;
                void* arg2 = context->unk30;
                state.line = line;
                uint32_t raw = context->unk28;
                uint32_t masked = raw & 0x8f;
                state.flags = 6;
                bool flag = (masked == 0xa);
                FUN_1420b1d20(arg1, arg2, 0, "appendCredits", &state, 1, flag);
            } while (FUN_141b93c40(ReaderPtr_14126a560(readerStorage), line, sizeof(line), 10) != 0);
        }

        ReleaseResult_14126a560(state);
    }

    FUN_141b93a00(ReaderPtr_14126a560(readerStorage));
}
}   // namespace f4m_14126a560

// @f4 0x14126a6e0
namespace f4m_14126a6e0 {
struct Manager14126a6e0 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager14126a6e0* DAT_1438ccfd0;
// Register (id, object) in the manager's handle table.
void FUN_140006a20(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor14126a6e0 {
    uint32_t id;

    bool FUN_14126a6e0(void* const* object);
};

bool Visitor14126a6e0::FUN_14126a6e0(void* const* object)
{
    if (*object != NULL)
    {
        FUN_140006a20(DAT_1438ccfd0->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_14126a6e0

// @f4 0x14126a760
namespace f4m_14126a760 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14126a760(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126a760

// @f4 0x14126a7f0
namespace f4m_14126a7f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14126a7f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14126a7f0

// @f4 0x14126a840
namespace f4m_14126a840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14126a840(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14126a840

// @f4 0x14126a8c0
namespace f4m_14126a8c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14126a8c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14126a8c0

// @f4 0x14126a8e0
namespace f4m_14126a8e0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_14126a8e0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14126a8e0

// @f4 0x14126a910
namespace f4m_14126a910 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* FUN_1420f1890(void* memory, void* source, void* argument);
void* FUN_141b0efd0(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void FUN_14126a910(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = FUN_1420f1890(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_14126a910

// @f4 0x14126a9e0
namespace f4m_14126a9e0 {
extern "C" {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0[];
void* FUN_1420419c0(void* initData);
void FUN_142043cf0(void* manager, const char* name, void* creator, void* userData);
void FUN_14126aa90();
}

// Lazily creates the menu manager, then registers the credits menu with it.
void* FUN_14126a9e0(void* self, void* userData)
{
    void* manager = DAT_1458d0898;
    if (!manager) {
        manager = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = manager;
    }
    FUN_142043cf0(manager, "CreditsMenu", (void*)&FUN_14126aa90, userData);
    return self;
}
}   // namespace f4m_14126a9e0

// @f4 0x14126aa50
namespace f4m_14126aa50 {
extern "C" void FUN_14126a380(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_14126aa50(unsigned int flag);
};

void *ObjectStub::FUN_14126aa50(unsigned int flag)
{
    FUN_14126a380(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_14126aa50

// @f4 0x14126ab10
namespace f4m_14126ab10 {
class __declspec(novtable) SWFToCodeFunctionHandler {
public:
    virtual void RegisterFunctions() = 0;
private:
    void* handler;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual void ProcessInput() = 0;
private:
    void* inputControl;
};

class Movie
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void SetPause(int value);   // 0x158
};
class DisplayObject;

class __declspec(novtable) MenuBase_FUN_140b324e0 : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    MenuBase_FUN_140b324e0() throw();

    unsigned char inheritedState[0x20];
    Movie* movie;                       // 0x40
    unsigned char movieState[0x10];
    uint32_t menuFlags;                 // 0x58
    unsigned char pad5c[8];
    uint8_t field64;                    // 0x64
    unsigned char pad65[3];
    uint32_t field68;                   // 0x68
    unsigned char pad6c[4];
    BSTArrayHeapAllocator displaysStorage;
    BSTArrayBase displaysEntries;
    DisplayObject* root;
    unsigned char rootState[0x50];
};

struct Member_14126ab10
{
    Member_14126ab10() throw() : value(0) {}
    void FUN_140b06da0(void* source) throw();
    void* value;
};

extern void* DAT_1458de410;
extern void* DAT_145a67210;
extern const char DAT_142d86a20[];
void FUN_142110ad0(void* manager, MenuBase_FUN_140b324e0*, Movie**, const char*, const char*, int, float);
void* FUN_14204ad70() throw();
const char* FUN_141b41fe0(void* string) throw();
void FUN_142113fc0(void* object) throw();
void FUN_14126ae10(void* menu) throw();

class CursorMenu : public MenuBase_FUN_140b324e0 {
public:
    CursorMenu();
    virtual void RegisterFunctions();
    virtual void ProcessInput();

    Member_14126ab10 member;
};

CursorMenu::CursorMenu()
{
    const char* name = FUN_141b41fe0(FUN_14204ad70());
    const char* path = DAT_142d86a20;
    FUN_142110ad0(DAT_1458de410, this, &movie, name, path, 1, 0.0f);
    movie->SetPause(1);
    FUN_142113fc0(DAT_145a67210);
    menuFlags |= 0x2800800;
    field64 = 0x14;
    FUN_14126ae10(this);
    member.FUN_140b06da0(inheritedState);
}
}   // namespace f4m_14126ab10

// @f4 0x14126abf0
namespace f4m_14126abf0 {
void FUN_142114030(char*);
void FUN_140b325a0(char*);
extern char DAT_142d86928[];
extern char DAT_142d869d8[];
extern char* DAT_145a67210;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14126abf0(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d86928;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d869d8;
    char* value1 = DAT_145a67210;
    if (value1 != 0) {
        FUN_142114030(value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0xE0));
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
    }
    FUN_140b325a0(arg0);
}
}   // namespace f4m_14126abf0

// @f4 0x14126ac50
namespace f4m_14126ac50 {
// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_PassOn = 2,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
    union {
        bool b;
        unsigned int u;
        void* p;
    } data2;                      // +28
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QCursorMenu();
}

// The game's input contexts.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
        kContext_Cursor = 4,   // src: reasoned
    };
}

// Maps input to user events.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// The HUD's colour kinds.  src: PC_PDB_2019 (enum name)
enum HUDColorTypes {
    kHUDColor_Cursor = 2,   // src: reasoned
};
// The default alpha of a HUD filter.  src: reasoned
extern const float DAT_142c48d60;

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes colorType, float alpha);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

// What a menu does.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MENU_FLAGS : unsigned int {
    kMenuFlag_CustomRendering = 1 << 15,
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x40];
    BSFixedString customRendererName;   // +48
    uint8_t pad50[8];
    unsigned int menuFlags;             // +58
    uint8_t pad5C[0x14];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name); layout src: reasoned (the shader targets at +70)
class GameMenuBase : public IMenu {
public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;   // +70
    uint8_t pad88[0x58];
};

// The mouse cursor menu.  src: PC_PDB_2019 (class name); layout src: reasoned
class CursorMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound names)
    void RefreshInputContext();
    void UpdateCustomRenderer(IUIMessageData* data);

public:
    BSGFxShaderFXTarget* pCursor_mc;   // +E0 (a unique_ptr in the game; a plain pointer here, this function never frees it)
};

// Handles a message to the cursor menu: opening or reopening it takes the custom renderer from the message, opening
// also colours the cursor for the HUD; closing removes its input contexts; an update refreshes them and the renderer.
// src: PC_PDB_2019 0x14126ac50
UI_MESSAGE_RESULTS CursorMenu::ProcessMessage(UIMessage& arMessage)
{
    if (arMessage.eType == kMessage_Show) {
        if (BSUIMessageData* data = static_cast<BSUIMessageData*>(arMessage.QData())) {
            unsigned int flags = data->data2.u;
            if (flags & 0x10000) {
                customRendererName = data->fixedData;
                if (flags & 0x8000) {
                    menuFlags |= kMenuFlag_CustomRendering;
                } else {
                    menuFlags &= ~kMenuFlag_CustomRendering;
                }
            }
        }
        pCursor_mc->CreateAndSetFiltersToHUD(kHUDColor_Cursor, DAT_142c48d60);
        shaderFXObjects.push_back(pCursor_mc);
    } else if (arMessage.eType == kMessage_Reshow) {
        if (BSUIMessageData* data = static_cast<BSUIMessageData*>(arMessage.QData())) {
            unsigned int flags = data->data2.u;
            if (flags & 0x10000) {
                customRendererName = data->fixedData;
                if (flags & 0x8000) {
                    menuFlags |= kMenuFlag_CustomRendering;
                } else {
                    menuFlags &= ~kMenuFlag_CustomRendering;
                }
            }
        }
    } else if (arMessage.eType == kMessage_Hide) {
        while (DAT_1459da210->PopInputContext(UserEvents::kContext_Cursor)) {
        }
    } else if (arMessage.eType == kMessage_Update && arMessage.Menu == InterfaceStrings::QCursorMenu()) {
        RefreshInputContext();
        UpdateCustomRenderer(arMessage.QData());
    } else {
        IMenu::ProcessMessage(arMessage);
    }
    return kMessageResult_PassOn;
}
}   // namespace f4m_14126ac50

// @f4 0x14126ae10
namespace f4m_14126ae10 {
uint8_t FUN_141b28690(char*, uint32_t);
void FUN_141b41d40(char*, const char*);
void FUN_142936bcc(char*);
uint8_t FUN_141b287d0(char*, char*);
void FUN_141b285a0(char*, uint32_t);
extern char DAT_142bd12e0[];
extern char DAT_145a69010[];
extern char* DAT_1459da210;
extern uint32_t DAT_145a69018;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14126ae10()
{
    for (;;) {
        char* value1 = DAT_1459da210;
        uint8_t result2 = FUN_141b28690(value1, 4);
        if (result2 == 0) {
            break;
        }
        continue;
    }
    uint32_t value3 = DAT_145a69018;
    if ((value3 & 1) == 0) {
        uint32_t value4 = value3 | 1;
        DAT_145a69018 = value4;
        FUN_141b41d40(DAT_145a69010, "Cursor");
        FUN_142936bcc(DAT_142bd12e0);
    }
    char* value8 = DAT_1459da210;
    uint8_t result9 = FUN_141b287d0(value8, DAT_145a69010);
    if (result9 == 0) {
        char* value10 = DAT_1459da210;
        FUN_141b285a0(value10, 4);
    }
}
}   // namespace f4m_14126ae10

// @f4 0x14126aea0
namespace f4m_14126aea0 {
uint64_t FUN_141b41ed0(uint64_t, uint64_t);

void FUN_14126aea0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
        if (!((value151 & (1u << 16)) == 0)) {
            FUN_141b41ed0((arg1 + 0x48), (arg2 + 0x20));
            if (!((value151 & (1u << 15)) == 0)) {
                *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) | 0x8000);
            } else {
                *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) & 0xffff7fffu);
            }
        }
    }
}
}   // namespace f4m_14126aea0

// @f4 0x14126af00
namespace f4m_14126af00 {
extern unsigned char DAT_143805e80[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void FUN_14126aff0();
void* FUN_1420419c0(void*);
void FUN_142043cf0(void*, void*, void (*)(), void*);

void* FUN_14126af00(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = FUN_1420419c0(DAT_145a66dd0);
    }
    FUN_142043cf0(DAT_1458d0898, DAT_143805e80, FUN_14126aff0, object2);
    return object;
}
}   // namespace f4m_14126af00

// @f4 0x14126af70
namespace f4m_14126af70 {
// vftables of CursorMenu (src: RTTI): primary, and the one at +0x10.
extern const void* const DAT_142d86928[];
extern const void* const DAT_142d869d8[];

struct OwnedObject14126af70 {
    virtual void DeleteThis(uint32_t flags);
};

// The menu allocator; slot 12 frees a menu.
struct MenuAllocator14126af70 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* menu);
};
extern MenuAllocator14126af70* DAT_146577eb0;
extern void* DAT_145a67210;
void FUN_142114030(void* object);

// Stand-in for CursorMenu.
struct CursorMenu14126af70 {
    const void* const* vftable;        // 00
    char pad08[8];
    const void* const* secondVftable;  // 10
    char pad18[0xc8];
    OwnedObject14126af70* cursor;      // E0

    CursorMenu14126af70* FUN_14126af70(uint32_t flags);
};
// IMenu destructor.
void FUN_140b325a0(CursorMenu14126af70* menu);

// src: RTTI - CursorMenu, virtual function slot 0: scalar deleting destructor.
CursorMenu14126af70* CursorMenu14126af70::FUN_14126af70(uint32_t flags)
{
    vftable = DAT_142d86928;
    secondVftable = DAT_142d869d8;
    if (DAT_145a67210 != NULL)
    {
        FUN_142114030(DAT_145a67210);
    }
    if (cursor != NULL)
    {
        cursor->DeleteThis(1);
    }
    FUN_140b325a0(this);
    if (flags & 1)
    {
        DAT_146577eb0->Free(this);
    }
    return this;
}
}   // namespace f4m_14126af70
