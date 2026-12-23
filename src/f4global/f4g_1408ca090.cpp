#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <string.h>

// The game's global array new (out-of-line copy 0x140042ee0).
inline void* operator new[](size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace CombatMathUtilities
{
    class Point;
    class Sphere;
    class Capsule;
    class Cone;
    class AABB;
    class Box;
    class HalfSpace;

    // One registered shape type: its name CRC and its per-type functions (filled by InitializeShapes).
    struct ShapeTypeInfo
    {
        unsigned int uiNameCRC;          // name is a guess
        void* pFunction08;               // meaning unknown
        void* pFunction10;               // meaning unknown
        void* pFunction18;               // meaning unknown
        void* pFunction20;               // meaning unknown
        void* pFunction28;               // meaning unknown
        void* pFunction30;               // meaning unknown
        unsigned long long uiUnknown38;  // meaning unknown
    };

    // A shape-pair function in the dispatch tables (signature unknown).
    typedef void (*ShapePairFunction)();


    template <class T> void InitializeShapes(const char* apName);

    void Init();
}

// CombatMathUtilities::uiShapeTypeCounter: file-local in the original unit (with external linkage VC2012 reloads
// it after every store and memset); named by its address so the checker can bind it.
extern unsigned int DAT_145a5cf40;

extern CombatMathUtilities::ShapeTypeInfo* DAT_145a5cf48;              // per shape type info
extern CombatMathUtilities::ShapePairFunction** DAT_145a5cf50;         // shape-pair dispatch table
extern CombatMathUtilities::ShapePairFunction** DAT_145a5cf58;         // second shape-pair dispatch table

// src: PC_PDB_2019 0x1408ca090
void CombatMathUtilities::Init()
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x71), false, 0, 0);

    // The original's counter is file-local, so VC2012 rereads it only after calls; it is read into a local where the
    // game keeps it, as the extern copy here would otherwise be reread after every store.
    DAT_145a5cf50 = new ShapePairFunction*[DAT_145a5cf40];
    ShapePairFunction** ppSecond = new ShapePairFunction*[DAT_145a5cf40];
    unsigned int uiCount = DAT_145a5cf40;
    DAT_145a5cf58 = ppSecond;
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        unsigned int uiSize = uiCount;
        DAT_145a5cf50[i] = new ShapePairFunction[uiSize];
        ShapePairFunction* pSecond = new ShapePairFunction[DAT_145a5cf40];
        uiSize = DAT_145a5cf40;
        DAT_145a5cf58[i] = pSecond;
        memset(DAT_145a5cf50[i], 0, uiSize * sizeof(ShapePairFunction));
        memset(DAT_145a5cf58[i], 0, uiSize * sizeof(ShapePairFunction));
        uiCount = uiSize;
    }

    DAT_145a5cf48 = new ShapeTypeInfo[uiCount];
    memset(DAT_145a5cf48, 0, DAT_145a5cf40 * sizeof(ShapeTypeInfo));

    InitializeShapes<Point>("Point");
    InitializeShapes<Sphere>("Sphere");
    InitializeShapes<Capsule>("Capsule");
    InitializeShapes<Cone>("Cone");
    InitializeShapes<AABB>("AABB");
    InitializeShapes<Box>("Box");
    InitializeShapes<HalfSpace>("HalfSpace");
}
