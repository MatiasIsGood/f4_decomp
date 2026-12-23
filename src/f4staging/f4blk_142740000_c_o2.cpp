// src/f4staging/f4blk_142740000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>

// @f4 0x14274c060
namespace f4m_14274c060 {
extern const char DAT_142c4bb83[];

struct Info_14274c060 {
	char pad[0x40];
	const char* name;
};

struct Owner_14274c060 {
	char pad[0x80];
	void* value;
};

struct Visitor_14274c060 {
	void* first;
	Owner_14274c060* owner;
	Info_14274c060* info;
};

void FUN_1426ed860(void* obj, const char* name, void* a, void* b);

struct Target_14274c060 {
	int FUN_14274c060(void** obj);
};

int Target_14274c060::FUN_14274c060(void** obj)
{
	Visitor_14274c060* self = (Visitor_14274c060*)this;
	void* p = *obj;
	if (p) {
		const char* name = self->info->name;
		if (!name)
			name = DAT_142c4bb83;
		FUN_1426ed860(p, name, self->first, self->owner->value);
	}
	return 1;
}
}   // namespace f4m_14274c060

// @f4 0x14274c0c0
namespace f4m_14274c0c0 {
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
void FUN_14274c0c0(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sStack Variables:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14274c0c0

// @f4 0x14274c140
namespace f4m_14274c140 {
namespace BSScript
{
    class Object;
}

struct ScriptOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    const char* name;
};

struct ScriptContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* handler;
};

void FUN_142705860(BSScript::Object* object, const char* name, void* source, void* handler);

// Visits one bound script object and hands it to the script-side callback.
struct ScriptObjectVisitor
{
    void* source;
    ScriptContext* context;
    ScriptOwner* owner;

    uint32_t FUN_14274c140(const void* key, BSScript::Object* const& object);
};

uint32_t ScriptObjectVisitor::FUN_14274c140(const void* key, BSScript::Object* const& object)
{
    if (object)
        FUN_142705860(object, owner->name ? owner->name : "", source, context->handler);
    return 1;
}
}   // namespace f4m_14274c140

// @f4 0x14274c1b0
namespace f4m_14274c1b0 {
struct Inner_14274c1b0 { char pad[0x80]; void* v80; };
struct Mid_14274c1b0 { char pad[0x40]; const char* name; };
extern const char DAT_142c4bb83[];
void FUN_1426ed860(void* a, const char* name, void* b, void* c);

struct Ctx_14274c1b0 {
    void* first;
    Inner_14274c1b0* inner;
    Mid_14274c1b0* mid;
};

int FUN_14274c1b0(Ctx_14274c1b0* self, uint64_t* handle)
{
    void* obj = (void*)(*handle & ~1ULL);
    if (obj) {
        const char* name = self->mid->name;
        FUN_1426ed860(obj, name ? name : DAT_142c4bb83, self->first, self->inner->v80);
    }
    return 1;
}
}   // namespace f4m_14274c1b0

