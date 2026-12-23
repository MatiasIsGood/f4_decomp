// src/f4staging/f4blk_1423b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1423b40f0
namespace f4m_1423b40f0 {
// Scaleform AS3 text snapshot: findText over the snapshot's recorded string.
// The 8-byte Scaleform::String holds a pointer to a refcounted block whose text
// follows the header at offset 0xC; the low two bits of the pointer are flags.
// src: PDB 1.10.155

struct StringDataDesc
{
    unsigned __int64 Size;
    long RefCount;
    char Data[1];
};

struct String
{
    union
    {
        StringDataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    StringDataDesc* GetData() const { return (StringDataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct ASStringNode
{
    const char* pData;
    void* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

struct ASString
{
    ASStringNode* pNode;
};

class MemoryHeap
{
public:
    virtual void Destructor();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc);
    virtual void DestroyArena(unsigned __int64 arena);
    virtual bool ArenaIsEmpty(unsigned __int64 arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(unsigned __int64 limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
    virtual void* Alloc_2(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

// Scaleform::GFx::StaticTextSnapshotData, only used here by reference.
struct StaticTextSnapshotData
{
    void* StaticTextCharRefs[3];
    unsigned __int64 SnapshotString;
    unsigned int SelectColor;
};

// AS3 instance base of TextSnapshot; the snapshot data follows it.
struct TextSnapshotBase
{
    unsigned char Object[0x40];
};

struct TextSnapshot : TextSnapshotBase
{
    StaticTextSnapshotData SnapshotData;
};

extern MemoryHeap* DAT_146577eb0;  // src: PDB 1.10.155 Scaleform::Memory::pGlobalHeap

extern void FUN_142122d60(String* self, const char* pstr, unsigned int size);
extern int FUN_1422ff560(StaticTextSnapshotData* self, unsigned __int64 beginIndex, const char* ptext,
                         bool caseSensitive);

// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::findText  // src: PDB 1.10.155
void FUN_1423b40f0(TextSnapshot* self, int* result, int beginIndex, const ASString* textToFind, bool caseSensitive)
{
    String query;
    FUN_142122d60(&query, textToFind->pNode->pData, textToFind->pNode->Size);
    int found = FUN_1422ff560(&self->SnapshotData, (unsigned __int64)beginIndex, query.ToCStr(), caseSensitive);
    *result = found;

    StringDataDesc* pdata = query.GetData();
    if (_InterlockedDecrement(&pdata->RefCount) == 0)
        DAT_146577eb0->Free(pdata);
}
}   // namespace f4m_1423b40f0

// @f4 0x1423b4170
namespace f4m_1423b4170 {
// Stores the object held by the AS3 value at +0xe0 into the counted pointer `result`; when the value is an object
// kind (10, or 12..15) without an object, the fallback object embedded at +0x68 of the current result's owner (+8) is
// used instead. The new object is referenced before the old one is released (FUN_1421aca00 on the last release).
// Real names unknown. src: Scaleform SDK (AS3::Value kinds in the low 5 bits).

struct Owner1423b4170;

struct GCObject1423b4170
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            FUN_1421aca00();
    }
    void FUN_1421aca00() throw();

    void* vtable;              // 00
    Owner1423b4170* owner;     // 08
    char unk10[0x18 - 0x10];
    int32_t RefCount;          // 18
};

struct Owner1423b4170
{
    char unk00[0x68];
    GCObject1423b4170 fallback;   // 68
};

struct ObjectRef1423b4170
{
    ObjectRef1423b4170& operator=(GCObject1423b4170* p)
    {
        p->AddRef();
        pObject->Release();
        pObject = p;
        return *this;
    }

    GCObject1423b4170* pObject;
};

struct Holder1423b4170
{
    void GetObject(ObjectRef1423b4170& result);

    char unk00[0xe0];
    uint32_t valueFlags;            // e0: kind in the low 5 bits
    char unke4[0xf0 - 0xe4];
    GCObject1423b4170* valueObject; // f0
};

void Holder1423b4170::GetObject(ObjectRef1423b4170& result)
{
    uint32_t kind = valueFlags & 0x1f;
    if ((kind - 12 <= 3 || kind == 10) && !valueObject)
        result = &result.pObject->owner->fallback;
    else
        result = valueObject;
}
}   // namespace f4m_1423b4170

// @f4 0x1423b41d0
namespace f4m_1423b41d0 {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    void* pLowerOrNext;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

struct ASString
{
    ASStringNode* pNode;
};

struct RenderFont
{
    virtual void Reserved() = 0;
    virtual const char* GetName() = 0;
};

struct FontTraits
{
    char pad0[0x80];
    void* pVM;
};

struct FontVM
{
    char pad0[0x10];
    void* pStringManagerRef;
};

struct StringManagerRefObj
{
    char pad0[0x208];
    void* pStringManager;
};

struct Font
{
    char pad0[0x28];
    FontTraits* pTraits;
    char pad1[0x10];
    RenderFont* pFont;
    ASString fontName;
};

union ValueRef
{
    void* VObj;
    const void* pTraits;
};

struct ScratchRef
{
    ValueRef padding;
    ValueRef ref;
    ScratchRef() {}
};

struct ValueStruct
{
    void* VStr;
    ValueRef V2;
};

struct Value
{
    int Flags;
    char pad0[4];
    void* Bonus;
    union
    {
        double VNumber;
        ValueStruct VS;
    } value;
};

extern "C"
{
    void FUN_1420810c0(Value* result, const ASString* value);
    void FUN_1420c6890(Value* result);
    void FUN_1420c6b30(Value* result);
    ASStringNode* FUN_1421abf60(void* pStringManager, const char* name);
    unsigned int FUN_1421ac6b0(const ASString* str);
    void FUN_1421aca00(ASStringNode* node);
}

// Scaleform::GFx::AS3::Instances::fl_text::Font::fontNameGet  // src: PDB 1.10.155
void FUN_1423b41d0(Font* self, Value* result)
{
    RenderFont* pFont = self->pFont;
    ScratchRef scratch;
    ValueRef* scratchRef = &scratch.ref;
    if (pFont != nullptr)
    {
        StringManagerRefObj* manager = (StringManagerRefObj*)((FontVM*)self->pTraits->pVM)->pStringManagerRef;
        const char* name = pFont->GetName();
        ASString node;
        node.pNode = FUN_1421abf60(manager->pStringManager, name);
        ++node.pNode->RefCount;
        FUN_1420810c0(result, &node);
        ASStringNode* allocated = node.pNode;
        if (--allocated->RefCount == 0)
            FUN_1421aca00(allocated);
    }
    else
    {
        ASString* fontName = &self->fontName;
        if (FUN_1421ac6b0(fontName) != 0)
        {
            FUN_1420810c0(result, fontName);
            return;
        }
        ValueRef saved = *scratchRef;
        int flags = result->Flags;
        if ((flags & 0x1F) > 9)
        {
            unsigned char weak = (unsigned char)((unsigned int)flags >> 9);
            if (weak & 1)
                FUN_1420c6b30(result);
            else
                FUN_1420c6890(result);
        }
        ValueStruct emptyString;
        emptyString.VStr = nullptr;
        emptyString.V2 = saved;
        result->Flags &= 0xFFFFFFEC;
        result->Flags |= 0xC;
        result->value.VS = emptyString;
    }
}
}   // namespace f4m_1423b41d0

// @f4 0x1423b42b0
namespace f4m_1423b42b0 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_text {

class TextFormat
{
public:
    void fontSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    Value font;
};

// src: STRING "font" (property setter of the ActionScript class flash.text.TextFormat)
void TextFormat::fontSet(const Value&, const ASString& value)
{
    font.Assign(value);
}

}
}
}
}
}
}   // namespace f4m_1423b42b0

// @f4 0x1423b4500
namespace f4m_1423b4500 {
void FUN_1423b4520(void* context, uint64_t* result);

uint64_t* FUN_1423b4500(void* context, uint64_t* result)
{
    *result = 0;
    FUN_1423b4520(context, result);
    return result;
}
}   // namespace f4m_1423b4500

// @f4 0x1423b4730
namespace f4m_1423b4730 {
// src: Scaleform GFx 4 (Instances::fl_text::TextField::getCharIndexAtPoint, the AS3 TextField.getCharIndexAtPoint
// method): converts the pixel point to twips and asks the text field's document view for the character index.


namespace Scaleform { namespace Render { namespace Text {
    class DocView
    {
    public:
        size_t FUN_142288bb0(float x, float y);   // GetCharIndexAtPoint
    };
}}}

namespace Scaleform { namespace GFx {
    template <class C> class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }
        C* operator->() const { return pObject; }
        C* pObject;
    };

