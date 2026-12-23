// src/f4staging/f4blk_140350000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14035c4d0
namespace f4m_14035c4d0 {
class QueuedFile
{
public:
    virtual ~QueuedFile();
    uint8_t pad08[0x58];
};

namespace BSResource
{
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
    };
};
}

struct HandleArrayAllocator
{
    uint8_t pad00[0x38];
};

extern void FUN_141b10fc0(BSTArrayBase& arBase);

struct HandleArray
{
    uint8_t pad00[0x38];
    BSTArrayBase base;

    void FUN_1403684f0(bool abFree);

    ~HandleArray()
    {
        FUN_1403684f0(true);
        FUN_141b10fc0(base);
    }
};

namespace BGSCombinedCellGeometryDB
{
namespace ModelDB
{

class QueuedHandles
    : public QueuedFile
    , public BSResource::IEntryDB::PostFlushNotify
{
public:
    uint8_t pad68[0x20];
    HandleArray Handles;

    virtual ~QueuedHandles();
};

// src: PC_PDB_2019 0x14035c4d0
QueuedHandles::~QueuedHandles()
{
}

}
}
}   // namespace f4m_14035c4d0
