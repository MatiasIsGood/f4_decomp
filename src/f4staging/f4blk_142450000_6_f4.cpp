// src/f4staging/f4blk_142450000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142456b70
namespace f4m_142456b70 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_StyleSheet.cpp, TextStyleParserHandler<T>::PushCSSSelectorProperty
// src: PC_PDB_2019 0x142456b70
extern "C" int strcmp(const char*, const char*);

namespace Scaleform {

typedef size_t UPInt;

class IMemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* DAT_146577eb0_heap;

struct StringData { UPInt Size; long RefCount; char Data[1]; };

class String {
public:
    UPInt HData;
    String();
    void AppendString(const wchar_t* pstr, long long len);
    ~String()
    {
        StringData* d = GetData();
        if (_InterlockedDecrement(&d->RefCount) == 0)
            DAT_146577eb0_heap->Free(d);
    }
    StringData* GetData() const { return (StringData*)(HData & ~(UPInt)3); }
    bool operator == (const char* str) const { return strcmp(GetData()->Data, str) == 0; }
};

struct ArrayDefaultPolicy {};

template<class T, int, class P = ArrayDefaultPolicy> class Array {
public:
    T* Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
};

namespace Render { namespace Text { struct Style; } }

namespace GFx { namespace Text {

template<class T> struct CSSToken {
    int Type;
    const T* pBase;
    UPInt Length;
};

template<class T> class CSSHandler { public: virtual ~CSSHandler() {} };
class TextStyleParserHandlerBase { public: virtual ~TextStyleParserHandlerBase() {} };

template<class T>
class TextStyleParserHandler : public CSSHandler<T>, public TextStyleParserHandlerBase
{
public:
    typedef Render::Text::Style Style;
    void FUN_142455550(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_1424555e0(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142455720(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142455870(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142455930(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142455a30(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142455b30(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142455c30(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142455cd0(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142455d80(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142455e20(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142455ec0(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142456080(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void FUN_142456180(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);

    virtual void PushCSSSelectorProperty(const CSSToken<T>& name,
                                         const Array< CSSToken<T>, 2 >& value,
                                         void* pdata);
};

template <typename T>
void TextStyleParserHandler<T>::PushCSSSelectorProperty(const CSSToken<T>& name,
                                                        const Array< CSSToken<T>, 2 >& value,
                                                        void* pdata)
{
    String sname;
    sname.AppendString(name.pBase, (long long)name.Length);

    Array<Style*,2>* parr = (Array<Style*,2>*)pdata;

    if (value.GetSize() < 1) return;

    if      (sname == "color")              FUN_142455550(*parr, value);
    else if (sname == "display")            FUN_1424555e0(*parr, value);
    else if (sname == "font-family")        FUN_142455720(*parr, value);
    else if (sname == "font-size")          FUN_142455870(*parr, value);
    else if (sname == "font-style")         FUN_142455930(*parr, value);
    else if (sname == "font-weight")        FUN_142455a30(*parr, value);
    else if (sname == "kerning")            FUN_142455b30(*parr, value);
    else if (sname == "leading")            FUN_142455c30(*parr, value);
    else if (sname == "letter-spacing")     FUN_142455cd0(*parr, value);
    else if (sname == "margin-left")        FUN_142455d80(*parr, value);
    else if (sname == "margin-right")       FUN_142455e20(*parr, value);
    else if (sname == "text-align")         FUN_142455ec0(*parr, value);
    else if (sname == "text-decoration")    FUN_142456080(*parr, value);
    else if (sname == "text-indent")        FUN_142456180(*parr, value);
}

template void TextStyleParserHandler<wchar_t>::PushCSSSelectorProperty(const CSSToken<wchar_t>&, const Array< CSSToken<wchar_t>, 2 >&, void*);

}}}
}   // namespace f4m_142456b70
