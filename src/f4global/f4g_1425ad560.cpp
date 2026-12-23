#include "f4_common.h"

struct StringTable_1425ad560;

namespace bnet {

enum LoggerSeverity { kSeverityError = 4 };
class BdkMemoryLogT;

class Logger {
public:
    template <class T> static void Log(LoggerSeverity severity, const char* format, ...);
};

namespace _impl {
template <class T> class StdAllocator;
namespace _detail {

template <class C, int Capacity, int Flag0, int Flag1, class Alloc>
class FixedString {
public:
    void Reset() { length = 0; text[0] = 0; }
    void* unknown00;
    size_t length;
    C text[Capacity];
    char pad[0x120];
private:
    void Append(const C* str, size_t n);
    friend struct ::StringTable_1425ad560;
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_1430383c0[];

const char* FUN_1425e6a90(unsigned int index, unsigned char flag);
size_t FUN_14259b740(const char* s);

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char> > NameString_1425ad560;

struct StringTable_1425ad560 {
    char pad[0x110];
    NameString_1425ad560 names[20];

    void FUN_1425ad560(unsigned char flag);
};

void StringTable_1425ad560::FUN_1425ad560(unsigned char flag)
{
    for (size_t i = 0; i < 20; ++i)
    {
        const char* s = FUN_1425e6a90((unsigned int)i, flag);
        names[i].Reset();
        if (!s)
        {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kSeverityError, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        else
            names[i].Append(s, FUN_14259b740(s));
    }
}
