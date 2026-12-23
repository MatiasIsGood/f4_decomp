// src/f4staging/f4blk_142450000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142455230
namespace f4m_142455230 {
// The string payload behind a tagged name pointer.  src: reasoned name
struct NameData {
    uint64_t length;
    uint32_t refCount;
    char chars[1];
};

// A tagged pointer to NameData.  src: reasoned name
struct Name {
    uint64_t raw;
};

void FUN_142123730(Name* name, const Name* other);
uint64_t FUN_142124600(const char* chars, uint64_t length, uint32_t seed);

// src: reasoned name
struct Entry {
    char unknown000[0x18];
    void* value;
    char unknown020[8];
};

// src: reasoned name
struct Table {
    char unknown000[8];
    uint64_t mask;
    char unknown010[8];
    Entry entries[1];
};

struct Map;
int64_t FUN_142453d40(Map* map, int32_t* key, uint64_t bucket);

// src: reasoned name
struct Map {
    Table* table;

    void* Find(int32_t* key, uint64_t hash)
    {
        Table* t = table;
        if (t) {
            int64_t index = FUN_142453d40(this, key, t->mask & hash);
            if (index >= 0) {
                Entry* entry = &t->entries[index];
                if (entry) {
                    void** value = &entry->value;
                    if (value)
                        return *value;
                }
            }
        }
        return 0;
    }
};

// A cached (type, name) lookup.  src: reasoned name
struct Lookup {
    char unknown000[8];
    Map map;
    int32_t type;
    char unknown014[4];
    Name name;
    uint64_t hash;
};

// Sets the key and finds its value in the table.  src: reasoned name
void* FUN_142455230(Lookup* lookup, int32_t type, const Name& name)
{
    lookup->type = type;
    FUN_142123730(&lookup->name, &name);
    NameData* data = (NameData*)(name.raw & ~3ull);
    lookup->hash = lookup->type
        + FUN_142124600(data->chars, data->length & 0x7fffffffffffffffull, 0x1505);
    return lookup->map.Find(&lookup->type, lookup->hash);
}
}   // namespace f4m_142455230

// @f4 0x1424552f0
namespace f4m_1424552f0 {
struct CountedObject_1424552f0 {
    void* unk00;                 
    long refCount;               
};

struct Subject_1424552f0 {
    virtual void unk00() = 0;    
    virtual void unk08() = 0;    
    virtual void unk10() = 0;    
    virtual void* unk18(int value, CountedObject_1424552f0** handle) = 0;  
};

struct ReleaseManager_1424552f0 {
    virtual void unk00() = 0;    
    virtual void unk08() = 0;    
    virtual void unk10() = 0;    
    virtual void unk18() = 0;    
    virtual void unk20() = 0;    
    virtual void unk28() = 0;    
    virtual void unk30() = 0;    
    virtual void unk38() = 0;    
    virtual void unk40() = 0;    
    virtual void unk48() = 0;    
    virtual void unk50() = 0;    
    virtual void unk58() = 0;    
    virtual void unk60(CountedObject_1424552f0* object) = 0;  
};

extern ReleaseManager_1424552f0* DAT_146577eb0;

void FUN_142122d60(CountedObject_1424552f0** result, const char* string, size_t length);

void* FUN_1424552f0(Subject_1424552f0* subject, int value, const char* string, size_t length)
{
    CountedObject_1424552f0* handle;

    if (length == (size_t)-1) {
        length = (size_t)-1;
        do {
            ++length;
        } while (string[length] != 0);
    }

    FUN_142122d60(&handle, string, length);

    void* result = subject->unk18(value, &handle);

    CountedObject_1424552f0* counted =
        (CountedObject_1424552f0*)((uintptr_t)handle & ~(uintptr_t)3);
    long before = _InterlockedExchangeAdd(&counted->refCount, -1);
    long after = before - 1;
    if (after == 0)
        DAT_146577eb0->unk60(counted);

    return result;
}
}   // namespace f4m_1424552f0

// @f4 0x142455380
namespace f4m_142455380 {
struct StrData_142455380 {
    char pad0[8];
    volatile long refCount;
};

struct StrRef_142455380 {
    uint64_t bits;
};

struct Heap_142455380 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern Heap_142455380* DAT_146577eb0;

uint64_t FUN_142110020(const char* s);
void FUN_142122ec0(StrRef_142455380* s);
void FUN_142124240(StrRef_142455380* s, const char* str, uint64_t len);

struct Obj_142455380 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* Get(uint32_t id, StrRef_142455380* name);
};

