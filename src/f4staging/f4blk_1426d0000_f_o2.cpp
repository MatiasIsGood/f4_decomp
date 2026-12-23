// src/f4staging/f4blk_1426d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <algorithm>
#include <utility>

// @f4 0x1426df150
namespace f4m_1426df150 {
uint64_t FUN_142682470(uint64_t, uint64_t);
void FUN_1426dfef0(uint64_t, uint64_t);

void FUN_1426df150(int64_t argument1,int64_t argument2,int64_t argument3)

{
  int value1;
  
  value1 = (int)(FUN_142682470((uint64_t)(argument2 + 8),(uint64_t)(argument1 + 8)));
  if (value1 < 0) {
    FUN_1426dfef0((uint64_t)(argument2),(uint64_t)(argument1));
  }
  value1 = (int)(FUN_142682470((uint64_t)(argument3 + 8),(uint64_t)(argument2 + 8)));
  if (value1 < 0) {
    FUN_1426dfef0((uint64_t)(argument3),(uint64_t)(argument2));
    value1 = (int)(FUN_142682470((uint64_t)(argument2 + 8),(uint64_t)(argument1 + 8)));
    if (value1 < 0) {
      FUN_1426dfef0((uint64_t)(argument2),(uint64_t)(argument1));
    }
  }
  return;
}
}   // namespace f4m_1426df150

// @f4 0x1426df1f0
namespace f4m_1426df1f0 {
struct Entry_1426df1f0 {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
};
struct Predicate_1426df1f0 { char value; };
void FUN_1426df150(Entry_1426df1f0*, Entry_1426df1f0*, Entry_1426df1f0*, Predicate_1426df1f0);

void FUN_1426df1f0(Entry_1426df1f0* first, Entry_1426df1f0* middle, Entry_1426df1f0* last, Predicate_1426df1f0 comp)
{
    if (last - first > 40) {
        __int64 step = (last - first + 1) / 8;
        FUN_1426df150(first, first + step, first + 2 * step, comp);
        FUN_1426df150(middle - step, middle, middle + step, comp);
        FUN_1426df150(last - 2 * step, last - step, last, comp);
        FUN_1426df150(first + step, middle, last - step, comp);
    } else {
        FUN_1426df150(first, middle, last, comp);
    }
}
}   // namespace f4m_1426df1f0

// @f4 0x1426df310
namespace f4m_1426df310 {
struct FUN_1426df310_Entry
{
    uint32_t field00;
    uint32_t pad04;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
};

FUN_1426df310_Entry* FUN_1426df310(FUN_1426df310_Entry* begin, FUN_1426df310_Entry* end, FUN_1426df310_Entry* out)
{
    if (begin != end)
    {
        uint8_t* src = (uint8_t*)end + 0x30;
        FUN_1426df310_Entry* srcElem = end;
        FUN_1426df310_Entry* dstElem = out;
        ptrdiff_t delta = (uint8_t*)end - (uint8_t*)out - 0x18;
        uint64_t zero = 0;
        uint64_t* dst = &dstElem->field18;

        do
        {
            src -= 0x48;
            --srcElem;
            --dstElem;
            --out;

            dst = &dstElem->field18;

            out->field00 = *(uint32_t*)((uint8_t*)dst + delta);
            dstElem->field08 = *(uint64_t*)(src - 0x28);
            dst[-1] = *(uint64_t*)(src - 0x20);
            dst[0] = *(uint64_t*)(src - 0x18);
            dst[1] = *(uint64_t*)(src - 0x10);
            dst[2] = *(uint64_t*)(src - 8);
            dst[3] = *(uint64_t*)(src);
            dst[4] = *(uint64_t*)(src + 8);
            *(uint64_t*)(src) = zero;
            *(uint64_t*)(src + 8) = zero;
            dst[5] = srcElem->field40;
        } while ((uint8_t*)dst + delta != (uint8_t*)begin);
    }
    return out;
}
}   // namespace f4m_1426df310

