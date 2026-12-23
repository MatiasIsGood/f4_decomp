// src/f4staging/f4blk_140820000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14082d090
namespace f4m_14082d090 {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char FUN_140824780;
extern char DAT_140825120;
extern char DAT_140825140;
extern char DAT_140825180;
extern char DAT_1408251a0;
extern char DAT_140825160;
extern char DAT_1408251c0;
extern char DAT_1408251e0;
extern char DAT_140825200;
extern char FUN_140824790;
extern char FUN_1408247c0;
extern char FUN_1408270e0;
extern char FUN_1408273e0;
extern char FUN_1408276e0;
extern char FUN_140827260;
extern char FUN_140827560;
extern char FUN_1408279e0;
extern char FUN_140825220;
extern char FUN_140827860;
extern char FUN_140825460;
extern char FUN_140826f60;
extern char FUN_1408257a0;
extern char FUN_140829d80;
extern char FUN_140829860;
extern char FUN_140828c00;
extern char FUN_140828600;
extern char FUN_14082ae00;
extern char FUN_14082a820;
extern char FUN_140829af0;
extern char FUN_1408288d0;
extern char FUN_14082aae0;

inline void RegisterEntry(unsigned int mask, HandlerTable* table, int a, int b, void* fn)
{
    int bits = (1 << a) | (1 << b);
    if ((mask & bits) == bits) {
        table->entry[a][b] = fn;
    }
}

void FUN_14082d090(unsigned int mask, HandlerTable* table)
{
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 11; ++column) {
            RegisterEntry(0xFFFFFFFFu, table, row, column, &FUN_140824780);
        }
        table->entry[row][0] = &FUN_140824790;
        table->entry[0][row] = &FUN_140824790;
    }
    RegisterEntry(mask, table, 1, 1, &FUN_1408247c0);
    RegisterEntry(mask, table, 1, 2, &DAT_140825120);
    RegisterEntry(mask, table, 2, 1, &FUN_1408270e0);
    RegisterEntry(mask, table, 1, 3, &DAT_140825140);
    RegisterEntry(mask, table, 3, 1, &FUN_1408273e0);
    RegisterEntry(mask, table, 1, 4, &DAT_140825180);
    RegisterEntry(mask, table, 4, 1, &FUN_1408276e0);
    RegisterEntry(mask, table, 1, 5, &DAT_1408251a0);
    RegisterEntry(mask, table, 5, 1, &FUN_140827260);
    RegisterEntry(mask, table, 1, 6, &DAT_140825160);
    RegisterEntry(mask, table, 6, 1, &FUN_140827560);
    RegisterEntry(mask, table, 2, 2, &DAT_1408251c0);
    RegisterEntry(mask, table, 6, 2, &DAT_1408251e0);
    RegisterEntry(mask, table, 2, 6, &FUN_1408279e0);
    RegisterEntry(mask, table, 6, 6, &DAT_140825200);
    RegisterEntry(mask, table, 3, 3, &FUN_140825220);
    RegisterEntry(mask, table, 3, 2, &FUN_140825220);
    RegisterEntry(mask, table, 2, 3, &FUN_140827860);
    RegisterEntry(mask, table, 3, 6, &FUN_140825220);
    RegisterEntry(mask, table, 6, 3, &FUN_140827860);
    RegisterEntry(mask, table, 4, 2, &FUN_140825460);
    RegisterEntry(mask, table, 2, 4, &FUN_140826f60);
    RegisterEntry(mask, table, 4, 3, &FUN_140825460);
    RegisterEntry(mask, table, 3, 4, &FUN_140826f60);
    RegisterEntry(mask, table, 4, 6, &FUN_140825460);
    RegisterEntry(mask, table, 6, 4, &FUN_140826f60);
    RegisterEntry(mask, table, 4, 4, &FUN_1408257a0);
    RegisterEntry(mask, table, 4, 5, &FUN_1408257a0);
    RegisterEntry(mask, table, 5, 2, &FUN_140825460);
    RegisterEntry(mask, table, 2, 5, &FUN_140826f60);
    RegisterEntry(mask, table, 5, 3, &FUN_140825460);
    RegisterEntry(mask, table, 3, 5, &FUN_140826f60);
    RegisterEntry(mask, table, 5, 4, &FUN_1408257a0);
    RegisterEntry(mask, table, 5, 5, &FUN_1408257a0);
    RegisterEntry(mask, table, 5, 6, &FUN_140825460);
    RegisterEntry(mask, table, 6, 5, &FUN_140826f60);
    for (int index = 0; index < 11; ++index) {
        RegisterEntry(mask, table, 8, index, &FUN_140829d80);
        RegisterEntry(mask, table, index, 8, &FUN_140829860);
        RegisterEntry(mask, table, 7, index, &FUN_140828c00);
        RegisterEntry(mask, table, index, 7, &FUN_140828600);
        RegisterEntry(mask, table, 9, index, &FUN_14082ae00);
        RegisterEntry(mask, table, index, 9, &FUN_14082a820);
    }
    RegisterEntry(mask, table, 8, 8, &FUN_140829af0);
    RegisterEntry(mask, table, 7, 7, &FUN_1408288d0);
    RegisterEntry(mask, table, 9, 9, &FUN_14082aae0);
}
}   // namespace f4m_14082d090