void* FUN_142455380(Obj_142455380* self, uint32_t id, const char* str, int64_t len)
{
    if (len == -1)
        len = FUN_142110020(str);
    StrRef_142455380 name;
    FUN_142122ec0(&name);
    FUN_142124240(&name, str, len);
    void* result = self->Get(id, &name);
    StrData_142455380* d = (StrData_142455380*)(name.bits & ~3ull);
    if (_InterlockedDecrement(&d->refCount) == 0)
        DAT_146577eb0->Free(d);
    return result;
}
}   // namespace f4m_142455380

// @f4 0x142455420
namespace f4m_142455420 {
struct HashKey
{
    uint8_t unk00[0x10];
    uint64_t hash;
};

struct HashNode
{
    uint8_t first[0x18];
    void* second;
};

struct HashEntry
{
    intptr_t nextInChain;
    HashNode value;
};

struct HashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;
    HashEntry entries[1];
};

// Open hash set of nodes keyed by an object with a cached hash value.
struct NodeHashSet
{
    HashTable* table;

    intptr_t FUN_142453d40(const HashKey& key, uint64_t hashValue) const;

    const HashNode* Get(const HashKey& key) const
    {
        HashTable* current = table;
        if (current)
        {
            intptr_t index = FUN_142453d40(key, current->sizeMask & key.hash);
            if (index >= 0)
                return &current->entries[index].value;
        }
        return 0;
    }
};

struct NodeHash
{
    NodeHashSet set;

    void* const* Get(const HashKey& key) const
    {
        const HashNode* node = set.Get(key);
        if (node)
            return &node->second;
        return 0;
    }
};

struct NodeRegistry
{
    uint64_t unk00;
    NodeHash nodes;
};

struct NodeRegistryOwner
{
    NodeRegistry* registry;

    void* FUN_142455420(const HashKey& key);
};

void* NodeRegistryOwner::FUN_142455420(const HashKey& key)
{
    void* const* value = registry->nodes.Get(key);
    return value ? *value : 0;
}
}   // namespace f4m_142455420

// @f4 0x142455470
namespace f4m_142455470 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142455470(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142455470

// @f4 0x142455480
namespace f4m_142455480 {
extern "C" void FUN_142123730(void* self, void* src);
extern "C" uint64_t FUN_142124600(void* data, uint64_t len, uint32_t seed);

struct Cls_142455480 {
    uint8_t unk00[0x10];
    uint32_t f10;
    uint32_t pad14;
    uint64_t f18;
    uint64_t f20;
};

extern "C" Cls_142455480* FUN_142455480(Cls_142455480* self, uint32_t a, void* src)
{
    uint8_t* rdi = reinterpret_cast<uint8_t*>(self) + 0x10;
    *reinterpret_cast<uint32_t*>(rdi) = a;
    FUN_142123730(rdi + 8, src);
    uint64_t rcx = *reinterpret_cast<uint64_t*>(src);
    rcx &= 0xFFFFFFFFFFFFFFFCULL;
    uint64_t rdx = *reinterpret_cast<uint64_t*>(rcx);
    rcx += 0xC;
    rdx &= 0x7FFFFFFFFFFFFFFFULL;
    uint64_t rax = FUN_142124600(reinterpret_cast<void*>(rcx), rdx, 0x1505);
    int64_t idx = *reinterpret_cast<int32_t*>(rdi);
    uint64_t result = static_cast<uint64_t>(idx) + rax;
    *reinterpret_cast<uint64_t*>(rdi + 0x10) = result;
    return reinterpret_cast<Cls_142455480*>(rdi);
}
}   // namespace f4m_142455480

// @f4 0x1424554e0
namespace f4m_1424554e0 {
namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 lengthAndFlags;
        unsigned int references;
        char data[1];
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    void operator=(const String& other);
    static unsigned __int64 BernsteinHashFunction(const void* text, unsigned __int64 length, unsigned __int64 seed);
};

namespace Render {
namespace Text {

class StyleManagerBase {
public:
    enum KeyType : int {};
};

}
}

namespace GFx {
namespace Text {

struct StyleKey {
    Render::Text::StyleManagerBase::KeyType Type;
    String Value;
    unsigned __int64 HashValue;
};

class StyleManager;

class TextStyleParserHandlerBase {
public:
    StyleManager* pManager;

protected:
    const StyleKey& GetTempStyleKey(Render::Text::StyleManagerBase::KeyType t, const String& val);
};

// src: PC_PDB_2019 0x1424554e0
const StyleKey& TextStyleParserHandlerBase::GetTempStyleKey(Render::Text::StyleManagerBase::KeyType t, const String& val)
{
    StyleKey* key = (StyleKey*)((char*)pManager + 0x10);
    key->Type = t;
    key->Value = val;
    String::DataDesc* header = (String::DataDesc*)(val.HeapTypeBits & ~static_cast<unsigned __int64>(3));
    unsigned __int64 hash = String::BernsteinHashFunction(header->data, header->lengthAndFlags & 0x7fffffffffffffffui64, 5381);
    key->HashValue = hash + key->Type;
    return *key;
}

}
}

}
}   // namespace f4m_1424554e0

