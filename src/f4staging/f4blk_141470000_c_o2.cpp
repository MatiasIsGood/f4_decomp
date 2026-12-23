// src/f4staging/f4blk_141470000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <typeinfo>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14147c070
namespace f4m_14147c070 {
// src: PC_PDB_2019 0x14147b410
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    bool operator!() const { return pointer == nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

namespace BSScript {
class Object;
struct IObjectHandlePolicy;
}

class TESObjectREFR;
template <class Signature> class BSTThreadScrapFunction;

namespace GameScript {
namespace Internal {
// src: PC_PDB_2019 0x14147b410
class DistanceEventData {
public:
    enum EventType : int;
    typedef void EventCallback(const BSTSmartPointer<BSScript::Object>&, TESObjectREFR*, TESObjectREFR*, float, EventType);

    bool Update(const BSScript::IObjectHandlePolicy& handlePolicy,
                const BSTThreadScrapFunction<EventCallback>& sendEvent) const throw(); // Q14: Preserve normal-path cleanup of the conditional callback.
};
}
}

// src: reasoned names for the distance event dispatch closure and its erased operations
struct SendDistanceEvent {
    void* eventDispatcher;
};

struct ErasedDistanceCallback;
struct DistanceCallbackOperations {
    ErasedDistanceCallback* (*copy)(const ErasedDistanceCallback*, void*);
    ErasedDistanceCallback* (*move)(ErasedDistanceCallback*, void*);
    void (*invoke)(ErasedDistanceCallback*, const BSTSmartPointer<BSScript::Object>&, TESObjectREFR*,
                   TESObjectREFR*, float, GameScript::Internal::DistanceEventData::EventType);
    const std::type_info& (*targetType)(const ErasedDistanceCallback*);
    void (*destroy)(ErasedDistanceCallback*, bool);
};

// src: PC_PDB_2019 0x142db5f88
extern const DistanceCallbackOperations DAT_142db5f88;

struct ErasedDistanceCallback {
    const DistanceCallbackOperations* operations;
    SendDistanceEvent callback;
};

// src: PC_PDB_2019 0x14147b410
template <>
class BSTThreadScrapFunction<GameScript::Internal::DistanceEventData::EventCallback> {
public:
    BSTThreadScrapFunction(SendDistanceEvent callback) throw()
        : storage(&DAT_142db5f88, callback), target(&storage.callback)
    {
    }

    ~BSTThreadScrapFunction()
    {
        if (target) {
            target->operations->destroy(target, target != &storage.callback);
        }
    }

private:
    union InlineStorage {
        InlineStorage(const DistanceCallbackOperations* operations, SendDistanceEvent sendEvent) throw()
        {
            callback.operations = operations;
            callback.callback = sendEvent;
        }

        ErasedDistanceCallback callback;
        std::aligned_storage<3 * sizeof(void*), __alignof(void*)>::type capacity;
    } storage;

    ErasedDistanceCallback* target;
};

// src: reasoned name for the distance event data visitor
struct UpdateDistanceEvent {
    const BSScript::IObjectHandlePolicy& handlePolicy;
    const SendDistanceEvent& sendEvent;

    int FUN_14147c070(const BSTSmartPointer<GameScript::Internal::DistanceEventData>& apData, bool& arbRemove) const;
};

// src: PC_PDB_2019 0x14147c070
int UpdateDistanceEvent::FUN_14147c070(const BSTSmartPointer<GameScript::Internal::DistanceEventData>& apData,
                                     bool& arbRemove) const
{
    const bool noData = !apData;
    arbRemove = noData;
    if (!noData) {
        // Q14: Keep the conditional callback conversion in the guarded update.
        arbRemove = noData ? true : apData->Update(handlePolicy, sendEvent);
    }
    return 1;
}
}   // namespace f4m_14147c070

// @f4 0x14147c120
namespace f4m_14147c120 {
// Thread-local memory context id.
extern __declspec(thread) int DAT_146a8c9c0;

// Script type id: the raw kind in the low dword of an 8-byte value.
union ScriptTypeInfo {
    ScriptTypeInfo() {}
    ScriptTypeInfo(uint32_t k) : raw(0) { kind = k; }

    uint64_t raw;
    uint32_t kind;
};

struct ScriptVariable;
// Returns the variable's raw type id.
uint32_t FUN_1404de1a0(const ScriptVariable* variable);

// A script variable: its type and its 8-byte value.
struct ScriptVariable {
    union Value {
        uint64_t raw;
        float f;
        void* p;
    };

    // Stores the float's bits when the variable holds a float.
    void SetFloat(float f)
    {
        if (FUN_1404de1a0(this) == 4)
            value.raw = *reinterpret_cast<const uint32_t*>(&f);
    }

