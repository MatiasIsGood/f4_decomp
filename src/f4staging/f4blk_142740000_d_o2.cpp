// src/f4staging/f4blk_142740000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x14274d090
namespace f4m_14274d090 {
struct FixedString14274d090 {
    const char* data;
};
// BSFixedString assignment from a C string.
void FUN_141b41e70(FixedString14274d090* string, const char* text);
// Format a script message into `buffer`.
void FUN_14270ac20(void* script, const char* message, uint32_t severity, char* buffer, uint32_t bufferSize);

struct ScriptHolder14274d090 {
    void** script;

    void FUN_14274d090(FixedString14274d090* result);
};

// src: string "Unable to obtain function call information - returning None".
void ScriptHolder14274d090::FUN_14274d090(FixedString14274d090* result)
{
    char buffer[0x400];
    FUN_14270ac20(*script, "Unable to obtain function call information - returning None", 2, buffer, sizeof(buffer));
    FUN_141b41e70(result, buffer);
}
}   // namespace f4m_14274d090

// @f4 0x14274d370
namespace f4m_14274d370 {
// The engine's fixed string.  src: PC_PDB_2019
class BSFixedString
{
public:
    const char* QString() const;                     // 0x141b41fe0
    BSFixedString& operator=(const char* pcString);  // 0x141b41e70
    void* m_pData;
};

// A fixed-length string buffer policy.  src: PC_PDB_2019
class FixedLengthMemoryManagementPol
{
};

// A sized string.  src: reasoned
template <class T, int N, class MP>
class BSStringT
{
public:
    BSStringT() : m_pData(NULL), m_uiLength(0) {}
    int SPrintF(const char* pcFormat, ...);   // 0x140550b00

    char m_acBuffer[N];   // 0x000
    char* m_pData;        // 0x400
    uint32_t m_uiLength;  // 0x408
};

extern "C" char DAT_14307ec70[];   // the format string
extern "C" char DAT_142c4bb83[];   // the empty string

struct Model
{
    char m_pad000[0x10];
    BSFixedString m_kName;   // 0x10
};

struct Inner
{
    Model* m_pModel;   // 0x00
};

// The lambda's captures.  src: reasoned
struct Capture
{
    BSFixedString* m_pName;   // 0x00
    Inner* m_pInner;          // 0x08
};

// src: reasoned 0x14274d370
extern "C" void FUN_14274d370(Capture const* self, BSFixedString& arError)
{
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> errorText;
    errorText.SPrintF(DAT_14307ec70, self->m_pName->QString(),
                      self->m_pInner->m_pModel->m_kName.QString());

    const char* pcText = errorText.m_pData;
    arError = pcText ? pcText : DAT_142c4bb83;
}
}   // namespace f4m_14274d370

// @f4 0x14274d420
namespace f4m_14274d420 {
struct Inner_14274d420 {
    uint8_t* data;              
};

struct Source_14274d420 {
    uint8_t* flag;              
    void* field08;              
    Inner_14274d420* field10;   
};

struct BuildBuffer_14274d420 {
    uint8_t data[0x400];        
    const char* result;         
    uint32_t unk404;            
};

class BSFixedString {
public:
    const char* data;           
    BSFixedString& operator=(const char* text);
};

extern char DAT_14307e98c[];
extern char DAT_14307e994[];
extern char DAT_14307ecf0[];
extern char DAT_142c4bb83[];

extern const char* FUN_141b41fe0(void* obj);
extern void FUN_140550b00(BuildBuffer_14274d420* buffer, const char* format,
                          const char* accessor, const char* name2, const char* name1);

void FUN_14274d420(Source_14274d420* source, BSFixedString* output)
{
    BuildBuffer_14274d420 buffer;
    buffer.result = 0;
    buffer.unk404 = 0;

    const char* first = FUN_141b41fe0(source->field10->data + 0x10);
    const char* second = FUN_141b41fe0(source->field08);
    const char* accessor = *source->flag ? DAT_14307e98c : DAT_14307e994;

    FUN_140550b00(&buffer, DAT_14307ecf0, accessor, second, first);

    const char* chosen = buffer.result;
    *output = chosen ? chosen : DAT_142c4bb83;
}
}   // namespace f4m_14274d420

// @f4 0x14274d4e0
namespace f4m_14274d4e0 {
struct Target
{
    uint8_t pad[0x18];
    uint8_t part[1];    // 0x18
};

struct Source
{
    uint8_t pad[8];
    uint8_t slot[1];    // 0x8
};

struct Holder
{
    Target* target;
};

void FUN_1426ef530(void* a, void* b);

int FUN_14274d4e0(Holder* self, Source** source)
{
    Source* s = *source;
    if (s)
    {
        Target* t = self->target;
        FUN_1426ef530(s->slot, t ? t->part : 0);
    }
    return 1;
}
}   // namespace f4m_14274d4e0

