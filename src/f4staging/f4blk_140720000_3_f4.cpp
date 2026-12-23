// src/f4staging/f4blk_140720000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140723190
namespace f4m_140723190 {
// An object a package data owns and deletes through its virtual destructor.  src: reasoned
class PackageDataOwnedObject {
public:
    virtual ~PackageDataOwnedObject();
};

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESEscortPackageData)
class TESEscortPackageData : public TESPackageData {
public:
    virtual ~TESEscortPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESEscortPackageData vtable, then the TESPackageData base's)
TESEscortPackageData::~TESEscortPackageData()
{
    delete owned;
}
}   // namespace f4m_140723190

// @f4 0x140723550
namespace f4m_140723550 {
// An object a package data owns and deletes through its virtual destructor.  src: reasoned
class PackageDataOwnedObject {
public:
    virtual ~PackageDataOwnedObject();
};

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESFollowPackageData)
class TESFollowPackageData : public TESPackageData {
public:
    virtual ~TESFollowPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESFollowPackageData vtable, then the TESPackageData base's)
TESFollowPackageData::~TESFollowPackageData()
{
    delete owned;
}
}   // namespace f4m_140723550

// @f4 0x140723c40
namespace f4m_140723c40 {
// An object a package data owns and deletes through its virtual destructor.  src: reasoned
class PackageDataOwnedObject {
public:
    virtual ~PackageDataOwnedObject();
};

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESUseItemPackageData)
class TESUseItemPackageData : public TESPackageData {
public:
    virtual ~TESUseItemPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESUseItemPackageData vtable, then the TESPackageData base's)
TESUseItemPackageData::~TESUseItemPackageData()
{
    delete owned;
}
}   // namespace f4m_140723c40