// @f4 0x14274c210
namespace f4m_14274c210 {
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
void FUN_14274c210(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sRemote Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14274c210

// @f4 0x14274c2a0
namespace f4m_14274c2a0 {
extern char DAT_142c4bb83[];
struct Info_14274c2a0 {
    char pad00[0x40];
    const char* name;  // 40
};
struct Context_14274c2a0 {
    void* a;                // 00
    void* b;                // 08
    void* c;                // 10
    Info_14274c2a0* info;   // 18
};
void FUN_142795f70(void* target, const char* name, void* value, void* a, void* b, void* c);

// Passes the context's parts to FUN_142795f70 for the target (when there is one); always continues (1).
uint32_t FUN_14274c2a0(Context_14274c2a0* context, void* value, void** target)
{
    if (*target) {
        const char* name = context->info->name;
        FUN_142795f70(*target, name ? name : DAT_142c4bb83, value, context->a, context->b, context->c);
    }
    return 1;
}
}   // namespace f4m_14274c2a0

// @f4 0x14274c310
namespace f4m_14274c310 {
struct Target_14274c310;

// A handle whose low bit is a tag.
struct TaggedHandle_14274c310
{
    uintptr_t raw;
};

struct Visitor_14274c310
{
    void FUN_14274c310(const TaggedHandle_14274c310& handle);

    std::function<void(Target_14274c310*)>* callback; // 0x00
};

// Calls the callback with the handle's pointer, tag bit cleared.
void Visitor_14274c310::FUN_14274c310(const TaggedHandle_14274c310& handle)
{
    (*callback)(reinterpret_cast<Target_14274c310*>(handle.raw & ~static_cast<uintptr_t>(1)));
}
}   // namespace f4m_14274c310

// @f4 0x14274c370
namespace f4m_14274c370 {
// FUN_14274c370: formats a name from two parts into a 1 KB stack string and
// assigns the result (or an empty string) to a BSFixedString.

class BSFixedString
{
public:
	BSFixedString& operator=(const char* a_string);

	void* data;
};

struct FormatBuffer
{
	FormatBuffer() : text(0), length(0) {}

	char buffer[0x400];
	char* text;
	uint32_t length;
};

extern "C" const char DAT_14307e4c0[];
extern "C" const char DAT_142c4bb83[];

const char* FUN_141b41fe0(void* name);
void FUN_140550b00(FormatBuffer* out, const char* format, ...);

struct NameOwner
{
	uint8_t pad00[0x10];
	uint8_t name[8];
};

struct NamePair
{
	const char* prefix;
	NameOwner** owner;
};

void FUN_14274c370(NamePair* pair, BSFixedString* out)
{
	FormatBuffer buf;
	FUN_140550b00(&buf, DAT_14307e4c0, pair->prefix, FUN_141b41fe0((*pair->owner)->name));
	*out = buf.text ? buf.text : DAT_142c4bb83;
}
}   // namespace f4m_14274c370

// @f4 0x14274c400
namespace f4m_14274c400 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope
{
    int32_t* current;
    int32_t previous;

    void Enter(int32_t context)
    {
        current = &DAT_146a8c9c0;
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { *current = previous; }
};

struct ScriptValue;

struct ValueArray
{
    const void* allocator;
    ScriptValue* values;
};

struct ValueVisitor
{
    const ScriptValue* value;

    bool FUN_14274c400(ValueArray& output);
};

bool FUN_140551440(ValueArray* array, uint32_t count);
void FUN_1426f0fb0(ScriptValue* destination, const ScriptValue* source);

bool ValueVisitor::FUN_14274c400(ValueArray& output)
{
    AllocationContextScope allocation;
    allocation.Enter(0x12);
    FUN_140551440(&output, 1);
    FUN_1426f0fb0(output.values, value);
    allocation.Leave();
    return true;
}
}   // namespace f4m_14274c400

// @f4 0x14274c4a0
namespace f4m_14274c4a0 {
// Stand-in for an interned string handle: one pointer, assigned from a text pointer.
struct BSFixedString
{
    const char* handle;
};

// Stand-in for the owner: two object pointers, each resolved through the same lookup.
struct Owner
{
    void* first;
    void* second;
};

// Text buffer the formatting helper writes into; its result pointer follows the text.
struct FormatBuffer
{
    char text[0x400];
    const char* result;
    uint32_t length;
    FormatBuffer() : result(0), length(0) {}
};

extern char DAT_14307e590;
extern char DAT_142c4bb83;

void* FUN_141b41fe0(void* object);

void FUN_141b41e70(BSFixedString* target, const char* text);
void FUN_140550b00(FormatBuffer* buffer, const char* format, void* second, void* first);

// Generic: format a name from two looked-up objects, falling back to a fixed text when the result is empty.
void FUN_14274c4a0(Owner* owner, BSFixedString* target, void* unusedContext)
{
    FormatBuffer buffer;
    void* first = FUN_141b41fe0(owner->second);
    void* second = FUN_141b41fe0(owner->first);
    FUN_140550b00(&buffer, &DAT_14307e590, second, first);
    const char* text = buffer.result ? buffer.result : &DAT_142c4bb83;
    FUN_141b41e70(target, text);
}
}   // namespace f4m_14274c4a0

// @f4 0x14274c840
namespace f4m_14274c840 {
struct Handle_14274c840 {
    char pad00[0x18];
    uint64_t state;  // 18
};
void FUN_1426ed720(Handle_14274c840* handle);
bool FUN_1426ed2c0(Handle_14274c840* handle, uint32_t flags);

// True when there is no handle, or when FUN_1426ed2c0 fails for it (after FUN_1426ed720 when its state is clear).
bool FUN_14274c840(void* self, Handle_14274c840** handle)
{
    Handle_14274c840* object = *handle;
    bool empty = object == 0;
    if (!empty) {
        if (!(object->state & ~static_cast<uint64_t>(1))) {
            FUN_1426ed720(object);
        }
        empty = !FUN_1426ed2c0(*handle, 0);
    }
    return empty;
}
}   // namespace f4m_14274c840

// @f4 0x14274c880
namespace f4m_14274c880 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Handle;

bool FUN_14274c880(Handle* handle);

namespace BSScript
{
    class Object
    {
        uint8_t unknown000[0x18];
    public:
        uint64_t unknown018;
        bool GetInUse(unsigned int index) const;
        friend bool f4m_14274c880::FUN_14274c880(Handle* handle);
    private:
        void ClearCircularRefsToSelf();
    };
}

struct Handle
{
    BSScript::Object* object;
};

bool FUN_14274c880(Handle* handle)
{
    bool result = (handle->object == nullptr);
    if (!result)
    {
        if ((handle->object->unknown018 & -2) == 0)
            handle->object->ClearCircularRefsToSelf();
        result = !handle->object->GetInUse(0);
    }
    return result;
}
}   // namespace f4m_14274c880

// @f4 0x14274c8e0
namespace f4m_14274c8e0 {
extern "C" void FUN_14270ac20(void* self, const char* fmt, int arg, void* out, uint32_t size);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" char DAT_14307e820;

extern "C" void* FUN_14274c8e0(void** self, void* out)
{
    char buffer[0x400];
    void* inner = *self;
    void* obj = *reinterpret_cast<void**>(inner);
    FUN_14270ac20(obj, &DAT_14307e820, 2, buffer, 0x400);
    return FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14274c8e0

// @f4 0x14274c950
namespace f4m_14274c950 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void FUN_14270ac20(void* self, char* src, int mode, void* out, int size);
extern "C" void FUN_141b41e70(void* self, void* src);
extern "C" char DAT_14307e870;

struct Cls_14274c950 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_14274c950(Cls_14274c950* self, void* out)
{
    void* a = FUN_141b41fe0(self->unk08);
    void* b = FUN_141b41fe0(static_cast<uint8_t*>(*static_cast<void**>(self->unk00)) + 0x10);
    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, &DAT_14307e870, b, a);
    char out2[0x400];
    FUN_14270ac20(*static_cast<void**>(self->unk10), buffer, 2, out2, 0x400);
    FUN_141b41e70(out, out2);
}
}   // namespace f4m_14274c950

// @f4 0x14274ca20
namespace f4m_14274ca20 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" void FUN_14270ac20(void* self, const char* text, int a, char* out, int size);
extern "C" void* FUN_141b41e70(void* self, const char* text);
extern "C" const char DAT_14307e8b8[];

struct Cls_14274ca20 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_14274ca20(Cls_14274ca20* self, void* out)
{
    void* name = FUN_141b41fe0(self->unk00);
    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, DAT_14307e8b8, name);
    char result[0x400];
    FUN_14270ac20(*static_cast<void**>(self->unk08), buffer, 2, result, 0x400);
    FUN_141b41e70(out, result);
}
}   // namespace f4m_14274ca20