    template <typename T> inline T PixelsToTwips(T pixels) { return T(pixels * 20); }

    class DisplayObjectBase
    {
    public:
        char unk00[0xe0];
    };

    class TextField : public DisplayObjectBase
    {
    public:
        size_t GetCharIndexAtPoint(float x, float y) { return pDocument->FUN_142288bb0(x, y); }

        Ptr<Render::Text::DocView> pDocument;   // e0
    };

namespace AS3 { namespace Instances { namespace fl_text {
    class TextField
    {
    public:
        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj.GetPtr()); }
        void getCharIndexAtPoint(int32_t& result, double x, double y);

        char unk00[0x60];
        Ptr<GFx::DisplayObjectBase> pDispObj;   // 60
    };

    void TextField::getCharIndexAtPoint(int32_t& result, double x, double y)
    {
        size_t pos = GetTextField()->GetCharIndexAtPoint(float(PixelsToTwips(x)), float(PixelsToTwips(y)));
        result = (pos != (size_t)-1) ? (int32_t)pos : -1;
    }
}}}
}}
}   // namespace f4m_1423b4730

// @f4 0x1423b4780
namespace f4m_1423b4780 {
struct Inner_1423b4780
{
    char pad0[0xe0];
    void* lookup;       // 0xe0
};

struct Owner_1423b4780
{
    void FUN_1423b4780(int* result, int index);

