#include "f4_common.h"

inline void* operator new(size_t, void* p) throw() { return p; }

class IBehaviorGraphSwapSingleton
{
public:
    virtual ~IBehaviorGraphSwapSingleton();
};

class IBehaviorGraphSymbolSwapSingleton
{
public:
    virtual ~IBehaviorGraphSymbolSwapSingleton();
};

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton
{
public:
    BSBehaviorGraphSwapSingleton() throw() {}
    virtual ~BSBehaviorGraphSwapSingleton();
    static void InitSDM();
};

extern BSBehaviorGraphSwapSingleton* DAT_145a58600;     // pinstanceS
extern char DAT_145b035a0;                              // cBuffer
extern IBehaviorGraphSwapSingleton* DAT_145b072d0;
extern IBehaviorGraphSymbolSwapSingleton* DAT_145b072d8;
extern void* DAT_145b03598;
extern char DAT_145b035c0;
void* FUN_1416f7960(void* queue);

// src: PC_PDB_2019 0x1416f3270
void BSBehaviorGraphSwapSingleton::InitSDM()
{
    BSBehaviorGraphSwapSingleton* instance = DAT_145a58600;
    if (!instance)
    {
        instance = new (&DAT_145b035a0) BSBehaviorGraphSwapSingleton();
        DAT_145a58600 = instance;
    }
    DAT_145b072d0 = instance;
    IBehaviorGraphSymbolSwapSingleton* sym = instance;
    DAT_145b072d8 = sym;
    if (!DAT_145b03598)
        DAT_145b03598 = FUN_1416f7960(&DAT_145b035c0);
}
