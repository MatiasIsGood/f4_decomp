// src/f4staging/f4blk_140680000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14068bbc0
namespace f4m_14068bbc0 {
extern "C" int FUN_141b42170(void* self);
extern "C" void FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_141b41e60(void* self);
extern "C" bool FUN_14068bc70(void* self, void* a, void* b);

struct BSFixedString_14068bbc0 {
    void* data;
};

extern "C" bool FUN_14068bbc0(void* self, void* arg2, void* arg3)
{
    bool result = false;
    if (arg3 != nullptr) {
        if (FUN_141b42170(reinterpret_cast<uint8_t*>(arg3) + 0x38)) {
            void** vtbl = *reinterpret_cast<void***>(arg3);
            const char* name = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(arg3);
            BSFixedString_14068bbc0 str;
            FUN_141b41d40(&str, name);
            if (arg2 != nullptr) {
                void** vtbl2 = *reinterpret_cast<void***>(arg2);
                void* found = reinterpret_cast<void*(*)(void*, void*)>(vtbl2[0x2e])(arg2, &str);
                if (found != nullptr) {
                    FUN_14068bc70(self, found, arg3);
                    result = true;
                }
            }
            FUN_141b41e60(&str);
            return result;
        }
    }
    return true;
}
}   // namespace f4m_14068bbc0
