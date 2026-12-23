// src/f4staging/f4blk_140980000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "BSTArray.h"

// @f4 0x140987140
namespace f4m_140987140 {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t DAT_145a5cfd8;
extern "C" uint32_t DAT_145a5cfd4;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry_140987140 {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry_140987140* DAT_145a5cf48;

extern "C" void FUN_14097e7c0();
extern "C" void FUN_140988610();
extern "C" void FUN_14091cf80();
extern "C" void FUN_14091d1f0();
extern "C" void FUN_1409881c0();
extern "C" void FUN_140987d20();

extern "C" void FUN_14097e6b0();
extern "C" void FUN_1409884b0();
extern "C" void FUN_14091cea0();
extern "C" void FUN_14091d110();
extern "C" void FUN_140988070();
extern "C" void FUN_140987c40();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x140987140
template <>
void InitializeShapes<Box>(const char* apName) {
    InitializeShape<Box>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<Box>, Point>();
    InitDispatchTable<SweptShape<Box>, Sphere>();
    InitDispatchTable<SweptShape<Box>, Capsule>();
    InitDispatchTable<SweptShape<Box>, Cone>();
    InitDispatchTable<SweptShape<Box>, AABB>();
    InitDispatchTable<SweptShape<Box>, Box>();
    InitDispatchTable<SweptShape<Box>, HalfSpace>();

    ShapeTypeEntry_140987140& desc1 = DAT_145a5cf48[DAT_145a5cfd8];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &FUN_14097e7c0;
    desc1.fn10 = &FUN_140988610;
    desc1.fn18 = &FUN_14091cf80;
    desc1.fn20 = &FUN_14091d1f0;
    desc1.fn28 = &FUN_1409881c0;
    desc1.fn30 = &FUN_140987d20;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<Box> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<Box> >, HalfSpace>();

    ShapeTypeEntry_140987140& desc2 = DAT_145a5cf48[DAT_145a5cfd4];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &FUN_14097e6b0;
    desc2.fn10 = &FUN_1409884b0;
    desc2.fn18 = &FUN_14091cea0;
    desc2.fn20 = &FUN_14091d110;
    desc2.fn28 = &FUN_140988070;
    desc2.fn30 = &FUN_140987c40;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_140987140

// @f4 0x140987310
namespace f4m_140987310 {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t DAT_145a5cfdc;
extern "C" uint32_t DAT_145a5cff4;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry_140987310 {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry_140987310* DAT_145a5cf48;

extern "C" void FUN_14097e7e0();
extern "C" void FUN_140988630();
extern "C" void FUN_14091cfa0();
extern "C" void FUN_14091d210();
extern "C" void FUN_1409881f0();
extern "C" void FUN_140987d40();

extern "C" void FUN_14097e6d0();
extern "C" void FUN_1409884d0();
extern "C" void FUN_14091cec0();
extern "C" void FUN_14091d130();
extern "C" void FUN_1409880a0();
extern "C" void FUN_140987c60();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x140987310
template <>
void InitializeShapes<Capsule>(const char* apName) {
    InitializeShape<Capsule>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<Capsule>, Point>();
    InitDispatchTable<SweptShape<Capsule>, Sphere>();
    InitDispatchTable<SweptShape<Capsule>, Capsule>();
    InitDispatchTable<SweptShape<Capsule>, Cone>();
    InitDispatchTable<SweptShape<Capsule>, AABB>();
    InitDispatchTable<SweptShape<Capsule>, Box>();
    InitDispatchTable<SweptShape<Capsule>, HalfSpace>();

    ShapeTypeEntry_140987310& desc1 = DAT_145a5cf48[DAT_145a5cfdc];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &FUN_14097e7e0;
    desc1.fn10 = &FUN_140988630;
    desc1.fn18 = &FUN_14091cfa0;
    desc1.fn20 = &FUN_14091d210;
    desc1.fn28 = &FUN_1409881f0;
    desc1.fn30 = &FUN_140987d40;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<Capsule> >, HalfSpace>();

    ShapeTypeEntry_140987310& desc2 = DAT_145a5cf48[DAT_145a5cff4];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &FUN_14097e6d0;
    desc2.fn10 = &FUN_1409884d0;
    desc2.fn18 = &FUN_14091cec0;
    desc2.fn20 = &FUN_14091d130;
    desc2.fn28 = &FUN_1409880a0;
    desc2.fn30 = &FUN_140987c60;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_140987310

// @f4 0x1409874e0
namespace f4m_1409874e0 {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t DAT_145a5cfc4;
extern "C" uint32_t DAT_145a5cff8;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry_1409874e0 {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry_1409874e0* DAT_145a5cf48;

extern "C" void FUN_14097e800();
extern "C" void FUN_140988650();
extern "C" void FUN_14091cfc0();
extern "C" void FUN_14091d230();
extern "C" void FUN_140988220();
extern "C" void FUN_140987d60();

extern "C" void FUN_14097e6f0();
extern "C" void FUN_1409884f0();
extern "C" void FUN_14091cee0();
extern "C" void FUN_14091d150();
extern "C" void FUN_1409880d0();
extern "C" void FUN_140987c80();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x1409874e0
template <>
void InitializeShapes<Cone>(const char* apName) {
    InitializeShape<Cone>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<Cone>, Point>();
    InitDispatchTable<SweptShape<Cone>, Sphere>();
    InitDispatchTable<SweptShape<Cone>, Capsule>();
    InitDispatchTable<SweptShape<Cone>, Cone>();
    InitDispatchTable<SweptShape<Cone>, AABB>();
    InitDispatchTable<SweptShape<Cone>, Box>();
    InitDispatchTable<SweptShape<Cone>, HalfSpace>();

    ShapeTypeEntry_1409874e0& desc1 = DAT_145a5cf48[DAT_145a5cfc4];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &FUN_14097e800;
    desc1.fn10 = &FUN_140988650;
    desc1.fn18 = &FUN_14091cfc0;
    desc1.fn20 = &FUN_14091d230;
    desc1.fn28 = &FUN_140988220;
    desc1.fn30 = &FUN_140987d60;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<Cone> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<Cone> >, HalfSpace>();

    ShapeTypeEntry_1409874e0& desc2 = DAT_145a5cf48[DAT_145a5cff8];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &FUN_14097e6f0;
    desc2.fn10 = &FUN_1409884f0;
    desc2.fn18 = &FUN_14091cee0;
    desc2.fn20 = &FUN_14091d150;
    desc2.fn28 = &FUN_1409880d0;
    desc2.fn30 = &FUN_140987c80;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1409874e0

// @f4 0x1409876b0
namespace f4m_1409876b0 {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t DAT_145a5cfe8;
extern "C" uint32_t DAT_145a5d000;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry_1409876b0 {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry_1409876b0* DAT_145a5cf48;

extern "C" void FUN_14097e820();
extern "C" void FUN_140988670();
extern "C" void FUN_14091cfe0();
extern "C" void FUN_14091d250();
extern "C" void FUN_140988250();
extern "C" void FUN_140987d80();

extern "C" void FUN_14097e710();
extern "C" void FUN_140988510();
extern "C" void FUN_14091cf00();
extern "C" void FUN_14091d170();
extern "C" void FUN_140988100();
extern "C" void FUN_140987ca0();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x1409876b0
template <>
void InitializeShapes<HalfSpace>(const char* apName) {
    InitializeShape<HalfSpace>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<HalfSpace>, Point>();
    InitDispatchTable<SweptShape<HalfSpace>, Sphere>();
    InitDispatchTable<SweptShape<HalfSpace>, Capsule>();
    InitDispatchTable<SweptShape<HalfSpace>, Cone>();
    InitDispatchTable<SweptShape<HalfSpace>, AABB>();
    InitDispatchTable<SweptShape<HalfSpace>, Box>();
    InitDispatchTable<SweptShape<HalfSpace>, HalfSpace>();

    ShapeTypeEntry_1409876b0& desc1 = DAT_145a5cf48[DAT_145a5cfe8];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &FUN_14097e820;
    desc1.fn10 = &FUN_140988670;
    desc1.fn18 = &FUN_14091cfe0;
    desc1.fn20 = &FUN_14091d250;
    desc1.fn28 = &FUN_140988250;
    desc1.fn30 = &FUN_140987d80;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<HalfSpace> >, HalfSpace>();

    ShapeTypeEntry_1409876b0& desc2 = DAT_145a5cf48[DAT_145a5d000];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &FUN_14097e710;
    desc2.fn10 = &FUN_140988510;
    desc2.fn18 = &FUN_14091cf00;
    desc2.fn20 = &FUN_14091d170;
    desc2.fn28 = &FUN_140988100;
    desc2.fn30 = &FUN_140987ca0;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1409876b0

// @f4 0x140987880
namespace f4m_140987880 {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t DAT_145a5cfe0;
extern "C" uint32_t DAT_145a5cfec;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry_140987880 {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry_140987880* DAT_145a5cf48;

extern "C" void FUN_14097e840();
extern "C" void FUN_1409886b0();
extern "C" void FUN_14091d000();
extern "C" void FUN_14091d270();
extern "C" void FUN_140988280();
extern "C" void FUN_140987da0();

extern "C" void FUN_14097e730();
extern "C" void FUN_140988550();
extern "C" void FUN_14091cf20();
extern "C" void FUN_14091d190();
extern "C" void FUN_140988130();
extern "C" void FUN_140987cc0();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x140987880
template <>
void InitializeShapes<Point>(const char* apName) {
    InitializeShape<Point>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<Point>, Point>();
    InitDispatchTable<SweptShape<Point>, Sphere>();
    InitDispatchTable<SweptShape<Point>, Capsule>();
    InitDispatchTable<SweptShape<Point>, Cone>();
    InitDispatchTable<SweptShape<Point>, AABB>();
    InitDispatchTable<SweptShape<Point>, Box>();
    InitDispatchTable<SweptShape<Point>, HalfSpace>();

    ShapeTypeEntry_140987880& desc1 = DAT_145a5cf48[DAT_145a5cfe0];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &FUN_14097e840;
    desc1.fn10 = &FUN_1409886b0;
    desc1.fn18 = &FUN_14091d000;
    desc1.fn20 = &FUN_14091d270;
    desc1.fn28 = &FUN_140988280;
    desc1.fn30 = &FUN_140987da0;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<Point> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<Point> >, HalfSpace>();

    ShapeTypeEntry_140987880& desc2 = DAT_145a5cf48[DAT_145a5cfec];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &FUN_14097e730;
    desc2.fn10 = &FUN_140988550;
    desc2.fn18 = &FUN_14091cf20;
    desc2.fn20 = &FUN_14091d190;
    desc2.fn28 = &FUN_140988130;
    desc2.fn30 = &FUN_140987cc0;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_140987880

// @f4 0x140987a50
namespace f4m_140987a50 {
namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0
};
uint32_t GenerateCRC(uint32_t& a_crc, const char* __restrict a_str, ForceCaseMode a_mode, uint32_t a_init);
}  // namespace BSCRC32

extern "C" uint32_t DAT_145a5cfbc;
extern "C" uint32_t DAT_145a5cff0;

namespace CombatMathUtilities {

class Point;
class Sphere;
class Capsule;
class Cone;
class AABB;
class Box;
class HalfSpace;

template <class T>
class SweptShape {};

typedef void (*ShapeHookFn)();

struct ShapeTypeEntry_140987a50 {
    uint32_t crc;
    uint32_t flags;
    ShapeHookFn fn08;
    ShapeHookFn fn10;
    ShapeHookFn fn18;
    ShapeHookFn fn20;
    ShapeHookFn fn28;
    ShapeHookFn fn30;
    uint64_t extra;
};

template <class T>
void InitializeShape(const char* apName);

template <class T1, class T2>
void InitDispatchTable();

template <class T>
void InitializeShapes(const char* apName);

}  // namespace CombatMathUtilities

extern "C" CombatMathUtilities::ShapeTypeEntry_140987a50* DAT_145a5cf48;

extern "C" void FUN_14097e860();
extern "C" void FUN_1409886d0();
extern "C" void FUN_14091d020();
extern "C" void FUN_14091d290();
extern "C" void FUN_1409882b0();
extern "C" void FUN_140987dc0();

extern "C" void FUN_14097e750();
extern "C" void FUN_140988570();
extern "C" void FUN_14091cf40();
extern "C" void FUN_14091d1b0();
extern "C" void FUN_140988160();
extern "C" void FUN_140987ce0();

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x140987a50
template <>
void InitializeShapes<Sphere>(const char* apName) {
    InitializeShape<Sphere>(apName);

    char psweptName[260] = "Swept ";
    strcat_s(psweptName, sizeof(psweptName), apName);
    InitDispatchTable<SweptShape<Sphere>, Point>();
    InitDispatchTable<SweptShape<Sphere>, Sphere>();
    InitDispatchTable<SweptShape<Sphere>, Capsule>();
    InitDispatchTable<SweptShape<Sphere>, Cone>();
    InitDispatchTable<SweptShape<Sphere>, AABB>();
    InitDispatchTable<SweptShape<Sphere>, Box>();
    InitDispatchTable<SweptShape<Sphere>, HalfSpace>();

    ShapeTypeEntry_140987a50& desc1 = DAT_145a5cf48[DAT_145a5cfbc];
    BSCRC32::GenerateCRC(desc1.crc, psweptName, BSCRC32::kForceCaseNone, 0);
    desc1.fn08 = &FUN_14097e860;
    desc1.fn10 = &FUN_1409886d0;
    desc1.fn18 = &FUN_14091d020;
    desc1.fn20 = &FUN_14091d290;
    desc1.fn28 = &FUN_1409882b0;
    desc1.fn30 = &FUN_140987dc0;

    char psweptName2[260] = "Swept2x ";
    strcat_s(psweptName2, sizeof(psweptName2), apName);
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, Point>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, Sphere>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, Capsule>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, Cone>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, AABB>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, Box>();
    InitDispatchTable<SweptShape<SweptShape<Sphere> >, HalfSpace>();

    ShapeTypeEntry_140987a50& desc2 = DAT_145a5cf48[DAT_145a5cff0];
    BSCRC32::GenerateCRC(desc2.crc, psweptName2, BSCRC32::kForceCaseNone, 0);
    desc2.fn08 = &FUN_14097e750;
    desc2.fn10 = &FUN_140988570;
    desc2.fn18 = &FUN_14091cf40;
    desc2.fn20 = &FUN_14091d1b0;
    desc2.fn28 = &FUN_140988160;
    desc2.fn30 = &FUN_140987ce0;
}

}  // namespace CombatMathUtilities
}   // namespace f4m_140987a50

// @f4 0x140987c20
namespace f4m_140987c20 {
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
};

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;
};

// src: reasoned name (the shape table's load entry; counterpart of SaveShape<ShapeT>)
// Reads everything behind the common header of the shape, in elements of four bytes.
template <class ShapeT>
void LoadShape(BGSLoadGameBuffer* buffer, Shape& shape)
{
    buffer->LoadDataEndian(&shape + 1, sizeof(ShapeT) - sizeof(Shape), sizeof(uint32_t));
}

template void LoadShape<SweptShape<SweptShape<AABB> >>(BGSLoadGameBuffer* buffer, Shape& shape);

}
}   // namespace f4m_140987c20

// @f4 0x140987c40
namespace f4m_140987c40 {
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
};

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Box : public Shape
{
public:
    NiMatrix3 rotation;
    NiPoint3 origin;
    NiPoint3 extents;
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;
};

// src: reasoned name (the shape table's load entry; counterpart of SaveShape<ShapeT>)
// Reads everything behind the common header of the shape, in elements of four bytes.
template <class ShapeT>
void LoadShape(BGSLoadGameBuffer* buffer, Shape& shape)
{
    buffer->LoadDataEndian(&shape + 1, sizeof(ShapeT) - sizeof(Shape), sizeof(uint32_t));
}

template void LoadShape<SweptShape<SweptShape<Box> >>(BGSLoadGameBuffer* buffer, Shape& shape);

}
}   // namespace f4m_140987c40

// @f4 0x140987c60
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987c60 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987c60(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 64, sizeof(unsigned));
}
}   // namespace f4m_140987c60
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987c80
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987c80 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987c80(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 68, sizeof(unsigned));
}
}   // namespace f4m_140987c80
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987ca0
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987ca0 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987ca0(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 60, sizeof(unsigned));
}
}   // namespace f4m_140987ca0
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987cc0
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987cc0 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987cc0(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 44, sizeof(unsigned));
}
}   // namespace f4m_140987cc0
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987ce0
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987ce0 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987ce0(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 48, sizeof(unsigned));
}
}   // namespace f4m_140987ce0
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987d00
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987d00 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987d00(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 40, sizeof(unsigned));
}
}   // namespace f4m_140987d00
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987d20
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987d20 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987d20(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 124, sizeof(unsigned));
}
}   // namespace f4m_140987d20
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987d40
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987d40 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987d40(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 48, sizeof(unsigned));
}
}   // namespace f4m_140987d40
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987d60
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987d60 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987d60(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 52, sizeof(unsigned));
}
}   // namespace f4m_140987d60
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987d80
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987d80 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987d80(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 44, sizeof(unsigned));
}
}   // namespace f4m_140987d80
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987da0
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987da0 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987da0(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 28, sizeof(unsigned));
}
}   // namespace f4m_140987da0
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987dc0
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987dc0 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987dc0(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 32, sizeof(unsigned));
}
}   // namespace f4m_140987dc0
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987de0
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987de0 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987de0(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 24, sizeof(unsigned));
}
}   // namespace f4m_140987de0
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987e00
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987e00 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987e00(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 92, sizeof(unsigned));
}
}   // namespace f4m_140987e00
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987e20
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987e20 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987e20(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 32, sizeof(unsigned));
}
}   // namespace f4m_140987e20
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987e40
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987e40 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987e40(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 36, sizeof(unsigned));
}
}   // namespace f4m_140987e40
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987e60
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987e60 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987e60(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 28, sizeof(unsigned));
}
}   // namespace f4m_140987e60
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987e80
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987e80 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987e80(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 12, sizeof(unsigned));
}
}   // namespace f4m_140987e80
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987ea0
#pragma push_macro("F4_BGSLOADGAMEBUFFER_DECL")
namespace f4m_140987ea0 {
#ifndef F4_BGSLOADGAMEBUFFER_DECL
#define F4_BGSLOADGAMEBUFFER_DECL
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void*, unsigned, unsigned);
};
#endif

