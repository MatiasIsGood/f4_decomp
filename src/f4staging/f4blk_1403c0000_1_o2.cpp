// src/f4staging/f4blk_1403c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403c10b0
namespace f4m_1403c10b0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned int);
	char pad08[0x3a];
	unsigned short u42;
	char pad44[0x4];
	unsigned __int64 u48;
};

void FUN_140094630(unsigned __int64, unsigned int);

void FUN_1403c10b0(Object* apThis)
{
	FUN_140094630(apThis->u48, 0);
	apThis->u42 = apThis->u42 & 0xfffe;
	apThis->V14(0x80000000);
}
}   // namespace f4m_1403c10b0

// @f4 0x1403c1b20
namespace f4m_1403c1b20 {
struct Point { float x, y, z; };
struct VisibilityMask;
struct Grid;
struct CellTable;
struct ExtraData;
struct World {
    char worldState[0x58];
    Grid* grid;
};
struct Cell {
    char formData[0x40];
    unsigned char flags;
    ExtraData* extra;
};
extern World* DAT_145aa4288;
extern CellTable* FUN_1400f7a80(World*);
extern VisibilityMask* FUN_1403c19d0(Grid*, unsigned char, unsigned char, bool);
extern void FUN_140d56f90(const Point*, bool, unsigned*, unsigned*);
extern Cell* FUN_140066950(CellTable*, unsigned);
extern VisibilityMask* FUN_140094600(ExtraData*);
extern bool FUN_140d56bc0(VisibilityMask*, unsigned, unsigned);

static inline int CellCoordinate(float value) {
    float whole = static_cast<float>(static_cast<int>(value));
    if (!(value - whole >= 0.0f))
        whole -= 1.0f;
    return static_cast<int>(whole) >> 12;
}
unsigned FUN_1403c1b20(const Point* position) {
    unsigned count = 0;
    Grid* grid = DAT_145aa4288->grid;
    if (grid) {
        int cellX = (static_cast<int>(position->x) - 2048) >> 12;
        int cellY = (static_cast<int>(position->y) - 2048) >> 12;
        unsigned x = 0, y = 0;
        FUN_140d56f90(position, true, &x, &y);
        VisibilityMask* centerMask = FUN_1403c19d0(grid, cellX, cellY, false);
        if (centerMask && FUN_140d56bc0(centerMask, x, y))
            ++count;
        VisibilityMask* northMask = 0;
        bool crossesNorth = false;
        if (y == 15) {
            crossesNorth = true;
            northMask = FUN_1403c19d0(grid, cellX, cellY + 1, false);
            if (northMask && FUN_140d56bc0(northMask, x, 0))
                ++count;
        } else if (centerMask && FUN_140d56bc0(centerMask, x, y + 1))
            ++count;
        VisibilityMask* eastMask = 0;
        bool crossesEast = false;
        if (x == 15) {
            crossesEast = true;
            eastMask = FUN_1403c19d0(grid, cellX + 1, cellY, false);
            if (eastMask && FUN_140d56bc0(eastMask, 0, y))
                ++count;
        } else if (centerMask && FUN_140d56bc0(centerMask, x + 1, y))
            ++count;
        if (crossesNorth) {
            if (crossesEast) {
                VisibilityMask* cornerMask = FUN_1403c19d0(grid, cellX + 1, cellY + 1, false);
                if (cornerMask && FUN_140d56bc0(cornerMask, 0, 0))
                    ++count;
            } else if (northMask && FUN_140d56bc0(northMask, x + 1, 0))
                ++count;
        } else if (crossesEast) {
            if (eastMask && FUN_140d56bc0(eastMask, 0, y + 1))
                ++count;
        } else if (centerMask && FUN_140d56bc0(centerMask, x + 1, y + 1))
            ++count;
    } else {
        CellTable* table = FUN_1400f7a80(DAT_145aa4288);
        if (table) {
            int cellX = CellCoordinate(position->x);
            int cellY = CellCoordinate(position->y);
            unsigned x = 0, y = 0;
            FUN_140d56f90(position, false, &x, &y);
            unsigned column = static_cast<unsigned>(static_cast<short>(cellX)) << 16;
            unsigned row = static_cast<unsigned short>(cellY);
            Cell* centerCell = FUN_140066950(table, (column | row));
            VisibilityMask* centerMask = centerCell ? FUN_140094600(centerCell->extra) : 0;
            if ((centerMask && FUN_140d56bc0(centerMask, x, y)) || (centerCell && (centerCell->flags & 1)))
                ++count;
            VisibilityMask* northMask = 0;
            Cell* northCell = 0;
            bool crossesNorth = false;
            if (y == 15) {
                crossesNorth = true;
                northCell = FUN_140066950(table, (column | static_cast<unsigned short>(cellY + 1)));
                northMask = northCell ? FUN_140094600(northCell->extra) : 0;
                if ((northMask && FUN_140d56bc0(northMask, x, 0)) || (northCell && (northCell->flags & 1)))
                    ++count;
            } else if ((centerMask && FUN_140d56bc0(centerMask, x, y + 1)) || (centerCell && (centerCell->flags & 1)))
                ++count;
            VisibilityMask* eastMask = 0;
            Cell* eastCell = 0;
            bool crossesEast = false;
            if (x == 15) {
                crossesEast = true;
                eastCell = FUN_140066950(table, ((column + 0x10000u) | row));
                eastMask = eastCell ? FUN_140094600(eastCell->extra) : 0;
                if ((eastMask && FUN_140d56bc0(eastMask, 0, y)) || (eastCell && (eastCell->flags & 1)))
                    ++count;
            } else if ((centerMask && FUN_140d56bc0(centerMask, x + 1, y)) || (centerCell && (centerCell->flags & 1)))
                ++count;
            if (crossesNorth) {
                if (crossesEast) {
                    Cell* cornerCell = FUN_140066950(table, ((column + 0x10000u) | static_cast<unsigned short>(cellY + 1)));
                    VisibilityMask* cornerMask = cornerCell ? FUN_140094600(cornerCell->extra) : 0;
                    if ((cornerMask && FUN_140d56bc0(cornerMask, 0, 0)) || (cornerCell && (cornerCell->flags & 1)))
                        ++count;
                } else if ((northMask && FUN_140d56bc0(northMask, x + 1, 0)) || (northCell && (northCell->flags & 1)))
                    ++count;
            } else if (crossesEast) {
                if ((eastMask && FUN_140d56bc0(eastMask, 0, y + 1)) || (eastCell && (eastCell->flags & 1)))
                    ++count;
            } else if ((centerMask && FUN_140d56bc0(centerMask, x + 1, y + 1)) || (centerCell && (centerCell->flags & 1)))
                ++count;
        }
    }
    return count;
}
}   // namespace f4m_1403c1b20

// @f4 0x1403c1ff0
namespace f4m_1403c1ff0 {
// Reasoned: whether the count at 0xc4 is nonzero.
struct FUN_1403c1ff0_Object
{
    bool FUN_1403c1ff0() const;

    uint8_t  unk00[0xc4];
    volatile uint32_t count; // 0xc4, updated by other threads
};

bool FUN_1403c1ff0_Object::FUN_1403c1ff0() const
{
    return count != 0;
}
}   // namespace f4m_1403c1ff0
