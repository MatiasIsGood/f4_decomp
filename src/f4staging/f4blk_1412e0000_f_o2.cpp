// src/f4staging/f4blk_1412e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x1412ef0f0
namespace f4m_1412ef0f0 {
// A block of storage that appends 8-byte values at a moving cursor.
struct WriteBlock {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t* writePtr;   // +0x10
};

// The buffer an item is appended to; it has a direct path when a block is
// available and a virtual slow path otherwise.
struct Buffer {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int AppendSlow(uint32_t itemSize, const void* item);   // +0x28
    virtual void v06();
    virtual void v07();
    virtual uint64_t Lookup(uint64_t key);                         // +0x40

    uint64_t state;       // +0x08
    WriteBlock* block;    // +0x10
    bool direct;          // +0x18
};

struct Owner {
    Buffer* buffer;       // +0x00
    Buffer* source;       // +0x08
};

int FUN_140466520(Buffer* buffer, uint32_t itemSize);

bool FUN_1412ef0f0(Owner* owner, uint64_t* value)
{
    uint64_t item = owner->source->Lookup(*value);
    Buffer* buffer = owner->buffer;
    int status;
    if (buffer->direct && buffer->block) {
        status = FUN_140466520(buffer, 8);
        if (status == 0) {
            WriteBlock* block = buffer->block;
            *block->writePtr = item;
            block->writePtr++;
        }
    } else {
        status = buffer->AppendSlow(8, &item);
    }
    return status == 0;
}
}   // namespace f4m_1412ef0f0

// @f4 0x1412ef1a0
namespace f4m_1412ef1a0 {
struct Provider1412ef1a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator1412ef1a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual bool check(void* captured, void* arg);
};

struct Context1412ef1a0 {
    Provider1412ef1a0* provider;
    Validator1412ef1a0* validator;
};

struct ErrorCapture1412ef1a0 {
    void* vtable;
    void** capturedPtr;
};

struct Message1412ef1a0 {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString1412ef1a0 {
    void* data;
};

struct ErrorHandler1412ef1a0 {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture1412ef1a0* capture, uint32_t flags);
    long refCount;
};

struct Global1412ef1a0 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler1412ef1a0* handler;
};

extern Global1412ef1a0* DAT_1458d3308;
extern "C" char DAT_142d8eb90[];

void FUN_14270a120(ErrorCapture1412ef1a0* capture);
void FUN_141b41ca0(ErrorString1412ef1a0* message);
void FUN_141b41e60(ErrorString1412ef1a0* message);
void FUN_14270a140(ErrorCapture1412ef1a0* capture);