// @f4 0x1426df3b0
namespace f4m_1426df3b0 {
struct Reference { void *value; };
void FUN_1426df460(void *a, void *b, void *c, bool flag);

void FUN_1426df3b0(void *a, Reference unused, void *c)
{
    FUN_1426df460(a, unused.value, c, false);
}
}   // namespace f4m_1426df3b0

// @f4 0x1426df3d0
namespace f4m_1426df3d0 {
struct Tag {};
struct Entry {
    uint32_t id;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
};
void* FUN_1426deb10(Entry* first, void* zero, ptrdiff_t count, void* extra, Tag flag);

void* FUN_1426df3d0(Entry* src, Entry* last, Entry* dest, void* extra, Tag flag)
{
    dest->id = src->id;
    dest->f08 = src->f08;
    dest->f10 = src->f10;
    dest->f18 = src->f18;
    dest->f20 = src->f20;
    dest->f28 = src->f28;
    dest->f30 = src->f30;
    dest->f38 = src->f38;
    src->f30 = 0;
    src->f38 = 0;
    dest->f40 = src->f40;
    return FUN_1426deb10(src, 0, last - src, extra, flag);
}
}   // namespace f4m_1426df3d0

// @f4 0x1426df460
namespace f4m_1426df460 {
// src: reasoned from the array-element move and cleanup calls in the target.
extern "C" void FUN_1426deb10(void*, long long, long long, void*, bool) throw(...);
extern "C" void FUN_142681d20(void*);

struct Inner {
    unsigned long long m_first;
    unsigned long long m_count;
    unsigned long long m_data;
    unsigned long long m_end;
    ~Inner();
};

struct Outer {
    unsigned int m_kind;
    unsigned int m_pad;
    unsigned long long m_08;
    unsigned long long m_10;
    unsigned long long m_18;
    unsigned long long m_20;
    Inner m_inner;
};

void FUN_1426df460(Outer* base, Outer* onePast, bool flags)
{
    __declspec(align(16)) Outer temp;
    temp.m_kind = onePast[-1].m_kind;
    temp.m_08 = onePast[-1].m_08;
    temp.m_10 = onePast[-1].m_10;
    temp.m_18 = onePast[-1].m_18;
    temp.m_20 = onePast[-1].m_20;
    temp.m_inner.m_first = onePast[-1].m_inner.m_first;
    temp.m_inner.m_count = onePast[-1].m_inner.m_count;
    temp.m_inner.m_data = onePast[-1].m_inner.m_data;
    onePast[-1].m_inner.m_count = 0;
    onePast[-1].m_inner.m_data = 0;
    temp.m_inner.m_end = onePast[-1].m_inner.m_end;
    onePast[-1].m_kind = base->m_kind;
    onePast[-1].m_08 = base->m_08;
    onePast[-1].m_10 = base->m_10;
    onePast[-1].m_18 = base->m_18;
    onePast[-1].m_20 = base->m_20;
    onePast[-1].m_inner.m_first = base->m_inner.m_first;
    onePast[-1].m_inner.m_count = base->m_inner.m_count;
    onePast[-1].m_inner.m_data = base->m_inner.m_data;
    base->m_inner.m_count = 0;
    base->m_inner.m_data = 0;
    onePast[-1].m_inner.m_end = base->m_inner.m_end;
    long long index = ((char*)onePast - (char*)base - 0x48) / 0x48;
    FUN_1426deb10(base, 0, index, &temp, flags);
}

Inner::~Inner()
{
    FUN_142681d20(this);
}
}   // namespace f4m_1426df460

// @f4 0x1426df570
namespace f4m_1426df570 {
int FUN_14259b790(const void* a, const void* b, unsigned __int64 n);

namespace bnet {

class NodeChildren
{
public:
    NodeChildren& operator=(NodeChildren&& rhs)
    {
        m_pBegin = rhs.m_pBegin;
        m_pEnd = rhs.m_pEnd;
        rhs.m_pBegin = 0;
        rhs.m_pEnd = 0;
        return *this;
    }

