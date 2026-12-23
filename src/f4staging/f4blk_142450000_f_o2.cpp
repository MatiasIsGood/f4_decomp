// src/f4staging/f4blk_142450000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14245f220
namespace f4m_14245f220 {
extern "C" void FUN_14245d320(void* self);
extern "C" void FUN_14247e5c0(void* self);
extern "C" void FUN_14247e460(void* self, void* arg);
extern "C" void FUN_14247e420(void* self);
extern "C" void FUN_14247e580(void* self);
extern "C" void FUN_14247e4b0(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_14247e3f0(void* self);
extern "C" void FUN_14247e400(void* self);
extern "C" void FUN_14247e440(void* self);
extern "C" void FUN_14247e5a0(void* self);
extern "C" void FUN_14245ed30(void* self, void* arg);
extern "C" void FUN_14245d690(void* self, void* arg);

struct Cls_14245f220 {
    uint8_t unk00[8];
    uint32_t flags;
    uint8_t unk0c[0x4c];
    uint8_t unk58[0xd8];
    void* unk130;
};

extern "C" void FUN_14245f220(Cls_14245f220* self, Cls_14245f220* other, uint32_t flags)
{
    if (self == nullptr) {
        return;
    }
    if (other == nullptr) {
        return;
    }
    FUN_14245d320(self);
    if (flags & 0x20U) {
        FUN_14247e5c0(self);
    }
    if ((flags & 0x40U) && (other->flags & 2U)) {
        FUN_14247e460(self, &other->unk58);
    }
    if (flags & 4U) {
        FUN_14247e420(self);
    }
    if (flags & 0x100U) {
        FUN_14247e580(self);
    }
    if (flags & 0x1000U) {
        FUN_14247e4b0(self, 0, 1);
    } else if (flags & 0x800U) {
        FUN_14247e4b0(self, 0, 0);
    }
    if (flags & 0x80U) {
        FUN_14247e3f0(self);
    }
    if (flags & 0x200U) {
        FUN_14247e400(self);
    }
    if (flags & 8U) {
        FUN_14247e440(self);
    }
    if (flags & 0x400U) {
        FUN_14247e5a0(self);
    }
    if (other->flags & 0x8000U) {
        FUN_14245ed30(self, other->unk130);
    }
    FUN_14245d690(self, other);
}
}   // namespace f4m_14245f220

// @f4 0x14245f320
namespace f4m_14245f320 {
void FUN_14245e860(void* a, void* b, void* c, void* d, void* e, void* f, void* g);

void FUN_14245f320(void* a, void* b, void* c, void* d)
{
    FUN_14245e860(a, b, c, d, 0, 0, 0);
}
}   // namespace f4m_14245f320

// @f4 0x14245f5a0
#pragma push_macro("PNG_WARNING_PARAMETER_COUNT")
#pragma push_macro("PNG_WARNING_PARAMETER_SIZE")
namespace f4m_14245f5a0 {
// src: PDB 1.10.155 (libpng pngerror.c)
#define PNG_WARNING_PARAMETER_SIZE 32
#define PNG_WARNING_PARAMETER_COUNT 8

typedef char png_warning_parameters[PNG_WARNING_PARAMETER_COUNT][PNG_WARNING_PARAMETER_SIZE];

static size_t png_safecat(char* buffer, size_t bufsize, size_t pos, const char* string)
{
    if (buffer != NULL && pos < bufsize) {
        if (string != NULL)
            while (*string != '\0' && pos < bufsize - 1)
                buffer[pos++] = *string++;

        buffer[pos] = '\0';
    }

    return pos;
}

extern "C" void png_warning_parameter(png_warning_parameters p, int number, const char* string)
{
    if (number > 0 && number <= PNG_WARNING_PARAMETER_COUNT)
        (void)png_safecat(p[number - 1], (sizeof p[number - 1]), 0, string);
}
}   // namespace f4m_14245f5a0
#pragma pop_macro("PNG_WARNING_PARAMETER_COUNT")
#pragma pop_macro("PNG_WARNING_PARAMETER_SIZE")

// @f4 0x14245f830
namespace f4m_14245f830 {
struct TargetStruct
{
    uint8_t unk00[0x100];
    void* unk100;
};

extern "C" TargetStruct* FUN_14245f830(TargetStruct* self, void* val, uint64_t r8)
{
    if (self != nullptr)
    {
        if (r8 == 0x100)
        {
            self->unk100 = val;
            return self;
        }
    }

    return nullptr;
}
}   // namespace f4m_14245f830

// @f4 0x14245f850
namespace f4m_14245f850 {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int code);

// Reasoned: runs the shutdown callback (0x100) if any, then exits the process.
struct FUN_14245f850_Context
{
    uint8_t unk00[0x100];
    void (*shutdown)(); // 0x100
};

__declspec(noreturn) void FUN_14245f850(FUN_14245f850_Context* context)
{
    if (context && context->shutdown)
        context->shutdown();
    ExitProcess(0);
}
}   // namespace f4m_14245f850

