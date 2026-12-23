// src/f4staging/f4blk_141df0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141df21d0
namespace f4m_141df21d0 {
class hkFinishLoadedObjectFlag
{
public:
	int m_finishing;
};

class hkpConstraintData
{
public:
	hkpConstraintData(hkFinishLoadedObjectFlag f);
	virtual void Unk00();
};

class hkpHingeLimitsData : public hkpConstraintData
{
public:
	hkpHingeLimitsData(hkFinishLoadedObjectFlag f) : hkpConstraintData(f) {}
	virtual void Unk00();
};

void finishLoadedObjecthkpHingeLimitsData(void* p, int finishing);

// src: PC_PDB_2019 0x141df21d0
void finishLoadedObjecthkpHingeLimitsData(void* p, int finishing)
{
	if (p) {
		hkFinishLoadedObjectFlag f;
		f.m_finishing = finishing;
		new (p) hkpHingeLimitsData(f);
	}
}
}   // namespace f4m_141df21d0

// @f4 0x141df24f0
namespace f4m_141df24f0 {
// src: PC_PDB_2019 0x141df24f0

class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkpConstraintData {
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);
    virtual void getType() const;
    unsigned char m_pad[0x18];
};

class hkpLinearClearanceConstraintData : public hkpConstraintData {
public:
    struct Atoms {
        Atoms(hkFinishLoadedObjectFlag flag);
        unsigned char m_pad[0x120];
    };

    hkpLinearClearanceConstraintData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag) {}
    virtual void getType() const;

    Atoms m_atoms;
};

const void* getVtablehkpLinearClearanceConstraintData() {
    union {
        void* ptr;
        char buf[sizeof(hkpLinearClearanceConstraintData)];
    } u;
    new (u.buf) hkpLinearClearanceConstraintData(hkFinishLoadedObjectFlag());
    return u.ptr;
}
}   // namespace f4m_141df24f0
