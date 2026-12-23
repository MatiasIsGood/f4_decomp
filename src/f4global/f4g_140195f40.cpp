// src: PC_PDB_2019 0x140195f40
#include "f4_common.h"

extern "C" {
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void (*DAT_142c5bb78)(void*);
}

class BSFixedString {
public:
    ~BSFixedString();
    void* m_pData;
};

void f4_free(void* p);

class MemoryManager {
public:
    void Deallocate(void* p, bool b);
protected:
    static void UpdateInitState(char* base, unsigned int* fence);
    friend void f4_free(void* p);
};

void f4_free(void* p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
}

inline void operator delete(void* p)
{
    f4_free(p);
}

namespace BSResource {

class Location {
public:
    virtual ~Location()
    {
        if (m_bOwned)
            DAT_142c5bb78(this);
    }
protected:
    bool m_bOwned;
};

class LooseFileLocation : public Location {
public:
    virtual ~LooseFileLocation();

    BSFixedString Prefix;
    unsigned int uiMinimumAsyncPacketSize;
    bool bAsyncSupported;
};

LooseFileLocation::~LooseFileLocation()
{
}

}