// @f4 0x142455550
namespace f4m_142455550 {
namespace Scaleform {
namespace Render {
namespace Text {

template <class C>
class SGMLParser {
public:
    static bool ParseHexInt(unsigned long* pval, const C* pstr, unsigned long long len);
};


struct Style_142455550 {
    char pad[0x40];
    uint32_t color;
    char pad1[0x4a - 0x44];
    uint16_t presentMask;

};

}
}

namespace GFx {
namespace Text {

struct CSSToken_142455550 {
    uint32_t type;
    const wchar_t* text;
    unsigned long long length;
};

struct TokenArray_142455550 {
    CSSToken_142455550* data;
    unsigned long long size;
};

struct StyleArray_142455550 {
    Render::Text::Style_142455550** data;
    unsigned long long size;
};

class TextStyleParserHandler_142455550 {
public:
    void FUN_142455550(const StyleArray_142455550& styles, const TokenArray_142455550& value);
};

// src: PC_PDB_2019 0x142455550 (TextStyleParserHandler<wchar_t>::HandleColor)
void TextStyleParserHandler_142455550::FUN_142455550(const StyleArray_142455550& styles, const TokenArray_142455550& value)
{
    unsigned long long index = 0;
    if (value.data[0].type == 2) {
        index = 1;
        if (value.size < 2)
            return;
    }
    const CSSToken_142455550& tok = value.data[index];
    if (tok.type != 4 || tok.length != 7)
        return;
    const wchar_t* digits = tok.text + 1;
    unsigned long colval = 0;
    Render::Text::SGMLParser<wchar_t>::ParseHexInt(&colval, digits, 6);
    unsigned long long i = 0;
    if (i < styles.size) {
        uint32_t rgb = colval & 0xffffff;
        do {
            Render::Text::Style_142455550* style = styles.data[i];
            style->color &= 0xff000000;
            style->color |= rgb;
            style->presentMask |= 1;
            ++i;
        } while (i < styles.size);
    }
}

}
}
}
}   // namespace f4m_142455550

// @f4 0x1424555e0
namespace f4m_1424555e0 {
extern const char DAT_143029ec0[];
extern const char DAT_143029ec8[];
extern const char DAT_142c9c200[];

namespace Scaleform {

typedef uint64_t UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T>
inline T Min(T a, T b)
{
    return (a < b) ? a : b;
}

namespace Render {
namespace Text {

struct Style {
    uint64_t unk00[14];
    uint16_t unk70;
    uint16_t Flags;

    void SetDisplay(unsigned display) { Flags = (uint16_t)((Flags & 0xe7ff) | ((display & 3) << 11) | 0x100); }
};

template <class Char>
class SGMLCharIter {
public:
    static int StrCompare(const Char* p1, const char* p2, UPInt len);
};

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

template <class Char>
struct CSSToken {
    int Type;
    const Char* pStr;
    UPInt Length;
};

template <class Char>
class TextStyleParserHandler {
private:
    void HandleDisplay(const Array<Render::Text::Style*>& styles, const Array<CSSToken<Char> >& value);

