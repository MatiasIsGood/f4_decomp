// src/f4staging/f4blk_142b10000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142b1b030
namespace f4m_142b1b030 {
void FUN_142c01750();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b1b030()
{
    FUN_142936bcc(FUN_142c01750);
}
}   // namespace f4m_142b1b030

// @f4 0x142b1b040
namespace f4m_142b1b040 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1b040()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1b040

// @f4 0x142b1b080
namespace f4m_142b1b080 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1b080()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1b080

// @f4 0x142b1b0c0
namespace f4m_142b1b0c0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1b0c0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1b0c0

// @f4 0x142b1b100
namespace f4m_142b1b100 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1b100()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1b100

// @f4 0x142b1b140
namespace f4m_142b1b140 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1b140()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1b140

// @f4 0x142b1b180
namespace f4m_142b1b180 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142225820();
};

extern void (Handler::*DAT_14657eb90)();

void FUN_142b1b180()
{
    DAT_14657eb90 = &Handler::FUN_142225820;
}
}   // namespace f4m_142b1b180

// @f4 0x142b1b1b0
namespace f4m_142b1b1b0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142225840();
};

extern void (Handler::*DAT_14657ebb0)();

void FUN_142b1b1b0()
{
    DAT_14657ebb0 = &Handler::FUN_142225840;
}
}   // namespace f4m_142b1b1b0

// @f4 0x142b1b1e0
namespace f4m_142b1b1e0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142229170();
};

extern void (Handler::*DAT_14657ebd0)();

void FUN_142b1b1e0()
{
    DAT_14657ebd0 = &Handler::FUN_142229170;
}
}   // namespace f4m_142b1b1e0

// @f4 0x142b1b210
namespace f4m_142b1b210 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142226010();
};

extern void (PmfOwner::*DAT_14657ebf0)();

// stores a pointer to member
void FUN_142b1b210()
{
    DAT_14657ebf0 = &PmfOwner::FUN_142226010;
}
}   // namespace f4m_142b1b210

// @f4 0x142b1b240
namespace f4m_142b1b240 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422291b0();
};

extern void (PmfOwner::*DAT_14657ec00)();

// stores a pointer to member
void FUN_142b1b240()
{
    DAT_14657ec00 = &PmfOwner::FUN_1422291b0;
}
}   // namespace f4m_142b1b240

// @f4 0x142b1b270
namespace f4m_142b1b270 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142225800();
};

extern void (Handler::*DAT_14657eb70)();

void FUN_142b1b270()
{
    DAT_14657eb70 = &Handler::FUN_142225800;
}
}   // namespace f4m_142b1b270

// @f4 0x142b1b2a0
namespace f4m_142b1b2a0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422260f0();
};

extern void (PmfOwner::*DAT_14657f870)();

// stores a pointer to member
void FUN_142b1b2a0()
{
    DAT_14657f870 = &PmfOwner::FUN_1422260f0;
}
}   // namespace f4m_142b1b2a0

// @f4 0x142b1b2d0
namespace f4m_142b1b2d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422294c0();
};

extern void (PmfOwner::*DAT_14657f880)();

// stores a pointer to member
void FUN_142b1b2d0()
{
    DAT_14657f880 = &PmfOwner::FUN_1422294c0;
}
}   // namespace f4m_142b1b2d0

// @f4 0x142b1b300
namespace f4m_142b1b300 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void FUN_142228f00(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod DAT_14657f860;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657f860()
{
    DAT_14657f860 = &ScaleformInstance::FUN_142228f00;
}
}   // namespace f4m_142b1b300

// @f4 0x142b1b330
namespace f4m_142b1b330 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422261a0();
};

extern void (PmfOwner::*DAT_14657ec20)();

// stores a pointer to member
void FUN_142b1b330()
{
    DAT_14657ec20 = &PmfOwner::FUN_1422261a0;
}
}   // namespace f4m_142b1b330

// @f4 0x142b1b360
namespace f4m_142b1b360 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142229710();
};

extern void (PmfOwner::*DAT_14657ec30)();

// stores a pointer to member
void FUN_142b1b360()
{
    DAT_14657ec30 = &PmfOwner::FUN_142229710;
}
}   // namespace f4m_142b1b360

// @f4 0x142b1b390
namespace f4m_142b1b390 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void FUN_1422273d0(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod DAT_14657ec10;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec10()
{
    DAT_14657ec10 = &ScaleformInstance::FUN_1422273d0;
}
}   // namespace f4m_142b1b390

// @f4 0x142b1b3c0
namespace f4m_142b1b3c0 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void FUN_142225f90(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod DAT_14657ec50;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec50()
{
    DAT_14657ec50 = &ScaleformInstance::FUN_142225f90;
}
}   // namespace f4m_142b1b3c0

