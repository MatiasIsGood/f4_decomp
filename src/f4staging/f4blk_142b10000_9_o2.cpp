// src/f4staging/f4blk_142b10000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x142b19010
namespace f4m_142b19010 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421781f0();
};

extern void (Handler::*DAT_14657e090)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b19010()
{
    DAT_14657e090 = &Handler::FUN_1421781f0;
}
}   // namespace f4m_142b19010

// @f4 0x142b19040
namespace f4m_142b19040 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142176310();
};

extern void (Handler::*DAT_14657e100)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b19040()
{
    DAT_14657e100 = &Handler::FUN_142176310;
}
}   // namespace f4m_142b19040

// @f4 0x142b19070
namespace f4m_142b19070 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142176400();
};

extern void (Handler::*DAT_14657e110)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b19070()
{
    DAT_14657e110 = &Handler::FUN_142176400;
}
}   // namespace f4m_142b19070

// @f4 0x142b190a0
namespace f4m_142b190a0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

struct FirstBase
{
};

struct SecondBase
{
};

class Owner : public FirstBase, public SecondBase
{
public:
    void FUN_142177c20();
};

extern void (Owner::*DAT_14657e130)();

void FUN_142b190a0()
{
    DAT_14657e130 = &Owner::FUN_142177c20;
}
}   // namespace f4m_142b190a0

// @f4 0x142b190d0
namespace f4m_142b190d0 {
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
    void FUN_142179310();
};

extern void (PmfOwner::*DAT_14657e180)();

// stores a pointer to member
void FUN_142b190d0()
{
    DAT_14657e180 = &PmfOwner::FUN_142179310;
}
}   // namespace f4m_142b190d0

// @f4 0x142b19100
namespace f4m_142b19100 {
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
    void FUN_142173450();
};

extern void (PmfOwner::*DAT_14657e020)();

// stores a pointer to member
void FUN_142b19100()
{
    DAT_14657e020 = &PmfOwner::FUN_142173450;
}
}   // namespace f4m_142b19100

// @f4 0x142b19130
namespace f4m_142b19130 {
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
    void FUN_1421739b0();
};

extern void (PmfOwner::*DAT_14657e030)();

// stores a pointer to member
void FUN_142b19130()
{
    DAT_14657e030 = &PmfOwner::FUN_1421739b0;
}
}   // namespace f4m_142b19130

// @f4 0x142b19160
namespace f4m_142b19160 {
extern double DAT_14386c530;
extern double DAT_14386c538;
extern double DAT_14386c540;
extern double DAT_14386c548;
extern double DAT_14386c550;
extern double DAT_142c5ac18;
extern double DAT_142d264d8;
double FUN_1421ae900();
double FUN_1421ae8c0();
double FUN_1421ae920();

// Initializes the five constants at 0x14386c530.
void FUN_142b19160()
{
    DAT_14386c530 = FUN_1421ae900();
    DAT_14386c538 = FUN_1421ae8c0();
    DAT_14386c540 = FUN_1421ae920();
    DAT_14386c548 = DAT_142c5ac18;
    DAT_14386c550 = DAT_142d264d8;
}
}   // namespace f4m_142b19160

// @f4 0x142b191b0
namespace f4m_142b191b0 {
extern const char* DAT_143866658;
extern const void* DAT_1438683c8;
extern const void* DAT_1438683c0;

extern "C" void FUN_142189520();
extern "C" void FUN_14215b890();

struct FunctionThunkInfo {
    typedef void (*TThunkFunc)(const FunctionThunkInfo&, void*&, const void*&, void*&, unsigned int, const void*);
    TThunkFunc Method;
    const void* const* ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const void* DefArgValue;
};

extern FunctionThunkInfo DAT_143869780[3];

// src: PC_PDB_2019 0x142b191b0
void FUN_142b191b0()
{
    DAT_143869780[0].NamespaceName = DAT_143866658;
    memset(&DAT_143869780[0].DefArgValue, 0, sizeof(DAT_143869780[0].DefArgValue));

    DAT_143869780[1].Method = reinterpret_cast<FunctionThunkInfo::TThunkFunc>(&FUN_14215b890);
    DAT_143869780[1].ArgType = &DAT_1438683c0;
    DAT_143869780[1].Name = "call";
    DAT_143869780[1].NamespaceName = DAT_143866658;
    DAT_143869780[1].Flags = 0x3ffe00;
    memset(&DAT_143869780[1].DefArgValue, 0, sizeof(DAT_143869780[1].DefArgValue));

    DAT_143869780[2].Method = reinterpret_cast<FunctionThunkInfo::TThunkFunc>(&FUN_142189520);
    DAT_143869780[2].ArgType = &DAT_1438683c8;
    DAT_143869780[2].Name = "length";
    DAT_143869780[2].NamespaceName = 0;
    DAT_143869780[2].Flags = 0x10;
    memset(&DAT_143869780[2].DefArgValue, 0, sizeof(DAT_143869780[2].DefArgValue));
}
}   // namespace f4m_142b191b0

