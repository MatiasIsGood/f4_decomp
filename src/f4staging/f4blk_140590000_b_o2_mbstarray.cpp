// src/f4staging/f4blk_140590000_b_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "CHUNK_ID.h"
#include <new>

// @f4 0x14059ba40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14059ba40 {
#define BSTARRAY_SPECIAL_MEMBERS


class TESPackage;

// src: PC_PDB_2019 0x1401316e0, 0x140131730, 0x1401317f0
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* data, unsigned int size);
};

// src: RTTI and symbols for the array and its insertion members
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 0x140583ac0
    unsigned int Add(T&& value)
    {
        const unsigned int index = AddUninitialized();
        new (static_cast<T*>(this->data) + index) T(static_cast<T&&>(value));
        return index;
    }

private:
    // src: PC_PDB_2019 0x14005f300
    unsigned int AddUninitialized() throw() // Q14: The allocator does not throw during insertion.
    {
        return BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    }
};

// src: PC_PDB_2019 0x1405975e0
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);

private:
    // src: reasoned scene action state and base size
    unsigned int actionIndex;
    unsigned int actorAliasID;
    unsigned int flags;
    unsigned int startPhase;
    unsigned int endPhase;
    unsigned int reservedActionState;
};

// src: PC_PDB_2019 0x14059ba40
class BGSSceneActionPackage : public BGSSceneAction
{
public:
    virtual bool Load(TESFile* apFile);

private:
    unsigned int iCurrentPackIndex;
    BSTArray<TESPackage*, BSTArrayHeapAllocator> PackagesA;
};

// src: reasoned names from the ANAM and PNAM record tags
static const unsigned int kActionBoundaryChunk = 0x4D414E41;
static const unsigned int kPackageChunk = 0x4D414E50;

// src: PC_PDB_2019 0x14059ba40
bool BGSSceneActionPackage::Load(TESFile* apFile)
{
    bool loaded = BGSSceneAction::Load(apFile);
    unsigned int chunk = kPackageChunk;
    while (chunk != kActionBoundaryChunk && loaded)
    {
        apFile->NextChunk();
        chunk = static_cast<unsigned int>(apFile->GetTESChunk());
        switch (chunk)
        {
        case kActionBoundaryChunk:
            break;
        case kPackageChunk:
        {
            unsigned int iid = 0;
            loaded = apFile->GetChunkData(&iid, sizeof(iid));
            PackagesA.Add(reinterpret_cast<TESPackage*>(static_cast<uintptr_t>(iid)));
            break;
        }
        default:
            return loaded;
        }
    }
    return loaded;
}
}   // namespace f4m_14059ba40
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
