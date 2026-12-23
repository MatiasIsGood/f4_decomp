// src/f4staging/f4blk_140e90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140e96010
namespace f4m_140e96010 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec2b00();
void FUN_140ee6af0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e96010()
{
    Scratch scratch;
    FUN_140ee6af0(FUN_140ec2b00(), &scratch);
}
}   // namespace f4m_140e96010

// @f4 0x140e96040
namespace f4m_140e96040 {
struct Object;
struct Owner;
Owner* FUN_140ec2ba0(Object* object);
void FUN_140eeef80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96040(Object* object)
{
    FUN_140eeef80(FUN_140ec2ba0(object), object);
}
}   // namespace f4m_140e96040

// @f4 0x140e96070
namespace f4m_140e96070 {
// Resolves the object through its source helper and forwards both the result and the
// original argument to the sink.
void* FUN_140ec2ba0(void* a1);
void* FUN_140ef6fe0(void* a1, void* a2);

void* FUN_140e96070(void* a1) {
    return FUN_140ef6fe0(FUN_140ec2ba0(a1), a1);
}
}   // namespace f4m_140e96070

// @f4 0x140e960a0
namespace f4m_140e960a0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec2ba0();
void FUN_140ee6df0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e960a0()
{
    Scratch scratch;
    FUN_140ee6df0(FUN_140ec2ba0(), &scratch);
}
}   // namespace f4m_140e960a0

