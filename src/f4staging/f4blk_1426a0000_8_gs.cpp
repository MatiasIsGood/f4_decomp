// src/f4staging/f4blk_1426a0000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x1426a8480
namespace f4m_1426a8480 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T, class Allocator>
class vector
{
public:
    void InitializeStorage() { first = 0; capacityEnd = 0; }

    ~vector()
    {
        if (first)
            DAT_1465a34c0(first);
    }

    vector& operator=(vector&& other);

    bool HasStorage() const { return capacityEnd - first != 0; }
    void clear() { last = first; }

private:
    T* first;
    T* last;
    T* capacityEnd;
};
}

namespace bnet {
namespace _impl {
namespace _detail {
template <class T, unsigned int Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    FixedString()
    {
        storage.InitializeStorage();
        Clear();
    }

    __forceinline void Swap(FixedString& other)
    {
        FixedString temporary;
        unsigned __int64 savedLength;

        if (storage.HasStorage())
        {
            temporary.storage = static_cast<std::vector<T, Allocator>&&>(storage);
            savedLength = length;
            temporary.length = savedLength;
        }
        else
        {
            temporary.Append(local, length);
            savedLength = temporary.length;
        }

        Clear();
        Clear();
        MoveFrom(other);
        other.Clear();
        other.Clear();

        if (temporary.storage.HasStorage())
        {
            other.storage = static_cast<std::vector<T, Allocator>&&>(temporary.storage);
            other.length = temporary.length;
        }
        else
        {
            other.Append(temporary.local, savedLength);
        }
    }

private:
    void Append(const T* text, unsigned __int64 count);

    void Clear()
    {
        length = 0;
        local[0] = 0;
        storage.clear();
    }

    void MoveFrom(FixedString& other)
    {
        if (other.storage.HasStorage())
        {
            storage = static_cast<std::vector<T, Allocator>&&>(other.storage);
            length = other.length;
        }
        else
        {
            Append(other.local, other.length);
        }
    }

    std::vector<T, Allocator> storage;
    unsigned __int64 length;
    T local[Capacity];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, true, true,
    bnet::_impl::StdAllocator<char> > String;

void FUN_1426a8480(String& first, String& second)
{
    first.Swap(second);
}
}   // namespace f4m_1426a8480

// @f4 0x1426a85d0
namespace f4m_1426a85d0 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T, class Allocator>
class vector
{
public:
    void InitializeStorage() { first = 0; capacityEnd = 0; }

    ~vector()
    {
        if (first)
            DAT_1465a34c0(first);
    }

    vector& operator=(vector&& other);

    bool HasStorage() const { return capacityEnd - first != 0; }
    void clear() { last = first; }

private:
    T* first;
    T* last;
    T* capacityEnd;
};
}

namespace bnet {
namespace _impl {
namespace _detail {
template <class T, unsigned int Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    FixedString()
    {
        storage.InitializeStorage();
        Clear();
    }

    __forceinline void Swap(FixedString& other)
    {
        FixedString temporary;
        unsigned __int64 savedLength;

        if (storage.HasStorage())
        {
            temporary.storage = static_cast<std::vector<T, Allocator>&&>(storage);
            savedLength = length;
            temporary.length = savedLength;
        }
        else
        {
            temporary.Append(local, length);
            savedLength = temporary.length;
        }

        Clear();
        Clear();
        MoveFrom(other);
        other.Clear();
        other.Clear();

        if (temporary.storage.HasStorage())
        {
            other.storage = static_cast<std::vector<T, Allocator>&&>(temporary.storage);
            other.length = temporary.length;
        }
        else
        {
            other.Append(temporary.local, savedLength);
        }
    }

private:
    void Append(const T* text, unsigned __int64 count);

    void Clear()
    {
        length = 0;
        local[0] = 0;
        storage.clear();
    }

    void MoveFrom(FixedString& other)
    {
        if (other.storage.HasStorage())
        {
            storage = static_cast<std::vector<T, Allocator>&&>(other.storage);
            length = other.length;
        }
        else
        {
            Append(other.local, other.length);
        }
    }

