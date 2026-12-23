// src/f4staging/f4blk_140560000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14056c830
namespace f4m_14056c830 {
// src: PC_PDB_2019 0x14056c830
// BGSMovementType::~BGSMovementType (Shared/TESForms/Character/BGSMovementType.cpp): takes the type out of the
// name -> movement type map before the form data is cleared.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void ClearData();

    char unk08[0x20 - 0x08];
};

class BGSMovementType;

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, BGSMovementType*>)
struct MovementTypeMapEntry
{
    BSFixedString key;
    BGSMovementType* value;
    MovementTypeMapEntry* next;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<BSFixedString, BGSMovementType*, ...>, reduced)
struct MovementTypeMap
{
    struct AlwaysMatchFunctor
    {
    };

    // src: PC_PDB_2019 (BSTScatterTableKernel::ConditionalRemoveAt<AlwaysMatchFunctor>)
    bool ConditionalRemoveAt_FUN_14056d040(MovementTypeMapEntry* entries, unsigned int hash, const BSFixedString& key,
                                           AlwaysMatchFunctor& functor);

    bool erase(const BSFixedString& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)key.data, 0);
        AlwaysMatchFunctor functor;
        return ConditionalRemoveAt_FUN_14056d040(entries, hash, key, functor);
    }

    char unk00[0x20];
    MovementTypeMapEntry* entries;
};

extern MovementTypeMap DAT_143713cb8;

namespace Movement
{
    // src: PC_PDB_2019 (Movement::TypeData, reduced)
    struct TypeData
    {
        BSFixedString typeName;
    };
}

class BGSMovementType : public TESForm
{
public:
    virtual ~BGSMovementType();

    Movement::TypeData MovementTypeData;
};

BGSMovementType::~BGSMovementType()
{
    DAT_143713cb8.erase(MovementTypeData.typeName);
    ClearData();
}
}   // namespace f4m_14056c830