// @f4 0x140e960d0
namespace f4m_140e960d0 {
struct Object;
struct Owner;
Owner* FUN_140ec2c40(Object* object);
void FUN_140eef130(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e960d0(Object* object)
{
    FUN_140eef130(FUN_140ec2c40(object), object);
}
}   // namespace f4m_140e960d0

// @f4 0x140e96100
namespace f4m_140e96100 {
struct Object;
struct Owner;
Owner* FUN_140ec2c40(Object* object);
void FUN_140ef7180(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96100(Object* object)
{
    FUN_140ef7180(FUN_140ec2c40(object), object);
}
}   // namespace f4m_140e96100

// @f4 0x140e96130
namespace f4m_140e96130 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec2c40();
void FUN_140ee70f0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e96130()
{
    Scratch scratch;
    FUN_140ee70f0(FUN_140ec2c40(), &scratch);
}
}   // namespace f4m_140e96130

// @f4 0x140e96160
namespace f4m_140e96160 {
struct Object;
struct Owner;
Owner* FUN_140ec2ce0(Object* object);
void FUN_140eef2e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96160(Object* object)
{
    FUN_140eef2e0(FUN_140ec2ce0(object), object);
}
}   // namespace f4m_140e96160

// @f4 0x140e96190
namespace f4m_140e96190 {
struct Object;
struct Owner;
Owner* FUN_140ec2ce0(Object* object);
void FUN_140ef7320(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96190(Object* object)
{
    FUN_140ef7320(FUN_140ec2ce0(object), object);
}
}   // namespace f4m_140e96190

// @f4 0x140e961c0
namespace f4m_140e961c0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec2ce0();
void FUN_140ee73f0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e961c0()
{
    Scratch scratch;
    FUN_140ee73f0(FUN_140ec2ce0(), &scratch);
}
}   // namespace f4m_140e961c0

// @f4 0x140e961f0
namespace f4m_140e961f0 {
struct Object;
struct Owner;
Owner* FUN_140ec2d80(Object* object);
void FUN_140eef490(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e961f0(Object* object)
{
    FUN_140eef490(FUN_140ec2d80(object), object);
}
}   // namespace f4m_140e961f0

// @f4 0x140e96220
namespace f4m_140e96220 {
struct Object;
struct Owner;
Owner* FUN_140ec2d80(Object* object);
void FUN_140ef74c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96220(Object* object)
{
    FUN_140ef74c0(FUN_140ec2d80(object), object);
}
}   // namespace f4m_140e96220

// @f4 0x140e96250
namespace f4m_140e96250 {
char* FUN_140ec2d80();
void FUN_140ee76f0(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140e96250(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    char* result1 = FUN_140ec2d80();
    FUN_140ee76f0(result1, &out1);
}
}   // namespace f4m_140e96250

// @f4 0x140e96280
namespace f4m_140e96280 {
struct Object;
struct Owner;
Owner* FUN_140ec2e20(Object* object);
void FUN_140eef640(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96280(Object* object)
{
    FUN_140eef640(FUN_140ec2e20(object), object);
}
}   // namespace f4m_140e96280

// @f4 0x140e962b0
namespace f4m_140e962b0 {
struct Object;
struct Owner;
Owner* FUN_140ec2e20(Object* object);
void FUN_140ef7660(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e962b0(Object* object)
{
    FUN_140ef7660(FUN_140ec2e20(object), object);
}
}   // namespace f4m_140e962b0

// @f4 0x140e962e0
namespace f4m_140e962e0 {
char* FUN_140ec2e20();
void FUN_140ee79f0(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140e962e0(char* arg0, char* arg1, uint8_t arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint8_t f10;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    out1.f10 = arg2;
    char* result1 = FUN_140ec2e20();
    FUN_140ee79f0(result1, &out1);
}
}   // namespace f4m_140e962e0

// @f4 0x140e96310
namespace f4m_140e96310 {
struct Object;
struct Owner;
Owner* FUN_140ec2ec0(Object* object);
void FUN_140eef7f0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96310(Object* object)
{
    FUN_140eef7f0(FUN_140ec2ec0(object), object);
}
}   // namespace f4m_140e96310

// @f4 0x140e96340
namespace f4m_140e96340 {
struct Object;
struct Owner;
Owner* FUN_140ec2ec0(Object* object);
void FUN_140ef7800(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96340(Object* object)
{
    FUN_140ef7800(FUN_140ec2ec0(object), object);
}
}   // namespace f4m_140e96340

// @f4 0x140e96370
namespace f4m_140e96370 {
void* FUN_140ec2ec0();
void FUN_140ee7cf0(void* apThis, int* apValue);

void FUN_140e96370(int aiValue)
{
	int iValue = aiValue;
	FUN_140ee7cf0(FUN_140ec2ec0(), &iValue);
}
}   // namespace f4m_140e96370

// @f4 0x140e963a0
namespace f4m_140e963a0 {
struct Object;
struct Owner;
Owner* FUN_140ec2f60(Object* object);
void FUN_140eef9a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e963a0(Object* object)
{
    FUN_140eef9a0(FUN_140ec2f60(object), object);
}
}   // namespace f4m_140e963a0

// @f4 0x140e963d0
namespace f4m_140e963d0 {
struct Object;
struct Owner;
Owner* FUN_140ec2f60(Object* object);
void FUN_140ef79a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e963d0(Object* object)
{
    FUN_140ef79a0(FUN_140ec2f60(object), object);
}
}   // namespace f4m_140e963d0

// @f4 0x140e96400
namespace f4m_140e96400 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec2f60();
void FUN_140ee7ff0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e96400()
{
    Scratch scratch;
    FUN_140ee7ff0(FUN_140ec2f60(), &scratch);
}
}   // namespace f4m_140e96400

// @f4 0x140e96430
namespace f4m_140e96430 {
struct Object;
struct Owner;
Owner* FUN_140ec3000(Object* object);
void FUN_140eefb50(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96430(Object* object)
{
    FUN_140eefb50(FUN_140ec3000(object), object);
}
}   // namespace f4m_140e96430

// @f4 0x140e96460
namespace f4m_140e96460 {
struct Object;
struct Owner;
Owner* FUN_140ec3000(Object* object);
void FUN_140ef7b40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96460(Object* object)
{
    FUN_140ef7b40(FUN_140ec3000(object), object);
}
}   // namespace f4m_140e96460

// @f4 0x140e96490
namespace f4m_140e96490 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec3000();
void FUN_140ee82f0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e96490()
{
    Scratch scratch;
    FUN_140ee82f0(FUN_140ec3000(), &scratch);
}
}   // namespace f4m_140e96490

// @f4 0x140e964c0
namespace f4m_140e964c0 {
struct Object;
struct Owner;
Owner* FUN_140ec30a0(Object* object);
void FUN_140eefd00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e964c0(Object* object)
{
    FUN_140eefd00(FUN_140ec30a0(object), object);
}
}   // namespace f4m_140e964c0

// @f4 0x140e964f0
namespace f4m_140e964f0 {
struct Object;
struct Owner;
Owner* FUN_140ec30a0(Object* object);
void FUN_140ef7ce0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e964f0(Object* object)
{
    FUN_140ef7ce0(FUN_140ec30a0(object), object);
}
}   // namespace f4m_140e964f0

// @f4 0x140e96520
namespace f4m_140e96520 {
void* FUN_140ec30a0();
void FUN_140ee85f0(void* apThis, int* apValue);

void FUN_140e96520(int aiValue)
{
	int iValue = aiValue;
	FUN_140ee85f0(FUN_140ec30a0(), &iValue);
}
}   // namespace f4m_140e96520

// @f4 0x140e96550
namespace f4m_140e96550 {
struct Object;
struct Owner;
Owner* FUN_140ec3140(Object* object);
void FUN_140eefeb0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96550(Object* object)
{
    FUN_140eefeb0(FUN_140ec3140(object), object);
}
}   // namespace f4m_140e96550

// @f4 0x140e96580
namespace f4m_140e96580 {
struct Object;
struct Owner;
Owner* FUN_140ec3140(Object* object);
void FUN_140ef7e80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96580(Object* object)
{
    FUN_140ef7e80(FUN_140ec3140(object), object);
}
}   // namespace f4m_140e96580

// @f4 0x140e965b0
namespace f4m_140e965b0 {
void* FUN_140ec3140();
void FUN_140ee88f0(void* apThis, int* apValue);

void FUN_140e965b0(int aiValue)
{
	int iValue = aiValue;
	FUN_140ee88f0(FUN_140ec3140(), &iValue);
}
}   // namespace f4m_140e965b0

// @f4 0x140e965e0
namespace f4m_140e965e0 {
struct Object;
struct Owner;
Owner* FUN_140ec31e0(Object* object);
void FUN_140ef0060(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e965e0(Object* object)
{
    FUN_140ef0060(FUN_140ec31e0(object), object);
}
}   // namespace f4m_140e965e0

// @f4 0x140e96610
namespace f4m_140e96610 {
struct Object;
struct Owner;
Owner* FUN_140ec31e0(Object* object);
void FUN_140ef8020(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96610(Object* object)
{
    FUN_140ef8020(FUN_140ec31e0(object), object);
}
}   // namespace f4m_140e96610

// @f4 0x140e96640
namespace f4m_140e96640 {
class ByteHandler;
ByteHandler* FUN_140ec31e0();                                 // the handler
void* FUN_140ee8bf0(ByteHandler* handler, uint8_t* value);    // passes it the byte

// src: the function's name is not known. Passes the byte argument (by address) to the handler from FUN_140ec31e0.
void* FUN_140e96640(uint8_t value)
{
    uint8_t copy = value;
    return FUN_140ee8bf0(FUN_140ec31e0(), &copy);
}
}   // namespace f4m_140e96640

// @f4 0x140e96670
namespace f4m_140e96670 {
struct Object;
struct Owner;
Owner* FUN_140ec3280(Object* object);
void FUN_140ef0210(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96670(Object* object)
{
    FUN_140ef0210(FUN_140ec3280(object), object);
}
}   // namespace f4m_140e96670

// @f4 0x140e966a0
namespace f4m_140e966a0 {
struct Object;
struct Owner;
Owner* FUN_140ec3280(Object* object);
void FUN_140ef81c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e966a0(Object* object)
{
    FUN_140ef81c0(FUN_140ec3280(object), object);
}
}   // namespace f4m_140e966a0

// @f4 0x140e966d0
namespace f4m_140e966d0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec3280();
void FUN_140ee8ef0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e966d0()
{
    Scratch scratch;
    FUN_140ee8ef0(FUN_140ec3280(), &scratch);
}
}   // namespace f4m_140e966d0

// @f4 0x140e96700
namespace f4m_140e96700 {
struct Object;
struct Owner;
Owner* FUN_140ec3320(Object* object);
void FUN_140ef03c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96700(Object* object)
{
    FUN_140ef03c0(FUN_140ec3320(object), object);
}
}   // namespace f4m_140e96700

// @f4 0x140e96730
namespace f4m_140e96730 {
struct Object;
struct Owner;
Owner* FUN_140ec3320(Object* object);
void FUN_140ef8360(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96730(Object* object)
{
    FUN_140ef8360(FUN_140ec3320(object), object);
}
}   // namespace f4m_140e96730

// @f4 0x140e96760
namespace f4m_140e96760 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec3320();
void FUN_140ee91f0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e96760()
{
    Scratch scratch;
    FUN_140ee91f0(FUN_140ec3320(), &scratch);
}
}   // namespace f4m_140e96760

// @f4 0x140e96790
namespace f4m_140e96790 {
struct Object;
struct Owner;
Owner* FUN_140ec33c0(Object* object);
void FUN_140ef0720(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96790(Object* object)
{
    FUN_140ef0720(FUN_140ec33c0(object), object);
}
}   // namespace f4m_140e96790

// @f4 0x140e967c0
namespace f4m_140e967c0 {
struct Object;
struct Owner;
Owner* FUN_140ec33c0(Object* object);
void FUN_140ef86a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e967c0(Object* object)
{
    FUN_140ef86a0(FUN_140ec33c0(object), object);
}
}   // namespace f4m_140e967c0

// @f4 0x140e967f0
namespace f4m_140e967f0 {
void* FUN_140ec33c0();
void FUN_140ee97f0(void* apThis, void** apValue);

void FUN_140e967f0(void* apValue)
{
	void* pValue = apValue;
	FUN_140ee97f0(FUN_140ec33c0(), &pValue);
}
}   // namespace f4m_140e967f0

// @f4 0x140e96820
namespace f4m_140e96820 {
struct Object;
struct Owner;
Owner* FUN_140ec3460(Object* object);
void FUN_140ef0a80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96820(Object* object)
{
    FUN_140ef0a80(FUN_140ec3460(object), object);
}
}   // namespace f4m_140e96820

// @f4 0x140e96850
namespace f4m_140e96850 {
struct Object;
struct Owner;
Owner* FUN_140ec3460(Object* object);
void FUN_140ef89e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96850(Object* object)
{
    FUN_140ef89e0(FUN_140ec3460(object), object);
}
}   // namespace f4m_140e96850

// @f4 0x140e96880
namespace f4m_140e96880 {
// src: reasoned layout from this function: the pair passed on
struct IntPairArgument {
    int32_t first;    // 00
    int32_t second;   // 04
};

class PairHandler;
PairHandler* FUN_140ec3460();                                          // the handler
void FUN_140ee9df0(PairHandler* handler, IntPairArgument* argument);   // takes the pair

// src: the function's name is not known. Passes the two arguments, as a pair, to the handler from FUN_140ec3460.
void FUN_140e96880(int32_t first, int32_t second)
{
    IntPairArgument argument = { first, second };
    FUN_140ee9df0(FUN_140ec3460(), &argument);
}
}   // namespace f4m_140e96880

// @f4 0x140e968b0
namespace f4m_140e968b0 {
struct Object;
struct Owner;
Owner* FUN_140ec3500(Object* object);
void FUN_140ef0c30(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e968b0(Object* object)
{
    FUN_140ef0c30(FUN_140ec3500(object), object);
}
}   // namespace f4m_140e968b0

// @f4 0x140e968e0
namespace f4m_140e968e0 {
struct Object;
struct Owner;
Owner* FUN_140ec3500(Object* object);
void FUN_140ef8b80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e968e0(Object* object)
{
    FUN_140ef8b80(FUN_140ec3500(object), object);
}
}   // namespace f4m_140e968e0

// @f4 0x140e96910
namespace f4m_140e96910 {
class ByteHandler;
ByteHandler* FUN_140ec3500();                                 // the handler
void* FUN_140eea0f0(ByteHandler* handler, uint8_t* value);    // passes it the byte

// src: the function's name is not known. Passes the byte argument (by address) to the handler from FUN_140ec3500.
void* FUN_140e96910(uint8_t value)
{
    uint8_t copy = value;
    return FUN_140eea0f0(FUN_140ec3500(), &copy);
}
}   // namespace f4m_140e96910

// @f4 0x140e96940
namespace f4m_140e96940 {
struct Object;
struct Owner;
Owner* FUN_140ec35a0(Object* object);
void FUN_140ef0de0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96940(Object* object)
{
    FUN_140ef0de0(FUN_140ec35a0(object), object);
}
}   // namespace f4m_140e96940

// @f4 0x140e96970
namespace f4m_140e96970 {
struct Object;
struct Owner;
Owner* FUN_140ec35a0(Object* object);
void FUN_140ef8d20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96970(Object* object)
{
    FUN_140ef8d20(FUN_140ec35a0(object), object);
}
}   // namespace f4m_140e96970

// @f4 0x140e969a0
namespace f4m_140e969a0 {
void* FUN_140ec35a0();
void FUN_140eea3f0(void* apThis, int* apValue);

void FUN_140e969a0(int aiValue)
{
	int iValue = aiValue;
	FUN_140eea3f0(FUN_140ec35a0(), &iValue);
}
}   // namespace f4m_140e969a0

// @f4 0x140e969d0
namespace f4m_140e969d0 {
struct Object;
struct Owner;
Owner* FUN_140ec3640(Object* object);
void FUN_140ef0f90(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e969d0(Object* object)
{
    FUN_140ef0f90(FUN_140ec3640(object), object);
}
}   // namespace f4m_140e969d0

// @f4 0x140e96a00
namespace f4m_140e96a00 {
struct Object;
struct Owner;
Owner* FUN_140ec3640(Object* object);
void FUN_140ef8ec0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96a00(Object* object)
{
    FUN_140ef8ec0(FUN_140ec3640(object), object);
}
}   // namespace f4m_140e96a00

// @f4 0x140e96a30
namespace f4m_140e96a30 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec3640();
void FUN_140eea6f0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e96a30()
{
    Scratch scratch;
    FUN_140eea6f0(FUN_140ec3640(), &scratch);
}
}   // namespace f4m_140e96a30

// @f4 0x140e96a60
namespace f4m_140e96a60 {
struct Object;
struct Owner;
Owner* FUN_140ec36e0(Object* object);
void FUN_140ef1140(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96a60(Object* object)
{
    FUN_140ef1140(FUN_140ec36e0(object), object);
}
}   // namespace f4m_140e96a60

// @f4 0x140e96a90
namespace f4m_140e96a90 {
struct Object;
struct Owner;
Owner* FUN_140ec36e0(Object* object);
void FUN_140ef9060(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96a90(Object* object)
{
    FUN_140ef9060(FUN_140ec36e0(object), object);
}
}   // namespace f4m_140e96a90

// @f4 0x140e96ac0
namespace f4m_140e96ac0 {
// src: reasoned layout from this function: the record passed on
struct PointerIntsArgument {
    void* pointer;    // 00
    int32_t first;    // 08
    int32_t second;   // 0C
};

class TripleHandler;
TripleHandler* FUN_140ec36e0();                                              // the handler
void FUN_140eea9f0(TripleHandler* handler, PointerIntsArgument* argument);   // takes the record

// src: the function's name is not known. Passes the three arguments, as one record, to the handler from FUN_140ec36e0.
void FUN_140e96ac0(void* pointer, int32_t first, int32_t second)
{
    PointerIntsArgument argument = { pointer, first, second };
    FUN_140eea9f0(FUN_140ec36e0(), &argument);
}
}   // namespace f4m_140e96ac0

// @f4 0x140e96af0
namespace f4m_140e96af0 {
struct Object;
struct Owner;
Owner* FUN_140ec3780(Object* object);
void FUN_140ef12f0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96af0(Object* object)
{
    FUN_140ef12f0(FUN_140ec3780(object), object);
}
}   // namespace f4m_140e96af0

// @f4 0x140e96b20
namespace f4m_140e96b20 {
struct Object;
struct Owner;
Owner* FUN_140ec3780(Object* object);
void FUN_140ef9200(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96b20(Object* object)
{
    FUN_140ef9200(FUN_140ec3780(object), object);
}
}   // namespace f4m_140e96b20

// @f4 0x140e96b50
namespace f4m_140e96b50 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec3780();
void FUN_140eeacf0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e96b50()
{
    Scratch scratch;
    FUN_140eeacf0(FUN_140ec3780(), &scratch);
}
}   // namespace f4m_140e96b50

// @f4 0x140e96b80
namespace f4m_140e96b80 {
struct Object;
struct Owner;
Owner* FUN_140ec3820(Object* object);
void FUN_140ef14a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96b80(Object* object)
{
    FUN_140ef14a0(FUN_140ec3820(object), object);
}
}   // namespace f4m_140e96b80

// @f4 0x140e96bb0
namespace f4m_140e96bb0 {
struct Object;
struct Owner;
Owner* FUN_140ec3820(Object* object);
void FUN_140ef93a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96bb0(Object* object)
{
    FUN_140ef93a0(FUN_140ec3820(object), object);
}
}   // namespace f4m_140e96bb0

// @f4 0x140e96be0
namespace f4m_140e96be0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec3820();
void FUN_140eeaff0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e96be0()
{
    Scratch scratch;
    FUN_140eeaff0(FUN_140ec3820(), &scratch);
}
}   // namespace f4m_140e96be0

// @f4 0x140e96c10
namespace f4m_140e96c10 {
struct Object;
struct Owner;
Owner* FUN_140ec38c0(Object* object);
void FUN_140ef1650(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96c10(Object* object)
{
    FUN_140ef1650(FUN_140ec38c0(object), object);
}
}   // namespace f4m_140e96c10

// @f4 0x140e96c40
namespace f4m_140e96c40 {
struct Object;
struct Owner;
Owner* FUN_140ec38c0(Object* object);
void FUN_140ef9540(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96c40(Object* object)
{
    FUN_140ef9540(FUN_140ec38c0(object), object);
}
}   // namespace f4m_140e96c40

// @f4 0x140e96c70
namespace f4m_140e96c70 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec38c0();
void FUN_140eeb2f0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e96c70()
{
    Scratch scratch;
    FUN_140eeb2f0(FUN_140ec38c0(), &scratch);
}
}   // namespace f4m_140e96c70

// @f4 0x140e96ca0
namespace f4m_140e96ca0 {
struct Object;
struct Owner;
Owner* FUN_140ec3960(Object* object);
void FUN_140ef1800(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96ca0(Object* object)
{
    FUN_140ef1800(FUN_140ec3960(object), object);
}
}   // namespace f4m_140e96ca0

// @f4 0x140e96cd0
namespace f4m_140e96cd0 {
struct Object;
struct Owner;
Owner* FUN_140ec3960(Object* object);
void FUN_140ef96e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96cd0(Object* object)
{
    FUN_140ef96e0(FUN_140ec3960(object), object);
}
}   // namespace f4m_140e96cd0

// @f4 0x140e96d00
namespace f4m_140e96d00 {
// The singleton returned by the initializer owns the registry updated below.
void* FUN_140ec3960();
void FUN_140eeb5f0(void* registry, uint32_t* value);

// A request carries the identifier of the object to register at offset zero.
struct RegistrationRequest {
    uint32_t objectId;
};

// Queues the object named by the request for registration in the global registry.
void FUN_140e96d00(RegistrationRequest* request) {
    uint32_t objectId = request->objectId;
    void* registry = FUN_140ec3960();
    FUN_140eeb5f0(registry, &objectId);
}
}   // namespace f4m_140e96d00

// @f4 0x140e96d30
namespace f4m_140e96d30 {
struct Object;
struct Owner;
Owner* FUN_140ec3a00(Object* object);
void FUN_140ef1b60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96d30(Object* object)
{
    FUN_140ef1b60(FUN_140ec3a00(object), object);
}
}   // namespace f4m_140e96d30

// @f4 0x140e96d60
namespace f4m_140e96d60 {
struct Object;
struct Owner;
Owner* FUN_140ec3a00(Object* object);
void FUN_140ef9a20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96d60(Object* object)
{
    FUN_140ef9a20(FUN_140ec3a00(object), object);
}
}   // namespace f4m_140e96d60

// @f4 0x140e96d90
namespace f4m_140e96d90 {
void* FUN_140ec3a00();
void FUN_140eebbf0(void* apThis, void** apValue);

void FUN_140e96d90(void* apValue)
{
	void* pValue = apValue;
	FUN_140eebbf0(FUN_140ec3a00(), &pValue);
}
}   // namespace f4m_140e96d90

// @f4 0x140e96dc0
namespace f4m_140e96dc0 {
struct Object;
struct Owner;
Owner* FUN_140ec3aa0(Object* object);
void FUN_140ef19b0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96dc0(Object* object)
{
    FUN_140ef19b0(FUN_140ec3aa0(object), object);
}
}   // namespace f4m_140e96dc0

// @f4 0x140e96df0
namespace f4m_140e96df0 {
struct Object;
struct Owner;
Owner* FUN_140ec3aa0(Object* object);
void FUN_140ef9880(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96df0(Object* object)
{
    FUN_140ef9880(FUN_140ec3aa0(object), object);
}
}   // namespace f4m_140e96df0

// @f4 0x140e96e20
namespace f4m_140e96e20 {
uint64_t FUN_140ec3aa0();
uint64_t FUN_140eeb8f0(uint64_t, uint64_t);

uint64_t FUN_140e96e20(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
        uint32_t value3;
        uint8_t value4;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    localState1.value2 = arg2;
    localState1.value3 = static_cast<uint32_t>(arg3);
    localState1.value1 = value1;
    localState1.value4 = static_cast<uint8_t>(arg4);
    const uint64_t callResult1 = FUN_140ec3aa0();
    const uint64_t callResult2 = FUN_140eeb8f0(callResult1, reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace f4m_140e96e20

// @f4 0x140e96e60
namespace f4m_140e96e60 {
struct Object;
struct Owner;
Owner* FUN_140ec3b40(Object* object);
void FUN_140eeec20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96e60(Object* object)
{
    FUN_140eeec20(FUN_140ec3b40(object), object);
}
}   // namespace f4m_140e96e60

// @f4 0x140e96e90
namespace f4m_140e96e90 {
struct Object;
struct Owner;
Owner* FUN_140ec3b40(Object* object);
void FUN_140ef6ca0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96e90(Object* object)
{
    FUN_140ef6ca0(FUN_140ec3b40(object), object);
}
}   // namespace f4m_140e96e90

// @f4 0x140e96ec0
namespace f4m_140e96ec0 {
struct Object;
struct Owner;
Owner* FUN_140ec3c10(Object* object);
void FUN_140ef0570(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e96ec0(Object* object)
{
    FUN_140ef0570(FUN_140ec3c10(object), object);
}
}   // namespace f4m_140e96ec0

// @f4 0x140e96ef0
namespace f4m_140e96ef0 {
struct Manager_140e96ef0;
struct Object_140e96ef0;

Manager_140e96ef0* FUN_140ec3c10();                                     // the manager singleton
void               FUN_140ef8500(Manager_140e96ef0* manager, Object_140e96ef0* object);

// Hands the object to the manager.
void FUN_140e96ef0(Object_140e96ef0* object)
{
    FUN_140ef8500(FUN_140ec3c10(), object);
}
}   // namespace f4m_140e96ef0

// @f4 0x140e96f20
namespace f4m_140e96f20 {
// A reference-counted guard that keeps an object alive across a deferred callback.
struct DeferredGuard
{
    volatile long refCount;     // 0x008 - atomic reference count (vtable at 0x000)

    virtual void release(unsigned int) = 0; // first virtual method
};

// State handed to the deferred-callback helper by address.
struct GuardContext
{
    DeferredGuard* guard;   // 0x000
    unsigned int arg;       // 0x008
};

extern void* FUN_140ec3c10(DeferredGuard* guard, unsigned int arg);
extern void FUN_140ee94f0(void* result, GuardContext* context);

void FUN_140e96f20(DeferredGuard* guard, unsigned int arg)
{
    GuardContext context;
    context.guard = guard;
    if (guard)
    {
        _InterlockedIncrement(&guard->refCount);
    }
    context.arg = arg;
    void* result = FUN_140ec3c10(guard, arg);
    FUN_140ee94f0(result, &context);
    DeferredGuard* held = context.guard;
    if (held)
    {
        if (_InterlockedDecrement(&held->refCount) == 0)
        {
            held->release(1);
        }
    }
}
}   // namespace f4m_140e96f20
