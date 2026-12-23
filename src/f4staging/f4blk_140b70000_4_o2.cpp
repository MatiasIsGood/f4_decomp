// src/f4staging/f4blk_140b70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <functional>
#include <windows.h>
#include <stdint.h>

// @f4 0x140b74050
namespace f4m_140b74050 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

const char* FUN_141b41fe0(const BSFixedString* string);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b74050Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b10d50(BSTArrayBase* base, Unknown140b74050Functor& functor, uint32_t count, uint32_t itemSize);

static const uint32_t kUnknown140b74050NameReserve = 32;

template <class T>
inline void Unknown140b74050Destroy(T* items, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i) {
        items[i].~T();
    }
}

// A position in a BSTArray.
template <class T>
class Unknown140b74050Iterator {
public:
    explicit Unknown140b74050Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140b74050Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b74050Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray<BSFixedString>.
struct Unknown140b74050Names {
    Unknown140b74050Names()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSFixedString* Data() const { return static_cast<BSFixedString*>(allocator.data); }

    void Reserve(uint32_t count)
    {
        Unknown140b74050Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
    }

    Unknown140b74050Iterator<BSFixedString> begin() const
    {
        BSFixedString* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown140b74050Iterator<BSFixedString>(first);
    }

    Unknown140b74050Iterator<BSFixedString> end() const
    {
        BSFixedString* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140b74050Iterator<BSFixedString>(last);
    }