bool FUN_1412ef1a0(Context1412ef1a0* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler1412ef1a0* handler = 0;
        ErrorHandler1412ef1a0* candidate = DAT_1458d3308->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message1412ef1a0 msg;
        msg.m_captured = &captured;
        FUN_14270a120((ErrorCapture1412ef1a0*)&msg.m_vtable);
        msg.m_vtable = DAT_142d8eb90;
        msg.m_functor = &msg.m_captured;
        FUN_141b41ca0((ErrorString1412ef1a0*)&msg.m_msg);

        handler->report((ErrorCapture1412ef1a0*)&msg.m_vtable, 2);

        FUN_141b41e60((ErrorString1412ef1a0*)&msg.m_msg);
        FUN_14270a140((ErrorCapture1412ef1a0*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace f4m_1412ef1a0

// @f4 0x1412ef2d0
namespace f4m_1412ef2d0 {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct LocalString_1412ef2d0
{
    char buffer[0x400];
    char* text;
    uint32_t length;

    LocalString_1412ef2d0() : text(0), length(0) {}
    const char* c_str() const { return text ? text : ""; }
};

void FUN_140550b00(LocalString_1412ef2d0* string, const char* format, ...);

void FUN_1412ef2d0(uint64_t** id, BSFixedString* result)
{
    LocalString_1412ef2d0 text;
    FUN_140550b00(&text, "Object with save ID 0x%016I64X is missing, discarding hit registrations", **id);
    *result = text.c_str();
}
}   // namespace f4m_1412ef2d0

// @f4 0x1412ef360
namespace f4m_1412ef360 {
extern "C" uint64_t FUN_1426ec110(uint64_t handle);
extern "C" int FUN_141b42170(void* obj);
extern "C" bool FUN_142710cc0(void* obj, uint64_t handle);
extern "C" void FUN_1412ee380(void* self, const char* name, void* r8, void* r9, uint64_t stackArg);
extern "C" const char DAT_142d8e968[];

struct FUN_1412ef360_Struct {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
};

extern "C" int FUN_1412ef360(FUN_1412ef360_Struct* self, uint64_t* handlePtr)
{
    uint64_t handle = *handlePtr;
    if (handle != 0) {
        if (FUN_1426ec110(handle) == self->unk10) {
            if (FUN_141b42170(self->unk18) == 0 || FUN_142710cc0(self->unk18, *handlePtr)) {
                FUN_1412ee380(self->unk00, DAT_142d8e968, self->unk08, handlePtr, self->unk20);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1412ef360

// @f4 0x1412ef3e0
namespace f4m_1412ef3e0 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

extern "C" void FUN_1412f3a10(void* object, void* context, ArgList* args);

void FUN_1412ef3e0(Object* object, void* context, void* first, void* second, void* third)
{
    ArgList args;
    args.unknown000 = &first;
    args.unknown008 = &second;
    args.unknown010 = &third;
    FUN_1412f3a10(&object->unknown008, context, &args);
}
}   // namespace f4m_1412ef3e0

// @f4 0x1412ef420
namespace f4m_1412ef420 {
struct EventRegistry;
struct EventListener;
struct EventContext;
struct FixedString
{
    const char* text;
};

struct EventOwner
{
    const void* dispatch;

    EventRegistry* Registry()
    {
        return reinterpret_cast<EventRegistry*>(this + 1);
    }
};

struct ListenerRemoval
{
    EventListener* const* listener;
    EventContext* const* context;
    const bool* removeAll;
};

void FUN_1412f8790(EventRegistry* registry, const FixedString& name, const ListenerRemoval& removal);

void FUN_1412ef420(EventOwner* owner, const FixedString& name, EventListener* listener,
                    EventContext* context, bool removeAll)
{
    const ListenerRemoval removal = {&listener, &context, &removeAll};
    FUN_1412f8790(owner->Registry(), name, removal);
}
}   // namespace f4m_1412ef420

// @f4 0x1412ef460
namespace f4m_1412ef460 {
struct FUN_1412ef460_Arguments {
    void* fourth;
    void** fifth;
    void* second;
    void* third;
};

struct FUN_1412ef460_Owner {
    char unknown0[0x10];
    char member[8];

    void FUN_1412ef460(void* second, void* third, void* fourth, void* fifth);
};

void FUN_1412f5990(void* member, FUN_1412ef460_Arguments* arguments);

extern __declspec(thread) int DAT_146a8c9c0;

// Runs the member action with the per-thread mode set to 0x12 and the arguments bundled for it.
void FUN_1412ef460_Owner::FUN_1412ef460(void* second, void* third, void* fourth, void* fifth)
{
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x12;
    FUN_1412ef460_Arguments arguments = { fourth, &fifth, second, third };
    FUN_1412f5990(member, &arguments);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_1412ef460

// @f4 0x1412ef4d0
namespace f4m_1412ef4d0 {
struct EntryTable;

// Value stored under a key.
struct TableEntry
{
    uint64_t value;
    uint64_t key;
};

// Position returned by an insertion.
struct TablePosition
{
    void* node;
};

void FUN_1412fb770(EntryTable* table, TablePosition* position, const TableEntry* entry, uint64_t key, uint64_t hint, uint64_t value);

// Owner of a table that sits after its header.
struct TableOwner
{
    uint64_t header;
    uint8_t table[8];  // 0x08

    void FUN_1412ef4d0(uint64_t key, uint64_t hint, uint64_t value);
};

// Inserts the value under the key, ignoring where it landed.
void TableOwner::FUN_1412ef4d0(uint64_t key, uint64_t hint, uint64_t value)
{
    TableEntry entry = { value, key };
    TablePosition position;
    FUN_1412fb770((EntryTable*)table, &position, &entry, key, hint, value);
}
}   // namespace f4m_1412ef4d0

// @f4 0x1412ef520
namespace f4m_1412ef520 {
struct Localm18;
struct Object;

struct Localm18
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1412fa490(void*, void*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1412ef520(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm18 kLocalm18;
	kLocalm18.u0 = auiArg3;
	unsigned int v0 = DAT_146a8c9c0;
	kLocalm18.u8 = auiArg1;
	DAT_146a8c9c0 = 0x12;
	FUN_1412fa490(&apThis->k8, &kLocalm18, auiArg1, auiArg2, auiArg3, auiArg4);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_1412ef520

// @f4 0x1412ef590
namespace f4m_1412ef590 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void FUN_1412ef590(Arg* arg);
};

void FUN_1412f5ba0(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::FUN_1412ef590(Arg* arg)
{
    Arg* copy = arg;
    FUN_1412f5ba0(&member, &copy);
}
}   // namespace f4m_1412ef590

// @f4 0x1412ef5c0
namespace f4m_1412ef5c0 {
void FUN_1412f7ce0(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412ef5c0(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg1;
    out1.f8 = arg2;
    FUN_1412f7ce0((arg0 + 0x10), &out1);
}
}   // namespace f4m_1412ef5c0

// @f4 0x1412ef5f0
namespace f4m_1412ef5f0 {
void FUN_1412f7290(void* table, const void* args);

struct UnkOwner {
    uint64_t unk00;
    uint64_t unk08;
    void** table;
};

void FUN_1412ef5f0(UnkOwner* owner, void* arg0, void* arg1, void* arg2, void* arg3, void* arg4)
{
    void* args[5] = { arg0, arg1, arg2, arg3, arg4 };
    FUN_1412f7290(&owner->table, args);
}
}   // namespace f4m_1412ef5f0

// @f4 0x1412ef8b0
namespace f4m_1412ef8b0 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
void __fastcall FUN_1426f0960(void* var);
void __fastcall FUN_1412f1100(void* var, const void* a1, const void* a2);
void __fastcall FUN_1412f1790(void* var, const void* a1, const void* a2);
}

struct MemCtx_1412ef8b0 {
    uint32_t saved;
    MemCtx_1412ef8b0(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_1412ef8b0() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_1412ef8b0 {
    uint64_t raw;
    TypeInfo_1412ef8b0() {}
    TypeInfo_1412ef8b0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_1412ef8b0 {
    TypeInfo_1412ef8b0 type;
    uint64_t value;
    Variable_1412ef8b0() {}
    Variable_1412ef8b0(TypeInfo_1412ef8b0 ty) : type(ty), value(0) {}
    ~Variable_1412ef8b0() { FUN_1426f0960(this); }
    void Swap(Variable_1412ef8b0& other) {
        TypeInfo_1412ef8b0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_1412ef8b0 {
    uint64_t pad;
    Variable_1412ef8b0* data;
};

struct Src_1412ef8b0 {
    const void* p0;
    const void* p8;
    const void* p10;
    const void* const* p18;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1412ef8b0
bool PackStruct_1412ef8b0(const Src_1412ef8b0& src, VarArray_1412ef8b0& outArr) {
    MemCtx_1412ef8b0 ctx(0x12);
    FUN_140551440(&outArr, 3);
    {
        Variable_1412ef8b0 tmp;
        FUN_1412f1100(&tmp, src.p0, src.p8);
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable_1412ef8b0 tmp;
        FUN_1412f1100(&tmp, src.p10, src.p8);
        tmp.Swap(outArr.data[1]);
    }
    {
        Variable_1412ef8b0 tmp;
        FUN_1412f1790(&tmp, *src.p18, src.p8);
        tmp.Swap(outArr.data[2]);
    }
    return true;
}
}   // namespace f4m_1412ef8b0

// @f4 0x1412efa10
namespace f4m_1412efa10 {
// A block of storage that appends 8-byte values at a moving cursor.
struct WriteBlock {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t* writePtr;   // +0x10
};

// The buffer an item is appended to; it has a direct path when a block is
// available and a virtual slow path otherwise.
struct Buffer {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int AppendSlow(uint32_t itemSize, const void* item);   // +0x28
    virtual void v06();
    virtual void v07();
    virtual uint64_t Lookup(uint64_t key);                         // +0x40

    uint64_t state;       // +0x08
    WriteBlock* block;    // +0x10
    bool direct;          // +0x18
};

struct Owner {
    Buffer* buffer;       // +0x00
    Buffer* source;       // +0x08
};

int FUN_140466520(Buffer* buffer, uint32_t itemSize);

bool FUN_1412efa10(Owner* owner, uint64_t* value)
{
    uint64_t item = owner->source->Lookup(*value);
    Buffer* buffer = owner->buffer;
    int status;
    if (buffer->direct && buffer->block) {
        status = FUN_140466520(buffer, 8);
        if (status == 0) {
            WriteBlock* block = buffer->block;
            *block->writePtr = item;
            block->writePtr++;
        }
    } else {
        status = buffer->AppendSlow(8, &item);
    }
    return status == 0;
}
}   // namespace f4m_1412efa10

// @f4 0x1412efac0
namespace f4m_1412efac0 {
struct Provider1412efac0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator1412efac0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual bool check(void* captured, void* arg);
};

struct Context1412efac0 {
    Provider1412efac0* provider;
    Validator1412efac0* validator;
};

struct ErrorCapture1412efac0 {
    void* vtable;
    void** capturedPtr;
};

struct Message1412efac0 {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString1412efac0 {
    void* data;
};

struct ErrorHandler1412efac0 {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture1412efac0* capture, uint32_t flags);
    long refCount;
};

struct Global1412efac0 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler1412efac0* handler;
};

extern Global1412efac0* DAT_1458d3308;
extern "C" char DAT_142d8eba8[];

void FUN_14270a120(ErrorCapture1412efac0* capture);
void FUN_141b41ca0(ErrorString1412efac0* message);
void FUN_141b41e60(ErrorString1412efac0* message);
void FUN_14270a140(ErrorCapture1412efac0* capture);

bool FUN_1412efac0(Context1412efac0* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler1412efac0* handler = 0;
        ErrorHandler1412efac0* candidate = DAT_1458d3308->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message1412efac0 msg;
        msg.m_captured = &captured;
        FUN_14270a120((ErrorCapture1412efac0*)&msg.m_vtable);
        msg.m_vtable = DAT_142d8eba8;
        msg.m_functor = &msg.m_captured;
        FUN_141b41ca0((ErrorString1412efac0*)&msg.m_msg);

        handler->report((ErrorCapture1412efac0*)&msg.m_vtable, 2);

        FUN_141b41e60((ErrorString1412efac0*)&msg.m_msg);
        FUN_14270a140((ErrorCapture1412efac0*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace f4m_1412efac0

// @f4 0x1412efbf0
namespace f4m_1412efbf0 {
struct RefObject {
    void* vtable;
    void* field_08;
};

struct RefHandle {
    RefObject* object;
};

// A formatted-name scratch buffer: 0x400 bytes of text, then the result pointer and its length.
struct NameBuffer {
    char text[0x400];
    const char* name;
    int length;
};

void FUN_140550b00(void* out, const char* name, void* arg);
BSFixedString& FUN_141b41e70(BSFixedString* self, const char* rhs);
extern char DAT_142d8e970;
extern char DAT_142c4bb83;

BSFixedString& FUN_1412efbf0(RefHandle* handle, BSFixedString* result)
{
    NameBuffer buffer;
    buffer.name = nullptr;
    buffer.length = 0;

    RefObject* object = handle->object;
    void* inner = object->vtable;
    FUN_140550b00(&buffer, &DAT_142d8e970, inner);

    const char* str = &DAT_142c4bb83;
    if (buffer.name != 0)
        str = buffer.name;
    return FUN_141b41e70(result, str);
}
}   // namespace f4m_1412efbf0

// @f4 0x1412efc80
namespace f4m_1412efc80 {
extern "C" void* FUN_1426ec110(void* self);
extern "C" int FUN_141b42170(void* self);
extern "C" bool FUN_142710cc0(void* self, void* arg);
extern "C" void FUN_1412ee380(void* a, const char* name, void* c, void* d, void* e);
extern "C" char DAT_142d8e9c8[];

struct Cls_1412efc80 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

extern "C" int FUN_1412efc80(Cls_1412efc80* self, void** arg)
{
    void* p = *arg;
    if (p != nullptr) {
        void* r = FUN_1426ec110(p);
        if (r == self->unk10) {
            if (!FUN_141b42170(self->unk18) || FUN_142710cc0(self->unk18, *arg)) {
                FUN_1412ee380(self->unk00, DAT_142d8e9c8, self->unk08, arg, self->unk20);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1412efc80

// @f4 0x1412efd20
namespace f4m_1412efd20 {
struct TableEntry_1412efd20;

// A hash table keyed by 64-bit values.
struct Table_1412efd20
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_1412efd20* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_1412efd20
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_1412efd20 table;           // 0x10
};

// Hashes a 64-bit key.
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool FUN_1412f4d80(Table_1412efd20* table, TableEntry_1412efd20* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool FUN_1412efd20(TableOwner_1412efd20* owner, const uint64_t* key)
{
    Table_1412efd20* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_1412f4d80(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_1412efd20

// @f4 0x1412efd70
namespace f4m_1412efd70 {
// src: PC_PDB_2019 0x1412efd70

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
// Thread-local allocation tag at .tls + 0x9c0.
extern __declspec(thread) int DAT_146a8c9c0;

int FUN_1412f0080(void* aClosure, void* aEntry);
void FUN_1413033a0(void* aFirst, void* aSecond);
void FUN_141b0f2e0(void* aPool, void* aObject, int aClear);
void FUN_141b0f450(void* aBuffer, void* aFence);
void FUN_1426ebfa0(void* aObject);
int FUN_1426ed210(void* aObject);

struct BSScriptObject;
struct TESObjectREFR;

struct RegistrationEntry
{
    BSScriptObject* pObject;
    RegistrationEntry* pNext;
};

struct RegistrationCallback
{
    BSScriptObject* apRegisteredObj;
    const TESObjectREFR* aTarget;
    bool* pAbIngested;
};

struct TagScope
{
    int saved;
    TagScope(int aTag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aTag; }
};

static inline bool IsEmptySlot(const RegistrationEntry* cur, const RegistrationEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

struct RadiationDamageRegistrationList
{
    uint8_t pad_00[0x14];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    uint8_t pad_20[0x10];
    RegistrationEntry* pTable;
};

// GameScript::Internal::RadiationDamageRegistrationList::HandleEvent  // src: PDB 1.10.155
void FUN_1412efd70(RadiationDamageRegistrationList* aList, BSScriptObject* aVM,
                   const TESObjectREFR* aTarget, bool abIngested)
{
    TagScope tagScope(18);

    RegistrationCallback callback;
    callback.pAbIngested = &abIngested;
    callback.apRegisteredObj = aVM;
    callback.aTarget = aTarget;

    RegistrationEntry* cursor = nullptr;

    RegistrationEntry* pTable = aList->pTable;
    RegistrationEntry* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        cursor = pTable;
        scanEnd = pTable + aList->uiSize;
        while (IsEmptySlot(cursor, scanEnd))
            ++cursor;
    }

    RegistrationEntry* cursorEnd = nullptr;
    if (aList->pTable != nullptr)
        cursorEnd = aList->pTable + aList->uiSize;
    else
        cursorEnd = nullptr;

    int visitResult = 1;
    while (cursor != cursorEnd)
    {
        if (visitResult != 1)
            break;
        visitResult = FUN_1412f0080(&callback, cursor);
        do
        {
            ++cursor;
        } while (cursor < scanEnd && cursor->pNext == nullptr);
    }

    RegistrationEntry* entry = aList->pTable;
    if (entry != nullptr)
    {
        for (unsigned int i = aList->uiSize; i != 0; ++entry)
        {
            --i;
            if (entry->pNext != nullptr)
            {
                FUN_1413033a0(&entry->pObject, &entry->pObject);
                BSScriptObject* pObject = entry->pObject;
                entry->pNext = nullptr;
                if (pObject != nullptr && FUN_1426ed210(pObject) == 0)
                {
                    FUN_1426ebfa0(pObject);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(DAT_1438cc980, pObject, 0);
                }
            }
        }
    }
    else
    {
        aList->uiSize = 0;
    }

    unsigned int uiSize = aList->uiSize;
    aList->uiFree = uiSize;
    aList->uiLastFree = uiSize;
    DAT_146a8c9c0 = tagScope.saved;
}
}   // namespace f4m_1412efd70

// @f4 0x1412efef0
namespace f4m_1412efef0 {
extern "C" int FUN_140466520(void* self, int a);
extern "C" void FUN_1412f81f0(void* self, void** a);

struct Cls_1412efef0 {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Arg_1412efef0 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18;
};

struct Local_1412efef0 {
    void* unk00;
    void* unk08;
};

extern "C" bool FUN_1412efef0(Cls_1412efef0* self, void* a2, void* a3, Arg_1412efef0* a4)
{
    uint32_t* pbase = &self->unk10;
    uint32_t diff = self->unk14 - pbase[2];
    Local_1412efef0 local;
    local.unk00 = a4;
    local.unk08 = a2;
    int result;
    if (a4->unk18 != 0 && a4->unk10 != nullptr) {
        result = FUN_140466520(a4, 4);
        if (result == 0) {
            void* p = a4->unk10;
            *reinterpret_cast<uint32_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10)) = diff;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10) =
                reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10)) + 4;
        }
    } else {
        void** vtbl = *reinterpret_cast<void***>(a4);
        result = reinterpret_cast<int(*)(Arg_1412efef0*, int, uint32_t*)>(vtbl[5])(a4, 4, &diff);
    }
    bool ok = (result == 0);
    if (ok) {
        void* p = &local;
        FUN_1412f81f0(pbase, &p);
    }
    return ok;
}
}   // namespace f4m_1412efef0

// @f4 0x1412effa0
namespace f4m_1412effa0 {
namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

class BSStorage;
class BSTSmartPointerIntrusiveRefCount;
class BSTScatterTableDefaultHashPolicy;
template <class T, class Counter> class BSTSmartPointer;
template <class Element, class HashPolicy> class BSTSet {};

class __declspec(align(8)) BSIntrusiveRefCounted {
public:
    int32_t refCount;
};

namespace GameScript {
namespace Internal {

class RadiationDamageRegistrationList {
public:
    BSIntrusiveRefCounted refCounted;
    BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy>
        RegistrationSet;

    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&,
              const BSStorage& aStorage, bool& arDataValid);
};

}  // namespace Internal
}  // namespace GameScript

struct RegistrationLoadClosure {
    RegistrationLoadClosure(const BSStorage* aStorage, const BSScript::IVMSaveLoadInterface* aSaveLoadInterface)
        : storage(aStorage), saveLoadInterface(aSaveLoadInterface) {}

    const BSStorage* storage;
    const BSScript::IVMSaveLoadInterface* saveLoadInterface;
};

extern __declspec(thread) int DAT_146a8c9c0;

bool FUN_1412faf70(BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                          BSTScatterTableDefaultHashPolicy>* set,
                   const RegistrationLoadClosure& closure, const BSStorage& storage, bool& dataValid);

// src: PC_PDB_2019 0x1412effa0
bool GameScript::Internal::RadiationDamageRegistrationList::Load(
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&,
    const BSStorage& aStorage, bool& arDataValid) {
    int previousState = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x12;
    bool loaded = FUN_1412faf70(&RegistrationSet, RegistrationLoadClosure(&aStorage, &aSaveLoadInterface), aStorage,
                                arDataValid);
    DAT_146a8c9c0 = previousState;
    return loaded;
}
}   // namespace f4m_1412effa0