// @f4 0x14274cad0
namespace f4m_14274cad0 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void FUN_14270ac20(void* self, void* a, int b, void* c, int d);
extern "C" void FUN_141b41e70(void* self, void* a);
extern "C" char DAT_14307e8f8;

struct Cls_14274cad0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_14274cad0(Cls_14274cad0* self, void* arg)
{
    void* rax = self->unk08;
    void* rbx = FUN_141b41fe0(static_cast<uint8_t*>(*static_cast<void**>(rax)) + 0x10);
    void* rax2 = FUN_141b41fe0(self->unk00);
    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, &DAT_14307e8f8, rax2, rbx);
    void* rcx = self->unk10;
    char buffer2[0x400];
    FUN_14270ac20(*static_cast<void**>(rcx), buffer, 2, buffer2, 0x400);
    FUN_141b41e70(arg, buffer2);
}
}   // namespace f4m_14274cad0

// @f4 0x14274cba0
namespace f4m_14274cba0 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void FUN_14270ac20(void* self, void* a, int b, void* c, int d);
extern "C" void FUN_141b41e70(void* self, void* a);
extern "C" char DAT_14307e940;

struct Cls_14274cad0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_14274cba0(Cls_14274cad0* self, void* arg)
{
    void* rax = self->unk08;
    void* rbx = FUN_141b41fe0(static_cast<uint8_t*>(*static_cast<void**>(rax)) + 0x10);
    void* rax2 = FUN_141b41fe0(self->unk00);
    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, &DAT_14307e940, rax2, rbx);
    void* rcx = self->unk10;
    char buffer2[0x400];
    FUN_14270ac20(*static_cast<void**>(rcx), buffer, 2, buffer2, 0x400);
    FUN_141b41e70(arg, buffer2);
}
}   // namespace f4m_14274cba0