    void* m_pBegin;
    void* m_pEnd;
};

class ElementNode
{
public:
    ElementNode& operator=(ElementNode&& rhs)
    {
        m_uiType = rhs.m_uiType;
        m_pKey = rhs.m_pKey;
        m_uiKeyLength = rhs.m_uiKeyLength;
        m_uiValue0 = rhs.m_uiValue0;
        m_uiValue1 = rhs.m_uiValue1;
        m_uiValue2 = rhs.m_uiValue2;
        m_kChildren = static_cast<NodeChildren&&>(rhs.m_kChildren);
        m_uiFlags = rhs.m_uiFlags;
        return *this;
    }

    unsigned __int64 KeyLength() const { return m_uiKeyLength; }

    unsigned int m_uiType;
    const char* m_pKey;
    unsigned __int64 m_uiKeyLength;
    unsigned __int64 m_uiValue0;
    unsigned __int64 m_uiValue1;
    unsigned __int64 m_uiValue2;
    NodeChildren m_kChildren;
    unsigned __int64 m_uiFlags;
};

}

struct lessThanKey
{
    static int Compare(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight)
    {
        int iResult = FUN_14259b790(kLeft.m_pKey, kRight.m_pKey, std::min(kLeft.KeyLength(), kRight.KeyLength()));
        if (iResult == 0)
        {
            if (kLeft.m_uiKeyLength != kRight.m_uiKeyLength)
                return kLeft.m_uiKeyLength > kRight.m_uiKeyLength ? 1 : -1;
        }
        return iResult;
    }

    bool operator()(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight) const
    {
        return Compare(kLeft, kRight) < 0;
    }
};

void FUN_1426df570(bnet::ElementNode* pFirst, __int64 lHole, __int64 lTop, bnet::ElementNode&& kVal)
{
    lessThanKey kPred;
    __int64 lIdx = (lHole - 1) / 2;
    while (lTop < lHole && kPred(*(pFirst + lIdx), kVal))
    {
        *(pFirst + lHole) = static_cast<bnet::ElementNode&&>(*(pFirst + lIdx));
        lHole = lIdx;
        lIdx = (lHole - 1) / 2;
    }
    *(pFirst + lHole) = static_cast<bnet::ElementNode&&>(kVal);
}
}   // namespace f4m_1426df570

// @f4 0x1426df700
namespace f4m_1426df700 {
int FUN_14259b790(const void* a, const void* b, unsigned __int64 n);

namespace bnet {

class NodeChildren
{
public:
    NodeChildren& operator=(NodeChildren&& rhs)
    {
        m_pBegin = rhs.m_pBegin;
        m_pEnd = rhs.m_pEnd;
        rhs.m_pBegin = 0;
        rhs.m_pEnd = 0;
        return *this;
    }

    void* m_pBegin;
    void* m_pEnd;
};

class ElementNode
{
public:
    ElementNode& operator=(ElementNode&& rhs)
    {
        m_uiType = rhs.m_uiType;
        m_pKey = rhs.m_pKey;
        m_uiKeyLength = rhs.m_uiKeyLength;
        m_uiValue0 = rhs.m_uiValue0;
        m_uiValue1 = rhs.m_uiValue1;
        m_uiValue2 = rhs.m_uiValue2;
        m_kChildren = static_cast<NodeChildren&&>(rhs.m_kChildren);
        m_uiFlags = rhs.m_uiFlags;
        return *this;
    }

    unsigned __int64 KeyLength() const { return m_uiKeyLength; }

