// src/f4staging/f4blk_1427a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1427a2080
namespace f4m_1427a2080 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_141b41e60(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void FUN_1427a2080(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1427a2080

// @f4 0x1427a2300
namespace f4m_1427a2300 {
extern "C" void FUN_1427a6850(void* self);
extern "C" void FUN_141b14580(void* a1, void* a2);
extern "C" void FUN_141b41e60(void* self);

struct Cls_1427a2300 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Entry_1427a2300 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void FUN_1427a2300(Cls_1427a2300* self, void* a2, uint8_t a3)
{
    Entry_1427a2300* rbx = static_cast<Entry_1427a2300*>(self->unk20);
    uint32_t r14d = 0;
    uint8_t r15b = a3;
    if (rbx != nullptr) {
        uint32_t edi = self->unk04;
        if (edi != 0) {
            do {
                --edi;
                if (rbx->unk10 != nullptr) {
                    void* rbp = rbx->unk08;
                    if (rbp != nullptr) {
                        FUN_1427a6850(reinterpret_cast<uint8_t*>(rbp) + 8);
                        void* a1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbp) - 8);
                        FUN_141b14580(a1, reinterpret_cast<uint8_t*>(rbp) - 8);
                    }
                    rbx->unk10 = nullptr;
                    FUN_141b41e60(rbx);
                }
                rbx = reinterpret_cast<Entry_1427a2300*>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
            } while (edi != 0);
        }
        if (r15b != 0) {
            FUN_141b14580(self->unk18, self->unk20);
            self->unk04 = r14d;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14d;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace f4m_1427a2300

// @f4 0x1427a23b0
namespace f4m_1427a23b0 {
extern char DAT_1430834c0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a23b0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430834c0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a23b0

// @f4 0x1427a2430
namespace f4m_1427a2430 {
extern char DAT_143083328;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2430(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083328;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2430

// @f4 0x1427a24b0
namespace f4m_1427a24b0 {
extern char DAT_143083358;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a24b0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083358;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a24b0

// @f4 0x1427a2530
namespace f4m_1427a2530 {
extern char DAT_1430832f8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2530(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430832f8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2530

// @f4 0x1427a25b0
namespace f4m_1427a25b0 {
extern char DAT_143083280;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a25b0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083280;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a25b0

// @f4 0x1427a2630
namespace f4m_1427a2630 {
extern char DAT_1430832c8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2630(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430832c8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2630

// @f4 0x1427a26b0
namespace f4m_1427a26b0 {
extern char DAT_143083418;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a26b0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083418;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a26b0

// @f4 0x1427a2730
namespace f4m_1427a2730 {
struct ScriptErrorLogger;
struct ErrorDetails;

struct FixedString
{
    const void* entry;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorDetails* details;
    FixedString message;
};

extern const void* const DAT_143083388[];

void FUN_14270a120(CachedErrorMessage*);
void FUN_141b41ca0(FixedString*);
void FUN_14270a8f0(ScriptErrorLogger*, CachedErrorMessage*, uint32_t severity);
void FUN_141b41e60(FixedString*);
void FUN_14270a140(CachedErrorMessage*);

void FUN_1427a2730(ScriptErrorLogger* logger, const ErrorDetails* details, uint32_t severity)
{
    CachedErrorMessage error;
    FUN_14270a120(&error);
    error.dispatch = DAT_143083388;
    error.details = details;
    FUN_141b41ca0(&error.message);

    FUN_14270a8f0(logger, &error, severity);

    FUN_141b41e60(&error.message);
    FUN_14270a140(&error);
}
}   // namespace f4m_1427a2730

// @f4 0x1427a27b0
namespace f4m_1427a27b0 {
extern char DAT_143083268;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a27b0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083268;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a27b0

// @f4 0x1427a2830
namespace f4m_1427a2830 {
extern char DAT_143083298;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2830(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083298;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2830

// @f4 0x1427a28b0
namespace f4m_1427a28b0 {
extern char DAT_143083340;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a28b0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083340;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a28b0

// @f4 0x1427a2930
namespace f4m_1427a2930 {
extern char DAT_143083460;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2930(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083460;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2930

// @f4 0x1427a29b0
namespace f4m_1427a29b0 {
// Pooled string handle held by a cached error message.
struct CachedString {
    const char* data;
};

// BSScript::Internal::CachedErrorMessageImpl<lambda> (src: RTTI): the error text is
// produced on demand by the captured lambda and cached in the string.
struct CachedErrorMessageImpl {
    const void* const* vtable;
    const void* capture;
    CachedString message;
};

// CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007> vtable (src: RTTI)
extern const void* DAT_143083370[];

void FUN_14270a120(CachedErrorMessageImpl* object);
void FUN_14270a140(CachedErrorMessageImpl* object);
void FUN_141b41ca0(CachedString* string);
void FUN_141b41e60(CachedString* string);

struct ErrorLog {
    void FUN_14270a8f0(CachedErrorMessageImpl* error, uint32_t severity);
    void FUN_1427a29b0(const void* capture, uint32_t severity);
};

// Builds a lazily formatted error message on the stack, logs it, then destroys it.
void ErrorLog::FUN_1427a29b0(const void* capture, uint32_t severity)
{
    CachedErrorMessageImpl error;
    FUN_14270a120(&error);
    error.vtable = DAT_143083370;
    error.capture = capture;
    FUN_141b41ca0(&error.message);
    FUN_14270a8f0(&error, severity);
    FUN_141b41e60(&error.message);
    FUN_14270a140(&error);
}
}   // namespace f4m_1427a29b0

// @f4 0x1427a2a30
namespace f4m_1427a2a30 {
extern char DAT_1430833d0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2a30(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430833d0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2a30

// @f4 0x1427a2ab0
namespace f4m_1427a2ab0 {
extern char DAT_143083400;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2ab0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083400;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2ab0

// @f4 0x1427a2b30
namespace f4m_1427a2b30 {
extern char DAT_1430833b8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2b30(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430833b8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2b30

// @f4 0x1427a2bb0
namespace f4m_1427a2bb0 {
extern char DAT_1430832e0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2bb0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430832e0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2bb0

// @f4 0x1427a2c30
namespace f4m_1427a2c30 {
extern char DAT_1430834a8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2c30(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430834a8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2c30

// @f4 0x1427a2cb0
namespace f4m_1427a2cb0 {
extern char DAT_1430832b0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2cb0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430832b0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2cb0

// @f4 0x1427a2d30
namespace f4m_1427a2d30 {
extern char DAT_1430833e8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2d30(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430833e8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2d30

// @f4 0x1427a2db0
namespace f4m_1427a2db0 {
extern char DAT_143083448;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2db0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083448;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2db0

// @f4 0x1427a2e30
namespace f4m_1427a2e30 {
extern char DAT_143083310;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2e30(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083310;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2e30

// @f4 0x1427a2eb0
namespace f4m_1427a2eb0 {
extern char DAT_143083478;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2eb0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083478;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2eb0

// @f4 0x1427a2f30
namespace f4m_1427a2f30 {
extern char DAT_143083430;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a2f30(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143083430;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a2f30

// @f4 0x1427a2fb0
namespace f4m_1427a2fb0 {
// BSScript::ErrorLogger::PostError<<lambda_e8d4e30e0e52d536051cc32bac3eeaca>>  // src: PDB 1.10.155
void FUN_1427a2fb0();

extern const unsigned char DAT_1430834d8[];

// BSScript::ICachedErrorMessage::ICachedErrorMessage  // src: PDB 1.10.155
extern void FUN_14270a120(void* obj);
// BSFixedString::BSFixedString  // src: PDB 1.10.155
extern void FUN_141b41ca0(void* obj);
// BSScript::ErrorLogger::PostCachedError  // src: PDB 1.10.155
extern void FUN_14270a8f0(void* self, void* error, int severity);
// BSFixedString::~BSFixedString  // src: PDB 1.10.155
extern void FUN_141b41e60(void* obj);
// BSScript::ICachedErrorMessage::~ICachedErrorMessage  // src: PDB 1.10.155
extern void FUN_14270a140(void* obj);

// Lambda captured by LinkerProcessor::AddFunction  // src: PDB 1.10.155
struct AddFunctionFunctor
{
    const BSFixedString* sname;
    const BSFixedString* sstateName;
    void* arObjectTypeInfo;
};

// BSScript::Internal::CachedErrorMessageImpl<lambda>  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const unsigned char* vftable;
    const AddFunctionFunctor* functor;
    BSFixedString cachedValue;
};

void FUN_1427a2fb0(void* self, const AddFunctionFunctor* functor, int severity)
{
    CachedErrorMessage error;
    FUN_14270a120(&error);
    error.functor = functor;
    error.vftable = DAT_1430834d8;
    FUN_141b41ca0(&error.cachedValue);
    FUN_14270a8f0(self, &error, severity);
    FUN_141b41e60(&error.cachedValue);
    FUN_14270a140(&error);
}
}   // namespace f4m_1427a2fb0