    void* vtable;
    void* pData;
};

// src: PC_PDB_2019 0x1424555e0
template <>
void TextStyleParserHandler<wchar_t>::HandleDisplay(const Array<Render::Text::Style*>& styles,
                                                     const Array<CSSToken<wchar_t> >& value)
{
    UPInt idx = 0;
    if (value[0].Type == 2) {
        idx = 1;
        if (value.GetSize() < 2) {
            return;
        }
    }
    const CSSToken<wchar_t>& token = value[idx];
    if (token.Type != 0 && (token.Type != 1 || token.Length <= 2)) {
        return;
    }
    const wchar_t* pStr = token.pStr;
    UPInt len = token.Length;
    if (token.Type == 1) {
        ++pStr;
        len -= 2;
    }
    unsigned display = 1;
    if (Render::Text::SGMLCharIter<wchar_t>::StrCompare(pStr, DAT_143029ec0, Min<UPInt>(len, 6)) == 0) {
        display = 0;
    } else if (Render::Text::SGMLCharIter<wchar_t>::StrCompare(pStr, DAT_143029ec8, Min<UPInt>(len, 5)) != 0) {
        display = (Render::Text::SGMLCharIter<wchar_t>::StrCompare(pStr, DAT_142c9c200, Min<UPInt>(len, 4)) == 0) ? 2 : 0;
    }
    for (UPInt i = 0; i < styles.GetSize(); ++i) {
        styles[i]->SetDisplay(display);
    }
}

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1424555e0

// @f4 0x142455870
namespace f4m_142455870 {
struct Style {
    uint8_t pad0[0x46];
    uint16_t field_46;
    uint8_t pad48[0x2];
    uint16_t field_4a;
};

struct StyleArray {
    Style** data;
    uint64_t count;
};

struct Token {
    uint32_t type;
    uint8_t pad4[0x4];
    uint64_t text;
    uint64_t length;
};

struct TokenArray {
    Token* data;
    uint64_t count;
};

bool FUN_1423e47e0(float* value, const void* text, uint64_t length);

static inline void Help_1(uint64_t& num, StyleArray*& styles, float& fontSize)
{
    for (; num < (&styles->count)[0]; num += 1) {
        Style* style = styles->data[num];
        uint16_t converted;
        auto t1 = fontSize < 3276.8f ? (unsigned int)(int64_t)(fontSize * 2e+01f) : 0xffff;
        converted = t1;
        style->field_4a |= 8;
        style->field_46 = converted;
    }
}

static __forceinline void Help_2(uint64_t num, StyleArray* styles, float fontSize)
{
    Help_1(num, styles, fontSize);
}

void FUN_142455870(uint32_t self, StyleArray* styles, TokenArray* value)
{
    uint64_t num = 0;
    Token* tokens = value->data;
    uint64_t idx = 0;
    if (tokens[0].type == 2) {
        idx = 1;
        if (value->count < 2)
            return;
    }
    if (tokens[idx].type != 3)
        return;

    {
        float fontSize = 0.0f;
        FUN_1423e47e0(&fontSize, (const void*)tokens[idx].text, tokens[idx].length);

        if (fontSize == 0.0f)
            return;
        if (num > (&styles->count)[0])
            return;

        Help_2(num, styles, fontSize);
    }
}
}   // namespace f4m_142455870

// @f4 0x142455930
namespace f4m_142455930 {
// src: PC_PDB_2019 0x142455930 (Scaleform/GFx/Text/Text_StyleSheet.cpp)
// TextStyleParserHandler<wchar_t>::HandleFontStyle: CSS "font-style: normal | italic" sets every style's italic flag.

namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (Alg::Min)
namespace Alg {
template <class T>
inline T Min(const T a, const T b) { return (a < b) ? a : b; }
}

// src: Scaleform SDK (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
};

// src: Scaleform SDK (Array<T, SID, SizePolicy>: data, size, policy)
template <class T, int SID, class SizePolicy>
class Array
{
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    UPInt Policy;
};

namespace Render {
namespace Text {

// src: PC_PDB_2019 (Render::Text::TextFormat)
class TextFormat
{
public:
    void SetItalic(bool italic = true);
};

// src: PC_PDB_2019 (Render::Text::Style: the text format first)
class Style
{
public:
    TextFormat mTextFormat;
};

// src: PC_PDB_2019 (Render::Text::SGMLCharIter<Char>)
template <class Char>
class SGMLCharIter
{
public:
    static int StrCompare(const Char* dst, const char* src, UPInt len);
};

}
}

namespace GFx {
namespace Text {

// src: Scaleform SDK (CSSTokenType, the values this function tests)
enum CSSTokenType
{
    CSS_Token_Ident = 0,
    CSS_Token_String = 1,
    CSS_Token_Whitespace = 2
};

// src: PC_PDB_2019 (CSSToken<Char>)
template <class Char>
struct CSSToken
{
    CSSTokenType Type;
    const Char* pBuffer;
    UPInt Length;
};

// src: PC_PDB_2019 (TextStyleParserHandler<Char>)
template <class Char>
class TextStyleParserHandler
{
public:
    typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> StyleArray;
    typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> TokenArray;

