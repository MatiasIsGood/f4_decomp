// src/f4staging/f4blk_142b40000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>

// @f4 0x142b47000
namespace f4m_142b47000 {
void FUN_142936bcc(void (*)());
void FUN_142c06ef0();

void FUN_142b47000()
{
    FUN_142936bcc(FUN_142c06ef0);
}
}   // namespace f4m_142b47000

// @f4 0x142b47010
namespace f4m_142b47010 {
void FUN_142936bcc(void (*)());
void FUN_142c06f00();

void FUN_142b47010()
{
    FUN_142936bcc(FUN_142c06f00);
}
}   // namespace f4m_142b47010

// @f4 0x142b47020
namespace f4m_142b47020 {
void FUN_142936bcc(void (*)());
void FUN_142c06f10();

void FUN_142b47020()
{
    FUN_142936bcc(FUN_142c06f10);
}
}   // namespace f4m_142b47020

// @f4 0x142b47030
namespace f4m_142b47030 {
extern void* DAT_145a73890;

void FUN_142b47030()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b47030

// @f4 0x142b47040
namespace f4m_142b47040 {
extern void* DAT_145a73898;

void FUN_142b47040()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b47040

// @f4 0x142b47050
namespace f4m_142b47050 {
void FUN_142936bcc(void (*)());
void FUN_142c06f20();

void FUN_142b47050()
{
    FUN_142936bcc(FUN_142c06f20);
}
}   // namespace f4m_142b47050

// @f4 0x142b47060
namespace f4m_142b47060 {
void FUN_142936bcc(void (*)());
void FUN_142c06f30();

void FUN_142b47060()
{
    FUN_142936bcc(FUN_142c06f30);
}
}   // namespace f4m_142b47060

// @f4 0x142b47070
namespace f4m_142b47070 {
void FUN_142936bcc(void (*)());
void FUN_142c06f40();

void FUN_142b47070()
{
    FUN_142936bcc(FUN_142c06f40);
}
}   // namespace f4m_142b47070

// @f4 0x142b47080
namespace f4m_142b47080 {
extern void* DAT_145a73890;

void FUN_142b47080()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b47080

// @f4 0x142b47090
namespace f4m_142b47090 {
extern void* DAT_145a73898;

void FUN_142b47090()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b47090

// @f4 0x142b470a0
namespace f4m_142b470a0 {
void FUN_142936bcc(void (*)());
void FUN_142c06f50();

void FUN_142b470a0()
{
    FUN_142936bcc(FUN_142c06f50);
}
}   // namespace f4m_142b470a0

// @f4 0x142b470b0
namespace f4m_142b470b0 {
void FUN_142936bcc(void (*)());
void FUN_142c06f60();

void FUN_142b470b0()
{
    FUN_142936bcc(FUN_142c06f60);
}
}   // namespace f4m_142b470b0

// @f4 0x142b470c0
namespace f4m_142b470c0 {
void FUN_142936bcc(void (*)());
void FUN_142c06f70();

void FUN_142b470c0()
{
    FUN_142936bcc(FUN_142c06f70);
}
}   // namespace f4m_142b470c0

// @f4 0x142b470d0
namespace f4m_142b470d0 {
extern void* DAT_145a73890;

void FUN_142b470d0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b470d0

// @f4 0x142b470e0
namespace f4m_142b470e0 {
extern void* DAT_145a73898;

void FUN_142b470e0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b470e0

// @f4 0x142b470f0
namespace f4m_142b470f0 {
void FUN_142936bcc(void (*)());
void FUN_142c06f80();

void FUN_142b470f0()
{
    FUN_142936bcc(FUN_142c06f80);
}
}   // namespace f4m_142b470f0

// @f4 0x142b47100
namespace f4m_142b47100 {
void FUN_142936bcc(void (*)());
void FUN_142c06f90();

void FUN_142b47100()
{
    FUN_142936bcc(FUN_142c06f90);
}
}   // namespace f4m_142b47100

// @f4 0x142b47110
namespace f4m_142b47110 {
void FUN_142936bcc(void (*)());
void FUN_142c06fa0();

void FUN_142b47110()
{
    FUN_142936bcc(FUN_142c06fa0);
}
}   // namespace f4m_142b47110

// @f4 0x142b47120
namespace f4m_142b47120 {
extern void* DAT_145a73890;

void FUN_142b47120()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b47120

// @f4 0x142b47130
namespace f4m_142b47130 {
extern void* DAT_145a73898;

void FUN_142b47130()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b47130

// @f4 0x142b47140
namespace f4m_142b47140 {
// The pool's allocator: a pair of callbacks, built and copied by out-of-line helpers.
namespace FUN_1425a7e60
{
    struct PoolCallbacks
    {
        PoolCallbacks(void* allocateFn, void* releaseFn);
        PoolCallbacks() {}
        ~PoolCallbacks() {}

