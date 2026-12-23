// src/f4staging/f4blk_142580000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14258fbf0
namespace f4m_14258fbf0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _detail {

struct CharVector : public std::_Container_base0 {
    ~CharVector();
    CharVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void clear() { _Orphan_all(); _Mylast = _Myfirst; }
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

struct FixedString64 {
    ~FixedString64();
    FixedString64() : m_length(0) { m_buffer[0] = 0; m_data.clear(); }
    CharVector m_data;
    uint64_t m_length;
    char m_buffer[64];
};

struct UgcAuthorFilterInfo {
    UgcAuthorFilterInfo();
    FixedString64 m_authorName;
};

// src: PC_PDB_2019 0x14258fbf0
UgcAuthorFilterInfo::UgcAuthorFilterInfo()
{
}
}
}
}   // namespace f4m_14258fbf0

// @f4 0x14258fc40
namespace f4m_14258fc40 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace UgcType {
enum Sort {};
enum Order {};
}

namespace _detail {
struct UgcFilterInfo {
    UgcFilterInfo();
    ~UgcFilterInfo();
    uint8_t pad00[0x1258];
};

struct CharVector : public std::_Container_base0 {
    CharVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~CharVector();
    void clear() { _Orphan_all(); _Mylast = _Myfirst; }
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

struct FixedString {
    FixedString() : m_length(0) { m_buffer[0] = 0; m_data.clear(); }
    CharVector m_data;
    uint64_t m_length;
    char m_buffer[16];
};

struct UgcAuthorFilterInfo {
    UgcAuthorFilterInfo() {}
    FixedString m_author;
    uint8_t pad[0x60 - sizeof(FixedString)];
};

struct UgcPageFilterInfo {
    UgcPageFilterInfo(UgcType::Sort s, UgcType::Order o, int p, int r)
        : sort(s), order(o), page(p), resultCount(r) {}
    int sort;
    int order;
    int page;
    int resultCount;
};
}

struct UgcBrowseInfo : _detail::UgcFilterInfo, _detail::UgcAuthorFilterInfo, _detail::UgcPageFilterInfo {
    UgcBrowseInfo(UgcType::Sort sort, UgcType::Order order, int page, int resultCount);
};

// src: PC_PDB_2019 0x14258fc40
UgcBrowseInfo::UgcBrowseInfo(UgcType::Sort sort, UgcType::Order order, int page, int resultCount)
    : UgcFilterInfo(), UgcAuthorFilterInfo(), UgcPageFilterInfo(sort, order, page, resultCount)
{
}
}
}   // namespace f4m_14258fc40

// @f4 0x14258fce0
namespace f4m_14258fce0 {
struct Object_14258fce0
{
    char pad[0x1258];
    uint32_t a;     // 0x1258
    uint32_t b;     // 0x125c
    uint32_t c;     // 0x1260
    uint32_t d;     // 0x1264
};

void FUN_14258fee0(Object_14258fce0* self) throw();
Object_14258fce0* FUN_14258fce0(Object_14258fce0* self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    FUN_14258fee0(self);
    self->a = a;
    self->b = b;
    self->c = c;
    self->d = d;
    return self;
}
}   // namespace f4m_14258fce0

// @f4 0x14258fd40
namespace f4m_14258fd40 {
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    const char* FUN_1425acaf0(int idx);
    void FUN_142594930(void* dst, const char* src) throw(...);
}

template <size_t N>
struct FixedArray_14258fd40 : public std::_Container_base0 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    char buf[N];

    FixedArray_14258fd40() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedArray_14258fd40() {
        if (ptr) {
            _Orphan_all();
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

template <size_t N>
struct FixedString_14258fd40 : public FixedArray_14258fd40<N> {
    FixedString_14258fd40() : FixedArray_14258fd40<N>() {
        this->buf[0] = 0;
        this->_Orphan_all();
        this->cur = this->ptr;
    }
    FixedString_14258fd40(const char* s) : FixedArray_14258fd40<N>() {
        this->buf[0] = 0;
        this->_Orphan_all();
        this->cur = this->ptr;
        FUN_142594930(this, s);
    }
    ~FixedString_14258fd40() {}
};

template <size_t Bytes>
struct FixedVector_14258fd40 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[Bytes];

    FixedVector_14258fd40() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVector_14258fd40() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

namespace bnet {
struct UgcEditInfo {
    FixedString_14258fd40<0x80> m0;
    uint8_t bA0;
    FixedString_14258fd40<0x200> mA8;
    uint8_t b2C8;
    FixedVector_14258fd40<0xf00> m2D0;
    uint8_t b11F0;
    FixedString_14258fd40<0x38> m11F8;
    uint32_t dw1250;
    uint8_t b1254;
    FixedVector_14258fd40<0x300> m1258;
    uint8_t b1578;
    FixedVector_14258fd40<0xa00> m1580;
    uint8_t b1FA0;
    FixedVector_14258fd40<0x28> m1FA8;
    uint8_t b1FF0;
    FixedVector_14258fd40<0x28> m1FF8;
    uint8_t b2040;
    uint8_t pad2041;
    uint8_t b2042;

    UgcEditInfo();
};
}

// Initializes a UgcEditInfo instance with empty strings, vectors, and default flags.
// src: PC_PDB_2019 0x14258fd40
bnet::UgcEditInfo::UgcEditInfo()
    : m0(),
      bA0(0),
      mA8(),
      b2C8(0),
      m2D0(),
      b11F0(0),
      m11F8(FUN_1425acaf0(2)),
      dw1250(0),
      b1254(0),
      m1258(),
      b1578(0),
      m1580(),
      b1FA0(0),
      m1FA8(),
      b1FF0(0),
      m1FF8(),
      b2040(0),
      b2042(0)
{
}
}   // namespace f4m_14258fd40

// @f4 0x14258fee0
namespace f4m_14258fee0 {
// 0x14258fee0

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _detail {

// The heap block of a string, freed when anything after it fails.
struct CharBlock : public std::_Container_base0 {
    char* first;
    char* last;
    char* limit;

    CharBlock() : first(0), last(0), limit(0) {}
    ~CharBlock();
};

template <int N>
struct FixedText {
    CharBlock block;
    uint64_t length;
    char text[N];

    FixedText() : length(0) {
        text[0] = 0;
        block._Orphan_all();
        block.last = block.first;
    }
    ~FixedText();
};

struct CategoryList {
    void* first;
    void* last;
    void* limit;
    uint64_t length;
    uint8_t items[0xf00];

    CategoryList() : first(0), last(0), limit(0), length(0) {}
    ~CategoryList();
};

struct UgcFilterInfo {
    FixedText<256> first;
    CategoryList unk120;
    FixedText<128> second;
    FixedText<128> third;
    FixedText<10> fourth;
    FixedText<128> fifth;
    uint8_t unk1250;
    uint8_t unk1251;
    uint8_t unk1252;
    uint8_t unk1253;

    UgcFilterInfo();
};

    // src: PC_PDB_2019 0x14258fee0
UgcFilterInfo::UgcFilterInfo()
    : unk1251(0)
    , unk1253(0)
{
}

} // namespace _detail
} // namespace bnet
}   // namespace f4m_14258fee0
