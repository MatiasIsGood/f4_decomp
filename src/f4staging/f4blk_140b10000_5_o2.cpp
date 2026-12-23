// src/f4staging/f4blk_140b10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>

// @f4 0x140b15210
namespace f4m_140b15210 {
struct ExamineMenuValue;

bool FUN_1420b1d20(void* objectInterface, void* data, ExamineMenuValue* result, const char* name, const ExamineMenuValue* args,
                   size_t count, bool isDisplayObject) throw();               // the movie's ObjectInterface::Invoke
void FUN_1420b9c80(void* objectInterface, ExamineMenuValue* value, void* data) throw();  // its ObjectRelease

// src: modding community (Scaleform GFx::Value as the game uses it: object interface, type, data). Only what this
// function needs: a uint value, the managed-bit release, the display-object test and Invoke.
struct ExamineMenuValue {
    void* objectInterface;  // 00
    uint32_t type;          // 08 4 = unsigned int; 0x40 = managed
    uint32_t pad0C;
    void* data;             // 10

    ExamineMenuValue(uint32_t value) : objectInterface(0), type(4)
    {
        *reinterpret_cast<uint32_t*>(&data) = value;
    }
    ~ExamineMenuValue()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(objectInterface, this, data);
        }
    }
    bool IsManagedValue() const
    {
        return ((type >> 6) & 1) != 0;
    }
    bool IsDisplayObject() const
    {
        return (type & 0x8F) == 10;
    }
    bool Invoke(const char* name, ExamineMenuValue* result, const ExamineMenuValue* args, size_t count)
    {
        return FUN_1420b1d20(objectInterface, data, result, name, args, count, IsDisplayObject());
    }
};

// src: reasoned layout from this function: the thumbstick event (its id at +0x30, the stick at +0x40, the direction at +0x44)
struct ExamineThumbstickEvent {
    uint8_t unk00[0x30];
    int eventId;        // 30
    uint8_t unk34[0xc];
    int stick;          // 40 0 = left
    uint32_t direction; // 44
};

// src: RTTI (.?AVExamineConfirmMenu@@, its BSInputEventUser part); fields from this function
struct ExamineConfirmMenuInputView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    ExamineMenuValue menuObject;  // D0 the menu's movie object
};

// src: modding community (BSInputEventUser::OnThumbstickEvent, slot 4) and RTTI (ExamineConfirmMenu). Passes a
// left-thumbstick direction to the menu's movie as onLeftThumbstickInput.
void OnThumbstickEvent(ExamineConfirmMenuInputView* menu, ExamineThumbstickEvent* event)
{
    if (event->eventId == 0xb && event->stick == 0 && event->direction != 0) {
        ExamineMenuValue direction(event->direction);
        menu->menuObject.Invoke("onLeftThumbstickInput", 0, &direction, 1);
    }
}
}   // namespace f4m_140b15210

