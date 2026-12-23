#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace Render {
namespace Text {
class StyledText;
}
}
}
namespace Scaleform { unsigned __int64 SFwcslen(wchar_t const *); }
void FUN_14228c980(uint8_t *self,wchar_t *a1,uint64_t a2,bool a3, uint8_t *a4,uint8_t *a5,uint8_t *a6,uint8_t *a7);
namespace Scaleform {
namespace Render {
namespace Text {
class StyledText {
public:
    void Clear();
};
}
}
}

bool FUN_1423e4af0(uint8_t *, wchar_t *, uint64_t, uint8_t *, bool, bool, uint8_t *, uint8_t *, uint8_t *);

void FUN_14228c980(uint8_t *self,wchar_t *a1,uint64_t a2,bool a3, uint8_t *a4,uint8_t *a5,uint8_t *a6,uint8_t *a7)
{
    ((::Scaleform::Render::Text::StyledText *)(*(uint8_t **)(self + 0x10)))->Clear();
    if (a2 == 0xffffffffffffffff) {
        a2 = ::Scaleform::SFwcslen((wchar_t const *)(a1));
    }
    FUN_1423e4af0(*(uint8_t **)(self + 0x10),a1,a2,a4,(bool)((uint8_t)self[0x148] >> 2 & 1) ,a3,a5,a6,a7);

    (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 8)))(self,0x106);
    return;
}