// @f4 0x142b1b3f0
namespace f4m_142b1b3f0 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void FUN_142226ea0(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod DAT_14657ec60;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec60()
{
    DAT_14657ec60 = &ScaleformInstance::FUN_142226ea0;
}
}   // namespace f4m_142b1b3f0

// @f4 0x142b1b420
namespace f4m_142b1b420 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void FUN_1422273e0(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod DAT_14657ec70;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec70()
{
    DAT_14657ec70 = &ScaleformInstance::FUN_1422273e0;
}
}   // namespace f4m_142b1b420

// @f4 0x142b1b450
namespace f4m_142b1b450 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void FUN_142229080(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod DAT_14657ec80;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec80()
{
    DAT_14657ec80 = &ScaleformInstance::FUN_142229080;
}
}   // namespace f4m_142b1b450

// @f4 0x142b1b480
namespace f4m_142b1b480 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_14222d0b0();
};

extern void (PmfOwner::*DAT_14657ec90)();

// stores a pointer to member
void FUN_142b1b480()
{
    DAT_14657ec90 = &PmfOwner::FUN_14222d0b0;
}
}   // namespace f4m_142b1b480

// @f4 0x142b1b4b0
namespace f4m_142b1b4b0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422261f0();
};

extern void (PmfOwner::*DAT_14657eca0)();

// stores a pointer to member
void FUN_142b1b4b0()
{
    DAT_14657eca0 = &PmfOwner::FUN_1422261f0;
}
}   // namespace f4m_142b1b4b0

// @f4 0x142b1b4e0
namespace f4m_142b1b4e0 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void FUN_142227ed0(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod DAT_14657ecc0;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ecc0()
{
    DAT_14657ecc0 = &ScaleformInstance::FUN_142227ed0;
}
}   // namespace f4m_142b1b4e0

// @f4 0x142b1b510
namespace f4m_142b1b510 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142228530();
};

extern void (PmfOwner::*DAT_14657ecd0)();

// stores a pointer to member
void FUN_142b1b510()
{
    DAT_14657ecd0 = &PmfOwner::FUN_142228530;
}
}   // namespace f4m_142b1b510

// @f4 0x142b1b540
namespace f4m_142b1b540 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void FUN_142228f20(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod DAT_14657ece0;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ece0()
{
    DAT_14657ece0 = &ScaleformInstance::FUN_142228f20;
}
}   // namespace f4m_142b1b540

// @f4 0x142b1b570
namespace f4m_142b1b570 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void FUN_142225e90(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod DAT_14657ec40;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec40()
{
    DAT_14657ec40 = &ScaleformInstance::FUN_142225e90;
}
}   // namespace f4m_142b1b570

// @f4 0x142b1b5a0
namespace f4m_142b1b5a0 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void FUN_142228f30(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod DAT_14657ecf0;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ecf0()
{
    DAT_14657ecf0 = &ScaleformInstance::FUN_142228f30;
}
}   // namespace f4m_142b1b5a0

// @f4 0x142b1b5d0
namespace f4m_142b1b5d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422299d0();
};

extern void (PmfOwner::*DAT_14657ed00)();

// stores a pointer to member
void FUN_142b1b5d0()
{
    DAT_14657ed00 = &PmfOwner::FUN_1422299d0;
}
}   // namespace f4m_142b1b5d0

// @f4 0x142b1b600
namespace f4m_142b1b600 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142227f20();
};

extern void (Handler::*DAT_14657ed80)();

void FUN_142b1b600()
{
    DAT_14657ed80 = &Handler::FUN_142227f20;
}
}   // namespace f4m_142b1b600

// @f4 0x142b1b630
namespace f4m_142b1b630 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142228560();
};

extern void (PmfOwner::*DAT_14657eda0)();

// stores a pointer to member
void FUN_142b1b630()
{
    DAT_14657eda0 = &PmfOwner::FUN_142228560;
}
}   // namespace f4m_142b1b630

// @f4 0x142b1b660
namespace f4m_142b1b660 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142228a20();
};

extern void (Handler::*DAT_14657edc0)();

void FUN_142b1b660()
{
    DAT_14657edc0 = &Handler::FUN_142228a20;
}
}   // namespace f4m_142b1b660

// @f4 0x142b1b690
namespace f4m_142b1b690 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422262f0();
};

extern void (PmfOwner::*DAT_14657ede0)();

// stores a pointer to member
void FUN_142b1b690()
{
    DAT_14657ede0 = &PmfOwner::FUN_1422262f0;
}
}   // namespace f4m_142b1b690