// @f4 0x14082d460
namespace f4m_14082d460 {
extern "C" {
void FUN_1408247a0();
void FUN_1408247b0();
void FUN_140825810();
void FUN_1408281c0();
void FUN_140826ec0();
void FUN_140827b60();
void FUN_140826dd0();
void FUN_140827fa0();
void FUN_140826e70();
void FUN_1408283e0();
void FUN_140826f10();
void FUN_140827d80();
void FUN_140826e20();
void FUN_14082a570();
void FUN_14082a000();
void FUN_140829550();
void FUN_140828ed0();
void FUN_14082b6f0();
void FUN_14082b0c0();
void FUN_14082a2b0();
void FUN_1408291d0();
void FUN_14082b3b0();
}

typedef void (*DispatchFn_14082d460)();

struct DispatchTable_14082d460 {
    DispatchFn_14082d460 entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn_14082d460 fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn_14082d460 fnAB, DispatchFn_14082d460 fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock_14082d460(int shapeMask, DispatchTable_14082d460& table, int col, DispatchFn_14082d460 fnPair1, DispatchFn_14082d460 fnCol) {
    int bit = 1 << col;
    if (shapeMask & bit) {
        for (int i = 0; i < 10; ++i) {
            if (i == 1) {
                table.set(shapeMask, col, 1, fnPair1);
            }
            table.set(shapeMask, i, col, fnCol);
        }
    }
}

// Initializes the 11x11 Havok shape-cast dispatch table from the enabled shape type bitmask.
// src: reasoned name
void InitializeCastShapeFunctions_14082d460(int shapeMask, DispatchTable_14082d460& table) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            table.set(-1, i, j, FUN_1408247a0);
        }
        table.set(-1, i, 0, FUN_1408247b0);
        table.set(-1, 0, i, FUN_1408247b0);
    }
    table.set(shapeMask, 1, 1, FUN_140825810);

    SetCastBlock_14082d460(shapeMask, table, 6, FUN_1408281c0, FUN_140826ec0);
    SetCastBlock_14082d460(shapeMask, table, 2, FUN_140827b60, FUN_140826dd0);
    SetCastBlock_14082d460(shapeMask, table, 3, FUN_140827fa0, FUN_140826e70);
    SetCastBlock_14082d460(shapeMask, table, 4, FUN_1408283e0, FUN_140826f10);
    SetCastBlock_14082d460(shapeMask, table, 5, FUN_140827d80, FUN_140826e20);

    for (int i = 0; i < 11; ++i) {
        table.setSymmetric(shapeMask, 8, i, FUN_14082a570, FUN_14082a000);
        table.setSymmetric(shapeMask, 7, i, FUN_140829550, FUN_140828ed0);
        table.setSymmetric(shapeMask, 9, i, FUN_14082b6f0, FUN_14082b0c0);
    }
    table.set(shapeMask, 8, 8, FUN_14082a2b0);
    table.set(shapeMask, 7, 7, FUN_1408291d0);
    table.set(shapeMask, 9, 9, FUN_14082b3b0);
}
}   // namespace f4m_14082d460

// @f4 0x14082d780
namespace f4m_14082d780 {
class hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*);

void FUN_140829d80(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_140829860(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_140828c00(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_140828600(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_14082ae00(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_14082a820(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_140829af0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_1408288d0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void FUN_14082aae0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ClosestPointsFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the closest-points dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x14082d780
void _initializeUnwrapClosestPointsFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, FUN_140829d80);
        SetPairFunction(dispatchTable, shapeMask, i, 8, FUN_140829860);
        SetPairFunction(dispatchTable, shapeMask, 7, i, FUN_140828c00);
        SetPairFunction(dispatchTable, shapeMask, i, 7, FUN_140828600);
        SetPairFunction(dispatchTable, shapeMask, 9, i, FUN_14082ae00);
        SetPairFunction(dispatchTable, shapeMask, i, 9, FUN_14082a820);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, FUN_140829af0);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, FUN_1408288d0);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, FUN_14082aae0);
}
}
}   // namespace f4m_14082d780

// @f4 0x14082d8b0
namespace f4m_14082d8b0 {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void FUN_14082a570(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_14082a000(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140829550(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140828ed0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_14082b6f0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_14082b0c0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_14082a2b0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1408291d0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_14082b3b0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x14082d8b0
void _initializeUnwrapShapeCastFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, FUN_14082a570);
        SetPairFunction(dispatchTable, shapeMask, i, 8, FUN_14082a000);
        SetPairFunction(dispatchTable, shapeMask, 7, i, FUN_140829550);
        SetPairFunction(dispatchTable, shapeMask, i, 7, FUN_140828ed0);
        SetPairFunction(dispatchTable, shapeMask, 9, i, FUN_14082b6f0);
        SetPairFunction(dispatchTable, shapeMask, i, 9, FUN_14082b0c0);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, FUN_14082a2b0);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, FUN_1408291d0);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, FUN_14082b3b0);
}
}
}   // namespace f4m_14082d8b0

// @f4 0x14082dae0
namespace f4m_14082dae0 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 3).
class AllTestTester {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool Test(AllTestItem* item);  // 03 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitor {
    bool* result;           // 00
    AllTestTester* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t FUN_14082dae0(AllTestVisitor* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_14082dae0

// @f4 0x14082db40
namespace f4m_14082db40 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t FUN_14082db40(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_14082db40

// @f4 0x14082db80
namespace f4m_14082db80 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_14082e300(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a589f0;   // the static object
extern LazyResult* DAT_145a589e0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void InitCameraShake()
{
    if (!DAT_145a589e0) {
        DAT_145a589e0 = FUN_14082e300(&DAT_145a589f0);
    }
}
}   // namespace f4m_14082db80

// @f4 0x14082dbb0
namespace f4m_14082dbb0 {
extern void* DAT_145a589e0;
void FUN_14082e420(void*);

void FreeCameraShake()
{
    if (DAT_145a589e0 != 0)
    {
        FUN_14082e420(DAT_145a589e0);
        DAT_145a589e0 = 0;
    }
}
}   // namespace f4m_14082dbb0
