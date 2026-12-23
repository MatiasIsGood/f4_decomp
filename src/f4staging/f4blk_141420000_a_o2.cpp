// src/f4staging/f4blk_141420000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14142a030
namespace f4m_14142a030 {
extern "C" void FUN_1414251d0(void* self, const char* a, const char* b, void* fn, void* smartPointer);
extern "C" void* FUN_1426fcb40(void* typeInfo, void* pointer, int flag);
extern "C" char DAT_142dab1e8[];

struct Obj
{
    void* m_vtable;
    char m_pad20[0x20];
    void* m_typeInfo;
    char m_pad12[0x12];
    unsigned char m_flag;
};


struct Guard { Obj* p; unsigned char f; ~Guard() { p->m_flag = f; } };
struct Ref
{
    void** m_vtable;
    unsigned int m_refs;
};

// src: PC_PDB_2019 0x14142a030
Obj* FUN_14142a030(Obj* self, const char* name, const char* help, void* function, void* smartPointer)
{
    void** handle = (void**)smartPointer;
    FUN_1414251d0(self, name, help, function, smartPointer);
    self->m_vtable = DAT_142dab1e8;

    unsigned __int64 zero = 0;
    void* holder = *handle;
    void** vtable = *(void***)holder;
    void* found = (void*)zero;
    bool ok = ((bool (*)(void*, unsigned int, void**))vtable[9])(holder, 0x40, &found) != 0;

    void** infoPtr;
    if (ok)
    {
        char typeInfo[0x10];
        infoPtr = (void**)FUN_1426fcb40(typeInfo, &found, 0);
    }
    else
    {
        void* dummy = (void*)zero;
        *(int*)&dummy = 1;
        infoPtr = &dummy;
    }

    void* info = *infoPtr;
    Ref* ref = (Ref*)found;
    if (ref)
    {
        if (_InterlockedDecrement((long*)&ref->m_refs) == 0)
        {
            ((void (*)(Ref*, int))ref->m_vtable[0])(ref, 1);
        }
    }
    self->m_typeInfo = info;
    Guard guard; guard.p = self; guard.f = 1;
    return self;
}
}   // namespace f4m_14142a030