// @f4 0x142b1b6c0
namespace f4m_142b1b6c0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142229c20();
};

extern void (PmfOwner::*DAT_14657edf0)();

// stores a pointer to member
void FUN_142b1b6c0()
{
    DAT_14657edf0 = &PmfOwner::FUN_142229c20;
}
}   // namespace f4m_142b1b6c0

// @f4 0x142b1b6f0
namespace f4m_142b1b6f0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142226ed0();
};

extern void (Handler::*DAT_14657ed60)();

void FUN_142b1b6f0()
{
    DAT_14657ed60 = &Handler::FUN_142226ed0;
}
}   // namespace f4m_142b1b6f0

// @f4 0x142b1b720
namespace f4m_142b1b720 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142227a80();
};

extern void (Handler::*DAT_14657ee20)();

void FUN_142b1b720()
{
    DAT_14657ee20 = &Handler::FUN_142227a80;
}
}   // namespace f4m_142b1b720

// @f4 0x142b1b750
namespace f4m_142b1b750 {
struct StaticDispatchReceiver_142b1b750State {};
struct StaticDispatchReceiver_142b1b750Target {};
class StaticDispatchReceiver_142b1b750 : public StaticDispatchReceiver_142b1b750State, public StaticDispatchReceiver_142b1b750Target {
public:
    void FUN_142227aa0(void* event);
};

extern void (StaticDispatchReceiver_142b1b750::*DAT_14657ee40)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1b750() {
    DAT_14657ee40 = &StaticDispatchReceiver_142b1b750::FUN_142227aa0;
}
}   // namespace f4m_142b1b750

// @f4 0x142b1b780
namespace f4m_142b1b780 {
struct StaticDispatchReceiver_142b1b780State {};
struct StaticDispatchReceiver_142b1b780Target {};
class StaticDispatchReceiver_142b1b780 : public StaticDispatchReceiver_142b1b780State, public StaticDispatchReceiver_142b1b780Target {
public:
    void FUN_142227fa0(void* event);
};

extern void (StaticDispatchReceiver_142b1b780::*DAT_14657ee60)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1b780() {
    DAT_14657ee60 = &StaticDispatchReceiver_142b1b780::FUN_142227fa0;
}
}   // namespace f4m_142b1b780

// @f4 0x142b1b7b0
namespace f4m_142b1b7b0 {
struct StaticDispatchReceiver_142b1b7b0State {};
struct StaticDispatchReceiver_142b1b7b0Target {};
class StaticDispatchReceiver_142b1b7b0 : public StaticDispatchReceiver_142b1b7b0State, public StaticDispatchReceiver_142b1b7b0Target {
public:
    void FUN_142228250(void* event);
};

extern void (StaticDispatchReceiver_142b1b7b0::*DAT_14657ee80)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1b7b0() {
    DAT_14657ee80 = &StaticDispatchReceiver_142b1b7b0::FUN_142228250;
}
}   // namespace f4m_142b1b7b0

// @f4 0x142b1b7e0
namespace f4m_142b1b7e0 {
struct StaticDispatchReceiver_142b1b7e0State {};
struct StaticDispatchReceiver_142b1b7e0Target {};
class StaticDispatchReceiver_142b1b7e0 : public StaticDispatchReceiver_142b1b7e0State, public StaticDispatchReceiver_142b1b7e0Target {
public:
    void FUN_142228bc0(void* event);
};

extern void (StaticDispatchReceiver_142b1b7e0::*DAT_14657eea0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1b7e0() {
    DAT_14657eea0 = &StaticDispatchReceiver_142b1b7e0::FUN_142228bc0;
}
}   // namespace f4m_142b1b7e0

// @f4 0x142b1b810
namespace f4m_142b1b810 {
struct StaticDispatchReceiver_142b1b810State {};
struct StaticDispatchReceiver_142b1b810Target {};
class StaticDispatchReceiver_142b1b810 : public StaticDispatchReceiver_142b1b810State, public StaticDispatchReceiver_142b1b810Target {
public:
    void FUN_142225e10(void* event);
};

extern void (StaticDispatchReceiver_142b1b810::*DAT_14657ee00)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1b810() {
    DAT_14657ee00 = &StaticDispatchReceiver_142b1b810::FUN_142225e10;
}
}   // namespace f4m_142b1b810

// @f4 0x142b1b840
namespace f4m_142b1b840 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142226360();
};

extern void (PmfOwner::*DAT_14657ef00)();

// stores a pointer to member
void FUN_142b1b840()
{
    DAT_14657ef00 = &PmfOwner::FUN_142226360;
}
}   // namespace f4m_142b1b840

