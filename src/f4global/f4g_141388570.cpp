#include "f4_common.h"

class ExtraDataList;
int FUN_141388570(uint64_t *a1,int64_t a2);
class ExtraDataList {
public:
    char GetQuickkeyIndex() const;
};

int FUN_141388570(uint64_t *a1,int64_t a2)
{
    struct { char *v; } w_v1;
    char v2;
    int64_t v3;

    w_v1.v = (char *)*a1;
    v3 = *(int64_t *)(a2 + 8);
    do {
        if (v3 == 0) break;
        v2 = ((::ExtraDataList *)(*(uint8_t **)(v3 + 0x18)))->GetQuickkeyIndex();
        if (v2 == *w_v1.v) {
            *w_v1.v = -1;
        }
        v3 = *(int64_t *)(v3 + 0x10);
    } while (*w_v1.v != -1);
    return *(char *)*a1 != -1;
}