    void HandleFontStyle(const StyleArray& styles, const TokenArray& value);
};

template <class Char>
void TextStyleParserHandler<Char>::HandleFontStyle(const StyleArray& styles, const TokenArray& value)
{
    UPInt idx = 0;
    if (value[0].Type == CSS_Token_Whitespace)
    {
        idx = 1;
        if (value.GetSize() < 2)
            return;
    }
    const CSSToken<Char>& token = value[idx];
    if (token.Type == CSS_Token_Ident || (token.Type == CSS_Token_String && token.Length > 2))
    {
        const Char* pstr = token.pBuffer;
        UPInt len = token.Length;
        if (token.Type == CSS_Token_String)
        {
            pstr++;
            len -= 2;
        }
        if (!Render::Text::SGMLCharIter<Char>::StrCompare(pstr, "normal", Alg::Min<UPInt>(len, 6)))
        {
            for (UPInt i = 0; i < styles.GetSize(); i++)
                styles[i]->mTextFormat.SetItalic(false);
        }
        else if (!Render::Text::SGMLCharIter<Char>::StrCompare(pstr, "italic", Alg::Min<UPInt>(len, 6)))
        {
            for (UPInt i = 0; i < styles.GetSize(); i++)
                styles[i]->mTextFormat.SetItalic(true);
        }
    }
}

template class TextStyleParserHandler<wchar_t>;

}
}
}
}   // namespace f4m_142455930

// @f4 0x142455a30
namespace f4m_142455a30 {
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat;
}
}
}
void FUN_142455a30(uint8_t *self, uint8_t *a1,uint8_t *a2);
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat {
public:
    void SetBold(bool);
};
}
}
}

int FUN_1423e5860(wchar_t *, char *, uint64_t);

void FUN_142455a30(uint8_t *self, uint8_t *a1,uint8_t *a2)
{
    int *v1;
    int v2;
    uint64_t v3;
    wchar_t *v4;
    uint64_t v5;
    uint64_t _Var6;

    v1 = *(int **)a2;
    v3 = 0;
    v5 = v3;
    if (((*v1 != 2) || (v5 = 1, 2 <= *(uint64_t *)(a2 + 8))) && ((v2 = v1[v5 * 6], v2 == 0 || ((v2 == 1 && (2 < *(uint64_t *)(v1 + v5 * 6 + 4))))))) {
        v4 = *(wchar_t **)(v1 + v5 * 6 + 2);
        v5 = *(uint64_t *)(v1 + v5 * 6 + 4);
        if (v2 == 1) {
            v4 = v4 + 1;
            v5 = v5 - 2;
        }
        _Var6 = 6;
        if (v5 < 6) {
            _Var6 = v5;
        }
        v2 = FUN_1423e5860(v4,"normal",_Var6);
        if (v2 == 0) {
            for (; v3 < *(uint64_t *)(a1 + 8); v3 = v3 + 1) {
                ((Scaleform::Render::Text::TextFormat *)(*(uint8_t **)(*(int64_t *)a1 + v3 * 8)))->SetBold(false);
            }
        }
        else {
            _Var6 = 4;
            if (v5 < 4) {
                _Var6 = v5;
            }
            v2 = FUN_1423e5860(v4,"bold",_Var6);
            if (v2 == 0) {
                for (; v3 < *(uint64_t *)(a1 + 8); v3 = v3 + 1) {
                    ((Scaleform::Render::Text::TextFormat *)(*(uint8_t **)(*(int64_t *)a1 + v3 * 8)))->SetBold(true);
                }
            }
        }
    }
    return;
}
}   // namespace f4m_142455a30

