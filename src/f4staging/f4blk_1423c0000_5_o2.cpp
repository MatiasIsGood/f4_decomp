// src/f4staging/f4blk_1423c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423c5070
namespace f4m_1423c5070 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142f0a070;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_1423c5070(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142f0a070, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423c5070

// @f4 0x1423c5100
namespace f4m_1423c5100 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142f0a700;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_1423c5100(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142f0a700, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423c5100

// @f4 0x1423c5190
namespace f4m_1423c5190 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142f0a010;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_1423c5190(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142f0a010, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423c5190

// @f4 0x1423c5220
namespace f4m_1423c5220 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142f08d58;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_1423c5220(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142f08d58, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423c5220

// @f4 0x1423c52b0
namespace f4m_1423c52b0 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142f09120;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_1423c52b0(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142f09120, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423c52b0

// @f4 0x1423c5340
namespace f4m_1423c5340 {
extern const unsigned char DAT_142f08db8[];

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct AS3Value
{
    int Flags;         // 0x0
    int pad_04;        // 0x4
    void* pWeakProxy;  // 0x8
    union
    {
        struct
        {
            void* VStr;  // 0x10
            void* VObj;  // 0x18
        } VS;
        double VNumber;  // 0x10
    } value;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::DefArgs1<Vector3D*>
struct DefArgs1_Vector3DPtr
{
    void* _0;  // 0x0
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::UnboxArgV1<Value const, Vector3D*>
struct UnboxArgV1_Vector3DPtr
{
    void* Vm;     // 0x0
    AS3Value* r;  // 0x8
    void* a0;     // 0x10
};

extern "C" void* FUN_1420852c0(void* vm, const unsigned char* typeInfo, AS3Value* result, const AS3Value* from);
extern "C" void FUN_1420c6890(AS3Value* value);
extern "C" void FUN_1420c6b30(AS3Value* value);

// Scaleform::GFx::AS3::UnboxArgV1<Value const, Vector3D*>::UnboxArgV1  // src: PDB 1.10.155
UnboxArgV1_Vector3DPtr* FUN_1423c5340(UnboxArgV1_Vector3DPtr* this_ptr,
                                       void* vm,
                                       AS3Value* result,
                                       unsigned int argc,
                                       const AS3Value* argv,
                                       const DefArgs1_Vector3DPtr* da)
{
    this_ptr->Vm = vm;
    this_ptr->r = result;
    this_ptr->a0 = da->_0;
    if (argc != 0)
    {
        AS3Value to;
        to.Flags = 0;
        to.pWeakProxy = nullptr;
        FUN_1420852c0(vm, DAT_142f08db8, &to, argv);
        int flags = to.Flags;
        this_ptr->a0 = to.value.VS.VStr;
        if ((flags & 0x1f) > 9)
        {
            if (((unsigned char)((unsigned int)flags >> 9)) & 1)
                FUN_1420c6b30(&to);
            else
                FUN_1420c6890(&to);
        }
    }
    return this_ptr;
}
}   // namespace f4m_1423c5340

// @f4 0x1423c53d0
namespace f4m_1423c53d0 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142ee5380;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_1423c53d0(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142ee5380, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423c53d0

// @f4 0x1423c5510
namespace f4m_1423c5510 {
class TypeInfo;
class Instance;

extern const TypeInfo DAT_142f08db8;

// Not-a-number default for numeric arguments.
double FUN_1421ae900();

// Script value: kind in the low five flag bits, weak-reference bit 9, payload at +0x10.
struct Value {
    union {
        uint32_t flags;
        struct {
            uint32_t kind : 5;
            uint32_t unk05 : 4;
            uint32_t weakRef : 1;
            uint32_t unk0A : 22;
        } bits;
    };
    uint32_t unk04;
    void* bonus;
    Instance* object;
    void* unk18;

    Value() : flags(0), bonus(0) {}
    int GetKind() const { return bits.kind; }
    bool IsWeakRef() const { return bits.weakRef != 0; }
    void FUN_1420c6b30();
    void FUN_1420c6890();
    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef())
                FUN_1420c6b30();
            else
                FUN_1420c6890();
        }
    }
};

struct VM {
    void FUN_1420852c0(const TypeInfo& type, Value& result, const Value& value);
};

// Unpacked arguments of a native method: a number defaulting to NaN and an object argument.
struct UnboxArgs {
    VM& vm;
    Value& result;
    double a0;
    Instance* a1;

    UnboxArgs(VM& machine, Value& returnValue, uint32_t argc, const Value* argv, Instance* const& defaultObject);
};

UnboxArgs::UnboxArgs(VM& machine, Value& returnValue, uint32_t argc, const Value* argv, Instance* const& defaultObject)
    : vm(machine), result(returnValue), a0(FUN_1421ae900()), a1(defaultObject) {
    if (argc) {
        Value converted;
        machine.FUN_1420852c0(DAT_142f08db8, converted, *argv);
        a1 = converted.object;
        converted.Release();
    }
}
}   // namespace f4m_1423c5510

// @f4 0x1423c55c0
namespace f4m_1423c55c0 {
// Result of a lookup: a flags word (low 5 bits: kind; bit 9: owned flag), then two pointers.
struct LookupResult {
    int flags;
    void* reserved;
    void* found;
};

// Record that keeps the owner and reference, a cleared slot and the resolved value.
struct LookupRecord {
    void* owner;
    void* reference;
    void* cleared;
    void* value;
};

extern char DAT_142ed8680[];

void FUN_1420852c0(void* owner, void* key, LookupResult* result, void* extra);
void FUN_1420c6890(LookupResult* result);
void FUN_1420c6b30(LookupResult* result);

LookupRecord* FUN_1423c55c0(LookupRecord* self, void* owner, void* reference, int resolve, void* extra,
                            void** outValue)
{
    self->owner = owner;
    self->reference = reference;
    self->cleared = NULL;
    self->value = *outValue;
    if (resolve != 0) {
        LookupResult result;
        result.flags = 0;
        result.reserved = NULL;
        FUN_1420852c0(owner, DAT_142ed8680, &result, extra);
        self->value = result.found;
        if ((result.flags & 0x1f) > 9) {
            if ((unsigned char)((unsigned)result.flags >> 9) & 1) {
                FUN_1420c6b30(&result);
                return self;
            }
            FUN_1420c6890(&result);
        }
    }
    return self;
}
}   // namespace f4m_1423c55c0

// @f4 0x1423c5650
namespace f4m_1423c5650 {
struct Value_1423c5650
{
    uint32_t flags;         // 0x00
    void* pad;              // 0x08
    uint64_t data;          // 0x10

    int8_t GetType() const { return (int8_t)(flags & 0x1f); }
    bool IsHeap() const { return (flags >> 9) & 1; }
};

struct Node_1423c5650
{
    void* a;            // 0x00
    void* b;            // 0x08
    uint64_t c;         // 0x10
    uint64_t d;         // 0x18
};

void FUN_1420852c0(void* a, const void* table, Value_1423c5650* value, void* e);
void FUN_1420c6b30(Value_1423c5650* v);
void FUN_1420c6890(Value_1423c5650* v);
extern const char DAT_142f0a700[];

Node_1423c5650* FUN_1423c5650(Node_1423c5650* self, void* a, void* b, int enable, void* e, const uint64_t* d)
{
    self->a = a;
    self->b = b;
    self->c = 0;
    self->d = *d;
    if (enable)
    {
        Value_1423c5650 value;
        value.flags = 0;
        value.pad = 0;
        FUN_1420852c0(a, DAT_142f0a700, &value, e);
        self->d = value.data;
        int32_t t = value.flags & 0x1f;
        bool heap = value.IsHeap();
        if (t > 9)
        {
            if (heap) FUN_1420c6b30(&value); else FUN_1420c6890(&value);
        }
    }
    return self;
}
}   // namespace f4m_1423c5650

// @f4 0x1423c56e0
namespace f4m_1423c56e0 {
void FUN_1420872e0(void* target, uint32_t* result, uint64_t* value);

struct Node_1423c56e0
{
    void* a;            // 0x00
    void* b;            // 0x08
    void* c;            // 0x10
    uint64_t d;         // 0x18
};

Node_1423c56e0* FUN_1423c56e0(Node_1423c56e0* self, void* a, void* b, uint32_t flag, void* target, uint64_t* d)
{
    self->b = b;
    self->a = a;
    self->c = 0;
    self->d = *d;
    if (flag)
    {
        uint32_t result;
        FUN_1420872e0(target, &result, &self->d);
    }
    return self;
}
}   // namespace f4m_1423c56e0

// @f4 0x1423c57c0
namespace f4m_1423c57c0 {
struct ASStringNode;

void FUN_1421aca00(ASStringNode* node);

// src: Scaleform GFx SDK (public) string node and AS3 value layout
struct ASStringNode
{
    const char* data;
    char* manager;
    ASStringNode* nextAlloc;
    uint32_t refCount;

    void AddRef() { ++refCount; }
    void Release()
    {
        if (--refCount == 0)
            FUN_1421aca00(this);
    }
};

struct ASString
{
    ASStringNode* node;

    ASString(const ASString& other) : node(other.node) { node->AddRef(); }

    void SetEmpty()
    {
        ASStringNode* empty = reinterpret_cast<ASStringNode*>(node->manager + 0x68);
        empty->AddRef();
        node->Release();
        node = empty;
    }
};

struct CheckResult
{
    bool result;
    CheckResult(bool r) : result(r) {}
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    void* unk08;
    void* object;

    CheckResult FUN_142087920(ASString& result) const;
};

struct StringConverter
{
    void* unk00;
    void* unk08;
    void* unk10;
    ASString str;

    StringConverter(void* a, void* b, int convert, const Value& value, const ASString& init);
};

// src: reasoned name; keeps a string that is optionally converted from a value
StringConverter::StringConverter(void* a, void* b, int convert, const Value& value, const ASString& init)
    : unk00(a), unk08(b), unk10(0), str(init)
{
    if (convert)
    {
        uint32_t kind = value.flags & 0x1f;
        if (((kind >= 12 && kind <= 15) || kind == 10) && value.object == 0)
            str.SetEmpty();
        else
            value.FUN_142087920(str);
    }
}
}   // namespace f4m_1423c57c0

// @f4 0x1423c5870
namespace f4m_1423c5870 {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char DAT_142f09060;
void FUN_1420852c0(void* owner, char* table, ScriptValue* value, void* argument);
void FUN_1420c6b30(ScriptValue* value);
void FUN_1420c6890(ScriptValue* value);

ScriptResult* FUN_1423c5870(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        FUN_1420852c0(owner, &DAT_142f09060, &value, argument);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                FUN_1420c6b30(&value);
            else
                FUN_1420c6890(&value);
        }
    }
    return result;
}
}   // namespace f4m_1423c5870

// @f4 0x1423c5900
namespace f4m_1423c5900 {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char DAT_142f08db8;
void FUN_1420852c0(void* owner, char* table, ScriptValue* value, void* argument);
void FUN_1420c6b30(ScriptValue* value);
void FUN_1420c6890(ScriptValue* value);

ScriptResult* FUN_1423c5900(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        FUN_1420852c0(owner, &DAT_142f08db8, &value, argument);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                FUN_1420c6b30(&value);
            else
                FUN_1420c6890(&value);
        }
    }
    return result;
}
}   // namespace f4m_1423c5900

// @f4 0x1423c5990
namespace f4m_1423c5990 {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char DAT_142ee5240;
void FUN_1420852c0(void* owner, char* table, ScriptValue* value, void* argument);
void FUN_1420c6b30(ScriptValue* value);
void FUN_1420c6890(ScriptValue* value);

ScriptResult* FUN_1423c5990(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        FUN_1420852c0(owner, &DAT_142ee5240, &value, argument);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                FUN_1420c6b30(&value);
            else
                FUN_1420c6890(&value);
        }
    }
    return result;
}
}   // namespace f4m_1423c5990