// @f4 0x14245f870
namespace f4m_14245f870 {
extern "C" void* FUN_142937654();
extern "C" int FUN_14293765a(void* stream, const char* format, ...);
extern "C" char DAT_142c55330;

extern "C" int FUN_14245f870(const char* msg)
{
    void* stream = FUN_142937654();
    FUN_14293765a(static_cast<char*>(stream) + 0x60, "libpng warning: %s", msg);
    void* stream2 = FUN_142937654();
    return FUN_14293765a(static_cast<char*>(stream2) + 0x60, &DAT_142c55330);
}
}   // namespace f4m_14245f870

// @f4 0x14245f8b0
namespace f4m_14245f8b0 {
void FUN_14245f8b0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x118) = arg2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x108) = arg3;
        *reinterpret_cast<uint64_t*>(arg1 + 0x110) = arg4;
    }
}
}   // namespace f4m_14245f8b0

// @f4 0x14245f8d0
namespace f4m_14245f8d0 {
struct FUN_14245f8d0_Object
{
    uint8_t unk000[0x118];
    void*   data; // 0x118
};

// Reasoned: the object's data, or NULL without an object.
void* FUN_14245f8d0(const FUN_14245f8d0_Object* object)
{
    if (!object)
        return NULL;
    return object->data;
}
}   // namespace f4m_14245f8d0

// @f4 0x14245f8e0
namespace f4m_14245f8e0 {
extern "C" void* __iob_func(void);
extern "C" int fprintf(void* stream, const char* format, ...);

extern const char DAT_142c55330[];

struct WarningContext_14245f8e0
{
    uint8_t unk00[0x110];
    void (*unk110)(WarningContext_14245f8e0*, const char*);
};

void FUN_14245f8e0(WarningContext_14245f8e0* context, const char* message)
{
    int offset = 0;
    const char* original = message;

    if (context != 0)
    {
        if (*message == '#')
        {
            offset = 1;
            int index = 1;
            do
            {
                if (message[index] == ' ')
                    break;
                ++index;
                ++offset;
            } while (index < 15);
        }

        if (context->unk110 != 0)
        {
            context->unk110(context, original + offset);
            return;
        }
    }

    const char* adjusted = original + offset;
    fprintf((uint8_t*)__iob_func() + 0x60, "libpng warning: %s", adjusted);
    fprintf((uint8_t*)__iob_func() + 0x60, DAT_142c55330);
}
}   // namespace f4m_14245f8e0

// @f4 0x14245fbd0
namespace f4m_14245fbd0 {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int exitCode);

// Statically linked CRT entry points (direct calls in the game).
struct FILE_14245fbd0 { char data[0x30]; };
extern "C" FILE_14245fbd0* __cdecl __iob_func(void);
extern "C" int __cdecl fprintf(FILE_14245fbd0* stream, const char* format, ...);


struct png_struct_14245fbd0
{
    char pad00[0x100];
    void (*longjmp_fn)(png_struct_14245fbd0*, int);   // 0x100
};

extern const char DAT_14302ab48[];   // libpng error format string (the literal does not bind by content)
void FUN_14245fbd0(png_struct_14245fbd0* png_ptr, const char* error_message)
{
    fprintf(&__iob_func()[2], DAT_14302ab48, error_message ? error_message : "undefined");
    fprintf(&__iob_func()[2], "\n");
    if (png_ptr && png_ptr->longjmp_fn)
        png_ptr->longjmp_fn(png_ptr, 1);
    ExitProcess(0);
}
}   // namespace f4m_14245fbd0

// @f4 0x14245fc40
namespace f4m_14245fc40 {
struct FileStream
{
    char* cursor;
    int available;
    char* buffer;
    int flags;
    int descriptor;
    int characterBuffer;
    int bufferSize;
    char* temporaryName;
};

extern "C" FileStream* __iob_func();
extern "C" int fprintf(FileStream* stream, const char* format, ...);
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int exitCode);

struct PngContext
{
    uint64_t jumpBuffer[32];
    void (*jump)(void* buffer, int code);
    void (*onError)(PngContext* context, const char* message);
};

void FUN_14245fc40(PngContext* context, const char* message)
{
    if (context && context->onError)
        context->onError(context, message);

    const char* diagnostic = message ? message : "undefined";
    fprintf(&__iob_func()[2], "libpng error: %s", diagnostic);
    fprintf(&__iob_func()[2], "\n");

    if (context && context->jump)
        context->jump(context->jumpBuffer, 1);
    ExitProcess(0);
}
}   // namespace f4m_14245fc40

// @f4 0x14245fcd0
namespace f4m_14245fcd0 {
struct Object {
    uint8_t pad0[0x158];
    uint32_t flags;
};

void FUN_14245f8e0(Object*);
__declspec(noreturn) void FUN_14245fc40(Object*);

void FUN_14245fcd0(Object* obj)
{
    if ((obj->flags & 0x800000) != 0)
    {
        FUN_14245f8e0(obj);
    }
    else
    {
        FUN_14245fc40(obj);
    }
}
}   // namespace f4m_14245fcd0