// @f4 0x142455b30
namespace f4m_142455b30 {
namespace Scaleform {
struct ArrayDefaultPolicy;

template <class T, int Heap, class Policy> class Array {
public:
    size_t GetSize() const { return size; }
    const T& operator[](size_t index) const { return data[index]; }

private:
    T* data;
    size_t size;
    size_t capacity;
};

namespace Render {
namespace Text {
class TextFormat {};

struct Style {
    TextFormat textFormat;
};

extern "C" void FUN_142271970(TextFormat* format, bool enabled); // TextFormat::SetKerning

template <class Char> class SGMLCharIter {
public:
    static int StrCompare(const Char* text, const char* keyword, size_t count);
};
}
}

namespace GFx {
namespace Text {
enum CSSTokenType { kIdentifier, kQuotedString, kLeadingSeparator };

template <class Char> struct CSSToken {
    CSSTokenType type;
    const Char* text;
    size_t length;
};

template <class Char> class TextStyleParserHandler {
    typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> Styles;
    typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> Tokens;
    void HandleKerning(const Styles& styles, const Tokens& tokens);
};

extern "C" const char DAT_142c937f4[5]; // "true"
extern "C" const char DAT_142c937ec[6]; // "false"

// src: PC_PDB_2019 0x142455b30
template <> void TextStyleParserHandler<wchar_t>::HandleKerning(const Styles& styles, const Tokens& tokens)
{
    size_t valueIndex = 0;
    if (tokens[0].type == kLeadingSeparator) {
        ++valueIndex;
        if (tokens.GetSize() < 2)
            return;
    }

    const CSSToken<wchar_t>& value = tokens[valueIndex];
    if (value.type != kIdentifier && (value.type != kQuotedString || value.length <= 2))
        return;

    const wchar_t* text = value.text;
    size_t length = value.length;
    if (value.type == kQuotedString) {
        ++text;
        length -= 2;
    }

    typedef Render::Text::SGMLCharIter<wchar_t> CharIter;
    if (CharIter::StrCompare(text, DAT_142c937f4, length < 4 ? length : 4) == 0) {
        for (size_t index = 0; index < styles.GetSize(); ++index)
            Render::Text::FUN_142271970(&styles[index]->textFormat, true);
    } else if (CharIter::StrCompare(text, DAT_142c937ec, length < 5 ? length : 5) == 0) {
        for (size_t index = 0; index < styles.GetSize(); ++index)
            Render::Text::FUN_142271970(&styles[index]->textFormat, false);
    }
}
}
}
}
}   // namespace f4m_142455b30

// @f4 0x142455c30
namespace f4m_142455c30 {
// src: PC_PDB_2019 (namespaces, class names, member names and layouts)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned short UInt16;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
namespace Text {

    class ParagraphFormat {
    public:
        enum {
            PresentMask_Leading = 0x8
        };

        void SetLeading(SInt16 leading)
        {
            Leading = leading;
            PresentMask |= PresentMask_Leading;
        }

        char Unknown00[0x0c];
        SInt16 Leading;       // +0x0c
        char Unknown0e[0x04];
        UInt16 PresentMask;   // +0x12
    };

    struct Style {
        char mTextFormat[0x60];
        ParagraphFormat mParagraphFormat;   // +0x60
    };

    template <class Char>
    class SGMLParser {
    public:
        static bool ParseFloat(float* pdestVal, const Char* pstr, UPInt len);
    };

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

    enum CSSTokenType {
        Tok_Unknown = 0,
        Tok_Ident = 1,
        Tok_Whitespace = 2,
        Tok_Number = 3
    };

    template <class Char>
    struct CSSToken {
        int Type;
        const Char* pData;
        UPInt Length;
    };

    template <class Char>
    class TextStyleParserHandler {
        typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> StyleArray;
        typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> TokenArray;

    private:
        void HandleLeading(const StyleArray& styles, const TokenArray& value);
    };

    // src: PC_PDB_2019 0x142455c30
    template <>
    void TextStyleParserHandler<wchar_t>::HandleLeading(const StyleArray& styles, const TokenArray& value)
    {
        UPInt i = 0;
        if (value[0].Type == Tok_Whitespace) {
            ++i;
            if (value.GetSize() < 2) {
                return;
            }
        }
        if (value[i].Type == Tok_Number) {
            UPInt len = value[i].Length;
            const wchar_t* pstr = value[i].pData;
            float num = 0;
            Render::Text::SGMLParser<wchar_t>::ParseFloat(&num, pstr, len);
            if (num != 0) {
                UPInt j = 0;
                if (j < styles.GetSize()) {
                    SInt16 leading = (SInt16)num;
                    for (; j < styles.GetSize(); ++j) {
                        styles[j]->mParagraphFormat.SetLeading(leading);
                    }
                }
            }
        }
    }

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142455c30

// @f4 0x142455cd0
namespace f4m_142455cd0 {
// src: PC_PDB_2019 (namespaces, class names, member names and layouts)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned short UInt16;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
namespace Text {

    struct TextFormat {
        char beforeLetterSpacing[68];
        SInt16 LetterSpacing;
        char beforeMask[4];
        UInt16 PresentMask;
        void SetLetterSpacing(SInt16 v) { LetterSpacing = v; PresentMask |= 2; }
    };
    struct Style {
        TextFormat mTextFormat;
    };
    template <class Char>
    class SGMLParser {
    public:
        static bool ParseFloat(float* pdestVal, const Char* pstr, UPInt len);
    };

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

