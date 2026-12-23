// src/f4staging/f4blk_142590000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <cstring>

// @f4 0x142594070
namespace f4m_142594070 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

extern void (*DAT_1465a34c0)(void*);

// The heap half of the string: frees its block when anything after it fails.
struct CharBlock_FUN_142591640 : std::_Container_base0
{
    CharBlock_FUN_142591640() : m_begin(0), m_end(0), m_limit(0) {}
    ~CharBlock_FUN_142591640()
    {
        if (m_begin)
        {
            _Orphan_all();
            DAT_1465a34c0(m_begin);
        }
    }
    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    char* m_begin;
    char* m_end;
    char* m_limit;
};

namespace bnet
{
	enum LoggerSeverity
	{
		kSeverityError = 4
	};

	class BdkMemoryLogT;

	struct Logger
	{
		template <class T>
		static void Log(LoggerSeverity a_severity, const char* a_tag, ...);
	};

namespace _impl
{
template <class T>
class StdAllocator
{
public:
    StdAllocator() {}
};
}
}

struct LoggerState_1438b09d4
{
	int unk00;
	int unk04;
};

extern void* DAT_1465a22c8;
extern const char DAT_1430383c0[];
extern LoggerState_1438b09d4 DAT_1438b09d4;
unsigned long long FUN_14259b740(const char* a_text);
extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
namespace _impl
{
namespace _detail
{
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    CharBlock_FUN_142591640 m_block;
    unsigned long long m_length;
    C m_buffer[N];

    FixedString(const C* apData) : m_length(0)
    {
        m_buffer[0] = 0;
        m_block.Clear();
        if (apData == 0) {
            if (DAT_1465a22c8 && DAT_1438b09d4.unk00 <= 4 && DAT_1438b09d4.unk04 >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kSeverityError, DAT_1430383c0, "Appending FixedString with nullptr");
        } else {
            Append(apData, FUN_14259b740(apData));
        }
    }

    ~FixedString() {}

private:
    void Append(const C* apData, size_t auiCount);
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(const char* apData) : _detail::FixedString<char, N, A, B, Alloc>(apData) {}
    ~FixedString() {}
};

template <class T, int N, int A, class Alloc>
class FixedVector
{
public:
    char* m_first;
    char* m_last;
    char* m_end;
    unsigned __int64 m_size;
    unsigned char m_buffer[N * sizeof(T)];

    void push_back(T&& arValue);
};
}

class UgcEditInfo
{
public:
    _impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > m_title;
    bool m_titleSet;
    _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
    bool m_descriptionSet;
    _impl::FixedVector<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> >, 40, 1, _impl::StdAllocator<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > > > m_categories;
    bool m_categoriesSet;

    void FUN_142594070(const char* category);
};
}

void bnet::UgcEditInfo::FUN_142594070(const char* category)
{
    m_categories.push_back(_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> >(category));
    m_categoriesSet = true;
}
}   // namespace f4m_142594070

// @f4 0x142594150
namespace f4m_142594150 {
namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

extern void (*DAT_1465a34c0)(char*);

// The heap half of the string: frees its block when anything after it fails.
struct CharBlock_FUN_142591640 : std::_Container_base0
{
    CharBlock_FUN_142591640() : m_begin(0), m_end(0), m_limit(0) {}
    ~CharBlock_FUN_142591640()
    {
        if (m_begin)
        {
            _Orphan_all();
            DAT_1465a34c0(m_begin);
        }
    }
    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    char* m_begin;
    char* m_end;
    char* m_limit;
};

namespace bnet
{
namespace _impl
{
template<class T> class StdAllocator;
namespace _detail
{
// Layout from Append (0x142594c00): heap vector at 0x00, length at 0x18, inline text at 0x20.
// Field names, Assign and ClearBuffer are inferred names.
template<class Char, int Capacity, bool AllowOverflow, bool NullTerminate, class Allocator>
class FixedString
{
public:
    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_block.Clear();
    }

    ~FixedString() {}

    void Assign(const Char* value)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_block.Clear();
        Append(value);
    }

private:
    void Append(const Char* value);

    CharBlock_FUN_142591640 m_block;
    size_t m_length;          // characters in m_buffer (Append keeps it)
    Char m_buffer[Capacity];  // inline text, used while m_limit == m_begin
};
}

template<int Capacity, bool AllowOverflow, bool NullTerminate, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, AllowOverflow, NullTerminate, Allocator>
{
};

template<class T, int N, bool B, class A>
class FixedVector
{
public:
    bool UsesHeap() const { return pFirst != pLast; }
    T& back() { return UsesHeap() ? pFirst[uiSize - 1] : ((T*)aStorage)[uiSize - 1]; }

    void push_back(T&& arValue);

