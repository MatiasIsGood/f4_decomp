// src/f4staging/f4blk_1409c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409cf550
namespace f4m_1409cf550 {
void FUN_1409cf570(void*, int, int, int);

void FUN_1409cf550(void* apArg1)
{
    FUN_1409cf570(apArg1, 0, 0, 0);
}
}   // namespace f4m_1409cf550

// @f4 0x1409cfa00
namespace f4m_1409cfa00 {
struct ReferenceNode;

struct ReferenceSettings
{
    static const size_t TargetOffset = 0x190;

    ReferenceNode* GetTarget() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ReferenceNode* const*>(storage + TargetOffset);
    }
};

ReferenceSettings* FUN_14006b1f0();

struct AlignmentTest
{
    struct Operations
    {
        void (*reset)(AlignmentTest*);
        void (*update)(AlignmentTest*);
        float (*compareDirection)(AlignmentTest*, ReferenceNode*);
    };

    const Operations* operations;
};

struct AlignmentQuery
{
    static const size_t AlignmentTestOffset = 0x58;

    bool FUN_1409cfa00();
};

bool AlignmentQuery::FUN_1409cfa00()
{
    bool aligned = false;
    ReferenceSettings* settings = FUN_14006b1f0();
    char* storage = reinterpret_cast<char*>(this);
    const AlignmentTest::Operations* operations =
        *reinterpret_cast<const AlignmentTest::Operations* const*>(storage + AlignmentTestOffset);
    ReferenceNode* target = settings->GetTarget();
    AlignmentTest* test = reinterpret_cast<AlignmentTest*>(storage + AlignmentTestOffset);
    if (!(operations->compareDirection(test, target) > -0.99f))
        aligned = true;
    return aligned;
}
}   // namespace f4m_1409cfa00
