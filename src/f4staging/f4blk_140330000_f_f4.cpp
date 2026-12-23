// src/f4staging/f4blk_140330000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14033f040
namespace f4m_14033f040 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT
{
    MC_UNK_62 = 0x62
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext
{
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// The form types.  src: PC_PDB_2019 (ENUM_FORM_ID; the enumerator names are reasoned)
enum ENUM_FORM_ID {
    kFormTypeCELL = 0x3F,
    kFormTypeWRLD = 0x4A
};

// src: RTTI
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// The base of every game object.  src: PC_PDB_2019 (layout)
class TESForm : public BaseFormComponent
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: RTTI
class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

// src: PC_PDB_2019 (layout)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    // Cell flag bits.  src: reasoned
    enum {
        CF_INTERIOR = 1
    };

    bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Returns the index of the first element equal to item, or 0xFFFFFFFF.
    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
            if (static_cast<T*>(this->data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    // src: PC_PDB_2019 0x1400b4f40
    void RemoveFast(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 (layout)
class TESObjectDOOR
{
public:
    void RemoveRandomTeleport(TESForm* apSpace);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t AltOpenText;
    uint64_t AltCloseText;
    void* pOpenSound;
    void* pCloseSound;
    void* pLoopSound;
    uint8_t cFlags;
    BSTArray<TESForm*, BSTArrayHeapAllocator> RandomTeleports;
};

// Removes an interior cell or a worldspace from the door's random teleport destinations.
// src: PC_PDB_2019 0x14033f040
void TESObjectDOOR::RemoveRandomTeleport(TESForm* apSpace)
{
    AutoMemContext context(MC_UNK_62, false, 0, 0);

    if (apSpace) {
        switch (apSpace->GetFormType()) {
        case kFormTypeCELL:
            if (!static_cast<TESObjectCELL*>(apSpace)->IsInterior()) {
                break;
            }
        case kFormTypeWRLD:
            {
                uint32_t index = RandomTeleports.GetItemIndex(apSpace);
                if (index != 0xFFFFFFFF) {
                    RandomTeleports.RemoveFast(index, 1);
                }
            }
            break;
        }
    }
}
}   // namespace f4m_14033f040

// @f4 0x14033f1b0
namespace f4m_14033f1b0 {
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }
};

class TESForm
{
public:
    char pad00[0x20];
};

class TESWorldSpace;
class TESObjectREFR;

class TESObjectCELL : public TESForm
{
public:
    static TESObjectREFR* PickRandomTeleportDoorInSpace(TESForm* apDestination, TESForm* apSpace, TESObjectREFR** appBackup);

    char pad20[0x20];
    uint16_t cCellFlags;

    bool IsInterior() const { return (cCellFlags & 1) != 0; }
};

class TESObjectREFR : public TESForm
{
public:
    TESWorldSpace* GetWorldspace();

    char pad20[0xb8 - 0x20];
    TESObjectCELL* pParentCell;
};

class TESObjectDOOR;

class PlayerCharacter
{
public:
    unsigned char GetLastSpaceForDoor(TESObjectDOOR* apDoor);
    void SetLastSpaceForDoor(TESObjectDOOR* apDoor, unsigned char aucSpace);
};

extern "C" PlayerCharacter* DAT_145aa4388;

namespace BSRandom
{
    uint32_t UnsignedInt(uint32_t auiMax);
}

class TESObjectDOOR : public TESForm
{
public:
    TESObjectREFR* FindRandomTeleportTarget(TESObjectREFR* apStartDoor, TESObjectREFR*);

    char pad20[0x138 - 0x20];
    BSTArray<TESForm*, BSTArrayHeapAllocator> RandomTeleports;
};

// src: PC_PDB_2019 0x14033f1b0
TESObjectREFR* TESObjectDOOR::FindRandomTeleportTarget(TESObjectREFR* apStartDoor, TESObjectREFR*)
{
    TESObjectREFR* pTarget = 0;
    TESObjectREFR* pbackup = 0;
    if (apStartDoor)
    {
        TESForm* pSpace = (TESForm*)apStartDoor->GetWorldspace();
        if (!pSpace)
        {
            TESObjectCELL* pCell = apStartDoor->pParentCell;
            if (pCell && pCell->IsInterior())
                pSpace = pCell;
        }
        if (pSpace)
        {
            BSScrapArray<bool> checked(RandomTeleports.size);
            for (uint32_t i = 0; i < checked.size; ++i)
                checked[i] = false;
            uint32_t uiCount = RandomTeleports.size;
            uint32_t uiIndex = (uint32_t)-1;
            uint32_t uiTries = 0;
            uint32_t uiBackupIndex = (uint32_t)-1;
            uint32_t uiLastSpace = DAT_145aa4388->GetLastSpaceForDoor(this);
            while (uiTries < uiCount && !pTarget)
            {
                ++uiTries;
                uiIndex = BSRandom::UnsignedInt((uint32_t)-1) % uiCount;
                while (checked[uiIndex])
                    uiIndex = BSRandom::UnsignedInt((uint32_t)-1) % uiCount;
                pTarget = TESObjectCELL::PickRandomTeleportDoorInSpace(RandomTeleports[uiIndex], pSpace, &pbackup);
                if (pbackup && uiBackupIndex == (uint32_t)-1)
                    uiBackupIndex = uiIndex;
                if (pTarget && uiIndex == uiLastSpace)
                {
                    pbackup = pTarget;
                    uiBackupIndex = uiIndex;
                    pTarget = 0;
                }
                checked[uiIndex] = true;
            }
            if (uiIndex != (uint32_t)-1)
                DAT_145aa4388->SetLastSpaceForDoor(this, (unsigned char)uiIndex);
        }
    }
    return pTarget;
}
}   // namespace f4m_14033f1b0