// @f4 0x14274d540
namespace f4m_14274d540 {
extern char DAT_142c4bb83[];
extern char DAT_14307ee30[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void FUN_140550b00(Buffer_14274e200* buffer, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Formats the heading (format at 0x14307ee30) for the value into a buffer and copies its text (empty when none) into the message.
void FUN_14274d540(void*** value, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    FUN_140550b00(&buffer, DAT_14307ee30, **value);
    FUN_141b41e70(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14274d540

// @f4 0x14274d5b0
namespace f4m_14274d5b0 {
// src: Bethesda's BSFixedString, assigned from a C string (the import's mangled name).
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    void* data;
};

// A stack string with a 1 KB buffer: the text pointer and length start empty and are set by the formatter.
struct FUN_14274d5b0_Buffer
{
    char        buffer[0x400];
    const char* text;   // 0x400
    uint32_t    length; // 0x408
    FUN_14274d5b0_Buffer() : text(0), length(0) {}
};

void FUN_140550b00(FUN_14274d5b0_Buffer* out, const char* format, ...); // printf into the buffer

extern const char DAT_14307ee30[]; // "Duplicate object handle 0x%016I64X loaded from object handle"
extern const char DAT_142c4bb83[]; // ""

// Reasoned: writes the duplicate-handle message for the handle this points at into a BSFixedString.
struct FUN_14274d5b0_Handle
{
    uint64_t* handle;
    void FUN_14274d5b0(BSFixedString& message) const;
};

void FUN_14274d5b0_Handle::FUN_14274d5b0(BSFixedString& message) const
{
    FUN_14274d5b0_Buffer text;
    FUN_140550b00(&text, DAT_14307ee30, *handle);
    message = text.text ? text.text : DAT_142c4bb83;
}
}   // namespace f4m_14274d5b0

// @f4 0x14274d640
namespace f4m_14274d640 {
// Layouts and names follow the build's type information for BSScriptInternalVirtualMachine.obj
// (src: PDB 1.10.155).

template <unsigned int N>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[N];  // 000
};

template <unsigned int N>
struct __declspec(align(8)) BSStringT : FixedLengthMemoryManagementPol<N>
{
    char* pString;           // after the member buffer
    unsigned short sLen;     // +8
    unsigned short sMaxLen;  // +10

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

template <unsigned int N>
struct BSStaticStringT : BSStringT<N>
{
};

// BSScript::IObjectHandlePolicy (src: PDB 1.10.155): the handle policy converts an object handle
// into the fixed string that names the object, the slot the re-create error message calls.
struct IObjectHandlePolicy
{
    virtual void dtr_IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 h);
    virtual bool GetHandleType(unsigned __int64 h, unsigned int* puiType);
    virtual bool IsHandleLoaded(unsigned __int64 h);
    virtual bool IsHandleObjectAvailable(unsigned __int64 h);
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 h);
    virtual unsigned __int64 EmptyHandle();
    virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject);
    virtual bool HasParent(unsigned __int64 h);
    virtual unsigned __int64 GetParentHandle(unsigned __int64 h);
    virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 h);
    virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 h);
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 h);
    virtual void PersistHandle(unsigned __int64 h);
    virtual void ReleaseHandle(unsigned __int64 h);
    virtual void ConvertHandleToString(unsigned __int64 h, BSFixedString* arName);
};

struct VirtualMachine
{
    char pad00[0x90];
    IObjectHandlePolicy* pHandlePolicy;  // 90
};

// Captures of the object-table load functor (src: PDB 1.10.155).
struct LoadObjectTableFunctor
{
    VirtualMachine* pVM;                 // 00
    bool* pbHandleRemapped;              // 08
    unsigned __int64* pNewObjHandle;     // 10
    unsigned __int64* pCobjHandle;       // 18
    unsigned __int64* pScriptHandle;     // 20
    BSFixedString* pObjTypeName;         // 28
};

extern "C" void FUN_141b41ca0(BSFixedString* a_string);                 // BSFixedString::BSFixedString
extern "C" const char* FUN_141b41fe0(BSFixedString* a_string);          // BSFixedString::QString
extern "C" void FUN_141b41e70(BSFixedString* a_string, const char* a_source);  // BSFixedString::operator<<
extern "C" void FUN_141b41e60(BSFixedString* a_string);                 // BSFixedString::~BSFixedString
// BSStringT<char,1024,FixedLengthMemoryManagementPol>::SPrintF
extern "C" void FUN_140550b00(BSStaticStringT<1024>* a_string, const char* a_format,
                              unsigned __int64 uiArg1, const char* pArg2, const char* pArg3);

