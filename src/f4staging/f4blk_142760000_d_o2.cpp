// src/f4staging/f4blk_142760000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x14276d010
namespace f4m_14276d010 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300_14276d010(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14276d010

// @f4 0x14276d080
namespace f4m_14276d080 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14276d080(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14276d080

// @f4 0x14276d6b0
namespace f4m_14276d6b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_14276d6b0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_14276d6b0

// @f4 0x14276d6c0
namespace f4m_14276d6c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_14276d6c0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14276d6c0

// @f4 0x14276d6d0
namespace f4m_14276d6d0 {
extern char DAT_14671ea50;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14276d6d0() const;
};

const void* BGSProcedureRangeExecState::FUN_14276d6d0() const
{
    return &DAT_14671ea50;
}
}   // namespace f4m_14276d6d0

// @f4 0x14276d6e0
namespace f4m_14276d6e0 {
// An eight-byte value returned through memory.
struct Value_14276d6e0
{
    Value_14276d6e0(const Value_14276d6e0& other) : value(other.value) {}

    uint64_t value;
};

struct Object_14276d6e0
{
    Value_14276d6e0 FUN_14276d6e0() const;

    uint8_t unk00[0x20];
    Value_14276d6e0 value; // 0x20
};

// Returns a copy of the value.
Value_14276d6e0 Object_14276d6e0::FUN_14276d6e0() const
{
    return value;
}
}   // namespace f4m_14276d6e0

// @f4 0x14276d700
namespace f4m_14276d700 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetParamCount(const AutoPropGetFunction*)
{
    return 0;
}
}
}
}   // namespace f4m_14276d700

// @f4 0x14276d710
namespace f4m_14276d710 {
// The C runtime's exit-handler registration; used to destroy a static object.
extern "C" int FUN_142936bcc(void (__cdecl* function)(void));

// An 8-byte script value: a 4-byte type tag and the payload behind it.
// src: reasoned name (BSScript value)
struct BSScriptVariable {
    union {
        uint64_t typeAndFlags;   // +0x00  the whole tag, padding included
        struct {
            uint32_t type;   // +0x00  value type plus flag bits
            uint32_t pad;    // +0x04
        };
    };

    // An unset value.
    BSScriptVariable() : typeAndFlags(0) { type = 0; }
};

// Builds a fixed string from a literal.  src: reasoned name
extern "C" void FUN_141b41d40(BSFixedString* self, const char* name);

// Assigns a fixed string, keeping the interned entry alive.  src: reasoned name
extern "C" BSFixedString* FUN_141b41ed0(BSFixedString* self, const BSFixedString* other);

// The one-time empty name, its construction flag and the destructor the exit handler runs.
extern "C" BSFixedString DAT_1458d4170;
extern "C" uint32_t DAT_1458d4178;
extern "C" char DAT_142b57d10;

namespace BSScript {
namespace Internal {

// The automatic property getter of a script object.  src: RTTI
class AutoPropGetFunction {
public:
    // Virtual function slot 6.  src: RTTI
    void GetParam(uint32_t index, BSFixedString* name, BSScriptVariable* value) const;
};

// A property getter declares no parameters, so the caller's slots are filled
// with the shared empty name and an unset value and nothing is reported.
// src: reasoned name (the setter twin's slot reports its single argument)
void AutoPropGetFunction::GetParam(uint32_t index, BSFixedString* name, BSScriptVariable* value) const
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(reinterpret_cast<void (__cdecl*)(void)>(&DAT_142b57d10));
    }
    FUN_141b41ed0(name, &DAT_1458d4170);
    *value = BSScriptVariable();
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace f4m_14276d710

// @f4 0x14276d790
namespace f4m_14276d790 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetStackFrameSize(const AutoPropGetFunction*)
{
    return 0;
}
}
}
}   // namespace f4m_14276d790

