// src/f4staging/f4blk_140330000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14033ecb0
namespace f4m_14033ecb0 {
extern uint32_t FUN_140089f80(void *data);
extern void FUN_1400fc340(void *manager, void *object);
extern void *DAT_145aa4288;
// src: reasoned — sends objects without a data count to the current manager.
void DispatchObjectWithoutData(void *object) {
  void *data =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(object) + 0x48);
  if (!FUN_140089f80(data))
    FUN_1400fc340(DAT_145aa4288, object);
}
}   // namespace f4m_14033ecb0

// @f4 0x14033ecf0
namespace f4m_14033ecf0 {
// FUN_14033ecf0: unless the object's handle is already in use or the global flags have bit 1
// set, hands the object to the second manager.

struct HandleOwner;

int FUN_14008a080(HandleOwner* a_owner);

struct GlobalState
{
    unsigned char pad000[0x360];
    unsigned int flags;
};

extern GlobalState* DAT_145a73360;

struct QueuedObject;

struct ObjectProcessor
{
    void FUN_1400fbd00(QueuedObject* a_object);
};

extern ObjectProcessor* DAT_145aa4288;

struct QueuedObject
{
    void FUN_14033ecf0();

    unsigned char pad00[0x48];
    HandleOwner* owner;
};

void QueuedObject::FUN_14033ecf0()
{
    if (FUN_14008a080(owner) == 0 && !(static_cast<unsigned char>(DAT_145a73360->flags >> 1) & 1)) {
        DAT_145aa4288->FUN_1400fbd00(this);
    }
}
}   // namespace f4m_14033ecf0

// @f4 0x14033ef30
namespace f4m_14033ef30 {
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt148Positive(const uint32_t* fields) {
    return fields[82] > 0;
}
}   // namespace f4m_14033ef30

// @f4 0x14033efc0
namespace f4m_14033efc0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_14033efc0
{
    uint32_t saved;
    ScopedMemoryContext_14033efc0(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~ScopedMemoryContext_14033efc0() throw() { DAT_146a8c9c0 = saved; }
};

class TESForm
{
public:
    char pad00[0x10];
    char pad10[0xa];
    unsigned char cFormType;        // 0x1a
    char pad1b[0x25];
    unsigned short sCellFlags;      // 0x40 (TESObjectCELL)
};

struct TESFormArray_14033efc0
{
    TESForm** data;
    uint32_t capacity;
    uint32_t size;
};

// AddUnique<TESForm*, BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x1400a3b90
uint32_t FUN_1400a3b90(TESFormArray_14033efc0& array, TESForm* const& item) throw();

class TESObjectDOOR
{
public:
    void AddRandomTeleport(TESForm* apSpace);

    char pad00[0x138];
    TESFormArray_14033efc0 RandomTeleports;     // 0x138
};

// src: PC_PDB_2019 0x14033efc0
void TESObjectDOOR::AddRandomTeleport(TESForm* apSpace)
{
    ScopedMemoryContext_14033efc0 scope(0x62);
    if (apSpace)
    {
        int type = apSpace->cFormType;
        switch (type)
        {
        case 0x3f:
            if (!(apSpace->sCellFlags & 1))
                break;
        case 0x4a:
            FUN_1400a3b90(RandomTeleports, apSpace);
            break;
        }
    }
}
}   // namespace f4m_14033efc0