    T* pFirst;
    T* pLast;
    T* pEnd;
    uint64_t uiSize;
    char aStorage[N * sizeof(T)];   // inline storage for the first N items
};
}

namespace _detail
{
class UgcFilterInfo
{
public:
    void AddCategory(const char* category);

private:
    typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > Category;
    typedef _impl::FixedVector<Category, 40, true, _impl::StdAllocator<Category> > Categories;

    _impl::FixedString<256, true, true, _impl::StdAllocator<char> > m_searchText;
    Categories m_categories;
};

// src: PC_PDB_2019 0x142594150
void UgcFilterInfo::AddCategory(const char* category)
{
    m_categories.push_back(Category());
    m_categories.back().Assign(category);
}
}
}
}   // namespace f4m_142594150

// @f4 0x142594230
namespace f4m_142594230 {
struct ArrayList_142594230
{
    uint8_t* begin;                   
    uint8_t* end;                     
    uint8_t* capacity;                
    union
    {
        uint64_t count;               
        struct
        {
            uint32_t countLow;        
            uint32_t slots[11];       
        } storage;
    };
};

struct Owner_142594230
{
    uint8_t unk00[0x1fa8];            
    ArrayList_142594230 list;         
    uint8_t changed;                  
};

void FUN_142596240(ArrayList_142594230* list, uint64_t count);
void FUN_14259a850(ArrayList_142594230* list, uint32_t* value);

void FUN_142594230(Owner_142594230* owner, uint32_t value)
{
    ArrayList_142594230* list = &owner->list;

    if (list->begin == list->end)
    {
        uint64_t index = list->count + 1;
        if (index > 10)
            FUN_142596240(list, index);
        else
        {
            uint32_t* slot = &list->storage.slots[index];
            if (slot != 0)
                *slot = value;
            ++list->count;
            owner->changed = 1;
            return;
        }
    }

    FUN_14259a850(list, &value);
    list->count = (list->end - list->begin) >> 2;
    owner->changed = 1;
}
}   // namespace f4m_142594230

// @f4 0x1425942c0
namespace f4m_1425942c0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_142594330(void* self, const char* src, size_t count);
}

void FUN_1425942c0(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_142594330(self, src, len);
}
}   // namespace f4m_1425942c0

// @f4 0x142594330
namespace f4m_142594330 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 9;
    }

    void FUN_142594330(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[16];
};

void FixedString::FUN_142594330(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142594330

// @f4 0x142594520
namespace f4m_142594520 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_142594590(void* self, const char* src, size_t count);
}

void FUN_142594520(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_142594590(self, src, len);
}
}   // namespace f4m_142594520

// @f4 0x142594590
namespace f4m_142594590 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 255;
    }

    void FUN_142594590(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[256];
};

void FixedString::FUN_142594590(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142594590

// @f4 0x142594780
namespace f4m_142594780 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1425947f0(void* self, const char* src, size_t count);
}

void FUN_142594780(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1425947f0(self, src, len);
}
}   // namespace f4m_142594780

// @f4 0x1425947f0
namespace f4m_1425947f0 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct DynFixedString_1425947f0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x200];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x1ff);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void FUN_14259b0e0(DynFixedString_1425947f0* self, size_t needed);

void DynFixedString_1425947f0::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            FUN_14259b0e0(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_1425947f0

// @f4 0x142594930
namespace f4m_142594930 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1425949a0(void* self, const char* src, size_t count);
}

void FUN_142594930(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1425949a0(self, src, len);
}
}   // namespace f4m_142594930

// @f4 0x1425949a0
namespace f4m_1425949a0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 49;
    }

    void FUN_1425949a0(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[50];
};

void FixedString::FUN_1425949a0(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425949a0

// @f4 0x142594b90
namespace f4m_142594b90 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_142594c00(void* self, const char* src, size_t count);
}

void FUN_142594b90(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_142594c00(self, src, len);
}
}   // namespace f4m_142594b90

// @f4 0x142594c00
namespace f4m_142594c00 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 63;
    }

    void FUN_142594c00(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[64];
};

void FixedString::FUN_142594c00(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142594c00

// @f4 0x142594df0
namespace f4m_142594df0 {
struct FixedString;
struct StringLog;
extern StringLog* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];

size_t FUN_14259b740(const char* text);
void FUN_142594e60(FixedString* destination, const char* text, size_t length);
void FUN_142577820(int32_t level, const char* category, const char* message, ...);

void FUN_142594df0(FixedString* destination, const char* suffix)
{
    if (!suffix)
    {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
    }
    else
    {
        const size_t length = FUN_14259b740(suffix);
        FUN_142594e60(destination, suffix, length);
    }
}
}   // namespace f4m_142594df0

// @f4 0x142594e60
namespace f4m_142594e60 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 127;
    }

    void FUN_142594e60(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[128];
};

void FixedString::FUN_142594e60(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142594e60