// @f4 0x14274cc70
namespace f4m_14274cc70 {
class BSFixedString;
int BSsprintf(char *, unsigned __int64, char const *, ...);
void FUN_14274cc70(uint64_t *a1,uint8_t *a2);
class BSFixedString {
public:
    char const * QString() const;
};

uint8_t * FUN_141b41e70(uint8_t *, char *);

void FUN_14270ac20(uint8_t *, char *, uint32_t, char *, uint32_t);

void FUN_14274cc70(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    char *v2;
    char *v3;
    char s808 [1024];
    char s408 [1024];

    v1 = ((char *)(((BSFixedString *)((uint8_t *)(*(int64_t *)a1[2] + 0x10)))->QString()));
    v2 = ((char *)(((BSFixedString *)((uint8_t *)a1[1]))->QString()));
    v3 = "setter";
    BSsprintf(s808, 0x400, (char const *)("Property %s for property %s not found on %s. Aborting call and returning None"), (*(int *)*a1 == 2 ? "getter" : v3), v2, v1);
    FUN_14270ac20(*(uint8_t **)a1[3],s808,2,s408,0x400);
    FUN_141b41e70(a2,s408);
    return;
}
}   // namespace f4m_14274cc70

// @f4 0x14274cd50
namespace f4m_14274cd50 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_14307e9f0[]; // the "%s %s"-style format

const char* FUN_141b41fe0(const void* str);                 // the text of a fixed string
void        FUN_141b41e70(void* str, const char* text);     // sets a fixed string
void        FUN_14270ac20(void* log, const char* text, uint32_t severity, char* out, uint32_t outSize);

// src: reasoned
struct Owner_14274cd50
{
    uint8_t unk00[0x10];
    uint8_t name[8]; // 0x10
};

// src: reasoned
struct Message_14274cd50
{
    void FUN_14274cd50(void* out);

