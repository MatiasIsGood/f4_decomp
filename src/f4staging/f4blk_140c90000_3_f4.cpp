// src/f4staging/f4blk_140c90000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140c93c50
namespace f4m_140c93c50 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

private:
    const char* data;
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& name);
};

struct MenuModeMessage {
    explicit MenuModeMessage(const BSFixedString& name) : menuName(name), entering(true) {}

    BSFixedString menuName;
    bool entering;
};

class MenuModeEventSource;

extern UI* DAT_1458d0898;
extern MenuModeEventSource DAT_143787ea8;

void FUN_140c8f5b0(MenuModeEventSource* source, const MenuModeMessage& message, bool defer);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const* begin() const {
        T const* first = 0;
        if (size)
            first = static_cast<T const*>(data);
        return first;
    }

    T const* end() const {
        T const* last = 0;
        if (size)
            last = static_cast<T const*>(data) + size;
        return last;
    }
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct NotifyOpenMenu {
    BSContainer::ForEachResult operator()(const BSFixedString& menu) const {
        if (DAT_1458d0898->GetMenuOpen(menu)) {
            MenuModeMessage message(menu);
            FUN_140c8f5b0(&DAT_143787ea8, message, false);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140c93c50
template <> template <>
BSContainer::ForEachResult BSTArray<BSFixedString, BSScrapArrayAllocator>::ForEach(const NotifyOpenMenu& functor)
{
    const BSFixedString* current = begin();
    const BSFixedString* last = end();
    for (; current != last; ++current) {
        if (functor(*current) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c93c50