    char pad0[0x60];
    Inner_1423b4780* inner;     // 0x60
};

int64_t FUN_1422896b0(void* lookup, int index);

void Owner_1423b4780::FUN_1423b4780(int* result, int index)
{
    if (index < 0) { *result = -1; return; }
    void* lookup = inner->lookup;
    int64_t found = FUN_1422896b0(lookup, index);
    *result = (found != -1) ? (int)found : -1;
}
}   // namespace f4m_1423b4780

// @f4 0x1423b4800
namespace f4m_1423b4800 {
struct Log_1423b4800
{
    virtual ~Log_1423b4800();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b4800 { unsigned char unknown[0x20]; Log_1423b4800* log; };
struct Runtime_1423b4800 { unsigned char unknown[0x80]; Services_1423b4800* services; };
struct Binding_1423b4800 { unsigned char unknown[0x28]; Runtime_1423b4800* runtime; };
extern const char DAT_142f05068[];

void FUN_1423b4800(const Binding_1423b4800* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f05068);
}
}   // namespace f4m_1423b4800

// @f4 0x1423b4830
namespace f4m_1423b4830 {
namespace Scaleform {
namespace Render {
namespace Text {
// src: PC_PDB_2019 0x1423b4830
class DocView {
public:
    unsigned GetLineIndexAtPoint(float x, float y);
};
}
}

namespace GFx {
// src: reasoned (field offset only)
class TextField {
public:
    char pad[0xe0];
    Render::Text::DocView* pDocument;
    Render::Text::DocView* GetDocument() const { return pDocument; }
};

namespace AS3 {
namespace Instances {
namespace fl_text {

// src: PC_PDB_2019 0x1423b4830
class TextField {
public:
    void getLineIndexAtPoint(long& result, double x, double y);

    char pad[0x60];
    GFx::TextField* pDispObj;
    GFx::TextField* GetTextField() const { return pDispObj; }
};

static inline double PixelsToTwips(double v) { return v * 20.0; } // src: reasoned

void TextField::getLineIndexAtPoint(long& result, double x, double y)
{
    GFx::TextField* ptxtDisp = GetTextField();
    unsigned i = ptxtDisp->GetDocument()->GetLineIndexAtPoint(float(PixelsToTwips(x)), float(PixelsToTwips(y)));
    result = (i != ~0u) ? (long)i : -1;
}

}
}
}
}
}
}   // namespace f4m_1423b4830

// @f4 0x1423b4880
namespace f4m_1423b4880 {
extern "C" int32_t FUN_142289ac0(void* self, uint32_t index);

extern "C" void FUN_1423b4880(void* self, uint32_t* out, int32_t index)
{
    if (index < 0) {
        *out = 0xFFFFFFFFU;
        return;
    }
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xE0);
    int32_t r = FUN_142289ac0(q, static_cast<uint32_t>(index));
    uint32_t v = 0xFFFFFFFFU;
    if (r != -1) {
        v = static_cast<uint32_t>(r);
    }
    *out = v;
}
}   // namespace f4m_1423b4880

// @f4 0x1423b48c0
namespace f4m_1423b48c0 {
extern "C" uint64_t FUN_142289b20(void* self, uint32_t index, uint32_t unused);

extern "C" void FUN_1423b48c0(void* self, uint32_t* out, int32_t index)
{
    if (index < 0) {
        *out = 0xFFFFFFFF;
        return;
    }
    void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(inner) + 0xE0);
    uint64_t result = FUN_142289b20(target, static_cast<uint32_t>(index), 0);
    *out = (result != 0xFFFFFFFFFFFFFFFFULL) ? static_cast<uint32_t>(result) : 0xFFFFFFFF;
}
}   // namespace f4m_1423b48c0