// @f4 0x142b1b870
namespace f4m_142b1b870 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142229f30();
};

extern void (PmfOwner::*DAT_14657ef10)();

// stores a pointer to member
void FUN_142b1b870()
{
    DAT_14657ef10 = &PmfOwner::FUN_142229f30;
}
}   // namespace f4m_142b1b870

// @f4 0x142b1b8a0
namespace f4m_142b1b8a0 {
struct StaticDispatchReceiver_142b1b8a0State {};
struct StaticDispatchReceiver_142b1b8a0Target {};
class StaticDispatchReceiver_142b1b8a0 : public StaticDispatchReceiver_142b1b8a0State, public StaticDispatchReceiver_142b1b8a0Target {
public:
    void FUN_142229180(void* event);
};

extern void (StaticDispatchReceiver_142b1b8a0::*DAT_14657eec0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1b8a0() {
    DAT_14657eec0 = &StaticDispatchReceiver_142b1b8a0::FUN_142229180;
}
}   // namespace f4m_142b1b8a0

// @f4 0x142b1b8d0
namespace f4m_142b1b8d0 {
struct StaticDispatchReceiver_142b1b8d0State {};
struct StaticDispatchReceiver_142b1b8d0Target {};
class StaticDispatchReceiver_142b1b8d0 : public StaticDispatchReceiver_142b1b8d0State, public StaticDispatchReceiver_142b1b8d0Target {
public:
    void FUN_14222d1e0(void* event);
};

extern void (StaticDispatchReceiver_142b1b8d0::*DAT_14657eee0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1b8d0() {
    DAT_14657eee0 = &StaticDispatchReceiver_142b1b8d0::FUN_14222d1e0;
}
}   // namespace f4m_142b1b8d0

// @f4 0x142b1b900
namespace f4m_142b1b900 {
struct StaticDispatchReceiver_142b1b900State {};
struct StaticDispatchReceiver_142b1b900Target {};
class StaticDispatchReceiver_142b1b900 : public StaticDispatchReceiver_142b1b900State, public StaticDispatchReceiver_142b1b900Target {
public:
    void FUN_142226d20(void* event);
};

extern void (StaticDispatchReceiver_142b1b900::*DAT_14657f3e0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1b900() {
    DAT_14657f3e0 = &StaticDispatchReceiver_142b1b900::FUN_142226d20;
}
}   // namespace f4m_142b1b900

// @f4 0x142b1b930
namespace f4m_142b1b930 {
struct StaticDispatchReceiver_142b1b930State {};
struct StaticDispatchReceiver_142b1b930Target {};
class StaticDispatchReceiver_142b1b930 : public StaticDispatchReceiver_142b1b930State, public StaticDispatchReceiver_142b1b930Target {
public:
    void FUN_142226da0(void* event);
};

extern void (StaticDispatchReceiver_142b1b930::*DAT_14657f400)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1b930() {
    DAT_14657f400 = &StaticDispatchReceiver_142b1b930::FUN_142226da0;
}
}   // namespace f4m_142b1b930

// @f4 0x142b1b960
namespace f4m_142b1b960 {
struct StaticDispatchReceiver_142b1b960State {};
struct StaticDispatchReceiver_142b1b960Target {};
class StaticDispatchReceiver_142b1b960 : public StaticDispatchReceiver_142b1b960State, public StaticDispatchReceiver_142b1b960Target {
public:
    void FUN_142226e20(void* event);
};

extern void (StaticDispatchReceiver_142b1b960::*DAT_14657f420)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1b960() {
    DAT_14657f420 = &StaticDispatchReceiver_142b1b960::FUN_142226e20;
}
}   // namespace f4m_142b1b960

// @f4 0x142b1b990
namespace f4m_142b1b990 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142228030();
};

extern void (PmfOwner::*DAT_14657f440)();

// stores a pointer to member
void FUN_142b1b990()
{
    DAT_14657f440 = &PmfOwner::FUN_142228030;
}
}   // namespace f4m_142b1b990

// @f4 0x142b1b9c0
namespace f4m_142b1b9c0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142228140();
};

extern void (PmfOwner::*DAT_14657f460)();

// stores a pointer to member
void FUN_142b1b9c0()
{
    DAT_14657f460 = &PmfOwner::FUN_142228140;
}
}   // namespace f4m_142b1b9c0