    unsigned int m_uiType;
    const char* m_pKey;
    unsigned __int64 m_uiKeyLength;
    unsigned __int64 m_uiValue0;
    unsigned __int64 m_uiValue1;
    unsigned __int64 m_uiValue2;
    NodeChildren m_kChildren;
    unsigned __int64 m_uiFlags;
};

}

struct lessThanKey
{
    static int Compare(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight)
    {
        int iResult = FUN_14259b790(kLeft.m_pKey, kRight.m_pKey, std::min(kLeft.KeyLength(), kRight.KeyLength()));
        if (iResult == 0)
        {
            if (kLeft.m_uiKeyLength != kRight.m_uiKeyLength)
                return kLeft.m_uiKeyLength > kRight.m_uiKeyLength ? 1 : -1;
        }
        return iResult;
    }

    bool operator()(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight) const
    {
        return Compare(kLeft, kRight) < 0;
    }
};

typedef bnet::ElementNode ElementNodeT;

std::pair<ElementNodeT*, ElementNodeT*> FUN_1426df970(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred);
void FUN_1426defe0(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred, __int64* pDiff, ElementNodeT* pVal);
void FUN_1426df8c0(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred);
void FUN_1426dece0(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred, ElementNodeT* pVal);

void FUN_1426df700(ElementNodeT* pFirst, ElementNodeT* pLast, __int64 lIdeal, lessThanKey kPred)
{
    __int64 lCount;
    for (; 32 < (lCount = pLast - pFirst) && 0 < lIdeal;)
    {
        std::pair<ElementNodeT*, ElementNodeT*> kMid = FUN_1426df970(pFirst, pLast, kPred);
        lIdeal /= 2;
        lIdeal += lIdeal / 2;
        if (kMid.first - pFirst < pLast - kMid.second)
        {
            FUN_1426df700(pFirst, kMid.first, lIdeal, kPred);
            pFirst = kMid.second;
        }
        else
        {
            FUN_1426df700(kMid.second, pLast, lIdeal, kPred);
            pLast = kMid.first;
        }
    }
    if (32 < lCount)
    {
        if (1 < pLast - pFirst)
            FUN_1426defe0(pFirst, pLast, kPred, 0, 0);
        FUN_1426df8c0(pFirst, pLast, kPred);
    }
    else if (1 < lCount)
    {
        FUN_1426dece0(pFirst, pLast, kPred, 0);
    }
}
}   // namespace f4m_1426df700

// @f4 0x1426df8c0
namespace f4m_1426df8c0 {
struct HeapElem { char unk00[0x48]; };
struct HeapPred { };
void FUN_1426df460(HeapElem* first, HeapElem* last, HeapPred pred, int iZero);
// src: PC_PDB_2019 0x1426df8c0
void FUN_1426df8c0(HeapElem* first, HeapElem* last, HeapPred pred)
{
    while (last - first > 1)
    {
        FUN_1426df460(first, last, pred, 0);
        --last;
    }
}
}   // namespace f4m_1426df8c0

// @f4 0x1426df970
namespace f4m_1426df970 {
extern int FUN_14259b790(const char* lhs, const char* rhs, unsigned __int64 count); // ?Compare@StringUtil@_impl@bnet@@SAHPEBD0_K@Z (src: PDB 1.10.155)

namespace bnet
{
// src: PDB 1.10.155 (the class name and its template argument, from the callees' public names; there is no type record, so the
// members are offset names: a non-owning view of a character range, the data pointer at 0 and the length at 8)
template <class T>
class BasicSubString
{
public:
    const T*         unknown000;
    unsigned __int64 unknown008;

    unsigned __int64 Length() const { return unknown008; }