// @f4 0x14276d7a0
namespace f4m_14276d7a0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const AutoPropGetFunction*)
{
    return true;
}
}
}
}   // namespace f4m_14276d7a0

// @f4 0x14276d7b0
namespace f4m_14276d7b0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsStatic(const AutoPropGetFunction*)
{
    return false;
}
}
}
}   // namespace f4m_14276d7b0

// @f4 0x14276d7c0
namespace f4m_14276d7c0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const AutoPropGetFunction*)
{
    return false;
}
}
}
}   // namespace f4m_14276d7c0

// @f4 0x14276d7d0
namespace f4m_14276d7d0 {
namespace BSScript {
namespace Internal { class AutoPropGetFunction; }
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

// src: RTTI and the modding community virtual interface.
IFunction::FunctionType GetFunctionType(const Internal::AutoPropGetFunction*)
{
    return IFunction::FunctionType::kPropertyGetter;
}
}
}   // namespace f4m_14276d7d0

// @f4 0x14276d7e0
namespace f4m_14276d7e0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetUserFlags(const AutoPropGetFunction*)
{
    return 0;
}
}
}
}   // namespace f4m_14276d7e0

// @f4 0x14276d7f0
namespace f4m_14276d7f0 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_14276d7f0()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_14276d7f0

// @f4 0x14276d850
namespace f4m_14276d850 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;
}
}

void FUN_14276d850(BSScript::Internal::AutoPropGetFunction*)
{
}
}   // namespace f4m_14276d850

// @f4 0x14276da30
namespace f4m_14276da30 {
extern char DAT_14671ea78;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14276da30() const;
};

const void* BGSProcedureRangeExecState::FUN_14276da30() const
{
    return &DAT_14671ea78;
}
}   // namespace f4m_14276da30

// @f4 0x14276da40
namespace f4m_14276da40 {
// Clears the result and returns false.
bool FUN_14276da40(void* unk1, void* unk2, float* result)
{
    *result = 0.0f;
    return false;
}
}   // namespace f4m_14276da40

// @f4 0x14276da50
namespace f4m_14276da50 {
extern const char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern uint32_t DAT_1458d4178;

void FUN_141b41d40(void*, const char*);
void FUN_141b41ed0(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b57d10();

uint8_t FUN_14276da50(void*, void*, void* object)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(object, DAT_1458d4170);
    return 0;
}
}   // namespace f4m_14276da50

// @f4 0x14276dab0
namespace f4m_14276dab0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanBeCalledFromTasklets(const AutoPropGetFunction*)
{
    return true;
}
}
}
}   // namespace f4m_14276dab0

// @f4 0x14276dac0
namespace f4m_14276dac0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;
}
}

void FUN_14276dac0(BSScript::Internal::AutoPropGetFunction*)
{
}
}   // namespace f4m_14276dac0

// @f4 0x14276dad0
namespace f4m_14276dad0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_14276dad0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_14276dad0

// @f4 0x14276dae0
namespace f4m_14276dae0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_14276dae0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14276dae0

// @f4 0x14276daf0
namespace f4m_14276daf0 {
extern char DAT_14671ea50;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14276daf0() const;
};

const void* BGSProcedureRangeExecState::FUN_14276daf0() const
{
    return &DAT_14671ea50;
}
}   // namespace f4m_14276daf0

// @f4 0x14276db00
namespace f4m_14276db00 {
// src: REASONED clears the selected fields in the output object.
uint8_t* ClearOutputFieldsAt0And0(const void*, uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    return fields;
}
}   // namespace f4m_14276db00

// @f4 0x14276db20
namespace f4m_14276db20 {
namespace BSScript {
namespace Internal { class AutoPropSetFunction; }

// src: RTTI and the modding community virtual interface.
uint32_t GetParamCount(const Internal::AutoPropSetFunction*)
{
    return 1;
}
}
}   // namespace f4m_14276db20