    uint8_t*          name;  // 0x00, a fixed string
    Owner_14274cd50** owner; // 0x08
    void**            log;   // 0x10
};

// Formats the owner's and the message's names, runs the text through the log and stores the result.
void Message_14274cd50::FUN_14274cd50(void* out)
{
    const char* ownerName = FUN_141b41fe0((*owner)->name);
    const char* text = FUN_141b41fe0(name);
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307e9f0, text, ownerName);
    char result[0x400];
    FUN_14270ac20(*log, buffer, 2, result, sizeof(result));
    FUN_141b41e70(out, result);
}
}   // namespace f4m_14274cd50

// @f4 0x14274ce20
namespace f4m_14274ce20 {
struct Value;
struct FormatContext;
struct String;

struct FormatSource
{
    FormatContext* context;
};

struct FormatRequest
{
    FormatSource* source;
    const Value* value;
};

void FUN_14270ac20(FormatContext* context, const Value* value, uint32_t format, char* text, uint32_t capacity);
String* FUN_141b41e70(String* output, const char* text);

void FUN_14274ce20(const FormatRequest* request, String* output)
{
    char text[1024];
    FUN_14270ac20(request->source->context, request->value, 1, text, sizeof(text));
    FUN_141b41e70(output, text);
}
}   // namespace f4m_14274ce20

// @f4 0x14274ce90
namespace f4m_14274ce90 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void FUN_14270ac20(void* self, const char* format, int a, char* out, int size);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" const char DAT_14307ea30[];

struct Cls_14274ce90 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void* FUN_14274ce90(Cls_14274ce90* self, void* out)
{
    void* rbx = FUN_141b41fe0(self->unk08);
    void* r8 = self->unk00;
    void* rcx = *reinterpret_cast<void**>(r8);
    void* rax = FUN_141b41fe0(reinterpret_cast<uint8_t*>(rcx) + 0x10);
    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, DAT_14307ea30, rax, rbx);
    void* rcx2 = self->unk10;
    void* rcx3 = *reinterpret_cast<void**>(rcx2);
    char out2[0x400];
    FUN_14270ac20(rcx3, buffer, 2, out2, 0x400);
    return FUN_141b41e70(out, out2);
}
}   // namespace f4m_14274ce90

// @f4 0x14274cf60
namespace f4m_14274cf60 {
extern "C" void FUN_14270ac20(void* self, void* a2, uint32_t a3, void* a4, uint32_t a5);
extern "C" void* FUN_141b41e70(void* self, const char* str);

struct FUN_14274cf60_Inner {
    void* unk00;
};

struct FUN_14274cf60_Outer {
    FUN_14274cf60_Inner* unk00;
    void* unk08;
};

extern "C" void* FUN_14274cf60(FUN_14274cf60_Outer* self, void* out)
{
    char buffer[0x400];
    FUN_14270ac20(self->unk00->unk00, self->unk08, 2, buffer, 0x400);
    return FUN_141b41e70(out, buffer);
}
}   // namespace f4m_14274cf60

// @f4 0x14274cfd0
namespace f4m_14274cfd0 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void FUN_14270ac20(void* self, char* src, int mode, void* out, int size);
extern "C" void FUN_141b41e70(void* self, void* src);
extern "C" char DAT_14307ea60;

struct Cls_14274c950 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_14274cfd0(Cls_14274c950* self, void* out)
{
    void* a = FUN_141b41fe0(self->unk08);
    void* b = FUN_141b41fe0(static_cast<uint8_t*>(*static_cast<void**>(self->unk00)) + 0x10);
    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, &DAT_14307ea60, b, a);
    char out2[0x400];
    FUN_14270ac20(*static_cast<void**>(self->unk10), buffer, 2, out2, 0x400);
    FUN_141b41e70(out, out2);
}
}   // namespace f4m_14274cfd0
