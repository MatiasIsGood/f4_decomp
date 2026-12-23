// src/f4staging/f4blk_141b30000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141b3f360
namespace f4m_141b3f360 {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* state);
    friend class NiMemManager;
};

extern char DAT_1438cc980;              // cbuffer: the memory manager storage
extern uint32_t DAT_1438cce00;          // uiinitFence

class NiAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Initialize();
};

class NiInitOptions {
public:
    NiAllocator* GetAllocator() const;
};

class NiMemManager {
public:
    NiMemManager() : m_pkAllocator(0) {}
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    static void _SDMInit();

    NiAllocator* m_pkAllocator;
};

extern NiMemManager* DAT_145b67290;     // DAT_145b67290
extern NiInitOptions* DAT_145b673b8;    // DAT_145b673b8

// src: PC_PDB_2019 0x141b3f360
void NiMemManager::_SDMInit()
{
    DAT_145b67290 = new NiMemManager;
    DAT_145b67290->m_pkAllocator = DAT_145b673b8->GetAllocator();
    DAT_145b67290->m_pkAllocator->Initialize();
}
}   // namespace f4m_141b3f360

// @f4 0x141b3fa00
namespace f4m_141b3fa00 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kNetImmerseContext = 0x3b };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
    MEM_CONTEXT previous;

public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};

class NiAllocator;
class NiInitOptions {
    NiAllocator* allocator;
    bool ownsAllocator;

public:
    NiInitOptions();
};

class NiStaticDataManager {
public:
    static void Init(const NiInitOptions* options);
};

typedef void (*InitCallback)();
extern "C" InitCallback DAT_145b672a0;
extern "C" InitCallback DAT_145b672b0[16];
extern "C" unsigned int DAT_145b673b0;
extern "C" bool DAT_145b673b4;
extern "C" bool DAT_145b673b5;
extern "C" const NiInitOptions* DAT_145b673b8;
extern "C" void FUN_141b411a0(); // Initializes the core memory manager and system description.

// src: PC_PDB_2019 0x141b3fa00
void NiStaticDataManager::Init(const NiInitOptions* options)
{
    {
        AutoMemContext context(kNetImmerseContext);
        if (!options && !DAT_145b673b8) {
            void* storage = MemoryManager::GetSingleton().Allocate(sizeof(NiInitOptions), 0, false);
            options = storage ? new (storage) NiInitOptions : nullptr;
            DAT_145b673b4 = true;
        } else {
            if (DAT_145b673b8)
                options = DAT_145b673b8;
            DAT_145b673b4 = false;
        }
        DAT_145b673b8 = options;
        FUN_141b411a0();
        if (DAT_145b672a0)
            DAT_145b672a0();
        for (unsigned int i = 0; i < DAT_145b673b0; ++i)
            DAT_145b672b0[i]();
    }
    DAT_145b673b5 = true;
}
}   // namespace f4m_141b3fa00