void FUN_140987ea0(BGSLoadGameBuffer* buffer, unsigned* record)
{
    buffer->LoadDataEndian(record + 1, 16, sizeof(unsigned));
}
}   // namespace f4m_140987ea0
#pragma pop_macro("F4_BGSLOADGAMEBUFFER_DECL")

// @f4 0x140987ec0
namespace f4m_140987ec0 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;     // 0x00
    uint32_t isLocal : 1;       // bit 31: elements stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Element_140987ec0
{
    char data[0xa0];
};

typedef bool (*ElementPredicate_140987ec0)(Element_140987ec0* element, uint16_t key);

struct ElementArray_140987ec0 : public BSTSmallArrayHeapAllocator<0x140>
{
    BSTArrayBase base;          // 0x148

    Element_140987ec0* Data() { return (Element_140987ec0*)(isLocal ? (void*)local : heap); }
    Element_140987ec0* begin() { return base.size == 0 ? 0 : Data(); }

    uint32_t FUN_140987ec0(const uint16_t& key, const ElementPredicate_140987ec0& predicate);
};

// Removes every element the predicate accepts; returns how many were removed.
uint32_t ElementArray_140987ec0::FUN_140987ec0(const uint16_t& key, const ElementPredicate_140987ec0& predicate)
{
    uint32_t oldSize = base.size;
    Element_140987ec0* it = begin();
    for (;;) {
        if (it == (base.size == 0 ? 0 : (isLocal ? (Element_140987ec0*)local : (Element_140987ec0*)heap) + base.size))
            break;
        if (predicate(it, key)) {
            uint32_t index = (uint32_t)(it - (isLocal ? (Element_140987ec0*)local : (Element_140987ec0*)heap));
            if (base.size == 1) {
                if ((isLocal ? (Element_140987ec0*)local : (Element_140987ec0*)heap))
                    base.size = 0;
            } else {
                uint32_t count = base.size - index - 1;
                base.MoveItems((isLocal ? (Element_140987ec0*)local : (Element_140987ec0*)heap), index, index + 1, count, sizeof(Element_140987ec0));
                --base.size;
            }
            it = base.size == 0 ? 0 : (isLocal ? (Element_140987ec0*)local : (Element_140987ec0*)heap) + index;
        } else {
            ++it;
        }
    }
    return oldSize - base.size;
}
}   // namespace f4m_140987ec0
