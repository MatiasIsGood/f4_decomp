#include "f4_common.h"
#include <sstream>

class Json {
public:
    class Value {
    public:
        const Value& operator[](int index) const;
        const Value& operator[](unsigned int index) const;
    };
};

extern const char DAT_142db9300[];
extern const char DAT_142db8898[];
extern const char DAT_142db8db0[];

extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* expression, const wchar_t* file, unsigned int line);
extern "C" __declspec(dllimport) void __cdecl abort();

const Json::Value& Json::Value::operator[](int index) const
{
    if (index < 0) {
        std::ostringstream oss;
        oss << DAT_142db9300;
        _wassert((const wchar_t*)DAT_142db8db0, (const wchar_t*)DAT_142db8898, 0xd11);
        abort();
    }
    return (*this)[(unsigned int)index];
}