    void Release()
    {
        BSFixedString* items = Data();
        if (items) {
            Unknown140b74050Destroy(items, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class Unknown140b74050Form;

// A BSTArray of forms.
struct Unknown140b74050Forms {
    Unknown140b74050Forms()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    Unknown140b74050Form** Data() const { return static_cast<Unknown140b74050Form**>(allocator.data); }

    void Push(Unknown140b74050Form* form)
    {
        Unknown140b74050Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140b74050Form*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown140b74050Form*(form);
        }
    }

    void Release()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A form found by name.
class Unknown140b74050Form {
public:
    bool FUN_140130310();
    bool FUN_140132040();
    void FUN_140132020(bool value);
};

// The table that finds forms by editor name.
class Unknown140b74050Table {
public:
    Unknown140b74050Form* FUN_140115390(const char* name);
};

extern Unknown140b74050Table* DAT_1458cf080;

void FUN_140046610(Unknown140b74050Names* names, uint32_t flags);
void FUN_140046330(Unknown140b74050Forms* forms);
bool FUN_140046d60();
void FUN_140046d80(uint32_t value);

namespace ModManager {

// Looks up the forms named in the list and hands them on.  src: PC_PDB_2019 0x140b74050
void FixModDependencies()
{
    Unknown140b74050Names names;
    names.Reserve(kUnknown140b74050NameReserve);
    Unknown140b74050Forms forms;
    FUN_140046610(&names, 0);
    for (auto& name : names) {
        Unknown140b74050Table* table = DAT_1458cf080;
        Unknown140b74050Form* form = table->FUN_140115390(FUN_141b41fe0(&name));
        if (form) {
            if (!form->FUN_140130310() && form->FUN_140132040()) {
                form->FUN_140132020(false);
            }
            forms.Push(form);
        }
    }
    FUN_140046330(&forms);
    if (FUN_140046d60()) {
        FUN_140046d80(0);
    }
    forms.Release();
    names.Release();
}

} // namespace ModManager
}   // namespace f4m_140b74050

// @f4 0x140b74250
namespace f4m_140b74250 {
// src: PC_PDB_2019 0x140b74250 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1458cf080;
extern uint8_t DAT_142c4a948[];
bool FUN_140130310(uint8_t*);
bool FUN_140132040(uint8_t*);
uint32_t FUN_141b10d80(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* FUN_140115390(uint8_t*, uint8_t*);
uint8_t* FUN_141b41fe0(uint8_t*);
void FUN_140132020(uint8_t*, bool);

uint32_t FUN_140b74250(uint64_t a0, uint64_t a1)
{
    uint64_t l18[2];
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    bool r3;
    bool r4;
    uint64_t t5;
    uint32_t t6;
    uint32_t r7;
    t0 = DAT_1458cf080;
    r1 = FUN_141b41fe0((uint8_t*)a1);
    r2 = FUN_140115390((uint8_t*)t0, r1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        r3 = FUN_140130310(r2);
        if (((uint8_t)r3 == (uint8_t)0x0)) {
            r4 = FUN_140132040(r2);
            if (((uint8_t)r4 != (uint8_t)0x0)) {
                FUN_140132020(r2, false);
            }
        }
        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
        t6 = *(uint32_t*)((uint8_t*)(uint8_t*)t5 + 0x8);
        *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c4a948;
        *(uint64_t*)((uint8_t*)l18 + 0x8) = t5;
        r7 = FUN_141b10d80((uint8_t*)(t5 + (uint64_t)0x10), ((uint8_t*)l18), t6, 8);
        if ((r7 != 0xffffffffu)) {
            if (((*(uint64_t*)((uint8_t*)(uint8_t*)t5) + ((uint64_t)r7 * (uint64_t)8)) != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t5) + ((uint64_t)r7 * (uint64_t)8))) = (uint64_t)r2;
                return 1;
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_140b74250

// @f4 0x140b74890
namespace f4m_140b74890 {
extern unsigned int DAT_145a67a2c;
extern char DAT_145a67b30[];
unsigned __int64 FUN_140044040(void*, unsigned __int64, unsigned int);

void FUN_140b74890(void*, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_140044040(DAT_145a67b30, auiArg1, 0);
	unsigned __int64 v0 = r0;
	DAT_145a67a2c = DAT_145a67a2c | 8;
}
}   // namespace f4m_140b74890

// @f4 0x140b748c0
#pragma push_macro("SF_INLINE")
namespace f4m_140b748c0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* DAT_1458d0ae8;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kInstallMod = 0xb,
    };

    // Closes the menu when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned (0x10 bytes)
    class CloseModManager_ConfirmCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        CloseModManager_ConfirmCallback() : answer(0) {}
        int answer;
    };

    // The menu's movie root.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67a40;

    // src: PC_PDB_2019 (bound names)
    bool WaitingOnAsyncTask(ASYNC_REQUEST_TYPE type);
    void ConfirmCloseManager();
}

// Asks the user to confirm closing the menu while an install is still running; otherwise closes it.
// src: PC_PDB_2019 0x140b748c0
void ModManager::ConfirmCloseManager()
{
    if (WaitingOnAsyncTask(kInstallMod)) {
        DAT_1458d0ae8->CreateYesNoMessage("", "$CloseModManager_Confirm", new CloseModManager_ConfirmCallback(),
                                          kWarning_ModManager, true, false);
    } else {
        DAT_145a67a40.Invoke("onConfirmCloseManager", 0, 0, 0);
    }
}
}   // namespace f4m_140b748c0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b749c0
namespace f4m_140b749c0 {
// src: PC_PDB_2019 0x140b749c0

struct FileEntry_140b749c0 {
    const char* name;              
    uint64_t unk08;                
};

struct FileList_140b749c0 {
    FileEntry_140b749c0* entries;  
    uint64_t unk08;                
    uint32_t count;                
    bool empty() const { return count == 0; }
    FileEntry_140b749c0* begin() const { return empty() ? 0 : entries; }
    FileEntry_140b749c0* end() const { return empty() ? 0 : entries + count; }
};

struct LoadContext_140b749c0 {
    char* nameBuffer;              
    FileList_140b749c0* files;     
    void* extra;                   
};

struct Parser_140b749c0 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    uint64_t unk38;   
};

extern char DAT_142c4bb83[];

void FUN_141b62a60(Parser_140b749c0* parser, const char* path, uint32_t first, uint32_t second);
bool FUN_141b62b10(Parser_140b749c0* parser);
void FUN_141b62ae0(Parser_140b749c0* parser);
void FUN_140b64670(Parser_140b749c0* parser, void* extra);

uint32_t FUN_140b749c0(LoadContext_140b749c0* context, const char* path)
{
    const char* baseName = strrchr(path, '/') + 1;
    const char* dash = strchr(path, '-');
    const char* dot = strrchr(path, '.');

    memset(context->nameBuffer, 0, 0x104);

    if (dash != 0 && dot != 0 && _stricmp(dot, ".manifest") == 0) {
        size_t length = (size_t)(dash - baseName);
        strncpy_s(context->nameBuffer, length + 1, baseName, length);

        FileList_140b749c0* files = context->files;
        FileEntry_140b749c0* entry = files->begin();
        FileEntry_140b749c0* end = files->end();
        for (; entry != end; ++entry) {
            const char* name = entry->name;
            if (_stricmp(name != 0 ? name : "", context->nameBuffer) == 0) {
                Parser_140b749c0 parser;
                FUN_141b62a60(&parser, path, 0, 0);
                if (FUN_141b62b10(&parser)) {
                    FUN_140b64670(&parser, context->extra);
                    FUN_141b62ae0(&parser);
                    break;
                }
                FUN_141b62ae0(&parser);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b749c0

// @f4 0x140b74b30
namespace f4m_140b74b30 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140b74b30(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140b74b30

// @f4 0x140b74bb0
namespace f4m_140b74bb0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b74bb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b74bb0

// @f4 0x140b74c40
namespace f4m_140b74c40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b74c40(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b74c40

// @f4 0x140b74c60
namespace f4m_140b74c60 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b74c60(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b74c60

// @f4 0x140b74cb0
namespace f4m_140b74cb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b74cb0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b74cb0

// @f4 0x140b74d00
namespace f4m_140b74d00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b74d00(ManagedObject* const& object)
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
}   // namespace f4m_140b74d00

// @f4 0x140b74ec0
namespace f4m_140b74ec0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);
extern void FUN_140044040(void*, void*, uint32_t);

struct Functor_140b74ec0 {
    void* vftable;
    void* allocator;
};

struct Elem_140b74ec0 {
    uint64_t m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
};

struct Obj_140b74ec0 {
    uint64_t m_o0;
    Elem_140b74ec0* m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[1];
};

uint32_t FUN_140b74ec0(Obj_140b74ec0* self, void* src) {
    Functor_140b74ec0 functor;
    functor.vftable = &DAT_142c49db8;
    functor.allocator = self;
    uint32_t idx = FUN_141b10d80(self->m_o18, &functor, self->m_o10, 0x10);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        Elem_140b74ec0* elem = self->m_o8 + idx;
        if (elem) {
            elem->m_o0 = 0;
            elem->m_o8 = 0;
            FUN_140044040(elem, src, 0);
        }
    }
    return idx;
}
}   // namespace f4m_140b74ec0

// @f4 0x140b74f50
namespace f4m_140b74f50 {
void FUN_140b5ca50(void*, void*);
uint32_t FUN_140b758b0();

void FUN_140b74f50(void* object, void* object2)
{
    if (FUN_140b758b0() == -1) {
        FUN_140b5ca50(object, object2);
    }
}
}   // namespace f4m_140b74f50