    ScriptTypeInfo type;
    Value value;
};

// Releases whatever the variable holds.
void FUN_1426f0960(ScriptVariable* variable);

class IVirtualMachine;
class ScriptObjectRef;

// Packs an object reference into a script variable.
void FUN_14147c540(ScriptVariable* out, ScriptObjectRef* object, IVirtualMachine* vm);

// The scrap array of call arguments.
struct ScriptArgumentArray : BSScrapArrayAllocator, BSTArrayBase {
    bool FUN_140551440(uint32_t count);  // resize
    ScriptVariable* Items() const { return static_cast<ScriptVariable*>(data); }
};

struct EventSource {
    void* unk00;
    void* unk08;
    IVirtualMachine* vm;
};

inline void SwapRaw(uint64_t& a, uint64_t& b)
{
    uint64_t t = a;
    a = b;
    b = t;
}

inline void SwapVariable(ScriptVariable& a, ScriptVariable& b)
{
    ScriptTypeInfo t = a.type;
    a.type = b.type;
    b.type = t;
    SwapRaw(a.value.raw, b.value.raw);
}

// The memory context saved for the duration of the call.
struct SavedContext {
    int context;
};

// Fills the three event arguments: two objects and a float.
struct EventArgumentPacker {
    ScriptObjectRef** first;
    EventSource** source;
    ScriptObjectRef** second;
    const float* value;

    bool FUN_14147c120(ScriptArgumentArray& args);
};

bool EventArgumentPacker::FUN_14147c120(ScriptArgumentArray& args)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x12;
    args.FUN_140551440(3);
    {
        ScriptVariable packed;
        FUN_14147c540(&packed, *first, (*source)->vm);
        SwapVariable(packed, args.Items()[0]);
        FUN_1426f0960(&packed);
    }
    {
        ScriptVariable packed;
        FUN_14147c540(&packed, *second, (*source)->vm);
        SwapVariable(packed, args.Items()[1]);
        FUN_1426f0960(&packed);
    }
    {
        float number = *value;
        ScriptVariable packed;
        packed.type = ScriptTypeInfo(4);
        packed.value.raw = 0;
        packed.SetFloat(number);
        SwapVariable(packed, args.Items()[2]);
        FUN_1426f0960(&packed);
    }
    DAT_146a8c9c0 = saved.context;
    return true;
}
}   // namespace f4m_14147c120

// @f4 0x14147c3e0
namespace f4m_14147c3e0 {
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
void FUN_14147c3e0(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sDistance Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14147c3e0

// @f4 0x14147c450
namespace f4m_14147c450 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14147c450(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14147c450

// @f4 0x14147c4d0
namespace f4m_14147c4d0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14147c4d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14147c4d0

// @f4 0x14147c540
namespace f4m_14147c540 {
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

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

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
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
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
void FUN_14147c8b0(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_14147c540(const void* form, IVirtualMachine* vm)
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
            FUN_14147c8b0(&object, form, vm->GetObjectHandlePolicy(), vm);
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
}   // namespace f4m_14147c540

// @f4 0x14147c790
namespace f4m_14147c790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14147c790(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14147c790

// @f4 0x14147c7e0
namespace f4m_14147c7e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14147c7e0(ManagedObject* const& object)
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
}   // namespace f4m_14147c7e0

// @f4 0x14147c860
namespace f4m_14147c860 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14147c860(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14147c860

// @f4 0x14147c880
namespace f4m_14147c880 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_14147c880(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_14147c880

// @f4 0x14147c8b0
namespace f4m_14147c8b0 {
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
void FUN_14147c8b0(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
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
}   // namespace f4m_14147c8b0

// @f4 0x14147cf90
namespace f4m_14147cf90 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
static inline void freeStorage(void *object) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
struct ScriptObject {
  unsigned FUN_1426ed210();
  void FUN_1426ebfa0();
};
struct Registration {
  long references;
  ScriptObject *receiver;
  unsigned __int64 first, second;
};
struct EventList;
struct EventIterator {
  Registration **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  Registration **data() { return static_cast<Registration **>(allocator.data); }
  void FUN_14147ee70(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct HandleVisitor {
  unsigned __int64 handle;
  VisitAction operator()(Registration *const &event, bool &remove) const {
    remove = event && (event->first == handle || event->second == handle);
    return Continue;
  }
};
void FUN_14147cf90(EventList &list, const HandleVisitor &visit,
                   bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = 1u;
        if (remaining < moved)
          moved = remaining;
        Registration *event = list.data()[index];
        if (event) {
          if (!_InterlockedDecrement(&event->references)) {
            ScriptObject *object = event->receiver;
            if (object && !object->FUN_1426ed210()) {
              object->FUN_1426ebfa0();
              freeStorage(object);
            }
            freeStorage(event);
          }
        }
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.FUN_14147ee70(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14147cf90