// @f4 0x14245fcf0
namespace f4m_14245fcf0 {
__declspec(noreturn) void FUN_14245fc40(void* png_ptr, const char* message); // png_error
void FUN_14245f740(void* png_ptr, char* buffer, const char* message);          // png_format_buffer

// libpng png_chunk_error
__declspec(noreturn) void FUN_14245fcf0(void* png_ptr, const char* error_message)
{
    char msg[18 + 64];
    if (png_ptr == NULL)
    {
        FUN_14245fc40(png_ptr, error_message);
    }
    else
    {
        FUN_14245f740(png_ptr, msg, error_message);
        FUN_14245fc40(png_ptr, msg);
    }
}
}   // namespace f4m_14245fcf0

// @f4 0x14245fd30
namespace f4m_14245fd30 {
struct FUN_14245fd30_Object;
void FUN_14245fb00(FUN_14245fd30_Object* object);
__declspec(noreturn) void FUN_14245fcf0();

// Reasoned: proceeds when flag 0x800000 (0x158) is set; otherwise a fatal error.
struct FUN_14245fd30_Object
{
    void FUN_14245fd30();

    uint8_t  unk00[0x158];
    uint32_t flags; // 0x158
};

void FUN_14245fd30_Object::FUN_14245fd30()
{
    if (flags & 0x800000)
        FUN_14245fb00(this);
    else
        FUN_14245fcf0();
}
}   // namespace f4m_14245fd30

// @f4 0x14245fea0
namespace f4m_14245fea0 {
extern "C" void FUN_14245f8e0(void* self, const void* data);

// Data copied into the record when it is activated.
struct F4Source {
    uint64_t value;
    uint16_t tail;
};

extern const F4Source DAT_14302abb0;

struct F4Record {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint32_t flags158;
    uint32_t flags15c;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint8_t  byte280;
    uint8_t  unk281;
    uint16_t unk282;
    uint32_t dword284;
    uint64_t qword288;
    uint16_t word290;
    uint16_t unk292;
    uint32_t unk294;
};

void FUN_14245fea0(F4Record* self, const F4Source* source, uint32_t kind, uint32_t enable, uint32_t extra)
{
    F4Record* p = self;
    if (!self)
        return;
    if (!kind) {
        FUN_14245f8e0(self, &DAT_14302abb0);
        return;
    }
    uint32_t flags = self->flags15c;
    flags = (flags & ~0x800000u) | 0x40080u;
    p->flags158 &= ~0x2000u;
    p->flags15c = flags;
    p->qword288 = source->value;
    p->word290 = source->tail;
    p->byte280 = (uint8_t)kind;
    p->dword284 = extra;
    if (enable)
        p->flags15c = flags | 0x100u;
    else
        p->flags15c = flags & ~0x100u;
}
}   // namespace f4m_14245fea0

// @f4 0x14245ff30
namespace f4m_14245ff30 {
struct Tag {};

int FUN_14245a210(void*, double, const char*, int);
void FUN_14245fea0(void*, void*, int, int, int);

void FUN_14245ff30(void* apArg1, void* apArg2, int apArg3, int apArg4, double apArg5, Tag)
{
    FUN_14245fea0(apArg1, apArg2, apArg3, apArg4, FUN_14245a210(apArg1, apArg5, "png_set_background", apArg4));
}
}   // namespace f4m_14245ff30

// @f4 0x14245ff90
namespace f4m_14245ff90 {
// src: REASONED sets bit 26 in the optional object's flag word.
void SetOptionalObjectFlag26(void* object) {
    if (object) {
        uint32_t* flags = reinterpret_cast<uint32_t*>(
            static_cast<unsigned char*>(object) + 0x15C);
        *flags |= 0x04000000;
    }
}
}   // namespace f4m_14245ff90

// @f4 0x14245ffb0
namespace f4m_14245ffb0 {
struct FUN_14245ffb0_Object
{
    uint8_t  unk000[0x15c];
    uint32_t flags; // 0x15c
};

// Reasoned: sets flag 0x400 on the object, if there is one.
void FUN_14245ffb0(FUN_14245ffb0_Object* object)
{
    if (object)
        object->flags |= 0x400;
}
}   // namespace f4m_14245ffb0

// @f4 0x14245ffd0
namespace f4m_14245ffd0 {
struct FUN_14245ffd0_Object
{
    uint8_t  unk000[0x15c];
    uint32_t flags; // 0x15c
};

// Reasoned: sets flag 0x40000 on the object, if there is one.
void FUN_14245ffd0(FUN_14245ffd0_Object* object)
{
    if (object)
        object->flags |= 0x40000;
}
}   // namespace f4m_14245ffd0

// @f4 0x14245fff0
namespace f4m_14245fff0 {
extern "C" uint32_t FUN_14245fff0(void* self, uint32_t value, uint32_t flag)
{
    if (value == 0xFFFFFFFF || value == 0xFFFE7960) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x158) |= 0x1000;
        return flag != 0 ? 0x35B60 : 0xB18F;
    }
    if (value == 0xFFFFFFFE || value == 0xFFFF3CB0) {
        return flag != 0 ? 0x250AC : 0x10175;
    }
    return value;
}
}   // namespace f4m_14245fff0
