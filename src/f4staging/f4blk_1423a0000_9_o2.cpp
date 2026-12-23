// src/f4staging/f4blk_1423a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423a9040
namespace f4m_1423a9040 {
void FUN_1420dc340(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 FUN_1423a9040(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_1420dc340(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1423a9040

// @f4 0x1423a90a0
namespace f4m_1423a90a0 {
// The key the lookup is performed with.  src: reasoned name
extern "C" char DAT_142f01060[];

// Fills the result block.  src: reasoned name
extern "C" void FUN_1420852c0(void* self, void* key, void* result, void* argument);

// Destroy the result block's payload, for the two payload kinds.  src: reasoned name
extern "C" void FUN_1420c6b30(void* result);
extern "C" void FUN_1420c6890(void* result);

// A lookup result: a small flag word and two pointer-sized values.  src: reasoned name
struct Result {
    uint32_t m_uiFlags;   // 0x00
    uint32_t m_uiPad;     // 0x04
    uint64_t m_uValue8;   // 0x08
    uint64_t m_uValue10;  // 0x10
};

// Looks the argument up, hands its value to the caller and releases the payload
// unless it is one of the plain value kinds.  src: reasoned name
void FUN_1423a90a0(void* self, uint64_t* out, void* argument)
{
    Result result;
    result.m_uiFlags = 0;
    result.m_uValue8 = 0;

    FUN_1420852c0(self, DAT_142f01060, &result, argument);

    *out = result.m_uValue10;

    int32_t flags = (int32_t)result.m_uiFlags;
    if ((flags & 0x1F) <= 9)
        return;

    uint32_t uflags = (uint32_t)flags;
    bool kind = (uflags >> 9) & 1;
    if (kind)
        FUN_1420c6b30(&result);
    else
        FUN_1420c6890(&result);
}
}   // namespace f4m_1423a90a0

// @f4 0x1423a9100
namespace f4m_1423a9100 {
struct Var_1423a9100
{
    uint32_t type;      // 0x00
    uint64_t value;     // 0x08
    uint64_t result;    // 0x10

    int8_t GetType() const { return (int8_t)(type & 0x1f); }
    bool IsHeap() const { return (type >> 9) & 1; }
};

void FUN_1420852c0(void* a, void* table, Var_1423a9100* out, void* c);
void FUN_1420c6b30(Var_1423a9100* v);
void FUN_1420c6890(Var_1423a9100* v);
extern char DAT_142f010c0;

void FUN_1423a9100(void* a, uint64_t* dst, void* c)
{
    Var_1423a9100 v;
    v.type = 0;
    v.value = 0;
    FUN_1420852c0(a, &DAT_142f010c0, &v, c);
    *dst = v.result;
    if ((int)(v.type & 0x1f) > 9)
    {
        if (v.IsHeap()) FUN_1420c6b30(&v); else FUN_1420c6890(&v);
    }
}
}   // namespace f4m_1423a9100

// @f4 0x1423a9160
namespace f4m_1423a9160 {
struct GCObject1423a9160;
extern void FUN_1420c6790(GCObject1423a9160* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423a9160 {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        FUN_1420c6790(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr1423a9160 {
    GCObject1423a9160* object;

    GCPtr1423a9160(const GCPtr1423a9160& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423a9160()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423a9160;
extern void FUN_142081560(GCHolder1423a9160* holder, GCObject1423a9160* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423a9160_Set(GCHolder1423a9160* holder, const GCPtr1423a9160& value)
{
    GCPtr1423a9160 held(value);
    FUN_142081560(holder, held.object);
}
}   // namespace f4m_1423a9160

// @f4 0x1423a91b0
namespace f4m_1423a91b0 {
struct GCObject1423a91b0;
extern void FUN_1420c6790(GCObject1423a91b0* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423a91b0 {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        FUN_1420c6790(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr1423a91b0 {
    GCObject1423a91b0* object;

    GCPtr1423a91b0(const GCPtr1423a91b0& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423a91b0()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423a91b0;
extern void FUN_142081560(GCHolder1423a91b0* holder, GCObject1423a91b0* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423a91b0_Set(GCHolder1423a91b0* holder, const GCPtr1423a91b0& value)
{
    GCPtr1423a91b0 held(value);
    FUN_142081560(holder, held.object);
}
}   // namespace f4m_1423a91b0

// @f4 0x1423a9200
namespace f4m_1423a9200 {
struct GCObject1423a9200;
extern void FUN_1420c6790(GCObject1423a9200* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423a9200 {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        FUN_1420c6790(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr1423a9200 {
    GCObject1423a9200* object;

    GCPtr1423a9200(const GCPtr1423a9200& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423a9200()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423a9200;
extern void FUN_142081560(GCHolder1423a9200* holder, GCObject1423a9200* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423a9200_Set(GCHolder1423a9200* holder, const GCPtr1423a9200& value)
{
    GCPtr1423a9200 held(value);
    FUN_142081560(holder, held.object);
}
}   // namespace f4m_1423a9200

// @f4 0x1423a9320
namespace f4m_1423a9320 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a9320(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9320

// @f4 0x1423a93a0
namespace f4m_1423a93a0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a93a0(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a93a0

// @f4 0x1423a9820
namespace f4m_1423a9820 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a9820(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9820

// @f4 0x1423a9880
namespace f4m_1423a9880 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a9880(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9880

// @f4 0x1423a98e0
namespace f4m_1423a98e0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a98e0(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a98e0

// @f4 0x1423a9940
namespace f4m_1423a9940 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a9940(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9940

// @f4 0x1423a99a0
namespace f4m_1423a99a0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a99a0(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a99a0

// @f4 0x1423a9a00
namespace f4m_1423a9a00 {
struct Value_FUN_1423a9a00
{
    uint32_t type;      // 0x00
    uint32_t pad;
    uint64_t a;         // 0x08
    uint64_t b;         // 0x10
    uint64_t c;         // 0x18

    Value_FUN_1423a9a00* FUN_1423a9a00();
};

Value_FUN_1423a9a00* FUN_1420ae1d0(Value_FUN_1423a9a00* self);
void FUN_14207dae0(Value_FUN_1423a9a00* v);
void FUN_14207db50(Value_FUN_1423a9a00* v);

static char TypeOf(uint32_t t) { return t & 0x1f; }
Value_FUN_1423a9a00* Value_FUN_1423a9a00::FUN_1423a9a00()
{
    Value_FUN_1423a9a00* src = FUN_1420ae1d0(this);
    uint64_t av = src->a;
    uint32_t t = src->type;
    a = av;
    uint64_t bv = src->b;
    type = t;
    b = bv;
    c = src->c;
    unsigned k = t & 0x1f;
    if ((int)k > 9)
    {
        bool owned = (t >> 9) & 1;
        if (owned)
            FUN_14207db50(src);
        else
            FUN_14207dae0(src);
    }
    return this;
}
}   // namespace f4m_1423a9a00

// @f4 0x1423a9a60
namespace f4m_1423a9a60 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a9a60(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9a60

// @f4 0x1423a9ac0
namespace f4m_1423a9ac0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a9ac0(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9ac0

// @f4 0x1423a9b20
namespace f4m_1423a9b20 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a9b20(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9b20

// @f4 0x1423a9b80
namespace f4m_1423a9b80 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a9b80(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9b80

// @f4 0x1423a9c10
namespace f4m_1423a9c10 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a9c10(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9c10

// @f4 0x1423a9cb0
namespace f4m_1423a9cb0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a9cb0(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9cb0

// @f4 0x1423a9d10
namespace f4m_1423a9d10 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1423a9d10(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9d10

// @f4 0x1423a9ea0
namespace f4m_1423a9ea0 {
// FUN_1423a9ea0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9ea0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423a9ea0 a_pred);

void FUN_1423a9ea0(void* a_first, void* a_last, Less_1423a9ea0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9ea0

// @f4 0x1423a9eb0
namespace f4m_1423a9eb0 {
// FUN_1423a9eb0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9eb0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423a9eb0 a_pred);

void FUN_1423a9eb0(void* a_first, void* a_last, Less_1423a9eb0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9eb0

// @f4 0x1423a9ec0
namespace f4m_1423a9ec0 {
// FUN_1423a9ec0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9ec0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423a9ec0 a_pred);

void FUN_1423a9ec0(void* a_first, void* a_last, Less_1423a9ec0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9ec0

// @f4 0x1423a9ed0
namespace f4m_1423a9ed0 {
// FUN_1423a9ed0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9ed0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423a9ed0 a_pred);

void FUN_1423a9ed0(void* a_first, void* a_last, Less_1423a9ed0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9ed0

// @f4 0x1423a9ee0
namespace f4m_1423a9ee0 {
// FUN_1423a9ee0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9ee0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423a9ee0 a_pred);

void FUN_1423a9ee0(void* a_first, void* a_last, Less_1423a9ee0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9ee0

// @f4 0x1423a9ef0
namespace f4m_1423a9ef0 {
// FUN_1423a9ef0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9ef0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423a9ef0 a_pred);

void FUN_1423a9ef0(void* a_first, void* a_last, Less_1423a9ef0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9ef0

// @f4 0x1423a9f00
namespace f4m_1423a9f00 {
// FUN_1423a9f00: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9f00 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423a9f00 a_pred);

void FUN_1423a9f00(void* a_first, void* a_last, Less_1423a9f00 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9f00

// @f4 0x1423a9f10
namespace f4m_1423a9f10 {
// Stores a handle's payload pointer together with the value that goes with it.
void FUN_1420be0d0(void* handle, void* value);

// The pointer a payload record carries; such a record is passed whole.
struct HandlePayload
{
    void* pointer;  // 0x00
};

// Rebinds a handle to the payload record and value it is given.
void FUN_1423a9f10(HandlePayload payload, void* value)
{
    FUN_1420be0d0(payload.pointer, value);
}
}   // namespace f4m_1423a9f10

// @f4 0x1423a9f20
namespace f4m_1423a9f20 {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void FUN_1420852c0(void* a, void* descriptor, Result* out, uint64_t key);
extern void FUN_1420c6b30(Result* r);
extern void FUN_1420c6890(Result* r);
extern char DAT_142f01060;

void FUN_1423a9f20(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    FUN_1420852c0(a, &DAT_142f01060, &result, e + ((uint64_t)b << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
}
}   // namespace f4m_1423a9f20

// @f4 0x1423a9f90
namespace f4m_1423a9f90 {

struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void FUN_1420852c0(void* a, void* descriptor, Result* out, uint64_t key);
extern void FUN_1420c6b30(Result* r);
extern void FUN_1420c6890(Result* r);
extern char DAT_142f010c0;

void FUN_1423a9f90(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    FUN_1420852c0(a, &DAT_142f010c0, &result, e + ((uint64_t)b << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
}
}   // namespace f4m_1423a9f90