    std::vector<T, Allocator> storage;
    unsigned __int64 length;
    T local[Capacity];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, true, true,
    bnet::_impl::StdAllocator<char> > String;

void FUN_1426a85d0(String& first, String& second)
{
    first.Swap(second);
}
}   // namespace f4m_1426a85d0

// @f4 0x1426a8880
namespace f4m_1426a8880 {
extern void (*DAT_1465a34c0)(void*);

struct FixedString_1426a8e00 {
    char* begin;
    char* cur;
    char* storage;
    unsigned long long size;
    char inlineChar;
    FixedString_1426a8e00(FixedString_1426a8e00&& other);
    ~FixedString_1426a8e00() { if (begin) DAT_1465a34c0(begin); }
};

struct ScanState {
    int mode;
    void* source;
    int flags;
    void* first;
    void* second;
};

struct Scanner : FixedString_1426a8e00 {
    char buffer[0x150 - sizeof(FixedString_1426a8e00)];
    ScanState state;
    Scanner(Scanner& other)
        : FixedString_1426a8e00(static_cast<FixedString_1426a8e00&&>(other))
    {
        state.mode = other.state.mode;
        state.source = other.state.source;
        state.flags = other.state.flags;
        state.first = other.state.first;
        state.second = other.state.second;
    }
};

void FUN_1426ab910(Scanner* self, Scanner* out);
void FUN_1425926e0(Scanner* out, FixedString_1426a8e00* text);
void FUN_142690f50(Scanner* out, char* data, unsigned long long size);

// reasoned name
void FUN_1426a8880(Scanner* self, Scanner* out)
{
    Scanner snapshot(*self);
    FUN_1426ab910(self, out);
    out->size = 0;
    out->inlineChar = 0;
    out->cur = out->begin;
    if (snapshot.storage - snapshot.begin) {
        FUN_1425926e0(out, &snapshot);
        out->size = snapshot.size;
    } else {
        FUN_142690f50(out, &snapshot.inlineChar, snapshot.size);
    }
    snapshot.size = 0;
    snapshot.inlineChar = 0;
    snapshot.cur = snapshot.begin;
    out->state.mode = snapshot.state.mode;
    out->state.source = snapshot.state.source;
    out->state.flags = snapshot.state.flags;
    out->state.first = snapshot.state.first;
    out->state.second = snapshot.state.second;
}
}   // namespace f4m_1426a8880

// @f4 0x1426a89e0
namespace f4m_1426a89e0 {
// src: reasoned name. std::swap for a Bethesda.net record made of a short fixed-capacity string, an int and a long
// fixed-capacity string: move the first into a temporary, move the second over the first, move the temporary over
// the second (the record's move assignment, FUN_1426aba50, is not inlined), then destroy the temporary.

extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    };
}
}

// src: shared symbol map (FixedString_1426a9130: Bethesda.net fixed-capacity string, 0x68 bytes; heap vector first)
struct FixedString_1426a9130
{
    FixedString_1426a9130(FixedString_1426a9130&& other);

    std::vector<char, bnet::_impl::StdAllocator<char> > m_heap;   // 00
    size_t m_length;                                              // 18
    char m_local[0x48];                                           // 20
};

// src: shared symbol map (FixedString_1426a8e00: Bethesda.net fixed-capacity string, 0x150 bytes; heap vector first)
struct FixedString_1426a8e00
{
    FixedString_1426a8e00(FixedString_1426a8e00&& other);

    std::vector<char, bnet::_impl::StdAllocator<char> > m_heap;   // 00
    size_t m_length;                                              // 18
    char m_local[0x130];                                          // 20
};

// The record (layout from the member-wise move).
struct Record_1426a89e0
{
    Record_1426a89e0(Record_1426a89e0&& other)
        : m_name(static_cast<FixedString_1426a9130&&>(other.m_name)),
          m_type(other.m_type),
          m_value(static_cast<FixedString_1426a8e00&&>(other.m_value))
    {
    }

    Record_1426a89e0& operator=(Record_1426a89e0&& other);