// @f4 0x142b1b9f0
namespace f4m_142b1b9f0 {
struct StaticDispatchReceiver_142b1b9f0State {};
struct StaticDispatchReceiver_142b1b9f0Target {};
class StaticDispatchReceiver_142b1b9f0 : public StaticDispatchReceiver_142b1b9f0State, public StaticDispatchReceiver_142b1b9f0Target {
public:
    void FUN_142225d90(void* event);
};

extern void (StaticDispatchReceiver_142b1b9f0::*DAT_14657f3c0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1b9f0() {
    DAT_14657f3c0 = &StaticDispatchReceiver_142b1b9f0::FUN_142225d90;
}
}   // namespace f4m_142b1b9f0

// @f4 0x142b1ba20
namespace f4m_142b1ba20 {
struct StaticDispatchReceiver_142b1ba20State {};
struct StaticDispatchReceiver_142b1ba20Target {};
class StaticDispatchReceiver_142b1ba20 : public StaticDispatchReceiver_142b1ba20State, public StaticDispatchReceiver_142b1ba20Target {
public:
    void FUN_142228be0(void* event);
};

extern void (StaticDispatchReceiver_142b1ba20::*DAT_14657f4c0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ba20() {
    DAT_14657f4c0 = &StaticDispatchReceiver_142b1ba20::FUN_142228be0;
}
}   // namespace f4m_142b1ba20

// @f4 0x142b1ba50
namespace f4m_142b1ba50 {
struct StaticDispatchReceiver_142b1ba50State {};
struct StaticDispatchReceiver_142b1ba50Target {};
class StaticDispatchReceiver_142b1ba50 : public StaticDispatchReceiver_142b1ba50State, public StaticDispatchReceiver_142b1ba50Target {
public:
    void FUN_142228d70(void* event);
};

extern void (StaticDispatchReceiver_142b1ba50::*DAT_14657f4d0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ba50() {
    DAT_14657f4d0 = &StaticDispatchReceiver_142b1ba50::FUN_142228d70;
}
}   // namespace f4m_142b1ba50

// @f4 0x142b1ba80
namespace f4m_142b1ba80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142226480();
};

extern void (PmfOwner::*DAT_14657f4e0)();

// stores a pointer to member
void FUN_142b1ba80()
{
    DAT_14657f4e0 = &PmfOwner::FUN_142226480;
}
}   // namespace f4m_142b1ba80

// @f4 0x142b1bab0
namespace f4m_142b1bab0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_14222a360();
};

extern void (PmfOwner::*DAT_14657f4f0)();

// stores a pointer to member
void FUN_142b1bab0()
{
    DAT_14657f4f0 = &PmfOwner::FUN_14222a360;
}
}   // namespace f4m_142b1bab0

// @f4 0x142b1bae0
namespace f4m_142b1bae0 {
struct StaticDispatchReceiver_142b1bae0State {};
struct StaticDispatchReceiver_142b1bae0Target {};
class StaticDispatchReceiver_142b1bae0 : public StaticDispatchReceiver_142b1bae0State, public StaticDispatchReceiver_142b1bae0Target {
public:
    void FUN_14222d0f0(void* event);
};

extern void (StaticDispatchReceiver_142b1bae0::*DAT_14657f500)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bae0() {
    DAT_14657f500 = &StaticDispatchReceiver_142b1bae0::FUN_14222d0f0;
}
}   // namespace f4m_142b1bae0

// @f4 0x142b1bb10
namespace f4m_142b1bb10 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142228370();
};

extern void (PmfOwner::*DAT_14657f480)();

// stores a pointer to member
void FUN_142b1bb10()
{
    DAT_14657f480 = &PmfOwner::FUN_142228370;
}
}   // namespace f4m_142b1bb10

// @f4 0x142b1bb40
namespace f4m_142b1bb40 {
struct StaticDispatchReceiver_142b1bb40State {};
struct StaticDispatchReceiver_142b1bb40Target {};
class StaticDispatchReceiver_142b1bb40 : public StaticDispatchReceiver_142b1bb40State, public StaticDispatchReceiver_142b1bb40Target {
public:
    void FUN_142228a30(void* event);
};

extern void (StaticDispatchReceiver_142b1bb40::*DAT_14657f4a0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bb40() {
    DAT_14657f4a0 = &StaticDispatchReceiver_142b1bb40::FUN_142228a30;
}
}   // namespace f4m_142b1bb40

// @f4 0x142b1bb70
namespace f4m_142b1bb70 {
struct StaticDispatchReceiver_142b1bb70State {};
struct StaticDispatchReceiver_142b1bb70Target {};
class StaticDispatchReceiver_142b1bb70 : public StaticDispatchReceiver_142b1bb70State, public StaticDispatchReceiver_142b1bb70Target {
public:
    void FUN_14222a810(void* event);
};

extern void (StaticDispatchReceiver_142b1bb70::*DAT_14657ef30)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bb70() {
    DAT_14657ef30 = &StaticDispatchReceiver_142b1bb70::FUN_14222a810;
}
}   // namespace f4m_142b1bb70

// @f4 0x142b1bba0
namespace f4m_142b1bba0 {
struct StaticDispatchReceiver_142b1bba0State {};
struct StaticDispatchReceiver_142b1bba0Target {};
class StaticDispatchReceiver_142b1bba0 : public StaticDispatchReceiver_142b1bba0State, public StaticDispatchReceiver_142b1bba0Target {
public:
    void FUN_1422264e0(void* event);
};

extern void (StaticDispatchReceiver_142b1bba0::*DAT_14657ef20)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bba0() {
    DAT_14657ef20 = &StaticDispatchReceiver_142b1bba0::FUN_1422264e0;
}
}   // namespace f4m_142b1bba0

// @f4 0x142b1bbd0
namespace f4m_142b1bbd0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142226550();
};