// @f4 0x140b15390
namespace f4m_140b15390 {
struct Value_140b15390
{
    void* interfacePtr;        
    uint32_t flags;            
    uint8_t unk0c[4];          
    union
    {
        const char* text;      
        uint8_t byteText;      
    };
};

struct ArrayElement_140b15390
{
    void* pointer;             
    uint32_t value;            
    uint8_t unk0c[4];          
};

struct ElementArray_140b15390
{
    ArrayElement_140b15390* data;   
    uint32_t capacity;              
    uint8_t unk0c[4];               
    uint32_t count;                 
    __forceinline ArrayElement_140b15390* begin() { if (!count) return 0; return data; }
    __forceinline ArrayElement_140b15390* end() { if (!count) return 0; return data + count; }
};

class ExamineConfirmMenu
{
public:
    struct InitData;
private:
    void Initialize(InitData* apData);
};

struct ExamineConfirmMenu::InitData
{
    uint8_t unk00[8];                    
    uint8_t confirmQuestion[8];          
    uint8_t acceptButtonText[8];         
    uint32_t kind;                       
    uint8_t showCancel;                  
    uint8_t unk1d[3];                    
    ElementArray_140b15390* arrayPtr;    
    ElementArray_140b15390 inlineArray;  
};
typedef ExamineConfirmMenu::InitData InitData_140b15390;

struct Menu_140b15390
{
    uint8_t unk00[0xe0];            
    void* interfacePtr;             
    uint32_t flags;                 
    uint8_t unkec[4];               
    void* gfxObject;                
};

struct Context_140b15390
{
    InitData_140b15390* initData;   
};

struct Holder_140b15390
{
    Context_140b15390* context;     
    void* owner;                    
    Holder_140b15390() {}
    Holder_140b15390(Context_140b15390* c, void* o) : context(c), owner(o) {}
};

static inline bool IsConfirmFlag_140b15390(uint32_t flags)
{
    return (flags & 0x8f) == 0xa;
}

static inline bool NeedsRelease_140b15390(uint32_t flags)
{
    return ((uint8_t)(flags >> 6) & 1) != 0;
}


const char* FUN_141b41fe0(void* string);
const char* FUN_141b42900(void* string);
bool FUN_1420d05e0(void* iface, void* object, const char* name, const Value_140b15390& value, bool flag);
void FUN_1420b9c80(void* iface, Value_140b15390* value, const char* text);
bool FUN_1420b1d20(void* iface, void* object, void* result, const char* name, const Value_140b15390* args, uint64_t count, bool flag);
int FUN_140b15a70(void* holder, void* pointer, uint32_t value);
int FUN_140b15730(void* holder, const ArrayElement_140b15390* element);
void FUN_140b168d0(const Holder_140b15390& holder, ElementArray_140b15390* array);

// src: PC_PDB_2019 0x140b15390
void ExamineConfirmMenu::Initialize(InitData* initData)
{
    Menu_140b15390* menu = reinterpret_cast<Menu_140b15390*>(this);
    {
    Value_140b15390 value;
    const char* question = FUN_141b41fe0(&initData->confirmQuestion);
    void* object = menu->gfxObject;
    void* iface = menu->interfacePtr;
    value.text = question;
    bool flag = IsConfirmFlag_140b15390(menu->flags);
    value.flags = 6;
    value.interfacePtr = 0;
    FUN_1420d05e0(iface, object, "confirmQuestion", value, flag);
    if (NeedsRelease_140b15390(value.flags))
        FUN_1420b9c80(value.interfacePtr, &value, value.text);

    }
    {
    Value_140b15390 value;
    const char* acceptText = FUN_141b42900(&initData->acceptButtonText);
    void* object = menu->gfxObject;
    void* iface = menu->interfacePtr;
    value.text = acceptText;
    bool flag = IsConfirmFlag_140b15390(menu->flags);
    value.interfacePtr = 0;
    value.flags = 6;
    FUN_1420d05e0(iface, object, "acceptButtonText", value, flag);
    if (NeedsRelease_140b15390(value.flags))
        FUN_1420b9c80(value.interfacePtr, &value, value.text);
    }

    switch (initData->kind)
    {
    case 1:
    {
        Context_140b15390 context;
        context.initData = initData;
        FUN_140b168d0(Holder_140b15390(&context, menu), context.initData->arrayPtr);
        break;
    }
    case 2:
    {
        Context_140b15390 context;
        context.initData = initData;
        Holder_140b15390 holder;
        holder.owner = menu;
        holder.context = &context;
        for (ArrayElement_140b15390* element = initData->inlineArray.begin(), *end = initData->inlineArray.end(); element != end; ++element)
        {
            ArrayElement_140b15390 temp;
            temp.pointer = element->pointer;
            temp.value = element->value;
            if (FUN_140b15730(&holder, &temp) != 1)
                break;
        }
        break;
    }
    case 3:
    {
        Context_140b15390 context;
        context.initData = initData;
        Holder_140b15390 holder;
        holder.owner = menu;
        holder.context = &context;
        ElementArray_140b15390* pArray = initData->arrayPtr;
        if (pArray != 0)
        {
            for (ArrayElement_140b15390* element = pArray->begin(), *end = pArray->end(); element != end; ++element)
            {
                if (FUN_140b15a70(&holder, element->pointer, element->value) == 0)
                    break;
            }
        }
        break;
    }
    }

    void* buildIface = menu->interfacePtr;
    void* buildObject = menu->gfxObject;
    bool buildFlag = IsConfirmFlag_140b15390(menu->flags);
    FUN_1420b1d20(buildIface, buildObject, 0, "Build", 0, 0, buildFlag);

    if (initData->showCancel == 0)
    {
        Value_140b15390 value;
        value.interfacePtr = 0;
        value.flags = 2;
        value.byteText = 0;
        buildIface = menu->interfacePtr;
        buildObject = menu->gfxObject;
        buildFlag = IsConfirmFlag_140b15390(menu->flags);
        FUN_1420d05e0(buildIface, buildObject, "hasCancelButton", value, buildFlag);
        if (NeedsRelease_140b15390(value.flags))
            FUN_1420b9c80(value.interfacePtr, &value, value.text);
    }
}
}   // namespace f4m_140b15390

