// src/f4staging/f4blk_141050000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14105b080
namespace f4m_14105b080 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d61ea8;
extern char DAT_142d61f68;
extern char DAT_142d62028;
extern char DAT_142d620e8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105b080(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61ea8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61f68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62028;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d620e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105b080

// @f4 0x14105b230
namespace f4m_14105b230 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d61ba8;
extern char DAT_142d61c68;
extern char DAT_142d61d28;
extern char DAT_142d61de8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105b230(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61ba8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61c68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61d28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61de8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105b230

// @f4 0x14105b3e0
namespace f4m_14105b3e0 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d624a8;
extern char DAT_142d62568;
extern char DAT_142d62628;
extern char DAT_142d626e8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105b3e0(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d624a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62568;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62628;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d626e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105b3e0

// @f4 0x14105b590
namespace f4m_14105b590 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d621a8;
extern char DAT_142d62268;
extern char DAT_142d62328;
extern char DAT_142d623e8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105b590(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d621a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62268;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62328;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d623e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105b590

// @f4 0x14105b740
namespace f4m_14105b740 {

struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d60ca8;
extern char DAT_142d60d68;
extern char DAT_142d60e28;
extern char DAT_142d60ee8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105b740(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d60ca8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d60d68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d60e28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d60ee8;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace f4m_14105b740

// @f4 0x14105b8f0
namespace f4m_14105b8f0 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d636a8;
extern char DAT_142d63768;
extern char DAT_142d63828;
extern char DAT_142d638e8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105b8f0(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d636a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d63768;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d63828;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d638e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105b8f0

// @f4 0x14105baa0
namespace f4m_14105baa0 {

struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d633a8;
extern char DAT_142d63468;
extern char DAT_142d63528;
extern char DAT_142d635e8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105baa0(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d633a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d63468;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d63528;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d635e8;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace f4m_14105baa0

// @f4 0x14105bc50
namespace f4m_14105bc50 {

struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d612a8;
extern char DAT_142d61368;
extern char DAT_142d61428;
extern char DAT_142d614e8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105bc50(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d612a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61368;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61428;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d614e8;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace f4m_14105bc50

// @f4 0x14105be00
namespace f4m_14105be00 {

struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d639a8;
extern char DAT_142d63a68;
extern char DAT_142d63b28;
extern char DAT_142d63be8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105be00(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d639a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d63a68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d63b28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d63be8;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace f4m_14105be00

// @f4 0x14105bfb0
namespace f4m_14105bfb0 {

struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d618a8;
extern char DAT_142d61968;
extern char DAT_142d61a28;
extern char DAT_142d61ae8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105bfb0(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d618a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61968;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61a28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61ae8;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace f4m_14105bfb0