// @f4 0x1423b4910
namespace f4m_1423b4910 {
struct Self;
struct Result;
void FUN_1423b4930(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423b4910(Self* self, Result** out)
{
    *out = 0;
    FUN_1423b4930(self, out);
    return out;
}
}   // namespace f4m_1423b4910

// @f4 0x1423b4c40
namespace f4m_1423b4c40 {
extern "C" uint64_t FUN_142289ce0(void* self, uint32_t index);

extern "C" void FUN_1423b4c40(void* self, uint32_t* out, int32_t index)
{
    if (index < 0) {
        *out = 0xFFFFFFFFU;
        return;
    }
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xE0);
    uint64_t r = FUN_142289ce0(q, static_cast<uint32_t>(index));
    uint32_t v = 0xFFFFFFFFU;
    if (r != 0xFFFFFFFFFFFFFFFFULL) {
        v = static_cast<uint32_t>(r);
    }
    *out = v;
}
}   // namespace f4m_1423b4c40

// @f4 0x1423b4dd0
namespace f4m_1423b4dd0 {
uint64_t FUN_14228a2d0(uint64_t, int64_t);

uint64_t FUN_1423b4dd0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = FUN_14228a2d0(value2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_1423b4dd0

// @f4 0x1423b4e00
namespace f4m_1423b4e00 {
// Applies the count to the owner's sub-object.  src: reasoned name
extern "C" bool FUN_142300270(void* aSub, long long a3, long long aCount);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x40];
};

// Applies the requested count and stores the result.
// src: reasoned name
void FUN_1423b4e00(Self* self, bool* a2, int a3, int a4)
{
    int count = (a4 > a3) ? a4 : (a3 + 1);
    *a2 = FUN_142300270((char*)self + 0x40, a3, count);
}
}   // namespace f4m_1423b4e00

// @f4 0x1423b4e30
namespace f4m_1423b4e30 {
struct Counted_1423b4e30
{
    char pad00[0x18];
    int32_t refCount;               // 0x18
};

struct Allocator_1423b4e30
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual void Unused58();
    virtual void Free(void* block);     // 0x60
};

struct Buffer_1423b4e30
{
    uint64_t length;                // 0x00 (top bit is a flag)
    volatile long refCount;         // 0x08
    char data[1];                   // 0x0c
};

struct Pool_1423b4e30
{
    char pad00[0x208];
    void* strings;                  // 0x208
};

struct Level2_1423b4e30
{
    char pad00[0x10];
    Pool_1423b4e30* pool;           // 0x10
};

struct Level1_1423b4e30
{
    char pad00[0x80];
    Level2_1423b4e30* inner;        // 0x80
};

struct Owner_1423b4e30
{
    char pad00[0x28];
    Level1_1423b4e30* context;      // 0x28
    char pad30[0x10];
    char source[1];                 // 0x40
};

extern Allocator_1423b4e30* DAT_146577eb0;

// StaticTextSnapshotData::GetSelectedText (returns a Scaleform::String by hidden pointer)
void FUN_1422ffa50(void* source, uint64_t* result, bool includeLineEndings);
Counted_1423b4e30* FUN_1421ac390(void* strings, const char* data, uint64_t length);
void FUN_1421aca00(Counted_1423b4e30* object);

// TextSnapshot::getSelectedText(ASString& result, bool includeLineEndings) (PC_PDB_2019 0x1423b4e30)
void FUN_1423b4e30(Owner_1423b4e30* self, Counted_1423b4e30** dst, bool includeLineEndings)
{
    uint64_t tagged;
    FUN_1422ffa50(self->source, &tagged, includeLineEndings);
    void* strings = self->context->inner->pool->strings;
    Buffer_1423b4e30* buf = (Buffer_1423b4e30*)(tagged & ~3ull);
    Counted_1423b4e30* created = FUN_1421ac390(strings, buf->data, buf->length & 0x7fffffffffffffffull);
    created->refCount += 2;
    Counted_1423b4e30* old = *dst;
    if (--old->refCount == 0)
        FUN_1421aca00(old);
    *dst = created;
    if (--created->refCount == 0)
        FUN_1421aca00(created);
    buf = (Buffer_1423b4e30*)(tagged & ~3ull);
    if (_InterlockedDecrement(&buf->refCount) == 0)
        DAT_146577eb0->Free(buf);
}
}   // namespace f4m_1423b4e30