// @f4 0x142b19260
namespace f4m_142b19260 {
extern const char* DAT_143866658;
extern const void* DAT_1438682a0;
extern const void* DAT_1438682a8;

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class Value;
struct TypeInfo;

struct ThunkInfo {
    typedef void (*TThunkFunc)(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
    TThunkFunc Method;
    const TypeInfo* const* ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const Value* DefArgValue;
};

namespace Instances {
class FunctionBase {
public:
    static void call(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};
}

namespace InstanceTraits {
class MethodInd {
public:
    static void lengthGet(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern Scaleform::GFx::AS3::ThunkInfo DAT_143869660[3];

void FUN_142b19260()
{
    using namespace Scaleform::GFx::AS3;
    DAT_143869660[0].NamespaceName = DAT_143866658;
    memset(&DAT_143869660[0].DefArgValue, 0, sizeof(DAT_143869660[0].DefArgValue));

    DAT_143869660[1].Method = &Instances::FunctionBase::call;
    DAT_143869660[1].ArgType = reinterpret_cast<const TypeInfo* const*>(&DAT_1438682a0);
    DAT_143869660[1].Name = "call";
    DAT_143869660[1].NamespaceName = DAT_143866658;
    DAT_143869660[1].Flags = 0x3ffe00;
    memset(&DAT_143869660[1].DefArgValue, 0, sizeof(DAT_143869660[1].DefArgValue));

    DAT_143869660[2].Method = &InstanceTraits::MethodInd::lengthGet;
    DAT_143869660[2].ArgType = reinterpret_cast<const TypeInfo* const*>(&DAT_1438682a8);
    DAT_143869660[2].Name = "length";
    DAT_143869660[2].NamespaceName = 0;
    DAT_143869660[2].Flags = 0x10;
    memset(&DAT_143869660[2].DefArgValue, 0, sizeof(DAT_143869660[2].DefArgValue));
}
}   // namespace f4m_142b19260

// @f4 0x142b19310
namespace f4m_142b19310 {
extern const char* DAT_143866658;
extern const void* DAT_143868280;
extern const void* DAT_143868278;

extern "C" void FUN_1421a5ed0();
extern "C" void FUN_14215b890();

struct FunctionThunkInfo {
    typedef void (*TThunkFunc)(const FunctionThunkInfo&, void*&, const void*&, void*&, unsigned int, const void*);
    TThunkFunc Method;
    const void* const* ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const void* DefArgValue;
};

extern FunctionThunkInfo DAT_1438695d0[3];

// src: PC_PDB_2019 0x142b19310
void FUN_142b19310()
{
    DAT_1438695d0[0].NamespaceName = DAT_143866658;
    memset(&DAT_1438695d0[0].DefArgValue, 0, sizeof(DAT_1438695d0[0].DefArgValue));

    DAT_1438695d0[1].Method = reinterpret_cast<FunctionThunkInfo::TThunkFunc>(&FUN_14215b890);
    DAT_1438695d0[1].ArgType = &DAT_143868278;
    DAT_1438695d0[1].Name = "call";
    DAT_1438695d0[1].NamespaceName = DAT_143866658;
    DAT_1438695d0[1].Flags = 0x3ffe00;
    memset(&DAT_1438695d0[1].DefArgValue, 0, sizeof(DAT_1438695d0[1].DefArgValue));

    DAT_1438695d0[2].Method = reinterpret_cast<FunctionThunkInfo::TThunkFunc>(&FUN_1421a5ed0);
    DAT_1438695d0[2].ArgType = &DAT_143868280;
    DAT_1438695d0[2].Name = "length";
    DAT_1438695d0[2].NamespaceName = 0;
    DAT_1438695d0[2].Flags = 0x10;
    memset(&DAT_1438695d0[2].DefArgValue, 0, sizeof(DAT_1438695d0[2].DefArgValue));
}
}   // namespace f4m_142b19310

// @f4 0x142b193c0
namespace f4m_142b193c0 {
extern const char* DAT_143866658;
extern const void* DAT_143868348;
extern const void* DAT_143868350;

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class Value;
struct TypeInfo;

struct ThunkInfo {
    typedef void (*TThunkFunc)(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
    TThunkFunc Method;
    const TypeInfo* const* ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const Value* DefArgValue;
};

namespace Instances {
class FunctionBase {
public:
    static void call(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};
}

namespace InstanceTraits {
class VTableInd {
public:
    static void lengthGet(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern Scaleform::GFx::AS3::ThunkInfo DAT_1438696f0[3];

// src: PC_PDB_2019 0x142b193c0
void FUN_142b193c0()
{
    using namespace Scaleform::GFx::AS3;
    DAT_1438696f0[0].NamespaceName = DAT_143866658;
    memset(&DAT_1438696f0[0].DefArgValue, 0, sizeof(DAT_1438696f0[0].DefArgValue));

    DAT_1438696f0[1].Method = &Instances::FunctionBase::call;
    DAT_1438696f0[1].ArgType = reinterpret_cast<const TypeInfo* const*>(&DAT_143868348);
    DAT_1438696f0[1].Name = "call";
    DAT_1438696f0[1].NamespaceName = DAT_143866658;
    DAT_1438696f0[1].Flags = 0x3ffe00;
    memset(&DAT_1438696f0[1].DefArgValue, 0, sizeof(DAT_1438696f0[1].DefArgValue));

    DAT_1438696f0[2].Method = &InstanceTraits::VTableInd::lengthGet;
    DAT_1438696f0[2].ArgType = reinterpret_cast<const TypeInfo* const*>(&DAT_143868350);
    DAT_1438696f0[2].Name = "length";
    DAT_1438696f0[2].NamespaceName = 0;
    DAT_1438696f0[2].Flags = 0x10;
    memset(&DAT_1438696f0[2].DefArgValue, 0, sizeof(DAT_1438696f0[2].DefArgValue));
}
}   // namespace f4m_142b193c0

// @f4 0x142b19470
namespace f4m_142b19470 {
extern void* DAT_143866658;
extern void* DAT_143869948;
extern void* DAT_143869978;
extern void* DAT_1438699a8;
extern void* DAT_1438699d8;
extern void* DAT_143869a08;
extern void* DAT_143869a38;
extern void* DAT_143869a68;
extern void* DAT_143869a98;
extern void* DAT_143869ac8;
extern void* DAT_143869af8;
extern void* DAT_143869b28;
extern void* DAT_143869b58;
extern void* DAT_143869b88;
extern void* DAT_143869bb8;
extern void* DAT_143869be8;
extern void* DAT_143869c18;
extern void* DAT_143869c48;
extern void* DAT_143869c78;

void* FUN_142b19470()
{
    DAT_143869948 = DAT_143866658;
    DAT_143869978 = DAT_143866658;
    DAT_1438699a8 = DAT_143866658;
    DAT_1438699d8 = DAT_143866658;
    DAT_143869a08 = DAT_143866658;
    DAT_143869a38 = DAT_143866658;
    DAT_143869a68 = DAT_143866658;
    DAT_143869a98 = DAT_143866658;
    DAT_143869ac8 = DAT_143866658;
    DAT_143869af8 = DAT_143866658;
    DAT_143869b28 = DAT_143866658;
    DAT_143869b58 = DAT_143866658;
    DAT_143869b88 = DAT_143866658;
    DAT_143869bb8 = DAT_143866658;
    DAT_143869be8 = DAT_143866658;
    DAT_143869c18 = DAT_143866658;
    DAT_143869c48 = DAT_143866658;
    DAT_143869c78 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b19470

// @f4 0x142b19500
namespace f4m_142b19500 {
extern "C" uint64_t DAT_143866658;
extern "C" uint64_t DAT_14386a068;
extern "C" uint64_t DAT_14386a098;

extern "C" void FUN_142b19500()
{
    uint64_t value = DAT_143866658;
    DAT_14386a068 = value;
    DAT_14386a098 = value;
}
}   // namespace f4m_142b19500

// @f4 0x142b19520
namespace f4m_142b19520 {
extern uint64_t DAT_143866658;
extern uint64_t DAT_14386a6c8;
extern uint64_t DAT_14386a6f8;
extern uint64_t DAT_14386a728;
extern uint64_t DAT_14386a758;
extern uint64_t DAT_14386a788;
extern uint64_t DAT_14386a7b8;
extern uint64_t DAT_14386a7e8;
extern uint64_t DAT_14386a818;
extern uint64_t DAT_14386a848;
extern uint64_t DAT_14386a878;
extern uint64_t DAT_14386a8a8;
extern uint64_t DAT_14386a8d8;
extern uint64_t DAT_14386a908;
extern uint64_t DAT_14386a938;
extern uint64_t DAT_14386a968;
extern uint64_t DAT_14386a998;
extern uint64_t DAT_14386a9c8;
extern uint64_t DAT_14386a9f8;
extern uint64_t DAT_14386aa28;
extern uint64_t DAT_14386aa58;
extern uint64_t DAT_14386aa88;
extern uint64_t DAT_14386aab8;
extern uint64_t DAT_14386aae8;
extern uint64_t DAT_14386ab18;
extern uint64_t DAT_14386ab48;
extern uint64_t DAT_14386ab78;
extern uint64_t DAT_14386aba8;
extern uint64_t DAT_14386abd8;
extern uint64_t DAT_14386ac08;
extern uint64_t DAT_14386ac38;
extern uint64_t DAT_14386ac68;
extern uint64_t DAT_14386ac98;
extern uint64_t DAT_14386acc8;
extern uint64_t DAT_14386acf8;
extern uint64_t DAT_14386ad28;
extern uint64_t DAT_14386ad58;
extern uint64_t DAT_14386ad88;
extern uint64_t DAT_14386adb8;
extern uint64_t DAT_14386ade8;
extern uint64_t DAT_14386ae18;
extern uint64_t DAT_14386ae48;

void FUN_142b19520(void)



{

  DAT_14386a6c8 = DAT_143866658;

  DAT_14386a6f8 = DAT_143866658;

  DAT_14386a728 = DAT_143866658;

  DAT_14386a758 = DAT_143866658;

  DAT_14386a788 = DAT_143866658;

  DAT_14386a7b8 = DAT_143866658;

  DAT_14386a7e8 = DAT_143866658;

  DAT_14386a818 = DAT_143866658;

  DAT_14386a848 = DAT_143866658;

  DAT_14386a878 = DAT_143866658;

  DAT_14386a8a8 = DAT_143866658;

  DAT_14386a8d8 = DAT_143866658;

  DAT_14386a908 = DAT_143866658;

  DAT_14386a938 = DAT_143866658;

  DAT_14386a968 = DAT_143866658;

  DAT_14386a998 = DAT_143866658;

  DAT_14386a9c8 = DAT_143866658;

  DAT_14386a9f8 = DAT_143866658;

  DAT_14386aa28 = DAT_143866658;

  DAT_14386aa58 = DAT_143866658;

  DAT_14386aa88 = DAT_143866658;

  DAT_14386aab8 = DAT_143866658;

  DAT_14386aae8 = DAT_143866658;

  DAT_14386ab18 = DAT_143866658;

  DAT_14386ab48 = DAT_143866658;

  DAT_14386ab78 = DAT_143866658;

  DAT_14386aba8 = DAT_143866658;

  DAT_14386abd8 = DAT_143866658;

  DAT_14386ac08 = DAT_143866658;

  DAT_14386ac38 = DAT_143866658;

  DAT_14386ac68 = DAT_143866658;

  DAT_14386ac98 = DAT_143866658;

  DAT_14386acc8 = DAT_143866658;

  DAT_14386acf8 = DAT_143866658;

  DAT_14386ad28 = DAT_143866658;

  DAT_14386ad58 = DAT_143866658;

  DAT_14386ad88 = DAT_143866658;

  DAT_14386adb8 = DAT_143866658;

  DAT_14386ade8 = DAT_143866658;

  DAT_14386ae18 = DAT_143866658;

  DAT_14386ae48 = DAT_143866658;

  return;

}
}   // namespace f4m_142b19520

// @f4 0x142b19650
namespace f4m_142b19650 {
extern "C" uint64_t DAT_143866658;
extern "C" uint64_t DAT_143869888;
extern "C" uint64_t DAT_1438698b8;

extern "C" void FUN_142b19650()
{
    uint64_t value = DAT_143866658;
    DAT_143869888 = value;
    DAT_1438698b8 = value;
}
}   // namespace f4m_142b19650

// @f4 0x142b19670
namespace f4m_142b19670 {
extern void* DAT_143866658;
extern void* DAT_143869d68;
extern void* DAT_143869d98;
extern void* DAT_143869dc8;
extern void* DAT_143869df8;
extern void* DAT_143869e28;
extern void* DAT_143869e58;

void* FUN_142b19670()
{
    DAT_143869d68 = DAT_143866658;
    DAT_143869d98 = DAT_143866658;
    DAT_143869dc8 = DAT_143866658;
    DAT_143869df8 = DAT_143866658;
    DAT_143869e28 = DAT_143866658;
    DAT_143869e58 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b19670

// @f4 0x142b196b0
namespace f4m_142b196b0 {
extern void* DAT_143866658;
extern void* DAT_143869558;
extern void* DAT_143869588;
extern void* DAT_1438695b8;

void* FUN_142b196b0()
{
    DAT_143869558 = DAT_143866658;
    DAT_143869588 = DAT_143866658;
    DAT_1438695b8 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b196b0

// @f4 0x142b196d0
namespace f4m_142b196d0 {
extern "C" uint64_t DAT_143866658;
extern "C" uint64_t DAT_143869d08;
extern "C" uint64_t DAT_143869d38;

extern "C" void FUN_142b196d0()
{
    uint64_t value = DAT_143866658;
    DAT_143869d08 = value;
    DAT_143869d38 = value;
}
}   // namespace f4m_142b196d0

// @f4 0x142b196f0
namespace f4m_142b196f0 {
extern "C" uint64_t DAT_143866658;
extern "C" uint64_t DAT_14386a668;
extern "C" uint64_t DAT_14386a698;

extern "C" void FUN_142b196f0()
{
    uint64_t value = DAT_143866658;
    DAT_14386a668 = value;
    DAT_14386a698 = value;
}
}   // namespace f4m_142b196f0

// @f4 0x142b19710
namespace f4m_142b19710 {
extern uint64_t DAT_143866658;
extern uint64_t DAT_14386a488;

void FUN_142b19710()
{
    DAT_14386a488 = DAT_143866658;
}
}   // namespace f4m_142b19710

// @f4 0x142b19720
namespace f4m_142b19720 {
extern void* DAT_143866658;
extern void* DAT_14386a0f8;
extern void* DAT_14386a128;
extern void* DAT_14386a158;
extern void* DAT_14386a188;
extern void* DAT_14386a1b8;
extern void* DAT_14386a1e8;
extern void* DAT_14386a218;
extern void* DAT_14386a248;
extern void* DAT_14386a278;
extern void* DAT_14386a2a8;
extern void* DAT_14386a2d8;
extern void* DAT_14386a308;
extern void* DAT_14386a338;
extern void* DAT_14386a368;
extern void* DAT_14386a398;
extern void* DAT_14386a3c8;
extern void* DAT_14386a3f8;
extern void* DAT_14386a428;
extern void* DAT_14386a458;

void* FUN_142b19720()
{
    DAT_14386a0f8 = DAT_143866658;
    DAT_14386a128 = DAT_143866658;
    DAT_14386a158 = DAT_143866658;
    DAT_14386a188 = DAT_143866658;
    DAT_14386a1b8 = DAT_143866658;
    DAT_14386a1e8 = DAT_143866658;
    DAT_14386a218 = DAT_143866658;
    DAT_14386a248 = DAT_143866658;
    DAT_14386a278 = DAT_143866658;
    DAT_14386a2a8 = DAT_143866658;
    DAT_14386a2d8 = DAT_143866658;
    DAT_14386a308 = DAT_143866658;
    DAT_14386a338 = DAT_143866658;
    DAT_14386a368 = DAT_143866658;
    DAT_14386a398 = DAT_143866658;
    DAT_14386a3c8 = DAT_143866658;
    DAT_14386a3f8 = DAT_143866658;
    DAT_14386a428 = DAT_143866658;
    DAT_14386a458 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b19720

// @f4 0x142b197b0
namespace f4m_142b197b0 {
extern void* DAT_143866658;
extern void* DAT_14386bc58;
extern void* DAT_14386bcb8;
extern void* DAT_14386bd18;

void* FUN_142b197b0()
{
    DAT_14386bc58 = DAT_143866658;
    DAT_14386bcb8 = DAT_143866658;
    DAT_14386bd18 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b197b0

// @f4 0x142b197d0
namespace f4m_142b197d0 {
extern uint64_t DAT_143866658;
extern uint64_t DAT_14386b508;
extern uint64_t DAT_14386b538;
extern uint64_t DAT_14386b568;
extern uint64_t DAT_14386b598;
extern uint64_t DAT_14386b5c8;
extern uint64_t DAT_14386b5f8;
extern uint64_t DAT_14386b628;
extern uint64_t DAT_14386b658;
extern uint64_t DAT_14386b688;
extern uint64_t DAT_14386b6b8;
extern uint64_t DAT_14386b6e8;
extern uint64_t DAT_14386b718;
extern uint64_t DAT_14386b748;
extern uint64_t DAT_14386b778;
extern uint64_t DAT_14386b7a8;
extern uint64_t DAT_14386b7d8;
extern uint64_t DAT_14386b808;
extern uint64_t DAT_14386b838;
extern uint64_t DAT_14386b868;
extern uint64_t DAT_14386b898;
extern uint64_t DAT_14386b8c8;
extern uint64_t DAT_14386b8f8;
extern uint64_t DAT_14386b928;
extern uint64_t DAT_14386b958;
extern uint64_t DAT_14386b988;
extern uint64_t DAT_14386b9b8;
extern uint64_t DAT_14386b9e8;
extern uint64_t DAT_14386ba18;
extern uint64_t DAT_14386ba48;
extern uint64_t DAT_14386ba78;
extern uint64_t DAT_14386baa8;
extern uint64_t DAT_14386bad8;
extern uint64_t DAT_14386bb08;
extern uint64_t DAT_14386bb38;
extern uint64_t DAT_14386bb68;
extern uint64_t DAT_14386bb98;
extern uint64_t DAT_14386bbc8;
extern uint64_t DAT_14386bbf8;
extern uint64_t DAT_14386bc28;

void FUN_142b197d0(void)



{

  DAT_14386b508 = DAT_143866658;

  DAT_14386b538 = DAT_143866658;

  DAT_14386b568 = DAT_143866658;

  DAT_14386b598 = DAT_143866658;

  DAT_14386b5c8 = DAT_143866658;

  DAT_14386b5f8 = DAT_143866658;

  DAT_14386b628 = DAT_143866658;

  DAT_14386b658 = DAT_143866658;

  DAT_14386b688 = DAT_143866658;

  DAT_14386b6b8 = DAT_143866658;

  DAT_14386b6e8 = DAT_143866658;

  DAT_14386b718 = DAT_143866658;

  DAT_14386b748 = DAT_143866658;

  DAT_14386b778 = DAT_143866658;

  DAT_14386b7a8 = DAT_143866658;

  DAT_14386b7d8 = DAT_143866658;

  DAT_14386b808 = DAT_143866658;

  DAT_14386b838 = DAT_143866658;

  DAT_14386b868 = DAT_143866658;

  DAT_14386b898 = DAT_143866658;

  DAT_14386b8c8 = DAT_143866658;

  DAT_14386b8f8 = DAT_143866658;

  DAT_14386b928 = DAT_143866658;

  DAT_14386b958 = DAT_143866658;

  DAT_14386b988 = DAT_143866658;

  DAT_14386b9b8 = DAT_143866658;

  DAT_14386b9e8 = DAT_143866658;

  DAT_14386ba18 = DAT_143866658;

  DAT_14386ba48 = DAT_143866658;

  DAT_14386ba78 = DAT_143866658;

  DAT_14386baa8 = DAT_143866658;

  DAT_14386bad8 = DAT_143866658;

  DAT_14386bb08 = DAT_143866658;

  DAT_14386bb38 = DAT_143866658;

  DAT_14386bb68 = DAT_143866658;

  DAT_14386bb98 = DAT_143866658;

  DAT_14386bbc8 = DAT_143866658;

  DAT_14386bbf8 = DAT_143866658;

  DAT_14386bc28 = DAT_143866658;

  return;

}
}   // namespace f4m_142b197d0

// @f4 0x142b198f0
namespace f4m_142b198f0 {
extern uint64_t DAT_143866658;
extern uint64_t DAT_14386bdd8;
extern uint64_t DAT_14386be08;
extern uint64_t DAT_14386be38;
extern uint64_t DAT_14386be68;
extern uint64_t DAT_14386be98;
extern uint64_t DAT_14386bec8;
extern uint64_t DAT_14386bef8;
extern uint64_t DAT_14386bf28;
extern uint64_t DAT_14386bf58;
extern uint64_t DAT_14386bf88;
extern uint64_t DAT_14386bfb8;
extern uint64_t DAT_14386bfe8;
extern uint64_t DAT_14386c018;
extern uint64_t DAT_14386c048;
extern uint64_t DAT_14386c078;
extern uint64_t DAT_14386c0a8;
extern uint64_t DAT_14386c0d8;
extern uint64_t DAT_14386c108;
extern uint64_t DAT_14386c138;
extern uint64_t DAT_14386c168;
extern uint64_t DAT_14386c198;
extern uint64_t DAT_14386c1c8;
extern uint64_t DAT_14386c1f8;
extern uint64_t DAT_14386c228;
extern uint64_t DAT_14386c258;
extern uint64_t DAT_14386c288;
extern uint64_t DAT_14386c2b8;
extern uint64_t DAT_14386c2e8;
extern uint64_t DAT_14386c318;
extern uint64_t DAT_14386c348;
extern uint64_t DAT_14386c378;
extern uint64_t DAT_14386c3a8;
extern uint64_t DAT_14386c3d8;
extern uint64_t DAT_14386c408;
extern uint64_t DAT_14386c438;
extern uint64_t DAT_14386c468;
extern uint64_t DAT_14386c498;
extern uint64_t DAT_14386c4c8;
extern uint64_t DAT_14386c4f8;

void FUN_142b198f0(void)



{

  DAT_14386bdd8 = DAT_143866658;

  DAT_14386be08 = DAT_143866658;

  DAT_14386be38 = DAT_143866658;

  DAT_14386be68 = DAT_143866658;

  DAT_14386be98 = DAT_143866658;

  DAT_14386bec8 = DAT_143866658;

  DAT_14386bef8 = DAT_143866658;

  DAT_14386bf28 = DAT_143866658;

  DAT_14386bf58 = DAT_143866658;

  DAT_14386bf88 = DAT_143866658;

  DAT_14386bfb8 = DAT_143866658;

  DAT_14386bfe8 = DAT_143866658;

  DAT_14386c018 = DAT_143866658;

  DAT_14386c048 = DAT_143866658;

  DAT_14386c078 = DAT_143866658;

  DAT_14386c0a8 = DAT_143866658;

  DAT_14386c0d8 = DAT_143866658;

  DAT_14386c108 = DAT_143866658;

  DAT_14386c138 = DAT_143866658;

  DAT_14386c168 = DAT_143866658;

  DAT_14386c198 = DAT_143866658;

  DAT_14386c1c8 = DAT_143866658;

  DAT_14386c1f8 = DAT_143866658;

  DAT_14386c228 = DAT_143866658;

  DAT_14386c258 = DAT_143866658;

  DAT_14386c288 = DAT_143866658;

  DAT_14386c2b8 = DAT_143866658;

  DAT_14386c2e8 = DAT_143866658;

  DAT_14386c318 = DAT_143866658;

  DAT_14386c348 = DAT_143866658;

  DAT_14386c378 = DAT_143866658;

  DAT_14386c3a8 = DAT_143866658;

  DAT_14386c3d8 = DAT_143866658;

  DAT_14386c408 = DAT_143866658;

  DAT_14386c438 = DAT_143866658;

  DAT_14386c468 = DAT_143866658;

  DAT_14386c498 = DAT_143866658;

  DAT_14386c4c8 = DAT_143866658;

  DAT_14386c4f8 = DAT_143866658;

  return;

}
}   // namespace f4m_142b198f0

// @f4 0x142b19a10
namespace f4m_142b19a10 {
extern void* DAT_143866658;
extern void* DAT_143869e88;
extern void* DAT_143869eb8;
extern void* DAT_143869ee8;
extern void* DAT_143869f18;
extern void* DAT_143869f48;

void* FUN_142b19a10()
{
    DAT_143869e88 = DAT_143866658;
    DAT_143869eb8 = DAT_143866658;
    DAT_143869ee8 = DAT_143866658;
    DAT_143869f18 = DAT_143866658;
    DAT_143869f48 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b19a10

// @f4 0x142b19a40
namespace f4m_142b19a40 {
extern void* DAT_143866658;
extern void* DAT_143869f78;
extern void* DAT_143869fa8;
extern void* DAT_143869fd8;
extern void* DAT_14386a008;
extern void* DAT_14386a038;

void* FUN_142b19a40()
{
    DAT_143869f78 = DAT_143866658;
    DAT_143869fa8 = DAT_143866658;
    DAT_143869fd8 = DAT_143866658;
    DAT_14386a008 = DAT_143866658;
    DAT_14386a038 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b19a40

// @f4 0x142b19a70
namespace f4m_142b19a70 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b19a70()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b19a70

// @f4 0x142b19ab0
namespace f4m_142b19ab0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b19ab0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b19ab0

// @f4 0x142b19af0
namespace f4m_142b19af0 {
struct StaticDispatchReceiver_142b19af0State {};
struct StaticDispatchReceiver_142b19af0Target {};
class StaticDispatchReceiver_142b19af0 : public StaticDispatchReceiver_142b19af0State, public StaticDispatchReceiver_142b19af0Target {
public:
    void FUN_1421c98b0(void* event);
};

extern void (StaticDispatchReceiver_142b19af0::*DAT_14657e488)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19af0() {
    DAT_14657e488 = &StaticDispatchReceiver_142b19af0::FUN_1421c98b0;
}
}   // namespace f4m_142b19af0

// @f4 0x142b19b20
namespace f4m_142b19b20 {
struct StaticDispatchReceiver_142b19b20State {};
struct StaticDispatchReceiver_142b19b20Target {};
class StaticDispatchReceiver_142b19b20 : public StaticDispatchReceiver_142b19b20State, public StaticDispatchReceiver_142b19b20Target {
public:
    void FUN_1421c98f0(void* event);
};

extern void (StaticDispatchReceiver_142b19b20::*DAT_14657e498)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19b20() {
    DAT_14657e498 = &StaticDispatchReceiver_142b19b20::FUN_1421c98f0;
}
}   // namespace f4m_142b19b20

// @f4 0x142b19b50
namespace f4m_142b19b50 {
struct StaticDispatchReceiver_142b19b50State {};
struct StaticDispatchReceiver_142b19b50Target {};
class StaticDispatchReceiver_142b19b50 : public StaticDispatchReceiver_142b19b50State, public StaticDispatchReceiver_142b19b50Target {
public:
    void FUN_1421ca9f0(void* event);
};

extern void (StaticDispatchReceiver_142b19b50::*DAT_14657e4b8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19b50() {
    DAT_14657e4b8 = &StaticDispatchReceiver_142b19b50::FUN_1421ca9f0;
}
}   // namespace f4m_142b19b50

// @f4 0x142b19b80
namespace f4m_142b19b80 {
struct StaticDispatchReceiver_142b19b80State {};
struct StaticDispatchReceiver_142b19b80Target {};
class StaticDispatchReceiver_142b19b80 : public StaticDispatchReceiver_142b19b80State, public StaticDispatchReceiver_142b19b80Target {
public:
    void FUN_1421caad0(void* event);
};

extern void (StaticDispatchReceiver_142b19b80::*DAT_14657e4d8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19b80() {
    DAT_14657e4d8 = &StaticDispatchReceiver_142b19b80::FUN_1421caad0;
}
}   // namespace f4m_142b19b80

// @f4 0x142b19bb0
namespace f4m_142b19bb0 {
struct StaticDispatchReceiver_142b19bb0State {};
struct StaticDispatchReceiver_142b19bb0Target {};
class StaticDispatchReceiver_142b19bb0 : public StaticDispatchReceiver_142b19bb0State, public StaticDispatchReceiver_142b19bb0Target {
public:
    void FUN_1421cb440(void* event);
};

extern void (StaticDispatchReceiver_142b19bb0::*DAT_14657e4f8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19bb0() {
    DAT_14657e4f8 = &StaticDispatchReceiver_142b19bb0::FUN_1421cb440;
}
}   // namespace f4m_142b19bb0

// @f4 0x142b19be0
namespace f4m_142b19be0 {
struct StaticDispatchReceiver_142b19be0State {};
struct StaticDispatchReceiver_142b19be0Target {};
class StaticDispatchReceiver_142b19be0 : public StaticDispatchReceiver_142b19be0State, public StaticDispatchReceiver_142b19be0Target {
public:
    void FUN_1421cb5a0(void* event);
};

extern void (StaticDispatchReceiver_142b19be0::*DAT_14657e508)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19be0() {
    DAT_14657e508 = &StaticDispatchReceiver_142b19be0::FUN_1421cb5a0;
}
}   // namespace f4m_142b19be0

// @f4 0x142b19c10
namespace f4m_142b19c10 {
struct StaticDispatchReceiver_142b19c10State {};
struct StaticDispatchReceiver_142b19c10Target {};
class StaticDispatchReceiver_142b19c10 : public StaticDispatchReceiver_142b19c10State, public StaticDispatchReceiver_142b19c10Target {
public:
    void FUN_1421c96d0(void* event);
};

extern void (StaticDispatchReceiver_142b19c10::*DAT_14657e468)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19c10() {
    DAT_14657e468 = &StaticDispatchReceiver_142b19c10::FUN_1421c96d0;
}
}   // namespace f4m_142b19c10

// @f4 0x142b19c40
namespace f4m_142b19c40 {
struct StaticDispatchReceiver_142b19c40State {};
struct StaticDispatchReceiver_142b19c40Target {};
class StaticDispatchReceiver_142b19c40 : public StaticDispatchReceiver_142b19c40State, public StaticDispatchReceiver_142b19c40Target {
public:
    void FUN_1421c9790(void* event);
};

extern void (StaticDispatchReceiver_142b19c40::*DAT_14657e538)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19c40() {
    DAT_14657e538 = &StaticDispatchReceiver_142b19c40::FUN_1421c9790;
}
}   // namespace f4m_142b19c40

// @f4 0x142b19c70
namespace f4m_142b19c70 {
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
    void FUN_1421c9990();
};

extern void (PmfOwner::*DAT_14657e578)();

// stores a pointer to member
void FUN_142b19c70()
{
    DAT_14657e578 = &PmfOwner::FUN_1421c9990;
}
}   // namespace f4m_142b19c70

// @f4 0x142b19ca0
namespace f4m_142b19ca0 {
struct StaticDispatchReceiver_142b19ca0State {};
struct StaticDispatchReceiver_142b19ca0Target {};
class StaticDispatchReceiver_142b19ca0 : public StaticDispatchReceiver_142b19ca0State, public StaticDispatchReceiver_142b19ca0Target {
public:
    void FUN_1421caa20(void* event);
};

extern void (StaticDispatchReceiver_142b19ca0::*DAT_14657e5a8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19ca0() {
    DAT_14657e5a8 = &StaticDispatchReceiver_142b19ca0::FUN_1421caa20;
}
}   // namespace f4m_142b19ca0

// @f4 0x142b19cd0
namespace f4m_142b19cd0 {
struct StaticDispatchReceiver_142b19cd0State {};
struct StaticDispatchReceiver_142b19cd0Target {};
class StaticDispatchReceiver_142b19cd0 : public StaticDispatchReceiver_142b19cd0State, public StaticDispatchReceiver_142b19cd0Target {
public:
    void FUN_1421cb140(void* event);
};

extern void (StaticDispatchReceiver_142b19cd0::*DAT_14657e5c8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19cd0() {
    DAT_14657e5c8 = &StaticDispatchReceiver_142b19cd0::FUN_1421cb140;
}
}   // namespace f4m_142b19cd0

// @f4 0x142b19d00
namespace f4m_142b19d00 {
struct StaticDispatchReceiver_142b19d00State {};
struct StaticDispatchReceiver_142b19d00Target {};
class StaticDispatchReceiver_142b19d00 : public StaticDispatchReceiver_142b19d00State, public StaticDispatchReceiver_142b19d00Target {
public:
    void FUN_1421c96a0(void* event);
};

extern void (StaticDispatchReceiver_142b19d00::*DAT_14657e5d8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19d00() {
    DAT_14657e5d8 = &StaticDispatchReceiver_142b19d00::FUN_1421c96a0;
}
}   // namespace f4m_142b19d00

// @f4 0x142b19d30
namespace f4m_142b19d30 {
struct StaticDispatchReceiver_142b19d30State {};
struct StaticDispatchReceiver_142b19d30Target {};
class StaticDispatchReceiver_142b19d30 : public StaticDispatchReceiver_142b19d30State, public StaticDispatchReceiver_142b19d30Target {
public:
    void FUN_1421c97c0(void* event);
};

extern void (StaticDispatchReceiver_142b19d30::*DAT_14657e5e8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19d30() {
    DAT_14657e5e8 = &StaticDispatchReceiver_142b19d30::FUN_1421c97c0;
}
}   // namespace f4m_142b19d30

// @f4 0x142b19d60
namespace f4m_142b19d60 {
struct StaticDispatchReceiver_142b19d60State {};
struct StaticDispatchReceiver_142b19d60Target {};
class StaticDispatchReceiver_142b19d60 : public StaticDispatchReceiver_142b19d60State, public StaticDispatchReceiver_142b19d60Target {
public:
    void FUN_1421c9700(void* event);
};

extern void (StaticDispatchReceiver_142b19d60::*DAT_14657e558)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19d60() {
    DAT_14657e558 = &StaticDispatchReceiver_142b19d60::FUN_1421c9700;
}
}   // namespace f4m_142b19d60

// @f4 0x142b19d90
namespace f4m_142b19d90 {
struct StaticDispatchReceiver_142b19d90State {};
struct StaticDispatchReceiver_142b19d90Target {};
class StaticDispatchReceiver_142b19d90 : public StaticDispatchReceiver_142b19d90State, public StaticDispatchReceiver_142b19d90Target {
public:
    void FUN_1421c9600(void* event);
};

extern void (StaticDispatchReceiver_142b19d90::*DAT_14657e678)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19d90() {
    DAT_14657e678 = &StaticDispatchReceiver_142b19d90::FUN_1421c9600;
}
}   // namespace f4m_142b19d90

// @f4 0x142b19dc0
namespace f4m_142b19dc0 {
struct StaticDispatchReceiver_142b19dc0State {};
struct StaticDispatchReceiver_142b19dc0Target {};
class StaticDispatchReceiver_142b19dc0 : public StaticDispatchReceiver_142b19dc0State, public StaticDispatchReceiver_142b19dc0Target {
public:
    void FUN_1421c98e0(void* event);
};

extern void (StaticDispatchReceiver_142b19dc0::*DAT_14657e688)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19dc0() {
    DAT_14657e688 = &StaticDispatchReceiver_142b19dc0::FUN_1421c98e0;
}
}   // namespace f4m_142b19dc0

// @f4 0x142b19df0
namespace f4m_142b19df0 {
struct StaticDispatchReceiver_142b19df0State {};
struct StaticDispatchReceiver_142b19df0Target {};
class StaticDispatchReceiver_142b19df0 : public StaticDispatchReceiver_142b19df0State, public StaticDispatchReceiver_142b19df0Target {
public:
    void FUN_1421ca000(void* event);
};

extern void (StaticDispatchReceiver_142b19df0::*DAT_14657e698)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19df0() {
    DAT_14657e698 = &StaticDispatchReceiver_142b19df0::FUN_1421ca000;
}
}   // namespace f4m_142b19df0

// @f4 0x142b19e20
namespace f4m_142b19e20 {
struct StaticDispatchReceiver_142b19e20State {};
struct StaticDispatchReceiver_142b19e20Target {};
class StaticDispatchReceiver_142b19e20 : public StaticDispatchReceiver_142b19e20State, public StaticDispatchReceiver_142b19e20Target {
public:
    void FUN_1421ca870(void* event);
};

extern void (StaticDispatchReceiver_142b19e20::*DAT_14657e6b8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19e20() {
    DAT_14657e6b8 = &StaticDispatchReceiver_142b19e20::FUN_1421ca870;
}
}   // namespace f4m_142b19e20

// @f4 0x142b19e50
namespace f4m_142b19e50 {
struct StaticDispatchReceiver_142b19e50State {};
struct StaticDispatchReceiver_142b19e50Target {};
class StaticDispatchReceiver_142b19e50 : public StaticDispatchReceiver_142b19e50State, public StaticDispatchReceiver_142b19e50Target {
public:
    void FUN_1421ca8a0(void* event);
};

extern void (StaticDispatchReceiver_142b19e50::*DAT_14657e6c8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19e50() {
    DAT_14657e6c8 = &StaticDispatchReceiver_142b19e50::FUN_1421ca8a0;
}
}   // namespace f4m_142b19e50

// @f4 0x142b19e80
namespace f4m_142b19e80 {
struct StaticDispatchReceiver_142b19e80State {};
struct StaticDispatchReceiver_142b19e80Target {};
class StaticDispatchReceiver_142b19e80 : public StaticDispatchReceiver_142b19e80State, public StaticDispatchReceiver_142b19e80Target {
public:
    void FUN_1421caa50(void* event);
};

extern void (StaticDispatchReceiver_142b19e80::*DAT_14657e6d8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19e80() {
    DAT_14657e6d8 = &StaticDispatchReceiver_142b19e80::FUN_1421caa50;
}
}   // namespace f4m_142b19e80

// @f4 0x142b19eb0
namespace f4m_142b19eb0 {
struct StaticDispatchReceiver_142b19eb0State {};
struct StaticDispatchReceiver_142b19eb0Target {};
class StaticDispatchReceiver_142b19eb0 : public StaticDispatchReceiver_142b19eb0State, public StaticDispatchReceiver_142b19eb0Target {
public:
    void FUN_1421cac30(void* event);
};

extern void (StaticDispatchReceiver_142b19eb0::*DAT_14657e6f8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19eb0() {
    DAT_14657e6f8 = &StaticDispatchReceiver_142b19eb0::FUN_1421cac30;
}
}   // namespace f4m_142b19eb0

// @f4 0x142b19ee0
namespace f4m_142b19ee0 {
struct StaticDispatchReceiver_142b19ee0State {};
struct StaticDispatchReceiver_142b19ee0Target {};
class StaticDispatchReceiver_142b19ee0 : public StaticDispatchReceiver_142b19ee0State, public StaticDispatchReceiver_142b19ee0Target {
public:
    void FUN_1421cac40(void* event);
};

extern void (StaticDispatchReceiver_142b19ee0::*DAT_14657e708)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19ee0() {
    DAT_14657e708 = &StaticDispatchReceiver_142b19ee0::FUN_1421cac40;
}
}   // namespace f4m_142b19ee0

// @f4 0x142b19f10
namespace f4m_142b19f10 {
struct StaticDispatchReceiver_142b19f10State {};
struct StaticDispatchReceiver_142b19f10Target {};
class StaticDispatchReceiver_142b19f10 : public StaticDispatchReceiver_142b19f10State, public StaticDispatchReceiver_142b19f10Target {
public:
    void FUN_1421c95f0(void* event);
};

extern void (StaticDispatchReceiver_142b19f10::*DAT_14657e668)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19f10() {
    DAT_14657e668 = &StaticDispatchReceiver_142b19f10::FUN_1421c95f0;
}
}   // namespace f4m_142b19f10

// @f4 0x142b19f40
namespace f4m_142b19f40 {
struct StaticDispatchReceiver_142b19f40State {};
struct StaticDispatchReceiver_142b19f40Target {};
class StaticDispatchReceiver_142b19f40 : public StaticDispatchReceiver_142b19f40State, public StaticDispatchReceiver_142b19f40Target {
public:
    void FUN_1421cab30(void* event);
};

extern void (StaticDispatchReceiver_142b19f40::*DAT_14657e768)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19f40() {
    DAT_14657e768 = &StaticDispatchReceiver_142b19f40::FUN_1421cab30;
}
}   // namespace f4m_142b19f40

// @f4 0x142b19f70
namespace f4m_142b19f70 {
struct StaticDispatchReceiver_142b19f70State {};
struct StaticDispatchReceiver_142b19f70Target {};
class StaticDispatchReceiver_142b19f70 : public StaticDispatchReceiver_142b19f70State, public StaticDispatchReceiver_142b19f70Target {
public:
    void FUN_1421cab40(void* event);
};

extern void (StaticDispatchReceiver_142b19f70::*DAT_14657e778)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19f70() {
    DAT_14657e778 = &StaticDispatchReceiver_142b19f70::FUN_1421cab40;
}
}   // namespace f4m_142b19f70

// @f4 0x142b19fa0
namespace f4m_142b19fa0 {
struct StaticDispatchReceiver_142b19fa0State {};
struct StaticDispatchReceiver_142b19fa0Target {};
class StaticDispatchReceiver_142b19fa0 : public StaticDispatchReceiver_142b19fa0State, public StaticDispatchReceiver_142b19fa0Target {
public:
    void FUN_1421cab60(void* event);
};

extern void (StaticDispatchReceiver_142b19fa0::*DAT_14657e798)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19fa0() {
    DAT_14657e798 = &StaticDispatchReceiver_142b19fa0::FUN_1421cab60;
}
}   // namespace f4m_142b19fa0

// @f4 0x142b19fd0
namespace f4m_142b19fd0 {
struct StaticDispatchReceiver_142b19fd0State {};
struct StaticDispatchReceiver_142b19fd0Target {};
class StaticDispatchReceiver_142b19fd0 : public StaticDispatchReceiver_142b19fd0State, public StaticDispatchReceiver_142b19fd0Target {
public:
    void FUN_1421cab70(void* event);
};

extern void (StaticDispatchReceiver_142b19fd0::*DAT_14657e7a8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b19fd0() {
    DAT_14657e7a8 = &StaticDispatchReceiver_142b19fd0::FUN_1421cab70;
}
}   // namespace f4m_142b19fd0
