// src/f4staging/f4blk_140b50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b514e0
namespace f4m_140b514e0 {
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* data;
};

struct GFxValue {
    void* pObjectInterface;
    uint32_t type;
    union {
        uint64_t uVal;
        bool bVal;
    };
    uint64_t unk18;

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2), bVal(b) {}
    ~GFxValue();
    bool IsManagedValue() const { return ((type >> 6) & 1) != 0; }
};

struct BSScrapArrayAllocator {
    void* allocator;
    void* data;
    uint32_t capacity;

    BSScrapArrayAllocator() : allocator(0), data(0), capacity(0) {}
};

struct ScrapArray {
    BSScrapArrayAllocator alloc;
    BSTArrayBase base;

    ScrapArray();
    ~ScrapArray();

    bool empty() const { return base.size == 0; }
    BSFixedString* begin() const { return empty() ? 0 : (BSFixedString*)alloc.data; }
    BSFixedString* end() const { return empty() ? 0 : (BSFixedString*)alloc.data + base.size; }
};

struct SomeObj {
    uint64_t unk[8];
};

struct TargetObj {
    void* p0;
    uint32_t flags;
    uint32_t padc;
    void* p10;

    void FUN_140b514e0();
};

extern void* DAT_1458cf080;
extern uint8_t DAT_145a675b6;

void FUN_141b41ca0(BSFixedString*) throw();
const char* FUN_141b41fe0(BSFixedString*) throw();
void FUN_140b4af20(TargetObj*, BSFixedString*) throw();
void FUN_141b62a60(SomeObj*, const char*, int, int) throw();
bool FUN_141b62b10(SomeObj*) throw();
void FUN_141b62ae0(SomeObj*) throw();
void FUN_141b10d00(BSTArrayBase*) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b114b0(BSScrapArrayAllocator*) throw();
void FUN_140b4b130(SomeObj*, ScrapArray*) throw();
void* FUN_140115390(void*, const char*) throw();
void FUN_140132020(void*, int) throw();
void FUN_1420d05e0(void*, void*, const char*, const GFxValue&, bool) throw();
void FUN_1420b9c80(void*, GFxValue*, uint64_t) throw();

BSFixedString::BSFixedString() throw() {
    FUN_141b41ca0(this);
}

ScrapArray::ScrapArray() {
    FUN_141b10d00(&base);
}

ScrapArray::~ScrapArray() {
    if (alloc.data) {
        BSFixedString* items = (BSFixedString*)alloc.data;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~BSFixedString();
        }
        FUN_141b114b0(&alloc);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}

GFxValue::~GFxValue() {
    if (IsManagedValue()) {
        FUN_1420b9c80(pObjectInterface, this, uVal);
        pObjectInterface = 0;
    }
    type = 0;
}

void TargetObj::FUN_140b514e0() {
    BSFixedString str;
    FUN_140b4af20(this, &str);
    SomeObj obj;
    FUN_141b62a60(&obj, FUN_141b41fe0(&str), 0, 0);
    if (FUN_141b62b10(&obj)) {
        ScrapArray arr;
        FUN_140b4b130(&obj, &arr);
        for (BSFixedString* it = arr.begin(); it != arr.end(); ++it) {
            void* found = FUN_140115390(DAT_1458cf080, FUN_141b41fe0(it));
            if (found) {
                FUN_140132020(found, 0);
            }
        }
        GFxValue val1;
        FUN_1420d05e0(p0, p10, "installQueued", val1, (flags & 0x8f) == 0xa);
        FUN_1420d05e0(p0, p10, "uninstallQueued", GFxValue(true), (flags & 0x8f) == 0xa);
    }
    DAT_145a675b6 = 0;
    FUN_141b62ae0(&obj);
}
}   // namespace f4m_140b514e0

// @f4 0x140b516f0
namespace f4m_140b516f0 {
extern "C" void FUN_140b51ae0();
extern "C" void FUN_140117d80(void* self, bool flag);
extern "C" void* DAT_1458cf080;
extern "C" uint8_t DAT_145a675b7;

extern "C" void FUN_140b516f0(uint8_t flag)
{
    uint8_t saved = flag;
    if (flag) {
        FUN_140b51ae0();
    }
    FUN_140117d80(DAT_1458cf080, true);
    if (!saved) {
        FUN_140b51ae0();
    }
    DAT_145a675b7 = 1;
}
}   // namespace f4m_140b516f0