extern void (PmfOwner::*DAT_14657ef60)();

// stores a pointer to member
void FUN_142b1bbd0()
{
    DAT_14657ef60 = &PmfOwner::FUN_142226550;
}
}   // namespace f4m_142b1bbd0

// @f4 0x142b1bc00
namespace f4m_142b1bc00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_14222a820();
};

extern void (PmfOwner::*DAT_14657ef70)();

// stores a pointer to member
void FUN_142b1bc00()
{
    DAT_14657ef70 = &PmfOwner::FUN_14222a820;
}
}   // namespace f4m_142b1bc00

// @f4 0x142b1bc30
namespace f4m_142b1bc30 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142229090();
};

extern void (PmfOwner::*DAT_14657ef40)();

// stores a pointer to member
void FUN_142b1bc30()
{
    DAT_14657ef40 = &PmfOwner::FUN_142229090;
}
}   // namespace f4m_142b1bc30

// @f4 0x142b1bc60
namespace f4m_142b1bc60 {
struct StaticDispatchReceiver_142b1bc60State {};
struct StaticDispatchReceiver_142b1bc60Target {};
class StaticDispatchReceiver_142b1bc60 : public StaticDispatchReceiver_142b1bc60State, public StaticDispatchReceiver_142b1bc60Target {
public:
    void FUN_142225fa0(void* event);
};

extern void (StaticDispatchReceiver_142b1bc60::*DAT_14657efa0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bc60() {
    DAT_14657efa0 = &StaticDispatchReceiver_142b1bc60::FUN_142225fa0;
}
}   // namespace f4m_142b1bc60

// @f4 0x142b1bc90
namespace f4m_142b1bc90 {
struct StaticDispatchReceiver_142b1bc90State {};
struct StaticDispatchReceiver_142b1bc90Target {};
class StaticDispatchReceiver_142b1bc90 : public StaticDispatchReceiver_142b1bc90State, public StaticDispatchReceiver_142b1bc90Target {
public:
    void FUN_142226d30(void* event);
};

extern void (StaticDispatchReceiver_142b1bc90::*DAT_14657efc0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bc90() {
    DAT_14657efc0 = &StaticDispatchReceiver_142b1bc90::FUN_142226d30;
}
}   // namespace f4m_142b1bc90

// @f4 0x142b1bcc0
namespace f4m_142b1bcc0 {
struct StaticDispatchReceiver_142b1bcc0State {};
struct StaticDispatchReceiver_142b1bcc0Target {};
class StaticDispatchReceiver_142b1bcc0 : public StaticDispatchReceiver_142b1bcc0State, public StaticDispatchReceiver_142b1bcc0Target {
public:
    void FUN_142226db0(void* event);
};

extern void (StaticDispatchReceiver_142b1bcc0::*DAT_14657efe0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bcc0() {
    DAT_14657efe0 = &StaticDispatchReceiver_142b1bcc0::FUN_142226db0;
}
}   // namespace f4m_142b1bcc0

// @f4 0x142b1bcf0
namespace f4m_142b1bcf0 {
struct StaticDispatchReceiver_142b1bcf0State {};
struct StaticDispatchReceiver_142b1bcf0Target {};
class StaticDispatchReceiver_142b1bcf0 : public StaticDispatchReceiver_142b1bcf0State, public StaticDispatchReceiver_142b1bcf0Target {
public:
    void FUN_142226e30(void* event);
};

extern void (StaticDispatchReceiver_142b1bcf0::*DAT_14657f000)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bcf0() {
    DAT_14657f000 = &StaticDispatchReceiver_142b1bcf0::FUN_142226e30;
}
}   // namespace f4m_142b1bcf0

// @f4 0x142b1bd20
namespace f4m_142b1bd20 {
struct StaticDispatchReceiver_142b1bd20State {};
struct StaticDispatchReceiver_142b1bd20Target {};
class StaticDispatchReceiver_142b1bd20 : public StaticDispatchReceiver_142b1bd20State, public StaticDispatchReceiver_142b1bd20Target {
public:
    void FUN_142227f30(void* event);
};

extern void (StaticDispatchReceiver_142b1bd20::*DAT_14657f020)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bd20() {
    DAT_14657f020 = &StaticDispatchReceiver_142b1bd20::FUN_142227f30;
}
}   // namespace f4m_142b1bd20

// @f4 0x142b1bd50
namespace f4m_142b1bd50 {
struct StaticDispatchReceiver_142b1bd50State {};
struct StaticDispatchReceiver_142b1bd50Target {};
class StaticDispatchReceiver_142b1bd50 : public StaticDispatchReceiver_142b1bd50State, public StaticDispatchReceiver_142b1bd50Target {
public:
    void FUN_142225da0(void* event);
};

extern void (StaticDispatchReceiver_142b1bd50::*DAT_14657ef80)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bd50() {
    DAT_14657ef80 = &StaticDispatchReceiver_142b1bd50::FUN_142225da0;
}
}   // namespace f4m_142b1bd50

// @f4 0x142b1bd80
namespace f4m_142b1bd80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142226600();
};

extern void (PmfOwner::*DAT_14657f080)();

// stores a pointer to member
void FUN_142b1bd80()
{
    DAT_14657f080 = &PmfOwner::FUN_142226600;
}
}   // namespace f4m_142b1bd80

// @f4 0x142b1bdb0
namespace f4m_142b1bdb0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_14222aa00();
};