    int Compare(const BasicSubString& rhs) const
    {
        int result = FUN_14259b790(unknown000, rhs.unknown000, std::min(Length(), rhs.Length()));
        if (result == 0 && Length() != rhs.Length())
            return Length() > rhs.Length() ? 1 : -1;
        return result;
    }
};

// src: PDB 1.10.155 (the class name, from the instance's public name; no type record: the key substring at 8 is measured from the
// code, the rest of the element is gaps named by their offset)
class ElementNode
{
public:
    uint8_t unknown000[8];
    BasicSubString<char> unknown008;
    uint8_t unknown018[0x30];
};
}

// src: PDB 1.10.155 (the predicate's name, from the instance's public name; its call operator compares the elements' key substrings)
struct lessThanKey
{
    bool operator()(const bnet::ElementNode& lhs, const bnet::ElementNode& rhs) const
    {
        return lhs.unknown008.Compare(rhs.unknown008) < 0;
    }
};

extern void FUN_1426df1f0(bnet::ElementNode* first, bnet::ElementNode* mid, bnet::ElementNode* last, lessThanKey pred); // ??$_Median@PEAVElementNode@bnet@@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@00UlessThanKey@@@Z (src: PDB 1.10.155)
extern void FUN_1426dfef0(bnet::ElementNode& lhs, bnet::ElementNode& rhs); // ??$swap@VElementNode@bnet@@@std@@YAXAEAVElementNode@bnet@@0@Z (src: PDB 1.10.155)

// Unguarded partition of [first, last) around the median element, by the key predicate.
std::pair<bnet::ElementNode*, bnet::ElementNode*> FUN_1426df970(bnet::ElementNode* first, bnet::ElementNode* last, lessThanKey pred)
{
    bnet::ElementNode* mid = first + (last - first) / 2;
    FUN_1426df1f0(first, mid, last - 1, pred);
    bnet::ElementNode* pfirst = mid;
    bnet::ElementNode* plast = pfirst + 1;

    while (first < pfirst && !pred(*(pfirst - 1), *pfirst) && !pred(*pfirst, *(pfirst - 1)))
        --pfirst;
    while (plast < last && !pred(*plast, *pfirst) && !pred(*pfirst, *plast))
        ++plast;

    bnet::ElementNode* gfirst = plast;
    bnet::ElementNode* glast = pfirst;

    for (;;)
    {
        for (; gfirst < last; ++gfirst)
            if (pred(*pfirst, *gfirst))
                ;
            else if (pred(*gfirst, *pfirst))
                break;
            else
                FUN_1426dfef0(*plast++, *gfirst);
        for (; first < glast; --glast)
            if (pred(*(glast - 1), *pfirst))
                ;
            else if (pred(*pfirst, *(glast - 1)))
                break;
            else
                FUN_1426dfef0(*--pfirst, *(glast - 1));
        if (glast == first && gfirst == last)
            return std::pair<bnet::ElementNode*, bnet::ElementNode*>(pfirst, plast);

        if (glast == first)
        {
            if (plast != gfirst)
                FUN_1426dfef0(*pfirst, *plast);
            ++plast;
            FUN_1426dfef0(*pfirst++, *gfirst++);
        }
        else if (gfirst == last)
        {
            if (--glast != --pfirst)
                FUN_1426dfef0(*glast, *pfirst);
            FUN_1426dfef0(*pfirst, *--plast);
        }
        else
            FUN_1426dfef0(*gfirst++, *--glast);
    }
}
}   // namespace f4m_1426df970

// @f4 0x1426dfe20
namespace f4m_1426dfe20 {
struct Entry_1426dfe20 {
    char data[0x48];
};
void FUN_1426defe0(Entry_1426dfe20* first, Entry_1426dfe20* last, void* a, void* b, void* c);

// Runs FUN_1426defe0 over the range when it holds more than one entry.
void FUN_1426dfe20(Entry_1426dfe20* first, Entry_1426dfe20* last, void* a)
{
    if (last - first > 1) {
        FUN_1426defe0(first, last, a, 0, 0);
    }
}
}   // namespace f4m_1426dfe20

