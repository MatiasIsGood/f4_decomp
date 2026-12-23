// src/f4staging/f4blk_141320000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <utility>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14132a090
namespace f4m_14132a090 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141329c30
{
    explicit ScopedMemoryContext_141329c30(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141329c30() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class TESObjectREFR;
class ScrapHeap;

namespace BSScript
{
    class TypeInfo
    {
    public:
        uint64_t uiRawType;
    };

    class Variable
    {
    public:
        ~Variable() throw() { Cleanup(); }
        Variable& operator=(Variable&& aRhs) throw()
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uValue.p, uValue.p);
            return *this;
        }
        TypeInfo VarType;       // 0x00
        union
        {
            int64_t i;
            void* p;
        } uValue;               // 0x08

    private:
        void Cleanup() throw();
    };
}

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pAllocator;      // 0x00
    void* pData;                // 0x08
    uint32_t uiCapacity;        // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t auiSize) throw();
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->pData)[aIndex]; }
};

BSScript::Variable FUN_14132a720(TESObjectREFR* apRef, void* apVM) throw();
BSScript::Variable FUN_14132a950(TESObjectREFR* apRef, void* apVM) throw();

struct Holder_141329c30 { char pad[0x38]; void* pVM; };

// Lambda in BGSGameScriptInventoryEventHandler.cpp; captures by reference.
struct Lambda_141329c30
{
    TESObjectREFR*& rpFirst;
    Holder_141329c30& rHolder;
    TESObjectREFR*& rpSecond;

    bool FUN_141329c30(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141329c30 (<lambda>::operator())
bool Lambda_141329c30::FUN_141329c30(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext_141329c30 scope(0x12);
    arArgs.SetSize(2);
    {
        BSScript::Variable var = FUN_14132a950(rpFirst, rHolder.pVM);
        arArgs[0] = std::move(var);
    }
    {
        BSScript::Variable var = FUN_14132a720(rpSecond, rHolder.pVM);
        arArgs[1] = std::move(var);
    }
    return true;
}
}   // namespace f4m_14132a090

// @f4 0x14132a1c0
namespace f4m_14132a1c0 {
namespace BSScript {
class TypeInfo {
public:
    enum RawType { kNone = 0, kString = 2, kFloat = 4 };
    TypeInfo(RawType t) { data.bits = 0; data.raw = t; }
    RawType GetRawType() const;
    union {
        RawType raw;
        uint64_t bits;
    } data;
};

class Variable {
public:
    Variable(const TypeInfo& t) : type(t), data(0) {}
    void ReplaceWith(Variable& other) {
        std::swap(other.type, type);
        std::swap(other.data, data);
        other.Cleanup();
    }
    void FromString(const BSFixedString& value);
    void FromFloat(float f) {
        if (type.GetRawType() == TypeInfo::kFloat)
            data = *(uint32_t*)&f;
    }
private:
    void Cleanup();
    TypeInfo type;
    uint64_t data;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    T& operator[](unsigned int index) {
        return static_cast<T*>(this->QBuffer())[index];
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct HolotapeChatterEvent {
    void* source;
    BSFixedString chatter;
    float time;
};

class ThreadMemoryContext {
public:
    explicit ThreadMemoryContext(uint32_t context) : previousContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    void Restore() const {
        DAT_146a8c9c0 = previousContext;
    }
private:
    uint32_t previousContext;
};

struct HolotapeChatterCallback {
    bool FUN_14132a1c0(BSScrapArray<BSScript::Variable>& arArgs) const;
    const HolotapeChatterEvent* event;
};

// src: PC_PDB_2019 0x14132a1c0 (lambda operator() in BGSGameScriptInventoryEventHandler.cpp)
bool HolotapeChatterCallback::FUN_14132a1c0(BSScrapArray<BSScript::Variable>& arArgs) const {
    ThreadMemoryContext ctx(18);
    arArgs.SetSize(2);
    {
        BSScript::Variable argument(BSScript::TypeInfo::kString);
        argument.FromString(event->chatter);
        arArgs[0].ReplaceWith(argument);
    }
    {
        const float time = event->time;
        BSScript::Variable argument(BSScript::TypeInfo::kFloat);
        argument.FromFloat(time);
        arArgs[1].ReplaceWith(argument);
    }
    ctx.Restore();
    return true;
}
}   // namespace f4m_14132a1c0

// @f4 0x14132a320
namespace f4m_14132a320 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void FUN_140550b00(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void FUN_14132a320(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sInventory Filters:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14132a320

// @f4 0x14132a380
namespace f4m_14132a380 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_14132a380(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = value1;
    FUN_141b41d70((arg1 + 8), arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg4;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg5;
    return arg1;
}
}   // namespace f4m_14132a380

// @f4 0x14132a3d0
namespace f4m_14132a3d0 {
struct Target_14132a3d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
};

struct Output_14132a3d0 {
    Target_14132a3d0* target;          
};

struct Info_14132a3d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint64_t unk30;                    
    uint64_t unk38;                    
    void* unk40;                       
};

struct Context_14132a3d0 {
    void* unk00;                       
    uint64_t unk08;                    
    void* unk10;                       
    Info_14132a3d0* unk18;             
};

struct Message_14132a3d0 {
    void* function;                    
};

struct FixedString_14132a3d0 {
    void* data;                        
    uint32_t length;                   
};

struct Slots_14132a3d0 {
    void* first;                       
    void* second;                      
};

struct CachedError_14132a3d0 {
    void* vtable;                      
    Slots_14132a3d0* args;             
};

struct MessageData_14132a3d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint64_t unk30;                    
    uint64_t unk38;                    
    FixedString_14132a3d0 name;        
};

extern "C" {
extern uint8_t DAT_142d901d0;
extern uint8_t DAT_142c4bb83;
extern uint8_t DAT_142d8e0e0;

void* FUN_1426ec110(void* function);
int FUN_141b42170(uint64_t* guard);
bool FUN_142710cc0(uint64_t* guard, void* function);
void FUN_14270a120(CachedError_14132a3d0* error);
void FUN_141b41ca0(FixedString_14132a3d0* string);
void FUN_14270a8f0(void* object, CachedError_14132a3d0* error, int flags);
void FUN_141b41e60(FixedString_14132a3d0* string);
void FUN_14270a140(CachedError_14132a3d0* error);
void FUN_140a18c60(MessageData_14132a3d0* data, void* format, void* name);
void FUN_14132c060(void* target, Slots_14132a3d0** indirect);
}

int FUN_14132a3d0(Context_14132a3d0* context, Message_14132a3d0* message, Output_14132a3d0* output)
{
    int result = 1;
    if (message->function == 0)
        goto done;
    if (FUN_1426ec110(message->function) != context->unk00)
        goto done;

    if (FUN_141b42170(&context->unk08))
    {
        if (!FUN_142710cc0(&context->unk08, message->function))
            goto done;
    }

    Slots_14132a3d0 slots;
    slots.first = context->unk18;
    slots.second = message;
    void* object = context->unk10;

    CachedError_14132a3d0 error;
    FUN_14270a120(&error);
    error.vtable = &DAT_142d901d0;
    error.args = &slots;

    FixedString_14132a3d0 formatted;
    FUN_141b41ca0(&formatted);
    FUN_14270a8f0(object, &error, 0);
    FUN_141b41e60(&formatted);
    FUN_14270a140(&error);

    void* fallback = &DAT_142c4bb83;
    MessageData_14132a3d0 data;
    data.name.data = 0;
    data.name.length = 0;

    void* name = fallback;
    if (context->unk18->unk40 != 0)
        name = context->unk18->unk40;
    FUN_140a18c60(&data, &DAT_142d8e0e0, name);

    if (data.name.data != 0)
        fallback = data.name.data;

    slots.first = context->unk10;
    void* finalName = fallback;
    slots.second = &finalName;
    Slots_14132a3d0* indirect = &slots;
    FUN_14132c060(&output->target->unk10, &indirect);

done:
    return result;
}
}   // namespace f4m_14132a3d0

// @f4 0x14132a570
namespace f4m_14132a570 {
// The game's interned string type; its assignment operator is out of line.
class BSFixedString
{
public:
    BSFixedString& operator=(const char* rhs);
};

extern const char DAT_142c4bb83; // empty fallback string

extern void FUN_1426ec040(void* source, char* buffer, uint32_t length, int flags);
extern void FUN_140550b00(void* self, const char* format, ...);

struct NameHolder
{
    uint8_t pad00[0x40];
    const char* name; // +0x40
};

struct DataHolder
{
    void* value; // +0x00
};

class InventoryRef
{
public:
    NameHolder* nameHolder; // +0x00
    DataHolder* dataHolder; // +0x08
};

// Fixed-capacity text builder the engine's formatting helper writes through.
struct TextBuffer
{
    char buffer[0x400];   // +0x000
    const char* data;     // +0x400
    uint32_t length;      // +0x408

