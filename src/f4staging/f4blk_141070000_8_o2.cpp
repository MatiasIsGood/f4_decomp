// src/f4staging/f4blk_141070000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141078070
namespace f4m_141078070 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d60fa8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078070(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d60fa8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078070

// @f4 0x141078120
namespace f4m_141078120 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62f28;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078120(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62f28;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078120

// @f4 0x1410781d0
namespace f4m_1410781d0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62c28;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410781d0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62c28;
        return object;
    }
    return 0;
}


}   // namespace f4m_1410781d0

// @f4 0x141078280
namespace f4m_141078280 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62928;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078280(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62928;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078280

// @f4 0x141078330
namespace f4m_141078330 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62028;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078330(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62028;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078330

// @f4 0x1410783e0
namespace f4m_1410783e0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61d28;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410783e0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61d28;
        return object;
    }
    return 0;
}


}   // namespace f4m_1410783e0

// @f4 0x141078490
namespace f4m_141078490 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62628;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078490(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62628;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078490

// @f4 0x141078540
namespace f4m_141078540 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62328;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078540(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62328;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078540

// @f4 0x1410785f0
namespace f4m_1410785f0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d60e28;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410785f0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d60e28;
        return object;
    }
    return 0;
}


}   // namespace f4m_1410785f0

// @f4 0x1410786a0
namespace f4m_1410786a0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d63828;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410786a0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d63828;
        return object;
    }
    return 0;
}


}   // namespace f4m_1410786a0

// @f4 0x141078750
namespace f4m_141078750 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d63528;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078750(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d63528;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078750

// @f4 0x141078800
namespace f4m_141078800 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61428;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078800(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61428;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078800

// @f4 0x1410788b0
namespace f4m_1410788b0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d63b28;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410788b0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d63b28;
        return object;
    }
    return 0;
}


}   // namespace f4m_1410788b0

// @f4 0x141078960
namespace f4m_141078960 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61a28;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078960(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61a28;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078960

// @f4 0x141078a10
namespace f4m_141078a10 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61728;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078a10(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61728;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078a10

// @f4 0x141078ac0
namespace f4m_141078ac0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d63228;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078ac0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d63228;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078ac0

// @f4 0x141078b70
namespace f4m_141078b70 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61128;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078b70(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61128;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078b70

// @f4 0x141078c20
namespace f4m_141078c20 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62fe8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078c20(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62fe8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078c20

// @f4 0x141078cd0
namespace f4m_141078cd0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62ce8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078cd0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62ce8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078cd0

// @f4 0x141078d80
namespace f4m_141078d80 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d629e8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078d80(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d629e8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078d80

// @f4 0x141078e30
namespace f4m_141078e30 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d620e8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078e30(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d620e8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078e30

// @f4 0x141078ee0
namespace f4m_141078ee0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61de8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078ee0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61de8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078ee0

// @f4 0x141078f90
namespace f4m_141078f90 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d626e8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141078f90(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d626e8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141078f90
