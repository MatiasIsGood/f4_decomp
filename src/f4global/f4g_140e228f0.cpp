#include "f4_common.h"

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140e228f0
{
    explicit ScopedMemoryContext_140e228f0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140e228f0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

enum PTYPE { PTYPE_DUMMY };

class TESPackage
{
public:
    char pad00[0x24];
    char type;
};

class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    static ActorPackageData* CreateActorPackageData(TESPackage* apPack);
    static ActorPackageData* CreateActorPackageDataFromType(PTYPE type) throw();
};

class CustomActorPackageData : public ActorPackageData
{
public:
    CustomActorPackageData(TESPackage* apPack) throw();
    char pad[0x20];
};

inline void* operator new(size_t, void* p, int) throw() { return p; }

// src: PC_PDB_2019 0x140e228f0
ActorPackageData* ActorPackageData::CreateActorPackageData(TESPackage* apPack)
{
    ScopedMemoryContext_140e228f0 scope(0x65);
    if (apPack->type != 0x12)
        return CreateActorPackageDataFromType((PTYPE)apPack->type);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
    return memory ? new (memory, 0) CustomActorPackageData(apPack) : 0;
}
