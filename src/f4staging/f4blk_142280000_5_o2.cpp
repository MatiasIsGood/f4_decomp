// src/f4staging/f4blk_142280000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422853e0
namespace f4m_1422853e0 {
struct FixedWStr {
    unsigned short Data[24]; // +0x00
    unsigned char Len;       // +0x30
};

struct WStrRef {
    const unsigned short* pStr; // +0x00
    unsigned __int64 Len;       // +0x08
};

static inline int CompareWStr2(const unsigned short* s1, unsigned __int64 len1, const unsigned short* s2, unsigned __int64 len2) {
    if (len1) {
        int ilen2 = static_cast<int>(len2);
        int ilen1 = static_cast<int>(len1);
        unsigned int c1, c2;
        do {
            c1 = *s1++;
            c2 = *s2++;
            --len1;
        } while (len1 && c1 && c1 == c2 && --len2);
        if (c1 == c2 && len2)
            return ilen1 - ilen2;
        return static_cast<int>(c1) - static_cast<int>(c2);
    }
    return -static_cast<int>(len2);
}

int EqualWStr_1422853e0(const FixedWStr& a, const WStrRef& b) {
    return CompareWStr2(b.pStr, b.Len, a.Data, a.Len) == 0;
}
}   // namespace f4m_1422853e0

// @f4 0x142285fd0
namespace f4m_142285fd0 {
// src: PC_PDB_2019 0x142285fd0
// Scaleform::Render::Text::DocView::ImageSubstitutor::FindImageDesc

namespace Scaleform {
namespace Render {
namespace Text {

struct ImageDesc;

namespace DocView {

struct ImageSubstitutor {
    struct Element {
        wchar_t SubString[20];
        ImageDesc* pImageDesc;
        unsigned char SubStringLen;
    };

    struct ElementArray {
        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
    };

    ElementArray Elements;

    // Compares the text (limited to n1 characters) with a substring of n2 characters.
    static int CompareSubString(const wchar_t* p1, unsigned __int64 n1, const wchar_t* p2, unsigned __int64 n2)
    {
        int r;
        unsigned __int64 a = n1;
        unsigned __int64 len = n2;
        if (n1 != 0) {
            unsigned __int64 total = len;
            int c1, c2;
            do {
                c1 = *p1++;
                c2 = *p2++;
                if (--a == 0 || c1 == 0 || c1 != c2) break;
            } while (--len != 0);
            if (c1 != c2 || len == 0) r = c1 - c2;
            else r = (int)n1 - (int)total;
        } else {
            r = -(int)len;
        }
        return r;
    }

    ImageDesc* FindImageDesc(const wchar_t* pstr, unsigned __int64 maxlen, unsigned __int64* ptextLen);
};

ImageDesc* ImageSubstitutor::FindImageDesc(const wchar_t* pstr, unsigned __int64 maxlen, unsigned __int64* ptextLen)
{
    unsigned __int64 index = 0;
    __int64 count = Elements.Size;
    while (count > 0) {
        __int64 half = count >> 1;
        unsigned __int64 mid = index + half;
        Element& e = Elements.Data[mid];
        if (-CompareSubString(pstr, maxlen, e.SubString, e.SubStringLen) < 0) {
            index = mid + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    if (index < Elements.Size) {
        Element& e = Elements.Data[index];
        if (CompareSubString(pstr, maxlen, e.SubString, e.SubStringLen) == 0) {
            if (ptextLen) *ptextLen = Elements.Data[index].SubStringLen;
            return Elements.Data[index].pImageDesc;
        }
    }
    return 0;
}

}
}
}
}
}   // namespace f4m_142285fd0
