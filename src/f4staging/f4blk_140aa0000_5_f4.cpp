// src/f4staging/f4blk_140aa0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140aa5f10
namespace f4m_140aa5f10 {
class BSFixedString { public: ~BSFixedString(); const char* data; };
class BSFixedStringCS { public: ~BSFixedStringCS(); const char* data; };

struct _SmallArr_140a8c770 {
    ~_SmallArr_140a8c770() { Clear_140a8c770(); }
    void Clear_140a8c770();
    uint8_t unk[0x90];
};

struct QuickContainerStateData {
    QuickContainerStateData(const QuickContainerStateData& a_other);
    QuickContainerStateData& operator=(const QuickContainerStateData& a_rhs);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    _SmallArr_140a8c770 items;   // +0x00
    BSFixedStringCS name;        // +0x90
    BSFixedString text;          // +0x98
    BSFixedStringCS extra;       // +0xa0
    uint8_t unka8[0x10];
};

class QuickContainerStateEvent;

template <class T>
struct BSTOptional {
    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            *reinterpret_cast<T*>(storage) = a_value;
        } else {
            new (storage) T(a_value);
            hasValue = true;
        }
        return *this;
    }

    uint64_t storage[sizeof(T) / 8];
    bool hasValue;
};

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    void SetValue(const QuickContainerStateData& arValue);

    uint64_t unk00;
    BSTOptional<QuickContainerStateData> OptionalValue;   // +0x08
    BSSpinLock DataLock;                                  // +0xc8
};

// src: PC_PDB_2019 0x140aa5f10
// Copies the new value in (assigning over the old one or constructing it fresh) and broadcasts it, under the lock.
template <>
void BSTValueEventSource<QuickContainerStateEvent>::SetValue(const QuickContainerStateData& arValue)
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    OptionalValue = arValue;
    BroadcastEvent();
}
}   // namespace f4m_140aa5f10