extern "C" const char DAT_142c4bb83[];   // ""
extern "C" const char DAT_14307ee90[];   // "Unable to re-create object 0x%016I64X - a %s object attached to %s"

// Builds the message for an object that could not be re-created while loading the object table.
// <lambda_523ce1a6935cc369bb2a3e6e41db82ae>::operator()  (src: PDB 1.10.155)
void FUN_14274d640(LoadObjectTableFunctor* a_functor, BSFixedString* arMessage)
{
    BSFixedString sobjAttachedTo;
    FUN_141b41ca0(&sobjAttachedTo);

    unsigned __int64 huiHandle;
    if (*a_functor->pbHandleRemapped)
        huiHandle = *a_functor->pNewObjHandle;
    else
        huiHandle = *a_functor->pCobjHandle;
    a_functor->pVM->pHandlePolicy->ConvertHandleToString(huiHandle, &sobjAttachedTo);

    BSStaticStringT<1024> sbuffer;
    const char* pAttachedToName = FUN_141b41fe0(&sobjAttachedTo);
    const char* pTypeName = FUN_141b41fe0(a_functor->pObjTypeName);
    FUN_140550b00(&sbuffer, DAT_14307ee90, *a_functor->pScriptHandle, pTypeName, pAttachedToName);

    const char* pMessage = sbuffer.pString != nullptr ? sbuffer.pString : DAT_142c4bb83;
    FUN_141b41e70(arMessage, pMessage);
    sbuffer.pString = nullptr;
    FUN_141b41e60(&sobjAttachedTo);
}
}   // namespace f4m_14274d640

// @f4 0x14274d7a0
namespace f4m_14274d7a0 {
extern char DAT_142c4bb83[];
extern char DAT_14307eee0[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void FUN_140550b00(Buffer_14274e200* buffer, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Formats the heading (format at 0x14307eee0) for the value into a buffer and copies its text (empty when none) into the message.
void FUN_14274d7a0(void*** value, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    FUN_140550b00(&buffer, DAT_14307eee0, **value);
    FUN_141b41e70(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14274d7a0

// @f4 0x14274d810
namespace f4m_14274d810 {
extern char DAT_142c4bb83[];
extern char DAT_14307ef60[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void FUN_140550b00(Buffer_14274e200* buffer, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Formats the heading (format at 0x14307ef60) for the value into a buffer and copies its text (empty when none) into the message.
void FUN_14274d810(void*** value, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    FUN_140550b00(&buffer, DAT_14307ef60, **value);
    FUN_141b41e70(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14274d810

// @f4 0x14274d880
namespace f4m_14274d880 {
extern char DAT_142c4bb83[];
extern char DAT_14307efd0[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
const char* FUN_141b41fe0(void* name);
void FUN_140550b00(Buffer_14274e200* buffer, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Formats the heading (format at 0x14307efd0) for the name into a buffer and copies its text (empty when none) into the message.
void FUN_14274d880(void** name, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    FUN_140550b00(&buffer, DAT_14307efd0, FUN_141b41fe0(*name));
    FUN_141b41e70(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14274d880

// @f4 0x14274db10
namespace f4m_14274db10 {
struct StructTableEntry
{
    uint64_t identifier;
};

struct FixedString;

int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
FixedString* FUN_141b41e70(FixedString* destination, const char* text);

void FUN_14274db10(const StructTableEntry* const& entry, FixedString& message)
{
    char buffer[1024];
    FUN_1400431d0(buffer, sizeof(buffer),
        "Failed to write struct table entry for struct 0x%016I64X to save game", entry->identifier);
    FUN_141b41e70(&message, buffer);
}
}   // namespace f4m_14274db10

// @f4 0x14274db70
namespace f4m_14274db70 {
extern char DAT_14307f0c0[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_14274db70(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f0c0, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_14274db70

// @f4 0x14274dbd0
namespace f4m_14274dbd0 {
extern char DAT_14307f120[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_14274dbd0(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f120, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_14274dbd0

// @f4 0x14274dc30
namespace f4m_14274dc30 {
extern char DAT_14307f1e0[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_14274dc30(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f1e0, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_14274dc30

// @f4 0x14274dc90
namespace f4m_14274dc90 {
extern char DAT_14307f238[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_14274dc90(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f238, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_14274dc90

// @f4 0x14274dfa0
namespace f4m_14274dfa0 {
extern char DAT_14307dc98[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_14274dfa0(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307dc98, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_14274dfa0