// @f4 0x14276db30
namespace f4m_14276db30 {
extern "C" {
void FUN_141b41ed0(void* dest, const void* src);
void FUN_141b41d40(void* dest, const void* src);
void FUN_142936bcc(void* arg);
extern char DAT_14671ea80[];
extern char DAT_142c4bb83[];
extern char DAT_1458d4170[];
extern unsigned int DAT_1458d4178;
extern char DAT_142b57d10[];
}

namespace BSScript { namespace Internal {

struct AutoPropSetFunction {
    char unk00[0x20];
    unsigned __int64 value;

    // Invoke the auto-property setter. src: RTTI vtable of AutoPropSetFunction, slot 6.
    void Invoke(int switchVal, void* dest, unsigned __int64* out);
};

} }

void BSScript::Internal::AutoPropSetFunction::Invoke(int switchVal, void* dest, unsigned __int64* out)
{
    if (!switchVal) {
        FUN_141b41ed0(dest, DAT_14671ea80);
        *out = this->value;
        return;
    }
    unsigned int guard = DAT_1458d4178;
    if (!(guard & 1)) {
        DAT_1458d4178 = guard | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    FUN_141b41ed0(dest, DAT_1458d4170);
    union { unsigned __int64 value; unsigned int tag; } result;
    result.value = 0;
    result.tag = 0;
    *out = result.value;
}
}   // namespace f4m_14276db30

// @f4 0x14276dbe0
namespace f4m_14276dbe0 {
namespace BSScript {
namespace Internal { class AutoPropSetFunction; }

// src: RTTI and the modding community virtual interface.
uint32_t GetStackFrameSize(const Internal::AutoPropSetFunction*)
{
    return 1;
}
}
}   // namespace f4m_14276dbe0

// @f4 0x14276dbf0
namespace f4m_14276dbf0 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const AutoPropSetFunction*)
{
    return true;
}
}
}
}   // namespace f4m_14276dbf0

// @f4 0x14276dc00
namespace f4m_14276dc00 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsStatic(const AutoPropSetFunction*)
{
    return false;
}
}
}
}   // namespace f4m_14276dc00

// @f4 0x14276dc10
namespace f4m_14276dc10 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const AutoPropSetFunction*)
{
    return false;
}
}
}
}   // namespace f4m_14276dc10

// @f4 0x14276dc20
namespace f4m_14276dc20 {
namespace BSScript {
namespace Internal { class AutoPropSetFunction; }
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

// src: RTTI and the modding community virtual interface.
IFunction::FunctionType GetFunctionType(const Internal::AutoPropSetFunction*)
{
    return IFunction::FunctionType::kPropertySetter;
}
}
}   // namespace f4m_14276dc20

// @f4 0x14276dc30
namespace f4m_14276dc30 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetUserFlags(const AutoPropSetFunction*)
{
    return 0;
}
}
}
}   // namespace f4m_14276dc30

// @f4 0x14276dc40
namespace f4m_14276dc40 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_14276dc40()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_14276dc40

// @f4 0x14276dca0
namespace f4m_14276dca0 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;
}
}

void FUN_14276dca0(BSScript::Internal::AutoPropSetFunction*)
{
}
}   // namespace f4m_14276dca0

// @f4 0x14276de90
namespace f4m_14276de90 {
extern char DAT_14671ea78;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14276de90() const;
};

const void* BGSProcedureRangeExecState::FUN_14276de90() const
{
    return &DAT_14671ea78;
}
}   // namespace f4m_14276de90

// @f4 0x14276dea0
namespace f4m_14276dea0 {
// Clears the result and returns false.
bool FUN_14276dea0(void* unk1, void* unk2, float* result)
{
    *result = 0.0f;
    return false;
}
}   // namespace f4m_14276dea0

