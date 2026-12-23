// src/f4staging/f4blk_141d60000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d68010
namespace f4m_141d68010 {
// BSConnectPoint::GetNewName  src: PDB 1.10.155

class BSFixedString {
public:
    BSFixedString(const char* str);
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(BSFixedString&& other);
    ~BSFixedString();

    const char* QString() const;

private:
    void* m_data;
};

bool FUN_141d68010(const BSFixedString& base, const char* name, BSFixedString& result)
{
    bool ok = false;
    if (name && *name) {
        const char* path = base.QString();
        const char* bar = strrchr(path, '|');
        if (bar && bar[1] == '0') {
            const size_t prefixLen = static_cast<size_t>(bar - path) + 1;
            const size_t nameLen = strlen(name);
            ok = prefixLen + 1 + nameLen < 0x100;
            if (ok) {
                char buffer[0x100];
                strncpy_s(buffer, prefixLen + 1, path, prefixLen);
                strncpy_s(buffer + prefixLen, nameLen + 1, name, nameLen);
                result = BSFixedString(buffer);
            }
        } else {
            ok = false;
        }
    }
    if (!ok) {
        result = base;
    }
    return ok;
}
}   // namespace f4m_141d68010