// @f4 0x1423c5af0
namespace f4m_1423c5af0 {
struct Machine
{
    uint8_t executionState[0xa8];
    bool parsing;
};

struct Name;
struct Value
{
    uint32_t flags;
    void* reference;
    uint64_t payload;
    uint64_t extra;
};

struct Arguments
{
    Value first;
    Value second;
};

struct Defaults
{
    uint64_t first;
    uint64_t second;
};

struct Binding
{
    Machine* machine;
    void* receiver;
    uint64_t first;
    uint64_t second;
};

extern const Name DAT_142f0a700;
void FUN_1420852c0(Machine* machine, const Name* name, Value* result, const Arguments* args);
bool* FUN_1420872e0(const Value* argument, bool* converted, uint64_t* result);
void FUN_1420c6890(Value* value);
void FUN_1420c6b30(Value* value);

Binding* FUN_1423c5af0(Binding* binding, Machine* machine, void* receiver, uint32_t argumentCount,
                       const Arguments* arguments, const Defaults* defaults)
{
    binding->machine = machine;
    binding->receiver = receiver;
    binding->first = defaults->first;
    if (argumentCount != 0)
    {
        Value value;
        value.flags = 0;
        value.reference = 0;
        FUN_1420852c0(machine, &DAT_142f0a700, &value, arguments);
        binding->first = value.payload;
        uint32_t flags = value.flags;
        if (static_cast<int32_t>(flags & 0x1f) > 9)
        {
            if ((flags & 0x200) ? true : false)
                FUN_1420c6b30(&value);
            else
                FUN_1420c6890(&value);
        }
    }

    binding->second = defaults->second;
    if (!machine->parsing && argumentCount > 1)
    {
        bool converted;
        FUN_1420872e0(&arguments->second, &converted, &binding->second);
    }
    return binding;
}
}   // namespace f4m_1423c5af0