extern void (PmfOwner::*DAT_14657f090)();

// stores a pointer to member
void FUN_142b1bdb0()
{
    DAT_14657f090 = &PmfOwner::FUN_14222aa00;
}
}   // namespace f4m_142b1bdb0

// @f4 0x142b1bde0
namespace f4m_142b1bde0 {
struct StaticDispatchReceiver_142b1bde0State {};
struct StaticDispatchReceiver_142b1bde0Target {};
class StaticDispatchReceiver_142b1bde0 : public StaticDispatchReceiver_142b1bde0State, public StaticDispatchReceiver_142b1bde0Target {
public:
    void FUN_14222d120(void* event);
};

extern void (StaticDispatchReceiver_142b1bde0::*DAT_14657f0a0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bde0() {
    DAT_14657f0a0 = &StaticDispatchReceiver_142b1bde0::FUN_14222d120;
}
}   // namespace f4m_142b1bde0

// @f4 0x142b1be10
namespace f4m_142b1be10 {
struct StaticDispatchReceiver_142b1be10State {};
struct StaticDispatchReceiver_142b1be10Target {};
class StaticDispatchReceiver_142b1be10 : public StaticDispatchReceiver_142b1be10State, public StaticDispatchReceiver_142b1be10Target {
public:
    void FUN_142227f60(void* event);
};

extern void (StaticDispatchReceiver_142b1be10::*DAT_14657f040)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1be10() {
    DAT_14657f040 = &StaticDispatchReceiver_142b1be10::FUN_142227f60;
}
}   // namespace f4m_142b1be10

// @f4 0x142b1be40
namespace f4m_142b1be40 {
struct StaticDispatchReceiver_142b1be40State {};
struct StaticDispatchReceiver_142b1be40Target {};
class StaticDispatchReceiver_142b1be40 : public StaticDispatchReceiver_142b1be40State, public StaticDispatchReceiver_142b1be40Target {
public:
    void FUN_142228a40(void* event);
};

extern void (StaticDispatchReceiver_142b1be40::*DAT_14657f060)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1be40() {
    DAT_14657f060 = &StaticDispatchReceiver_142b1be40::FUN_142228a40;
}
}   // namespace f4m_142b1be40

// @f4 0x142b1be70
namespace f4m_142b1be70 {
struct StaticDispatchReceiver_142b1be70State {};
struct StaticDispatchReceiver_142b1be70Target {};
class StaticDispatchReceiver_142b1be70 : public StaticDispatchReceiver_142b1be70State, public StaticDispatchReceiver_142b1be70Target {
public:
    void FUN_142225ea0(void* event);
};

extern void (StaticDispatchReceiver_142b1be70::*DAT_14657f0d0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1be70() {
    DAT_14657f0d0 = &StaticDispatchReceiver_142b1be70::FUN_142225ea0;
}
}   // namespace f4m_142b1be70

// @f4 0x142b1bea0
namespace f4m_142b1bea0 {
struct StaticDispatchReceiver_142b1bea0State {};
struct StaticDispatchReceiver_142b1bea0Target {};
class StaticDispatchReceiver_142b1bea0 : public StaticDispatchReceiver_142b1bea0State, public StaticDispatchReceiver_142b1bea0Target {
public:
    void FUN_142225fc0(void* event);
};

extern void (StaticDispatchReceiver_142b1bea0::*DAT_14657f0f0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bea0() {
    DAT_14657f0f0 = &StaticDispatchReceiver_142b1bea0::FUN_142225fc0;
}
}   // namespace f4m_142b1bea0

// @f4 0x142b1bed0
namespace f4m_142b1bed0 {
struct StaticDispatchReceiver_142b1bed0State {};
struct StaticDispatchReceiver_142b1bed0Target {};
class StaticDispatchReceiver_142b1bed0 : public StaticDispatchReceiver_142b1bed0State, public StaticDispatchReceiver_142b1bed0Target {
public:
    void FUN_142226d40(void* event);
};

extern void (StaticDispatchReceiver_142b1bed0::*DAT_14657f100)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bed0() {
    DAT_14657f100 = &StaticDispatchReceiver_142b1bed0::FUN_142226d40;
}
}   // namespace f4m_142b1bed0

// @f4 0x142b1bf00
namespace f4m_142b1bf00 {
struct StaticDispatchReceiver_142b1bf00State {};
struct StaticDispatchReceiver_142b1bf00Target {};
class StaticDispatchReceiver_142b1bf00 : public StaticDispatchReceiver_142b1bf00State, public StaticDispatchReceiver_142b1bf00Target {
public:
    void FUN_142226dc0(void* event);
};

extern void (StaticDispatchReceiver_142b1bf00::*DAT_14657f120)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bf00() {
    DAT_14657f120 = &StaticDispatchReceiver_142b1bf00::FUN_142226dc0;
}
}   // namespace f4m_142b1bf00

// @f4 0x142b1bf30
namespace f4m_142b1bf30 {
struct StaticDispatchReceiver_142b1bf30State {};
struct StaticDispatchReceiver_142b1bf30Target {};
class StaticDispatchReceiver_142b1bf30 : public StaticDispatchReceiver_142b1bf30State, public StaticDispatchReceiver_142b1bf30Target {
public:
    void FUN_142226e40(void* event);
};

extern void (StaticDispatchReceiver_142b1bf30::*DAT_14657f140)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bf30() {
    DAT_14657f140 = &StaticDispatchReceiver_142b1bf30::FUN_142226e40;
}
}   // namespace f4m_142b1bf30

// @f4 0x142b1bf60
namespace f4m_142b1bf60 {
struct StaticDispatchReceiver_142b1bf60State {};
struct StaticDispatchReceiver_142b1bf60Target {};
class StaticDispatchReceiver_142b1bf60 : public StaticDispatchReceiver_142b1bf60State, public StaticDispatchReceiver_142b1bf60Target {
public:
    void FUN_142225db0(void* event);
};

extern void (StaticDispatchReceiver_142b1bf60::*DAT_14657f0b0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bf60() {
    DAT_14657f0b0 = &StaticDispatchReceiver_142b1bf60::FUN_142225db0;
}
}   // namespace f4m_142b1bf60

// @f4 0x142b1bf90
namespace f4m_142b1bf90 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142228600();
};

extern void (PmfOwner::*DAT_14657f1c0)();

// stores a pointer to member
void FUN_142b1bf90()
{
    DAT_14657f1c0 = &PmfOwner::FUN_142228600;
}
}   // namespace f4m_142b1bf90

// @f4 0x142b1bfc0
namespace f4m_142b1bfc0 {
struct StaticDispatchReceiver_142b1bfc0State {};
struct StaticDispatchReceiver_142b1bfc0Target {};
class StaticDispatchReceiver_142b1bfc0 : public StaticDispatchReceiver_142b1bfc0State, public StaticDispatchReceiver_142b1bfc0Target {
public:
    void FUN_142228a50(void* event);
};

extern void (StaticDispatchReceiver_142b1bfc0::*DAT_14657f1e0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1bfc0() {
    DAT_14657f1e0 = &StaticDispatchReceiver_142b1bfc0::FUN_142228a50;
}
}   // namespace f4m_142b1bfc0

// @f4 0x142b1bff0
namespace f4m_142b1bff0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142228c00();
};

extern void (PmfOwner::*DAT_14657f200)();

// stores a pointer to member
void FUN_142b1bff0()
{
    DAT_14657f200 = &PmfOwner::FUN_142228c00;
}
}   // namespace f4m_142b1bff0