        void* allocate;
        void* release;
    };
}
using FUN_1425a7e60::PoolCallbacks;

PoolCallbacks* FUN_1425a7e40(PoolCallbacks* dest, const PoolCallbacks& src);  // copies the pair

extern char DAT_14257a1b0;
extern char DAT_14257ab30;

namespace bnet
{
    namespace _impl
    {
        // src: RTTI (vtable ??_7IPool@_impl@bnet@@6B@): the pool interface.
        class IPool
        {
        public:
            virtual ~IPool();
        };

        // src: RTTI (vtable ??_7?$FixedPool@$0CIAAA@$02@_impl@bnet@@6B@): COUNT blocks of SIZE bytes.
        template <unsigned int SIZE, unsigned int COUNT>
        class FixedPool : public IPool
        {
        public:
            FixedPool(const PoolCallbacks& callbacks)
            {
                FUN_1425a7e40(&m_callbacks, callbacks);
                memset(&m_used, 0, sizeof(m_used));
                for (unsigned int i = 0; i < COUNT; ++i)
                    m_free[i] = m_blocks[i];
            }

            virtual void* Allocate();

            PoolCallbacks m_callbacks;          // +0x08
            unsigned char m_blocks[COUNT][SIZE]; // +0x18
            unsigned char* m_free[COUNT];       // +0x78018
            unsigned __int64 m_used;            // +0x78030
        };
    }
}

extern bnet::_impl::FixedPool<0x28000, 3> DAT_1466a4cf0;

void FUN_142c06fb0();  // atexit destructor of the pool

// src: reasoned. Static initializer of bnet's fixed 3 x 160 KB block pool.
void FUN_142b47140()
{
    DAT_1466a4cf0.FixedPool<0x28000, 3>::FixedPool(PoolCallbacks(&DAT_14257a1b0, &DAT_14257ab30));
    atexit(FUN_142c06fb0);
}
}   // namespace f4m_142b47140

// @f4 0x142b474a0
namespace f4m_142b474a0 {
class BSFixedString;

extern BSFixedString DAT_14671e570;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07170();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b474a0()
{
    FUN_141b41d40(&DAT_14671e570, "ScriptObject");
    FUN_142936bcc(FUN_142c07170);
}
}   // namespace f4m_142b474a0

// @f4 0x142b474d0
namespace f4m_142b474d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e550[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07180();

void FUN_142b474d0()
{
    FUN_141b41d40(DAT_14671e550, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07180);
}
}   // namespace f4m_142b474d0

// @f4 0x142b47500
namespace f4m_142b47500 {
class BSFixedString;

extern BSFixedString DAT_14671e568;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07190();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47500()
{
    FUN_141b41d40(&DAT_14671e568, "self");
    FUN_142936bcc(FUN_142c07190);
}
}   // namespace f4m_142b47500

// @f4 0x142b47530
namespace f4m_142b47530 {
class BSFixedString;

extern BSFixedString DAT_14671e560;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c071a0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47530()
{
    FUN_141b41d40(&DAT_14671e560, "::State");
    FUN_142936bcc(FUN_142c071a0);
}
}   // namespace f4m_142b47530

// @f4 0x142b47560
namespace f4m_142b47560 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e558[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c071b0();

void FUN_142b47560()
{
    FUN_141b41d40(DAT_14671e558, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c071b0);
}
}   // namespace f4m_142b47560

// @f4 0x142b47590
namespace f4m_142b47590 {
class BSFixedString;

extern BSFixedString DAT_14671e5a0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c071c0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47590()
{
    FUN_141b41d40(&DAT_14671e5a0, "ScriptObject");
    FUN_142936bcc(FUN_142c071c0);
}
}   // namespace f4m_142b47590

// @f4 0x142b475c0
namespace f4m_142b475c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e580[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c071d0();

void FUN_142b475c0()
{
    FUN_141b41d40(DAT_14671e580, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c071d0);
}
}   // namespace f4m_142b475c0

// @f4 0x142b475f0
namespace f4m_142b475f0 {
class BSFixedString;

extern BSFixedString DAT_14671e598;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c071e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b475f0()
{
    FUN_141b41d40(&DAT_14671e598, "self");
    FUN_142936bcc(FUN_142c071e0);
}
}   // namespace f4m_142b475f0

// @f4 0x142b47620
namespace f4m_142b47620 {
class BSFixedString;

extern BSFixedString DAT_14671e590;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c071f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47620()
{
    FUN_141b41d40(&DAT_14671e590, "::State");
    FUN_142936bcc(FUN_142c071f0);
}
}   // namespace f4m_142b47620

// @f4 0x142b47650
namespace f4m_142b47650 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e588[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07200();

void FUN_142b47650()
{
    FUN_141b41d40(DAT_14671e588, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07200);
}
}   // namespace f4m_142b47650

// @f4 0x142b47680
namespace f4m_142b47680 {
void FUN_142936bcc(void (*)());
void FUN_142c07210();

void FUN_142b47680()
{
    FUN_142936bcc(FUN_142c07210);
}
}   // namespace f4m_142b47680

// @f4 0x142b47690
namespace f4m_142b47690 {
void FUN_142936bcc(void (*)());
void FUN_142c07220();

void FUN_142b47690()
{
    FUN_142936bcc(FUN_142c07220);
}
}   // namespace f4m_142b47690

// @f4 0x142b476a0
namespace f4m_142b476a0 {
void FUN_142936bcc(void (*)());
void FUN_142c07280();

void FUN_142b476a0()
{
    FUN_142936bcc(FUN_142c07280);
}
}   // namespace f4m_142b476a0

// @f4 0x142b476b0
namespace f4m_142b476b0 {
void FUN_142936bcc(void (*)());
void FUN_142c072e0();

void FUN_142b476b0()
{
    FUN_142936bcc(FUN_142c072e0);
}
}   // namespace f4m_142b476b0

// @f4 0x142b476c0
namespace f4m_142b476c0 {
class BSFixedString;

extern BSFixedString DAT_14671e5d0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07340();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b476c0()
{
    FUN_141b41d40(&DAT_14671e5d0, "ScriptObject");
    FUN_142936bcc(FUN_142c07340);
}
}   // namespace f4m_142b476c0

// @f4 0x142b476f0
namespace f4m_142b476f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e5b0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07350();

void FUN_142b476f0()
{
    FUN_141b41d40(DAT_14671e5b0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07350);
}
}   // namespace f4m_142b476f0

// @f4 0x142b47720
namespace f4m_142b47720 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_14671e5d8[];
void FUN_141b41d40(void*, void*);
void FUN_141b41d70(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b57d10();
void FUN_142c07360();

void FUN_142b47720()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41d70(DAT_14671e5d8, DAT_1458d4170);
    FUN_142936bcc(FUN_142c07360);
}
}   // namespace f4m_142b47720

// @f4 0x142b47780
namespace f4m_142b47780 {
class BSFixedString;

extern BSFixedString DAT_14671e5c8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07370();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47780()
{
    FUN_141b41d40(&DAT_14671e5c8, "self");
    FUN_142936bcc(FUN_142c07370);
}
}   // namespace f4m_142b47780

// @f4 0x142b477b0
namespace f4m_142b477b0 {
class BSFixedString;

extern BSFixedString DAT_14671e5c0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07380();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b477b0()
{
    FUN_141b41d40(&DAT_14671e5c0, "::State");
    FUN_142936bcc(FUN_142c07380);
}
}   // namespace f4m_142b477b0

// @f4 0x142b477e0
namespace f4m_142b477e0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e5b8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07390();

void FUN_142b477e0()
{
    FUN_141b41d40(DAT_14671e5b8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07390);
}
}   // namespace f4m_142b477e0

// @f4 0x142b47810
namespace f4m_142b47810 {
class BSFixedString;

extern BSFixedString DAT_14671e628;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c073a0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47810()
{
    FUN_141b41d40(&DAT_14671e628, "ScriptObject");
    FUN_142936bcc(FUN_142c073a0);
}
}   // namespace f4m_142b47810

// @f4 0x142b47840
namespace f4m_142b47840 {
class BSFixedString;
extern BSFixedString DAT_14671e608;
extern void FUN_141b41d40(BSFixedString* string, const char* value);
extern void FUN_142c073b0();
extern int FUN_142936bcc(void (*callback)());

// src: reasoned static initialization of an empty BSFixedString.
void InitializeEmptyInternedString() {
    FUN_141b41d40(&DAT_14671e608, "");
    FUN_142936bcc(FUN_142c073b0);
}
}   // namespace f4m_142b47840

// @f4 0x142b47870
namespace f4m_142b47870 {
class BSFixedString;

extern BSFixedString DAT_14671e620;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c073c0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47870()
{
    FUN_141b41d40(&DAT_14671e620, "self");
    FUN_142936bcc(FUN_142c073c0);
}
}   // namespace f4m_142b47870

// @f4 0x142b478a0
namespace f4m_142b478a0 {
class BSFixedString;

extern BSFixedString DAT_14671e618;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c073d0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b478a0()
{
    FUN_141b41d40(&DAT_14671e618, "::State");
    FUN_142936bcc(FUN_142c073d0);
}
}   // namespace f4m_142b478a0

// @f4 0x142b478d0
namespace f4m_142b478d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e610[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c073e0();

void FUN_142b478d0()
{
    FUN_141b41d40(DAT_14671e610, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c073e0);
}
}   // namespace f4m_142b478d0

// @f4 0x142b47900
namespace f4m_142b47900 {
class BSFixedString;

extern BSFixedString DAT_14671e650;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c073f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47900()
{
    FUN_141b41d40(&DAT_14671e650, "ScriptObject");
    FUN_142936bcc(FUN_142c073f0);
}
}   // namespace f4m_142b47900

// @f4 0x142b47930
namespace f4m_142b47930 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e630[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07400();

void FUN_142b47930()
{
    FUN_141b41d40(DAT_14671e630, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07400);
}
}   // namespace f4m_142b47930

// @f4 0x142b47960
namespace f4m_142b47960 {
class BSFixedString;

extern BSFixedString DAT_14671e648;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07410();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47960()
{
    FUN_141b41d40(&DAT_14671e648, "self");
    FUN_142936bcc(FUN_142c07410);
}
}   // namespace f4m_142b47960

// @f4 0x142b47990
namespace f4m_142b47990 {
class BSFixedString;

extern BSFixedString DAT_14671e640;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07420();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47990()
{
    FUN_141b41d40(&DAT_14671e640, "::State");
    FUN_142936bcc(FUN_142c07420);
}
}   // namespace f4m_142b47990

// @f4 0x142b479c0
namespace f4m_142b479c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e638[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07430();

void FUN_142b479c0()
{
    FUN_141b41d40(DAT_14671e638, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07430);
}
}   // namespace f4m_142b479c0

// @f4 0x142b479f0
namespace f4m_142b479f0 {
class BSFixedString;

extern BSFixedString DAT_14671e678;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07440();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b479f0()
{
    FUN_141b41d40(&DAT_14671e678, "ScriptObject");
    FUN_142936bcc(FUN_142c07440);
}
}   // namespace f4m_142b479f0

// @f4 0x142b47a20
namespace f4m_142b47a20 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e658[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07450();

void FUN_142b47a20()
{
    FUN_141b41d40(DAT_14671e658, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07450);
}
}   // namespace f4m_142b47a20

// @f4 0x142b47a50
namespace f4m_142b47a50 {
class BSFixedString;

extern BSFixedString DAT_14671e670;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07460();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47a50()
{
    FUN_141b41d40(&DAT_14671e670, "self");
    FUN_142936bcc(FUN_142c07460);
}
}   // namespace f4m_142b47a50

// @f4 0x142b47a80
namespace f4m_142b47a80 {
class BSFixedString;

extern BSFixedString DAT_14671e668;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07470();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47a80()
{
    FUN_141b41d40(&DAT_14671e668, "::State");
    FUN_142936bcc(FUN_142c07470);
}
}   // namespace f4m_142b47a80

// @f4 0x142b47ab0
namespace f4m_142b47ab0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e660[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07480();

void FUN_142b47ab0()
{
    FUN_141b41d40(DAT_14671e660, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07480);
}
}   // namespace f4m_142b47ab0

// @f4 0x142b47ae0
namespace f4m_142b47ae0 {
class BSFixedString;

extern BSFixedString DAT_14671e6a0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07490();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47ae0()
{
    FUN_141b41d40(&DAT_14671e6a0, "ScriptObject");
    FUN_142936bcc(FUN_142c07490);
}
}   // namespace f4m_142b47ae0

// @f4 0x142b47b10
namespace f4m_142b47b10 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e680[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c074a0();

void FUN_142b47b10()
{
    FUN_141b41d40(DAT_14671e680, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c074a0);
}
}   // namespace f4m_142b47b10

// @f4 0x142b47b40
namespace f4m_142b47b40 {
class BSFixedString;

extern BSFixedString DAT_14671e698;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c074b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47b40()
{
    FUN_141b41d40(&DAT_14671e698, "self");
    FUN_142936bcc(FUN_142c074b0);
}
}   // namespace f4m_142b47b40

// @f4 0x142b47b70
namespace f4m_142b47b70 {
class BSFixedString;

extern BSFixedString DAT_14671e690;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c074c0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47b70()
{
    FUN_141b41d40(&DAT_14671e690, "::State");
    FUN_142936bcc(FUN_142c074c0);
}
}   // namespace f4m_142b47b70

// @f4 0x142b47ba0
namespace f4m_142b47ba0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e688[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c074d0();

void FUN_142b47ba0()
{
    FUN_141b41d40(DAT_14671e688, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c074d0);
}
}   // namespace f4m_142b47ba0

// @f4 0x142b47bd0
namespace f4m_142b47bd0 {
class BSFixedString;

extern BSFixedString DAT_14671e6c8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c074f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47bd0()
{
    FUN_141b41d40(&DAT_14671e6c8, "ScriptObject");
    FUN_142936bcc(FUN_142c074f0);
}
}   // namespace f4m_142b47bd0

// @f4 0x142b47c00
namespace f4m_142b47c00 {
class BSFixedString;

extern BSFixedString DAT_14671e6d0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07500();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47c00()
{
    FUN_141b41d40(&DAT_14671e6d0, "<empty stack>");
    FUN_142936bcc(FUN_142c07500);
}
}   // namespace f4m_142b47c00

// @f4 0x142b47c30
namespace f4m_142b47c30 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e6a8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07510();

void FUN_142b47c30()
{
    FUN_141b41d40(DAT_14671e6a8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07510);
}
}   // namespace f4m_142b47c30

// @f4 0x142b47c60
namespace f4m_142b47c60 {
class BSFixedString;

extern BSFixedString DAT_14671e6d8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07520();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47c60()
{
    FUN_141b41d40(&DAT_14671e6d8, "<savegame>");
    FUN_142936bcc(FUN_142c07520);
}
}   // namespace f4m_142b47c60

// @f4 0x142b47c90
namespace f4m_142b47c90 {
class BSFixedString;

extern BSFixedString DAT_14671e6c0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07530();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47c90()
{
    FUN_141b41d40(&DAT_14671e6c0, "self");
    FUN_142936bcc(FUN_142c07530);
}
}   // namespace f4m_142b47c90

// @f4 0x142b47cc0
namespace f4m_142b47cc0 {
class BSFixedString;

extern BSFixedString DAT_14671e6b8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07540();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47cc0()
{
    FUN_141b41d40(&DAT_14671e6b8, "::State");
    FUN_142936bcc(FUN_142c07540);
}
}   // namespace f4m_142b47cc0

// @f4 0x142b47cf0
namespace f4m_142b47cf0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e6b0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07550();

void FUN_142b47cf0()
{
    FUN_141b41d40(DAT_14671e6b0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07550);
}
}   // namespace f4m_142b47cf0

// @f4 0x142b47d20
namespace f4m_142b47d20 {
class BSFixedString;

extern BSFixedString DAT_14671e720;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07560();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47d20()
{
    FUN_141b41d40(&DAT_14671e720, "ScriptObject");
    FUN_142936bcc(FUN_142c07560);
}
}   // namespace f4m_142b47d20

// @f4 0x142b47d50
namespace f4m_142b47d50 {
struct FixedString
{
    const char* entry;
};

extern FixedString DAT_14671e728;
void DAT_142c07570();
void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*cleanup)());

void FUN_142b47d50()
{
    FUN_141b41d40(&DAT_14671e728, "<empty stack>");
    FUN_142936bcc(DAT_142c07570);
}
}   // namespace f4m_142b47d50

// @f4 0x142b47d80
namespace f4m_142b47d80 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e700[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07580();

void FUN_142b47d80()
{
    FUN_141b41d40(DAT_14671e700, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07580);
}
}   // namespace f4m_142b47d80

// @f4 0x142b47db0
namespace f4m_142b47db0 {
class BSFixedString;

extern BSFixedString DAT_14671e738;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c07590();

// src: The initializer's string literal supplies the name.
void InitializeErrorFixedString()
{
    FUN_141b41d40(&DAT_14671e738, "error");
    FUN_142936bcc(FUN_142c07590);
}
}   // namespace f4m_142b47db0

// @f4 0x142b47de0
namespace f4m_142b47de0 {
class BSFixedString;

extern BSFixedString DAT_14671e748;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c075a0();

// src: The initializer's string literal supplies the name.
void InitializeFatalFixedString()
{
    FUN_141b41d40(&DAT_14671e748, "fatal");
    FUN_142936bcc(FUN_142c075a0);
}
}   // namespace f4m_142b47de0

// @f4 0x142b47e10
namespace f4m_142b47e10 {
class BSFixedString;

extern BSFixedString DAT_14671e730;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c075b0();

// src: The initializer's string literal supplies the name.
void InitializeInfoFixedString()
{
    FUN_141b41d40(&DAT_14671e730, "info");
    FUN_142936bcc(FUN_142c075b0);
}
}   // namespace f4m_142b47e10

// @f4 0x142b47e40
namespace f4m_142b47e40 {
class BSFixedString;

extern BSFixedString DAT_14671e750;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c075c0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47e40()
{
    FUN_141b41d40(&DAT_14671e750, "invalid severity");
    FUN_142936bcc(FUN_142c075c0);
}
}   // namespace f4m_142b47e40

// @f4 0x142b47e70
namespace f4m_142b47e70 {
extern const char DAT_142c56c48[];    // "self"
extern unsigned char DAT_14671e718[]; // sSelfVarNameC

void FUN_141b41d40(unsigned char* self, const char* text);   // BSFixedString::BSFixedString // src: PDB 1.10.155
__int64 FUN_142936bcc(void (*func)());                        // atexit // src: PDB 1.10.155
void FUN_142c075d0();                                         // dynamic atexit destructor for sSelfVarNameC // src: PDB 1.10.155

void FUN_142b47e70()   // BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''  // src: PDB 1.10.155
{
    FUN_141b41d40(DAT_14671e718, DAT_142c56c48);
    FUN_142936bcc(FUN_142c075d0);
}
}   // namespace f4m_142b47e70

// @f4 0x142b47ea0
namespace f4m_142b47ea0 {
class BSFixedString;

extern BSFixedString DAT_14671e710;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c075e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47ea0()
{
    FUN_141b41d40(&DAT_14671e710, "::State");
    FUN_142936bcc(FUN_142c075e0);
}
}   // namespace f4m_142b47ea0

// @f4 0x142b47ed0
namespace f4m_142b47ed0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e708[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c075f0();

void FUN_142b47ed0()
{
    FUN_141b41d40(DAT_14671e708, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c075f0);
}
}   // namespace f4m_142b47ed0

// @f4 0x142b47f00
namespace f4m_142b47f00 {
class BSFixedString;

extern BSFixedString DAT_14671e740;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c07600();

// src: The initializer's string literal supplies the name.
void InitializeWarningFixedString()
{
    FUN_141b41d40(&DAT_14671e740, "warning");
    FUN_142936bcc(FUN_142c07600);
}
}   // namespace f4m_142b47f00

// @f4 0x142b47f30
namespace f4m_142b47f30 {
class BSFixedString;

extern BSFixedString DAT_14671e798;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07610();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47f30()
{
    FUN_141b41d40(&DAT_14671e798, "ScriptObject");
    FUN_142936bcc(FUN_142c07610);
}
}   // namespace f4m_142b47f30

// @f4 0x142b47f60
namespace f4m_142b47f60 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e778[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07620();

void FUN_142b47f60()
{
    FUN_141b41d40(DAT_14671e778, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07620);
}
}   // namespace f4m_142b47f60

// @f4 0x142b47f90
namespace f4m_142b47f90 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString DAT_14671e7f8;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142c07630();

// Dynamic initializer: interns "<native>" and registers its release at exit.
void FUN_142b47f90()
{
    FUN_141b41d40(&DAT_14671e7f8, "<native>");
    FUN_142936bcc(DAT_142c07630);
}
}   // namespace f4m_142b47f90

// @f4 0x142b47fc0
namespace f4m_142b47fc0 {
class BSFixedString;

extern BSFixedString DAT_14671e7e8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c07640();

// src: The initializer's string literal supplies the name.
void InitializeParam10FixedString()
{
    FUN_141b41d40(&DAT_14671e7e8, "param10");
    FUN_142936bcc(FUN_142c07640);
}
}   // namespace f4m_142b47fc0

// @f4 0x142b47ff0
namespace f4m_142b47ff0 {
class BSFixedString;

extern BSFixedString DAT_14671e7f0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c07650();

// src: The initializer's string literal supplies the name.
void InitializeParam11FixedString()
{
    FUN_141b41d40(&DAT_14671e7f0, "param11");
    FUN_142936bcc(FUN_142c07650);
}
}   // namespace f4m_142b47ff0