// @f4 0x140b15680
namespace f4m_140b15680 {
struct WorkItem {
    void* form;
    char pad[8];
};

struct WorkArray {
    char pad0[0x28];
    WorkItem* first;
    char pad1[8];
    unsigned int count;
};

struct FormHolder {
    WorkArray* work;
};

struct ExamineForm {
    FormHolder* holder;
    void* sourceFiles;
};

struct SearchContext {
    void** needed;
    void** sourceFiles;
    int* count;
};

extern "C" int FUN_140b15df0(SearchContext* ctx, WorkItem* item);

extern "C" __int64 FUN_140b15680(ExamineForm* apForm, void* aNeeded, int a3)
{
    WorkItem* end = nullptr;
    SearchContext ctx;
    void*& apForma = aNeeded;
    WorkItem* cur = end;
    ctx.needed = &apForma;
    ctx.sourceFiles = &apForm->sourceFiles;
    int count = a3;
    ctx.count = &count;

    WorkArray*& work = apForm->holder->work;
    unsigned int n = work->count;
    if (n) {
        cur = work->first;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        WorkItem*& t1 = cur;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        end = n + t1;
        std::atomic_signal_fence(std::memory_order_seq_cst);
    }
    while (1) {
        WorkItem* t0 = end;
        WorkItem*& t6 = t0;
        WorkItem* t8 = t6;
        WorkItem*& t9 = cur;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        WorkItem*& t7 = t9;
        WorkItem* t10 = t8;
        if (cur == t10)
            break;
        WorkItem*& t3 = cur;
        WorkItem*& t4 = t7;
        WorkItem*& t2 = t4;
        if (FUN_140b15df0(&ctx, t2) != 1)
            break;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        cur = t3 + 1;
    }
    return 1;
}
}   // namespace f4m_140b15680

// @f4 0x140b15df0
namespace f4m_140b15df0 {
struct MovieValue;
struct ObjectInterface;
void FUN_1420b9c80(ObjectInterface*, MovieValue*, void*);
void FUN_1420b9c30(ObjectInterface*, MovieValue*, void*);
bool FUN_1420b1d20(ObjectInterface*, void*, MovieValue*, const char*, const MovieValue*, size_t, bool);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, UInt = 4, String = 6, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union { void* object; const char* string; uint32_t integer; } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(const char* value) : objectInterface(0), type(String) { data.string = value; }
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    bool Managed() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    void Release() {
        if (Managed()) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void Copy(const MovieValue& source) {
        Release();
        type = source.type;
        data.object = source.data.object;
        movieState = source.movieState;
        if (Managed()) {
            objectInterface = source.objectInterface;
            FUN_1420b9c30(objectInterface, this, data.object);
        }
    }
    void SetArg(MovieValue& source) {
        Copy(source);
        source.Release();
    }
    void Invoke(const MovieValue* args) {
        FUN_1420b1d20(objectInterface, data.object, 0, "AddComponentSource", args, 4, (type & Mask) == DisplayObject);
    }
};

struct FullName;
struct NameMethods { void* componentMethods[8]; const char* (*getName)(FullName*); };
struct FullName { NameMethods* methods; };
struct ComponentArray;
struct BaseForm {
    unsigned char formHeader[0x1a];
    uint8_t formType;
};
struct MiscItem : BaseForm {
    unsigned char modelData[0x68 - sizeof(BaseForm)];
    FullName fullName;
    unsigned char itemData[0x158 - 0x70];
    ComponentArray* components;
};
struct InventoryItem { BaseForm* object; uint32_t count; };
struct CraftingMenu { unsigned char menuState[0xe0]; MovieValue componentList; };
struct ComponentVisitor { BaseForm** component; CraftingMenu** menu; int32_t* remaining; };
const char* FUN_1401599b0(BaseForm*);
int32_t FUN_140154f60(ComponentArray*, BaseForm*);
int32_t FUN_140b15df0(ComponentVisitor* visitor, InventoryItem* entry) {
    BaseForm* requested = *visitor->component;
    BaseForm* object = entry->object;
    if (object == requested) {
        MovieValue args[4];
        { MovieValue name(FUN_1401599b0(requested)); args[0].SetArg(name); }
        { MovieValue count(entry->count); args[1].SetArg(count); }
        { MovieValue sourceName(""); args[2].SetArg(sourceName); }
        { MovieValue quantity(0u); args[3].SetArg(quantity); }
        (*visitor->menu)->componentList.Invoke(args);
        MovieValue* end = args + 4;
        for (int i = 3; i >= 0; --i) (--end)->Release();
    } else if (object->formType == 0x23) {
        MiscItem* source = static_cast<MiscItem*>(object);
        int32_t count = FUN_140154f60(source->components, requested) * entry->count;
        if (count) {
            if (count > *visitor->remaining) count = *visitor->remaining;
            MovieValue args[4];
            { MovieValue name(source->fullName.methods->getName(&source->fullName)); args[0].SetArg(name); }
            { MovieValue stackCount(entry->count); args[1].SetArg(stackCount); }
            { MovieValue componentName(FUN_1401599b0(*visitor->component)); args[2].SetArg(componentName); }
            { MovieValue quantity(static_cast<uint32_t>(count)); args[3].SetArg(quantity); }
            (*visitor->menu)->componentList.Invoke(args);
            *visitor->remaining -= count;
            MovieValue* end = args + 4;
            for (int i = 3; i >= 0; --i) (--end)->Release();
        }
    }
    return *visitor->remaining != 0;
}
}   // namespace f4m_140b15df0