// @f4 0x14142a0d0
namespace f4m_14142a0d0 {
extern const void* const DAT_142daac78; // ??_7?$NativeLatentFunction1@VTESObjectREFR@@XM@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction1@VTESObjectREFR@@XM@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction1_14142a0d0
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction1_14142a0d0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141424d30(BSScript::TESObjectREFRLatentNativeFunction1_14142a0d0* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction1_14142a0d0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction1_14142a0d0::TESObjectREFRLatentNativeFunction1_14142a0d0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141424d30(this, name, className, callback, extra);
    vtable = &DAT_142daac78;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a0d0

// @f4 0x14142a120
namespace f4m_14142a120 {
extern const void* const DAT_142daf6c8; // ??_7?$NativeLatentFunction1@VTESObjectREFR@@XPEAV1@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction1@VTESObjectREFR@@XPEAV1@@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction1_14142a120
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction1_14142a120(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141424dd0(BSScript::TESObjectREFRLatentNativeFunction1_14142a120* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction1_14142a120::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction1_14142a120::TESObjectREFRLatentNativeFunction1_14142a120(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141424dd0(this, name, className, callback, extra);
    vtable = &DAT_142daf6c8;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a120

// @f4 0x14142a170
namespace f4m_14142a170 {
extern const void* const DAT_142daaeb8; // ??_7?$NativeLatentFunction1@VTESObjectREFR@@X_N@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction1@VTESObjectREFR@@X_N@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction1_14142a170
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction1_14142a170(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1414251d0(BSScript::TESObjectREFRLatentNativeFunction1_14142a170* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction1_14142a170::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction1_14142a170::TESObjectREFRLatentNativeFunction1_14142a170(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1414251d0(this, name, className, callback, extra);
    vtable = &DAT_142daaeb8;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a170

// @f4 0x14142a1c0
namespace f4m_14142a1c0 {
extern const void* const DAT_142db0c98; // BSScript::NativeLatentFunction1<TESObjectREFR, bool, const BSFixedString&> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<TESObjectREFR, bool, const BSFixedString&>: a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction1
{
public: // members
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141424c90(BSScript::TESObjectREFRLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<TESObjectREFR, bool, const BSFixedString&> vtable); bool is script type 5
TESObjectREFRLatentNativeFunction1::TESObjectREFRLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141424c90(this, name, className, callback, extra);
    vtable = &DAT_142db0c98;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a1c0

// @f4 0x14142a210
namespace f4m_14142a210 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void FUN_141427610(void* self, const char* a, const char* b, void* fn, void* smartPointer);
extern "C" void* FUN_1426fcb40(void* typeInfo, void* pointer, int flag);
extern "C" char DAT_142dab378[];

struct Obj
{
    void* m_vtable;
    char m_pad20[0x20];
    void* m_typeInfo;
    char m_pad12[0x12];
    unsigned char m_flag;
};


struct Guard { Obj* p; unsigned char f; ~Guard() { p->m_flag = f; } };
struct Ref
{
    void** m_vtable;
    unsigned int m_refs;
};

// src: PC_PDB_2019 0x14142a030
// BSScript::NativeLatentFunction2<TESObjectREFR,TESObjectREFR * __ptr64,TESForm * __ptr64,unsigned int>::NativeLatentFunction2<TESObjectREFR,TESObjectREFR * __ptr in the 2019 PC symbols; placeholder name kept (template: BSScript::NativeLatentFunction2<TESObjectREFR,TESObjectREFR * __ptr64,TESForm * __ptr64,unsigned int>::NativeL)
Obj* FUN_14142a210(Obj* self, const char* name, const char* help, void* function, void* smartPointer)
{
    void** handle = (void**)smartPointer;
    FUN_141427610(self, name, help, function, smartPointer);
    self->m_vtable = DAT_142dab378;

    unsigned __int64 zero = 0;
    void* holder = *handle;
    void** vtable = *(void***)holder;
    void* found = (void*)zero;
    bool ok = ((bool (*)(void*, unsigned int, void**))vtable[9])(holder, 0x40, &found) != 0;

    void** infoPtr;
    if (ok)
    {
        char typeInfo[0x10];
        infoPtr = (void**)FUN_1426fcb40(typeInfo, &found, 0);
    }
    else
    {
        void* dummy = (void*)zero;
        *(int*)&dummy = 1;
        infoPtr = &dummy;
    }

    void* info = *infoPtr;
    Ref* ref = (Ref*)found;
    if (ref)
    {
        if (_InterlockedDecrement((long*)&ref->m_refs) == 0)
        {
            ((void (*)(Ref*, int))ref->m_vtable[0])(ref, 1);
        }
    }
    self->m_typeInfo = info;
    Guard guard; guard.p = self; guard.f = 1;
    return self;
}
}   // namespace f4m_14142a210

// @f4 0x14142a2b0
namespace f4m_14142a2b0 {
extern const void* const DAT_142db04b8; // ??_7?$NativeLatentFunction2@VTESObjectREFR@@XI_N@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction2@VTESObjectREFR@@XI_N@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction2_14142a2b0
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction2_14142a2b0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141427430(BSScript::TESObjectREFRLatentNativeFunction2_14142a2b0* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction2_14142a2b0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction2_14142a2b0::TESObjectREFRLatentNativeFunction2_14142a2b0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141427430(this, name, className, callback, extra);
    vtable = &DAT_142db04b8;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a2b0

// @f4 0x14142a300
namespace f4m_14142a300 {
extern const void* const DAT_142dae628; // BSScript::NativeLatentFunction2<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&>: a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction2
{
public: // members
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141427370(BSScript::TESObjectREFRLatentNativeFunction2* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction2::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&> vtable); bool is script type 5
TESObjectREFRLatentNativeFunction2::TESObjectREFRLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141427370(this, name, className, callback, extra);
    vtable = &DAT_142dae628;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a300

// @f4 0x14142a350
namespace f4m_14142a350 {
extern const void* const DAT_142dafd38; // ??_7?$NativeLatentFunction3@VRefrOrInventoryObj@GameScript@@XMMM@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<GameScript::RefrOrInventoryObj, void, ...> (vtable ??_7?$NativeLatentFunction3@VRefrOrInventoryObj@GameScript@@XMMM@BSScript@@6B@): a latent native member function of GameScript::RefrOrInventoryObj.
class RefrOrInventoryObjLatentNativeFunction3_14142a350
{
public:
    typedef void* Callback;

    RefrOrInventoryObjLatentNativeFunction3_14142a350(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141427a80(BSScript::RefrOrInventoryObjLatentNativeFunction3_14142a350* function, const char* name, const char* className,
                   BSScript::RefrOrInventoryObjLatentNativeFunction3_14142a350::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<GameScript::RefrOrInventoryObj, void, ...> vtable); void is script type 0
RefrOrInventoryObjLatentNativeFunction3_14142a350::RefrOrInventoryObjLatentNativeFunction3_14142a350(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141427a80(this, name, className, callback, extra);
    vtable = &DAT_142dafd38;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a350

// @f4 0x14142a3a0
namespace f4m_14142a3a0 {
extern const void* const DAT_142dadde8; // ??_7?$NativeLatentFunction3@VRefrOrInventoryObj@GameScript@@XPEAVTESObjectREFR@@AEBVBSFixedString@@AEBV4@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<GameScript::RefrOrInventoryObj, void, ...> (vtable ??_7?$NativeLatentFunction3@VRefrOrInventoryObj@GameScript@@XPEAVTESObjectREFR@@AEBVBSFixedString@@AEBV4@@BSScript@@6B@): a latent native member function of GameScript::RefrOrInventoryObj.
class RefrOrInventoryObjLatentNativeFunction3_14142a3a0
{
public:
    typedef void* Callback;

    RefrOrInventoryObjLatentNativeFunction3_14142a3a0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141427b50(BSScript::RefrOrInventoryObjLatentNativeFunction3_14142a3a0* function, const char* name, const char* className,
                   BSScript::RefrOrInventoryObjLatentNativeFunction3_14142a3a0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<GameScript::RefrOrInventoryObj, void, ...> vtable); void is script type 0
RefrOrInventoryObjLatentNativeFunction3_14142a3a0::RefrOrInventoryObjLatentNativeFunction3_14142a3a0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141427b50(this, name, className, callback, extra);
    vtable = &DAT_142dadde8;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a3a0

// @f4 0x14142a490
namespace f4m_14142a490 {
extern const void* const DAT_142daef48; // ??_7?$NativeLatentFunction3@VTESObjectREFR@@XPEAVBGSComponent@@I_N@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction3@VTESObjectREFR@@XPEAVBGSComponent@@I_N@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction3_14142a490
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction3_14142a490(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1414280e0(BSScript::TESObjectREFRLatentNativeFunction3_14142a490* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction3_14142a490::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction3_14142a490::TESObjectREFRLatentNativeFunction3_14142a490(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1414280e0(this, name, className, callback, extra);
    vtable = &DAT_142daef48;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a490

// @f4 0x14142a4e0
namespace f4m_14142a4e0 {
extern const void* const DAT_142da9c18; // ??_7?$NativeLatentFunction3@VTESObjectREFR@@XVFormOrInventoryObj@GameScript@@I_N@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction3@VTESObjectREFR@@XVFormOrInventoryObj@GameScript@@I_N@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction3_14142a4e0
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction3_14142a4e0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1414283f0(BSScript::TESObjectREFRLatentNativeFunction3_14142a4e0* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction3_14142a4e0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction3_14142a4e0::TESObjectREFRLatentNativeFunction3_14142a4e0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1414283f0(this, name, className, callback, extra);
    vtable = &DAT_142da9c18;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a4e0

// @f4 0x14142a530
namespace f4m_14142a530 {
extern const void* const DAT_142daa0d8; // ??_7?$NativeLatentFunction4@VTESObjectREFR@@XMMMM@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction4<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction4@VTESObjectREFR@@XMMMM@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction4_14142a530
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction4_14142a530(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

// The NativeFunction4<TESObjectREFR, bool, float, float, float, float> base constructor (named in the map); bound by
// address because the call passes the latent return type as a fifth argument.
void FUN_141428a40(BSScript::TESObjectREFRLatentNativeFunction4_14142a530* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction4_14142a530::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction4<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction4_14142a530::TESObjectREFRLatentNativeFunction4_14142a530(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141428a40(this, name, className, callback, extra);
    vtable = &DAT_142daa0d8;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a530

// @f4 0x14142a580
namespace f4m_14142a580 {
extern const void* const DAT_142daf288; // ??_7?$NativeLatentFunction4@VTESObjectREFR@@XPEAVTESForm@@I_NPEAV1@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction4<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction4@VTESObjectREFR@@XPEAVTESForm@@I_NPEAV1@@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction4_14142a580
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction4_14142a580(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141428b30(BSScript::TESObjectREFRLatentNativeFunction4_14142a580* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction4_14142a580::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction4<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction4_14142a580::TESObjectREFRLatentNativeFunction4_14142a580(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141428b30(this, name, className, callback, extra);
    vtable = &DAT_142daf288;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a580

// @f4 0x14142a5d0
namespace f4m_14142a5d0 {
extern const void* const DAT_142daf108; // ??_7?$NativeLatentFunction4@VTESObjectREFR@@XVFormOrInventoryObj@GameScript@@H_NPEAV1@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction4<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction4@VTESObjectREFR@@XVFormOrInventoryObj@GameScript@@H_NPEAV1@@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction4_14142a5d0
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction4_14142a5d0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141428cc0(BSScript::TESObjectREFRLatentNativeFunction4_14142a5d0* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction4_14142a5d0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction4<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction4_14142a5d0::TESObjectREFRLatentNativeFunction4_14142a5d0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141428cc0(this, name, className, callback, extra);
    vtable = &DAT_142daf108;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a5d0

// @f4 0x14142a620
namespace f4m_14142a620 {
namespace GameScript { class RefrOrInventoryObj; }

namespace BSScript
{
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct StaticFunctionTag;

    // Stand-in for the latent-function base class; its constructor is FUN_141428ff0.
    class NativeLatentFunctionBase_FUN_141428ff0
    {
    public:
        NativeLatentFunctionBase_FUN_141428ff0(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunctionBase_FUN_141428ff0();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        char pad30[0x10];
        bool flag;                   // 0x40
        char pad41;
        bool latent;                 // 0x42
    };

    // src: RTTI (vtable ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@AEBVBSFixedString@@I@BSScript@@6B@)
    template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
    class NativeLatentFunction5 : public NativeLatentFunctionBase_FUN_141428ff0
    {
    public:
        NativeLatentFunction5(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunction5();
    };
}

template <>
BSScript::NativeLatentFunction5<GameScript::RefrOrInventoryObj, void, GameScript::RefrOrInventoryObj, float, float, float, bool>::NativeLatentFunction5(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra)
    : NativeLatentFunctionBase_FUN_141428ff0(name, className, parameterCount, extra)
{
    extra = TypeInfo(0);
    returnType = extra;
    bool* l = &latent;
    *l = true;
}
}   // namespace f4m_14142a620

// @f4 0x14142a670
namespace f4m_14142a670 {
extern const void* const DAT_142daea48; // BSScript::NativeLatentFunction5<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&, TESObjectREFR*, const BSFixedString&, const BSFixedString&> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction5<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&, TESObjectREFR*, const BSFixedString&, const BSFixedString&>: a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction5
{
public: // members
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction5(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141429480(BSScript::TESObjectREFRLatentNativeFunction5* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction5::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction5<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&, TESObjectREFR*, const BSFixedString&, const BSFixedString&> vtable); bool is script type 5
TESObjectREFRLatentNativeFunction5::TESObjectREFRLatentNativeFunction5(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141429480(this, name, className, callback, extra);
    vtable = &DAT_142daea48;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14142a670

// @f4 0x14142a880
namespace f4m_14142a880 {
void FUN_141b41d70(void*);
void* FUN_14142a880(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14142a880

// @f4 0x14142a8b0
namespace f4m_14142a8b0 {
void FUN_141b41d70(void*);
void* FUN_14142a8b0(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14142a8b0

// @f4 0x14142a8f0
namespace f4m_14142a8f0 {
void FUN_141446070(void* apThis);

void* FUN_14142a8f0(void* apThis)
{
	FUN_141446070(apThis);
	return apThis;
}
}   // namespace f4m_14142a8f0

// @f4 0x14142ace0
namespace f4m_14142ace0 {
extern uint8_t DAT_142da75d8[];
extern uint64_t DAT_145b5b6d8;
void FUN_140411410(uint64_t, uint64_t);
void FUN_1413ffdd0(uint64_t, uint64_t);

uint64_t *
FUN_14142ace0(uint64_t *argument1,int64_t argument2,char argument3,char argument4,int64_t argument5,
             uint32_t argument6)

{
  *(uint32_t *)(argument1 + 1) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xc) = argument6;
  *argument1 = (uint64_t)DAT_142da75d8;
  argument1[2] = argument5;
  if (argument5 != 0) {
        _InterlockedIncrement((long *)((int *)(argument5 + 8)));
  }
  FUN_140411410((uint64_t)(argument2),(uint64_t)(argument1 + 4));
  *(uint8_t *)((int64_t)argument1 + 0x24) = 4;
  if (argument3 != '\0') {
    *(uint8_t *)((int64_t)argument1 + 0x24) = 5;
  }
  if (argument4 != '\0') {
    *(uint8_t *)((int64_t)argument1 + 0x24) = *(uint8_t *)((int64_t)argument1 + 0x24) | 2;
  }
  argument1[3] = DAT_145b5b6d8;
  FUN_1413ffdd0((uint64_t)(*(uint32_t *)(argument2 + 0x14)),(uint64_t)(1));
  return argument1;
}
}   // namespace f4m_14142ace0