    FixedString_1426a9130 m_name;    // 000
    int m_type;                      // 068
    FixedString_1426a8e00 m_value;   // 070
};

void FUN_1426aba50(Record_1426a89e0* dest, Record_1426a89e0* src);   // the record's move assignment

inline Record_1426a89e0& Record_1426a89e0::operator=(Record_1426a89e0&& other)
{
    FUN_1426aba50(this, &other);
    return *this;
}

void FUN_1426a89e0(Record_1426a89e0& a, Record_1426a89e0& b)
{
    Record_1426a89e0 tmp(static_cast<Record_1426a89e0&&>(a));
    a = static_cast<Record_1426a89e0&&>(b);
    b = static_cast<Record_1426a89e0&&>(tmp);
}
}   // namespace f4m_1426a89e0

// @f4 0x1426a8ac0
namespace f4m_1426a8ac0 {
extern unsigned __int64 DAT_1465a34c0;

extern void FUN_14268f600(void* dest, const void* src);
extern void FUN_142690aa0(void* dest, const void* src);
extern void FUN_1426121d0(void* info);
extern void FUN_1426220c0(void* vector);

// src: PDB 1.10.155 bnet::_impl::FixedString<200,1,1>
struct PriceTag
{
    unsigned __int64 m_begin;
    unsigned __int64 m_end;
    unsigned __int64 m_capacity;
    unsigned __int64 m_length;
    char m_buffer[200];

    ~PriceTag()
    {
        if (m_begin)
            reinterpret_cast<void (*)(void*)>(DAT_1465a34c0)(reinterpret_cast<void*>(m_begin));
    }
};

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::VCCS::AssociatedMedia,1,1>
struct PriceMedia
{
    char m_data[0x518];

    ~PriceMedia()
    {
        FUN_1426220c0(m_data);
    }
};

// src: PDB 1.10.155 bnet::Optional<bnet::VCCS::Currency::Info,1>
struct PriceCurrencyInfo
{
    char m_data[0xd8];
    bool m_has;
    char m_pad[7];

    ~PriceCurrencyInfo()
    {
        if (m_has)
        {
            FUN_1426121d0(m_data);
            m_has = false;
        }
    }
};

// src: PDB 1.10.155 bnet::VCCS::Price
struct Price
{
    int m_id;                        // 0x000
    char m_pad0[4];
    unsigned __int64 m_amount;       // 0x008
    unsigned __int64 m_originalAmount; // 0x010
    bool m_isOnSale;                 // 0x018
    char m_pad1[7];
    PriceTag m_tag;                  // 0x020
    unsigned __int64 m_startTime;    // 0x108
    unsigned __int64 m_endTime;      // 0x110
    PriceMedia m_media;              // 0x118
    PriceCurrencyInfo m_currencyInfo; // 0x630

    Price(const Price* other)
    {
        FUN_14268f600(this, other);
    }
};

// src: PDB 1.10.155 std::swap<bnet::VCCS::Price>
void FUN_1426a8ac0(Price* first, Price* second)
{
    Price temp(first);
    FUN_142690aa0(first, second);
    FUN_142690aa0(second, &temp);
}
}   // namespace f4m_1426a8ac0

// @f4 0x1426a8b80
namespace f4m_1426a8b80 {
// src: reasoned. A swap of two Bethesda.net records (0x330 bytes, a run of bnet FixedString fields): copy the first into a
// temporary, assign the second to the first, then the temporary to the second (std::swap before move semantics).

struct BnetRecord1426a8b80;
void FUN_1426aa150(BnetRecord1426a8b80* self, const BnetRecord1426a8b80* other);                         // copy constructor
BnetRecord1426a8b80* FUN_14263e880(BnetRecord1426a8b80* self, const BnetRecord1426a8b80* other);         // operator=
void FUN_142622cb0(BnetRecord1426a8b80* self);                                                           // destructor

struct BnetRecord1426a8b80
{
    BnetRecord1426a8b80(const BnetRecord1426a8b80& other) { FUN_1426aa150(this, &other); }
    ~BnetRecord1426a8b80() { FUN_142622cb0(this); }
    BnetRecord1426a8b80& operator=(const BnetRecord1426a8b80& other) { return *FUN_14263e880(this, &other); }

    char m_fields[0x330];   // strings and values, not used here
};

void SwapBnetRecords(BnetRecord1426a8b80& a, BnetRecord1426a8b80& b)
{
    BnetRecord1426a8b80 tmp(a);
    a = b;
    b = tmp;
}
}   // namespace f4m_1426a8b80