// @f4 0x1426dfea0
namespace f4m_1426dfea0 {
// A 72-byte element.
struct Element_1426dfea0
{
    uint8_t unk00[0x48];
};

// An empty comparison functor passed by value.
struct Less_1426dfea0
{
};

void FUN_1426df700(Element_1426dfea0* first, Element_1426dfea0* last, int64_t count, Less_1426dfea0 pred);

// Sorts the range (std::sort front end).
void FUN_1426dfea0(Element_1426dfea0* first, Element_1426dfea0* last, Less_1426dfea0 pred)
{
    FUN_1426df700(first, last, last - first, pred);
}
}   // namespace f4m_1426dfea0

// @f4 0x1426dfee0
namespace f4m_1426dfee0 {
// FUN_1426dfee0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1426df8c0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1426dfee0 {
};

void FUN_1426df8c0(void* a_first, void* a_last, Less_1426dfee0 a_pred);

void FUN_1426dfee0(void* a_first, void* a_last, Less_1426dfee0 a_pred)
{
    FUN_1426df8c0(a_first, a_last, a_pred);
}
}   // namespace f4m_1426dfee0

// @f4 0x1426dfef0
namespace f4m_1426dfef0 {
extern "C" {
void __fastcall FUN_142681d20(void* array);
}

// 0x20-byte subobject at offset +0x08..+0x27 of Node_1426dfef0.
struct NodeHeaderData_1426dfef0 {
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;

    NodeHeaderData_1426dfef0(NodeHeaderData_1426dfef0&& other)
        : field08(other.field08)
        , field10(other.field10)
        , field18(other.field18)
        , field20(other.field20) {}

    NodeHeaderData_1426dfef0& operator=(NodeHeaderData_1426dfef0&& other) {
        field08 = other.field08;
        field10 = other.field10;
        field18 = other.field18;
        field20 = other.field20;
        return *this;
    }
};

// Allocator-backed recursive child array at offset +0x28..+0x3F.
// Destroyed via FUN_142681d20, which frees data via allocator->vtable[1]
// after recursively destroying each 0x48-byte child element.
struct ChildArray_1426dfef0 {
    void*    allocator;
    uint64_t count;
    void*    data;

    ChildArray_1426dfef0(ChildArray_1426dfef0&& other)
        : allocator(other.allocator)
        , count(other.count)
        , data(other.data) {
        other.count = 0;
        other.data = 0;
    }

    ChildArray_1426dfef0& operator=(ChildArray_1426dfef0&& other) {
        allocator = other.allocator;
        count = other.count;
        data = other.data;
        other.count = 0;
        other.data = 0;
        return *this;
    }

    ~ChildArray_1426dfef0() {
        FUN_142681d20(this);
    }
};

// 8-byte aggregate tail at offset +0x40..+0x47.
struct NodeTail_1426dfef0 {
    uint32_t low;
    uint32_t high;
};

// 0x48-byte tree/container node swapped by FUN_1426dfef0.
struct Node_1426dfef0 {
    uint32_t                 tag;
    NodeHeaderData_1426dfef0 header;
    ChildArray_1426dfef0     children;
    NodeTail_1426dfef0       tail;

    Node_1426dfef0(Node_1426dfef0&& other)
        : tag(other.tag)
        , header(static_cast<NodeHeaderData_1426dfef0&&>(other.header))
        , children(static_cast<ChildArray_1426dfef0&&>(other.children))
        , tail(other.tail) {}

    Node_1426dfef0& operator=(Node_1426dfef0&& other) {
        tag = other.tag;
        header = static_cast<NodeHeaderData_1426dfef0&&>(other.header);
        children = static_cast<ChildArray_1426dfef0&&>(other.children);
        tail = other.tail;
        return *this;
    }
};

void __fastcall FUN_1426dfef0(Node_1426dfef0& a, Node_1426dfef0& b) {
    Node_1426dfef0 temp(static_cast<Node_1426dfef0&&>(a));
    a = static_cast<Node_1426dfef0&&>(b);
    b = static_cast<Node_1426dfef0&&>(temp);
}
}   // namespace f4m_1426dfef0