    TextBuffer() : data(0), length(0) {}

    const char* c_str() const { return data ? data : &DAT_142c4bb83; }
};

BSFixedString& FUN_14132a570(InventoryRef* self, BSFixedString& out)
{
    char name[0x400];

    FUN_1426ec040(self->dataHolder->value, name, 0x400, 0);

    TextBuffer text;
    FUN_140550b00(&text, "%s%s contains inventory filters:",
                  self->nameHolder->name ? self->nameHolder->name : &DAT_142c4bb83,
                  name);

    return out = text.c_str();
}
}   // namespace f4m_14132a570

// @f4 0x14132a630
namespace f4m_14132a630 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14132a630(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14132a630

// @f4 0x14132a6b0
namespace f4m_14132a6b0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14132a6b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14132a6b0

// @f4 0x14132a720
namespace f4m_14132a720 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, false);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_14132acc0(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_14132a720(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_14132acc0(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_14132a720

// @f4 0x14132aba0
namespace f4m_14132aba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14132aba0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14132aba0

// @f4 0x14132abf0
namespace f4m_14132abf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14132abf0(ManagedObject* const& object)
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
}   // namespace f4m_14132abf0

// @f4 0x14132ac70
namespace f4m_14132ac70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14132ac70(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14132ac70

// @f4 0x14132ac90
namespace f4m_14132ac90 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_14132ac90(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_14132ac90

// @f4 0x14132acc0
namespace f4m_14132acc0 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void FUN_1426e3bc0(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void FUN_14132acc0(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            FUN_1426e3bc0(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_14132acc0

// @f4 0x14132ad90
namespace f4m_14132ad90 {
struct BSFixedString {
    const char* data;
};

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct OwnerData_14132ad90 {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData_14132ad90* data;  // 00
};

struct Container {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct RegistryEx_14132ad90 : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void FUN_1426e3bc0(void* manager, Owner* owner, void* item);

void FUN_14132ad90(Owner* owner, void* key, Container* container, RegistryEx_14132ad90* registry)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (registry->Lookup(&object->name, &index)) {
        void* item = container->Find(0, key);
        if (container->IsValidIndex(index, item) || item == container->GetEnd()) {
            FUN_1426e3bc0(registry->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace f4m_14132ad90
