// src/f4staging/f4blk_141870000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1418733a0
namespace f4m_1418733a0 {
// src: PC_PDB_2019 0x1418733a0

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

private:
    unsigned int m_referenceCount;
};

class hkaSkeletonMapperData
{
public:
    ~hkaSkeletonMapperData();
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    virtual ~hkaSkeletonMapper();

    hkaSkeletonMapperData m_mapping;
};

hkaSkeletonMapper::~hkaSkeletonMapper()
{
}
}   // namespace f4m_1418733a0