// @f4 0x14276deb0
namespace f4m_14276deb0 {
struct Object_14276deb0
{
    uint8_t unk00[0x10]; 
};

extern "C" {
extern Object_14276deb0 DAT_14671ea80;
extern Object_14276deb0 DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern uint8_t DAT_142b57d10;
extern uint32_t DAT_1458d4178;

void FUN_141b41d40(Object_14276deb0* self, const char* text);
void FUN_142936bcc(void* object);
void FUN_141b41ed0(void* target, const Object_14276deb0* name);
}

bool FUN_14276deb0(void* context, uint32_t flag, void* target)
{
    bool result = flag != 0;
    if (result)
    {
        FUN_141b41ed0(target, &DAT_14671ea80);
    }
    else
    {
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
        FUN_141b41ed0(target, &DAT_1458d4170);
    }
    return result;
}
}   // namespace f4m_14276deb0

// @f4 0x14276df40
namespace f4m_14276df40 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanBeCalledFromTasklets(const AutoPropSetFunction*)
{
    return true;
}
}
}
}   // namespace f4m_14276df40

// @f4 0x14276df50
namespace f4m_14276df50 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;
}
}

void FUN_14276df50(BSScript::Internal::AutoPropSetFunction*)
{
}
}   // namespace f4m_14276df50

// @f4 0x14276df60
namespace f4m_14276df60 {
// src: PC_PDB_2019 0x14276df60 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSFixedString;
namespace BSScript { class TypeInfo; }

extern char DAT_14307fc28[];

void* FUN_141b41d70(void* self, BSFixedString const&);

namespace BSScript {
namespace Internal {
class AutoPropGetFunction
{
public:
    AutoPropGetFunction(BSFixedString const&, BSFixedString const&, BSScript::TypeInfo const&, unsigned int);

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint8_t sObjName[0x8];   // 10 BSFixedString
    uint8_t sPropName[0x8];   // 18 BSFixedString
    struct { uint64_t unk00; } kRetType;   // 20 BSScript::TypeInfo
    unsigned int uiVarIndex;   // 28
};
}
}


BSScript::Internal::AutoPropGetFunction::AutoPropGetFunction(BSFixedString const& asObjName, BSFixedString const& asPropName, BSScript::TypeInfo const& akType, unsigned int auiVarIndex)
{
    unk08 = 0;
    ((void**)this)[0] = (void*)DAT_14307fc28;
    FUN_141b41d70(&sObjName, asObjName);
    FUN_141b41d70(&sPropName, asPropName);
    kRetType.unk00 = *(const uint64_t*)((const uint8_t*)&akType + 0x0);
    uiVarIndex = (unsigned int)auiVarIndex;
}
}   // namespace f4m_14276df60

// @f4 0x14276dfc0
namespace f4m_14276dfc0 {
// src: PC_PDB_2019 0x14276dfc0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSFixedString;
namespace BSScript { class TypeInfo; }

extern char DAT_14307fcd8[];

void* FUN_141b41d70(void* self, BSFixedString const&);

namespace BSScript {
namespace Internal {
class AutoPropSetFunction
{
public:
    AutoPropSetFunction(BSFixedString const&, BSFixedString const&, BSScript::TypeInfo const&, unsigned int);

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint8_t sObjName[0x8];   // 10 BSFixedString
    uint8_t sPropName[0x8];   // 18 BSFixedString
    struct { uint64_t unk00; } kParamType;   // 20 BSScript::TypeInfo
    unsigned int uiVarIndex;   // 28
};
}
}


BSScript::Internal::AutoPropSetFunction::AutoPropSetFunction(BSFixedString const& asObjName, BSFixedString const& asPropName, BSScript::TypeInfo const& akType, unsigned int auiVarIndex)
{
    unk08 = 0;
    ((void**)this)[0] = (void*)DAT_14307fcd8;
    FUN_141b41d70(&sObjName, asObjName);
    FUN_141b41d70(&sPropName, asPropName);
    kParamType.unk00 = *(const uint64_t*)((const uint8_t*)&akType + 0x0);
    uiVarIndex = (unsigned int)auiVarIndex;
}
}   // namespace f4m_14276dfc0
