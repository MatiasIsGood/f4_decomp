// src/f4staging/f4blk_141490000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <sstream>
#include <string>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x141494ae0
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace f4m_141494ae0 {
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp with exceptions off (JSON_USE_EXCEPTION 0), amalgamated into jsoncpp.cpp.
#define JSON_FAIL_MESSAGE(message) { std::ostringstream oss; oss << message; assert(false && oss.str().c_str()); abort(); }
#define JSON_ASSERT_MESSAGE(condition, message) if (!(condition)) { JSON_FAIL_MESSAGE(message); }

namespace Json
{
    __declspec(noreturn) void throwRuntimeError(std::string const& msg);

    class Value
    {
    public:
        static const int maxInt = int(static_cast<unsigned int>(-1) / 2);
    };

    // src: PC_PDB_2019 0x141494ae0
    // Json::duplicateAndPrefixStringValue, a static helper; the readers call it by this name.
    // Line numbering of the amalgamated source, which the assertion records.
#line 2477 "src\\lib_json\\jsoncpp.cpp"
    /** Duplicates the specified string value.
     * @param value Pointer to the string to duplicate. Must be zero-terminated if
     *              length is "unknown".
     * @param length Length of the value. if equals to unknown, then it will be
     *               computed using strlen(value).
     * @return Pointer on the duplicate instance of string.
     */
    char* FUN_141494ae0(const char* value, unsigned int length)
    {
        // Avoid an integer overflow in the call to malloc below by limiting length
        // to a sane value.
        JSON_ASSERT_MESSAGE(length <= (unsigned)Value::maxInt - sizeof(unsigned) - 1U, "in Json::Value::duplicateAndPrefixStringValue(): length too big for prefixing");
        unsigned actualLength = length + static_cast<unsigned>(sizeof(unsigned)) + 1U;
        char* newString = static_cast<char*>(malloc(actualLength));
        if (newString == 0)
        {
            throwRuntimeError("in Json::Value::duplicateAndPrefixStringValue(): Failed to allocate string value buffer");
        }
        *reinterpret_cast<unsigned*>(newString) = length;
        memcpy(newString + sizeof(unsigned), value, length);
        newString[actualLength - 1U] = 0; // to avoid buffer over-run accidents by users later
        return newString;
    }
}
}   // namespace f4m_141494ae0
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")