    enum CSSTokenType {
        Tok_Unknown = 0,
        Tok_Ident = 1,
        Tok_Whitespace = 2,
        Tok_Number = 3
    };

    template <class Char>
    struct CSSToken {
        int Type;
        const Char* pData;
        UPInt Length;
    };

    template <class Char>
    class TextStyleParserHandler {
        typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> StyleArray;
        typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> TokenArray;

    private:
        void HandleLetterSpacing(const StyleArray& styles, const TokenArray& value);
    };

    // src: PC_PDB_2019 0x142455cd0
    template <>
    void TextStyleParserHandler<wchar_t>::HandleLetterSpacing(const StyleArray& styles, const TokenArray& value)
    {
        UPInt i = 0;
        if (value[0].Type == Tok_Whitespace) {
            ++i;
            if (value.GetSize() < 2) {
                return;
            }
        }
        if (value[i].Type == Tok_Number) {
            UPInt len = value[i].Length;
            const wchar_t* pstr = value[i].pData;
            float num = 0;
            Render::Text::SGMLParser<wchar_t>::ParseFloat(&num, pstr, len);
            if (num != 0) {
                UPInt j = 0;
                if (j < styles.GetSize()) {
                    SInt16 valueToSet = static_cast<SInt16>(num * 20.0f);
                    for (; j < styles.GetSize(); ++j) {
                        styles[j]->mTextFormat.SetLetterSpacing(valueToSet);
                    }
                }
            }
        }
    }

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142455cd0

// @f4 0x142455d80
namespace f4m_142455d80 {
// src: PC_PDB_2019 (namespaces, class names, member names and layouts)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned short UInt16;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
namespace Text {

    struct ParagraphFormat {
        char beforeLeftMargin[14];
        UInt16 LeftMargin;
        char beforeMask[2];
        UInt16 PresentMask;
        void SetLeftMargin(UInt16 v) { LeftMargin = v; PresentMask |= 16; }
    };
    struct Style {
        char textFormat[0x60];
        ParagraphFormat mParagraphFormat;
    };
    template <class Char>
    class SGMLParser {
    public:
        static bool ParseFloat(float* pdestVal, const Char* pstr, UPInt len);
    };

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

    enum CSSTokenType {
        Tok_Unknown = 0,
        Tok_Ident = 1,
        Tok_Whitespace = 2,
        Tok_Number = 3
    };

    template <class Char>
    struct CSSToken {
        int Type;
        const Char* pData;
        UPInt Length;
    };

    template <class Char>
    class TextStyleParserHandler {
        typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> StyleArray;
        typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> TokenArray;

    private:
        void HandleMarginLeft(const StyleArray& styles, const TokenArray& value);
    };

