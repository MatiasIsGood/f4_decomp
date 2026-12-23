// src/f4staging/f4blk_142410000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424197d0
namespace f4m_1424197d0 {
extern void* DAT_142f1a010[];
void FUN_142122ec0(void* subObject);

namespace Scaleform {
class RefCountImplCore {
public:
    volatile int RefCount;
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};
}

namespace Scaleform { namespace GFx {
class ASIMEManager : public Scaleform::RefCountImplCore
{
public:
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    void* unk80;
    void* unk88;
    void* unk90;
    ASIMEManager();
};

// src: PC_PDB_2019 0x1424197d0
ASIMEManager::ASIMEManager()
{
    *(void***)this = DAT_142f1a010;
    FUN_142122ec0(&unk10);
    FUN_142122ec0(&unk18);
    unk28 = 0;
    unk30 = 0;
    unk58 = 0;
    unk60 = 0;
    unk88 = 0;
    unk90 = 0;
    unk20 = 0;
    unk80 = 0;
    unk48 = 0;
    unk50 = 0;
}
} }
}   // namespace f4m_1424197d0