// @f4 0x140b51730
namespace f4m_140b51730 {
struct CCManager
{
    uint8_t pad0[0x8];
    void* movie;
};

struct BSString
{
    void* m0;
    uint32_t m8;
};

struct GFxValue
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern CCManager* volatile DAT_145a67600;
extern int DAT_145a67608;
extern void* DAT_145a67610;
extern unsigned char DAT_142c4bb83[];
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_140044040(void* str, const char* src, int len);
void FUN_1412c1230(void* movie, void* value, const char* str);
void FUN_1420b1d20(void* self, void* a, void* b, const char* name, void* value, int64_t count, uint8_t flag);
void FUN_141b0f2e0(void* mgr, void* ptr, int flag);
void FUN_141b0f450(void* mgr, void* ptr);
void FUN_1420b9c80(void* obj, void* value, void* data);

void FUN_140b51730(const char* astrErrorText, int aErrorType, int aErrorResult)
{
    BSString errorText;
    GFxValue errorTextVal;
    errorTextVal.m0 = 0;
    (&errorTextVal.m8)[0] = 0;
    errorText.m0 = 0;
    errorText.m8 = 0;
    FUN_140044040(&errorText, astrErrorText, 0);

    const char* text = (const char*)errorText.m0;
    FUN_1412c1230(DAT_145a67600->movie, &errorTextVal,
                  text ? text : (const char*)DAT_142c4bb83);

    uint8_t flag = (uint8_t)((DAT_145a67608 & 0x8f) == 0xa);
    FUN_1420b1d20(DAT_145a67600, DAT_145a67610, 0, "ShowDetailsPageError", &errorTextVal, 1, flag);

    if (text != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, (void*)text, 0);
    }
    if ((uint8_t)(errorTextVal.m8 >> 6) & 1)
    {
        FUN_1420b9c80(errorTextVal.m0, &errorTextVal, (&errorTextVal.m10)[0]);
    }
}
}   // namespace f4m_140b51730

// @f4 0x140b51d80
namespace f4m_140b51d80 {
// Generic value record: object handle, type word with flags, and a data word.
struct GenericValue {
    void* obj;              // +0x00
    unsigned int type;      // +0x08 (low 5 bits: kind, bit 6: refcounted)
    unsigned int pad;       // +0x0c
    void* data;             // +0x10
    char tail[8];           // +0x18
};

extern GenericValue DAT_145a67680;

static inline bool IsObjectKind(unsigned int t) { return (t & 0x8f) == 0xa; }
static inline bool IsRefcounted(unsigned int t) { return ((t >> 6) & 1) != 0; }

unsigned int FUN_1420a1e60(void* obj, void* data);
void FUN_1420a5b50(void* obj, void* data, unsigned int index, GenericValue* out);
void FUN_1420a8060(void* obj, void* data, const char* name, GenericValue* out, bool isObject);
void FUN_1420d05e0(void* obj, void* data, const char* name, GenericValue* in, bool isObject);
void FUN_1420b9c80(void* obj, GenericValue* value, void* data);

// Walks a generic array; for each element whose filename matches, stores the source value into its dataObj member.
void FUN_140b51d80(const char* name, GenericValue* source)
{
    unsigned int count;
    if ((DAT_145a67680.type & 0x8f) == 9)
        count = FUN_1420a1e60(DAT_145a67680.obj, DAT_145a67680.data);
    else
        count = 0;

    for (unsigned int i = 0; i < count; ++i) {
        GenericValue elem;
        GenericValue field;
        GenericValue member;
        elem.obj = nullptr; elem.type = 0;
        field.obj = nullptr; field.type = 0;
        member.obj = nullptr; member.type = 0;

        FUN_1420a5b50(DAT_145a67680.obj, DAT_145a67680.data, i, &elem);
        FUN_1420a8060(elem.obj, elem.data, "filename", &field, IsObjectKind(elem.type));
        void* fieldData = IsRefcounted(field.type) ? *static_cast<void**>(field.data) : field.data;
        if (_stricmp(name, static_cast<const char*>(fieldData)) == 0) {
            FUN_1420a8060(source->obj, source->data, "text", &member, IsObjectKind(source->type));
            FUN_1420d05e0(elem.obj, elem.data, "text", &member, IsObjectKind(elem.type));
            FUN_1420d05e0(elem.obj, elem.data, "dataObj", source, IsObjectKind(elem.type));
        }
        if (IsRefcounted(member.type)) {
            FUN_1420b9c80(member.obj, &member, member.data);
            member.obj = nullptr;
        }
        bool fieldRef = IsRefcounted(field.type);
        member.type = 0;
        if (fieldRef) {
            FUN_1420b9c80(field.obj, &field, field.data);
            field.obj = nullptr;
        }
        bool elemRef = IsRefcounted(elem.type);
        field.type = 0;
        if (elemRef) {
            FUN_1420b9c80(elem.obj, &elem, elem.data);
            elem.obj = nullptr;
        }
    }
}
}   // namespace f4m_140b51d80