    // src: PC_PDB_2019 0x142455d80
    template <>
    void TextStyleParserHandler<wchar_t>::HandleMarginLeft(const StyleArray& styles, const TokenArray& value)
    {
        UPInt i = 0;
        if (value[0].Type == Tok_Whitespace) {
            ++i;
            if (value.GetSize() < 2) {
                return;
            }
        }
        if (value[i].Type == Tok_Number) {
            UPInt len = value[i].Length;
            const wchar_t* pstr = value[i].pData;
            float num = 0;
            Render::Text::SGMLParser<wchar_t>::ParseFloat(&num, pstr, len);
            if (num != 0) {
                UPInt j = 0;
                if (j < styles.GetSize()) {
                    UInt16 valueToSet = static_cast<UInt16>(num);
                    for (; j < styles.GetSize(); ++j) {
                        styles[j]->mParagraphFormat.SetLeftMargin(valueToSet);
                    }
                }
            }
        }
    }

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142455d80

// @f4 0x142455e20
namespace f4m_142455e20 {
struct CallbackContext;

struct TextFieldFormat
{
    int16_t size;
    uint16_t presentFields;
};

struct TextField
{
    void* dispatch;
    uint8_t objectState[0x68];
    TextFieldFormat format;
};

struct TextFieldList
{
    TextField** fields;
    size_t count;
};

struct CallbackArgument
{
    uint32_t type;
    const wchar_t* text;
    size_t length;
};

struct CallbackArguments
{
    const CallbackArgument* values;
    size_t count;
};

bool FUN_1423e47e0(float* result, const wchar_t* text, size_t length);

void FUN_142455e20(CallbackContext*, const TextFieldList& fields, const CallbackArguments& args)
{
    size_t index = 0;
    const CallbackArgument* values = args.values;
    if (values[0].type == 2)
    {
        index = 1;
        if (args.count < 2)
            return;
    }
    const CallbackArgument& argument = values[index];
    if (argument.type == 3)
    {
        float size = 0.0f;
        FUN_1423e47e0(&size, argument.text, argument.length);
        size_t fieldIndex = 0;
        if (size != 0.0f && fieldIndex < fields.count)
        {
            const int16_t fontSize = static_cast<int16_t>(static_cast<int64_t>(size));

            do
            {
                TextFieldFormat& format = fields.fields[fieldIndex]->format;
                format.presentFields |= 0x20;
                format.size = fontSize;
            } while (++fieldIndex < fields.count);
        }
    }
}
}   // namespace f4m_142455e20

// @f4 0x142455ec0
namespace f4m_142455ec0 {
int FUN_1423e5860(wchar_t *, char *, uint64_t);

void FUN_142455ec0(uint8_t *self, uint8_t *a1,uint8_t *a2)
{
    uint16_t *v1;
    int *v2;
    int64_t v3;
    int v4;
    uint64_t v5;
    wchar_t *v6;
    uint64_t v7;
    uint64_t _Var8;

    v2 = *(int **)a2;
    v5 = 0;
    v7 = v5;
    if (((*v2 != 2) || (v7 = 1, 2 <= *(uint64_t *)(a2 + 8))) && ((v4 = v2[v7 * 6], v4 == 0 || ((v4 == 1 && (2 < *(uint64_t *)(v2 + v7 * 6 + 4))))))) {
        v6 = *(wchar_t **)(v2 + v7 * 6 + 2);
        v7 = *(uint64_t *)(v2 + v7 * 6 + 4);
        if (v4 == 1) {
            v6 = v6 + 1;
            v7 = v7 - 2;
        }
        _Var8 = 4;
        if (v7 < 4) {
            _Var8 = v7;
        }
        v4 = FUN_1423e5860(v6,"left",_Var8);
        if (v4 == 0) {
            if (v5 < *(uint64_t *)(a1 + 8)) {
                do {
                    v5 = v5 + 1;
                    v3 = *(int64_t *)(*(int64_t *)a1 + -8 + v5 * 8);
                    v1 = (uint16_t *)(v3 + 0x72);
                    *v1 = *v1 & 63999;
                    v1 = (uint16_t *)(v3 + 0x72);
                    *v1 = *v1 | 1;
                } while (v5 < *(uint64_t *)(a1 + 8));
            }
        }
        else {
            _Var8 = 6;
            if (v7 < 6) {
                _Var8 = v7;
            }
            v4 = FUN_1423e5860(v6,"center",_Var8);
            if (v4 == 0) {
                if (v5 < *(uint64_t *)(a1 + 8)) {
                    do {
                        v5 = v5 + 1;
                        v1 = (uint16_t *)(*(int64_t *)(*(int64_t *)a1 + -8 + v5 * 8) + 0x72);
                        *v1 = *v1 | 0x601;
                    } while (v5 < *(uint64_t *)(a1 + 8));
                }
            }
            else {
                _Var8 = 5;
                if (v7 < 5) {
                    _Var8 = v7;
                }
                v4 = FUN_1423e5860(v6,"right",_Var8);
                if (v4 == 0) {
                    if (v5 < *(uint64_t *)(a1 + 8)) {
                        do {
                            v5 = v5 + 1;
                            v3 = *(int64_t *)(*(int64_t *)a1 + -8 + v5 * 8);
                            v1 = (uint16_t *)(v3 + 0x72);
                            *v1 = *v1 & 0xfbff;
                            v1 = (uint16_t *)(v3 + 0x72);
                            *v1 = *v1 | 0x201;
                        } while (v5 < *(uint64_t *)(a1 + 8));
                    }
                }
                else {
                    _Var8 = 7;
                    if (v7 < 7) {
                        _Var8 = v7;
                    }
                    v4 = FUN_1423e5860(v6,"justify",_Var8);
                    if ((v4 == 0) && (v5 < *(uint64_t *)(a1 + 8))) {
                        do {
                            v5 = v5 + 1;
                            v3 = *(int64_t *)(*(int64_t *)a1 + -8 + v5 * 8);
                            v1 = (uint16_t *)(v3 + 0x72);
                            *v1 = *v1 & 0xfdff;
                            v1 = (uint16_t *)(v3 + 0x72);
                            *v1 = *v1 | 0x401;
                        } while (v5 < *(uint64_t *)(a1 + 8));
                    }
                }
            }
        }
    }
    return;
}
}   // namespace f4m_142455ec0
