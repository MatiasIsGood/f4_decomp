#include "f4_common.h"

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1409fd0c0
{
    explicit ScopedMemoryContext_1409fd0c0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1409fd0c0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class PipboyCompanionService;

inline void* operator new(size_t, void* p) throw() { return p; }

template <class T>
class BSCompanionService
{
public:
    void Initialize() throw();
};

class PipboyCompanionService : public BSCompanionService<PipboyCompanionService>
{
public:
    PipboyCompanionService() throw();
    static void InitSDM();
    char pad[0x1f8];
};

extern PipboyCompanionService* DAT_145a5fe10;   // pinstanceS
extern char DAT_145a5fe20;                      // cBuffer

// src: PC_PDB_2019 0x1409fd0c0
void PipboyCompanionService::InitSDM()
{
    ScopedMemoryContext_1409fd0c0 scope(0);
    PipboyCompanionService* instance = DAT_145a5fe10;
    if (!instance)
    {
        instance = new (&DAT_145a5fe20) PipboyCompanionService();
        DAT_145a5fe10 = instance;
    }
    instance->Initialize();
}
