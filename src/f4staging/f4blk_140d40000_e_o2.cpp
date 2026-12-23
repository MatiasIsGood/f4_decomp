// src/f4staging/f4blk_140d40000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140d4e020
namespace f4m_140d4e020 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4728;
extern SingletonSource DAT_145ab3e50;
Singleton* FUN_140d45af0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e020()
{
    if (!DAT_145aa4728)
        DAT_145aa4728 = FUN_140d45af0(&DAT_145ab3e50);
}
}   // namespace f4m_140d4e020

// @f4 0x140d4e050
namespace f4m_140d4e050 {
extern unsigned __int64 DAT_1459d75c8;
extern unsigned char DAT_145ab38d0[];

// Constructs the singleton object in the supplied static buffer, returning it.
extern unsigned __int64 FUN_140d45140(unsigned char* buffer);

// BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, ...> >::InitSDM  // src: PDB 1.10.155
void FUN_140d4e050()
{
    if (DAT_1459d75c8 == 0)
        DAT_1459d75c8 = FUN_140d45140(DAT_145ab38d0);
}
}   // namespace f4m_140d4e050

// @f4 0x140d4e080
namespace f4m_140d4e080 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4710;
extern SingletonSource DAT_145ab3930;
Singleton* FUN_140e20f40(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e080()
{
    if (!DAT_145aa4710)
        DAT_145aa4710 = FUN_140e20f40(&DAT_145ab3930);
}
}   // namespace f4m_140d4e080

// @f4 0x140d4e0b0
namespace f4m_140d4e0b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d75c0;
extern SingletonSource DAT_145ab3950;
Singleton* FUN_140f8cc10(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e0b0()
{
    if (!DAT_1459d75c0)
        DAT_1459d75c0 = FUN_140f8cc10(&DAT_145ab3950);
}
}   // namespace f4m_140d4e0b0

// @f4 0x140d4e0e0
namespace f4m_140d4e0e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59110;
extern SingletonSource DAT_145ab3980;
Singleton* FUN_140834ec0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e0e0()
{
    if (!DAT_145a59110)
        DAT_145a59110 = FUN_140834ec0(&DAT_145ab3980);
}
}   // namespace f4m_140d4e0e0

// @f4 0x140d4e110
namespace f4m_140d4e110 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a01710;
extern SingletonSource DAT_145aa5280;
Singleton* FUN_1406a2d10(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e110()
{
    if (!DAT_145a01710)
        DAT_145a01710 = FUN_1406a2d10(&DAT_145aa5280);
}
}   // namespace f4m_140d4e110

// @f4 0x140d4e140
namespace f4m_140d4e140 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0788;
extern SingletonSource DAT_145abc280;
Singleton* FUN_140d139b0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e140()
{
    if (!DAT_1458d0788)
        DAT_1458d0788 = FUN_140d139b0(&DAT_145abc280);
}
}   // namespace f4m_140d4e140

// @f4 0x140d4e170
namespace f4m_140d4e170 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4660;
extern SingletonSource DAT_145aa8960;
Singleton* FUN_140180690(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e170()
{
    if (!DAT_1458d4660)
        DAT_1458d4660 = FUN_140180690(&DAT_145aa8960);
}
}   // namespace f4m_140d4e170

// @f4 0x140d4e1a0
namespace f4m_140d4e1a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bd0;
extern SingletonSource DAT_145aaac60;
Singleton* FUN_1402ada70(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e1a0()
{
    if (!DAT_1458d4bd0)
        DAT_1458d4bd0 = FUN_1402ada70(&DAT_145aaac60);
}
}   // namespace f4m_140d4e1a0

// @f4 0x140d4e1d0
namespace f4m_140d4e1d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4718;
extern SingletonSource DAT_145ab39e0;
Singleton* FUN_140e8f250(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e1d0()
{
    if (!DAT_145aa4718)
        DAT_145aa4718 = FUN_140e8f250(&DAT_145ab39e0);
}
}   // namespace f4m_140d4e1d0

// @f4 0x140d4e200
namespace f4m_140d4e200 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0a98;
extern SingletonSource DAT_145ab30e0;
Singleton* FUN_14018faf0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e200()
{
    if (!DAT_1458d0a98)
        DAT_1458d0a98 = FUN_14018faf0(&DAT_145ab30e0);
}
}   // namespace f4m_140d4e200

// @f4 0x140d4e230
namespace f4m_140d4e230 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da120;
extern SingletonSource DAT_145ac60a0;
Singleton* FUN_140d451c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e230()
{
    if (!DAT_1459da120)
        DAT_1459da120 = FUN_140d451c0(&DAT_145ac60a0);
}
}   // namespace f4m_140d4e230

// @f4 0x140d4e260
namespace f4m_140d4e260 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4980;
extern SingletonSource DAT_145aa8860;
Singleton* FUN_140d45280(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e260()
{
    if (!DAT_1458d4980)
        DAT_1458d4980 = FUN_140d45280(&DAT_145aa8860);
}
}   // namespace f4m_140d4e260

// @f4 0x140d4e290
namespace f4m_140d4e290 {
extern void* DAT_1458ceb20;
void* FUN_140d4bfb0();

void FUN_140d4e290()
{
    if (DAT_1458ceb20 == 0)
    {
        DAT_1458ceb20 = FUN_140d4bfb0();
    }
}
}   // namespace f4m_140d4e290

// @f4 0x140d4e2b0
namespace f4m_140d4e2b0 {
extern unsigned char DAT_145aa5340[];
extern unsigned char DAT_145aa5348[];
extern unsigned char DAT_145aa5358[];
extern void* DAT_145a057e0;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void FUN_140d4e2b0()
{
    if (DAT_145a057e0 == 0)
    {
        DAT_145a057e0 = DAT_145aa5340;
        FUN_141b10fd0(DAT_145aa5348);
        FUN_141b10d00(DAT_145aa5358);
        DAT_145a057e0 = DAT_145aa5340;
    }
}
}   // namespace f4m_140d4e2b0

// @f4 0x140d4e300
namespace f4m_140d4e300 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f8;
extern SingletonSource DAT_145ab35e0;
Singleton* FUN_1407ee5b0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e300()
{
    if (!DAT_1458d32f8)
        DAT_1458d32f8 = FUN_1407ee5b0(&DAT_145ab35e0);
}
}   // namespace f4m_140d4e300

// @f4 0x140d4e330
namespace f4m_140d4e330 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0778;
extern SingletonSource DAT_145ab3640;
Singleton* FUN_1407f8980(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e330()
{
    if (!DAT_1458d0778)
        DAT_1458d0778 = FUN_1407f8980(&DAT_145ab3640);
}
}   // namespace f4m_140d4e330

// @f4 0x140d4e360
namespace f4m_140d4e360 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0880;
extern SingletonSource DAT_145aa5360;
Singleton* FUN_140678580(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e360()
{
    if (!DAT_1458d0880)
        DAT_1458d0880 = FUN_140678580(&DAT_145aa5360);
}
}   // namespace f4m_140d4e360

// @f4 0x140d4e390
namespace f4m_140d4e390 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa46f8;
extern SingletonSource DAT_145aa48d0;
Singleton* FUN_140d45490(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e390()
{
    if (!DAT_145aa46f8)
        DAT_145aa46f8 = FUN_140d45490(&DAT_145aa48d0);
}
}   // namespace f4m_140d4e390

// @f4 0x140d4e3c0
namespace f4m_140d4e3c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59238;
extern SingletonSource DAT_145abc080;
Singleton* FUN_1409e5f40(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e3c0()
{
    if (!DAT_145a59238)
        DAT_145a59238 = FUN_1409e5f40(&DAT_145abc080);
}
}   // namespace f4m_140d4e3c0

// @f4 0x140d4e3f0
namespace f4m_140d4e3f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f668;
extern SingletonSource DAT_145aa4740;
Singleton* FUN_141b2bd10(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e3f0()
{
    if (!DAT_145a5f668)
        DAT_145a5f668 = FUN_141b2bd10(&DAT_145aa4740);
}
}   // namespace f4m_140d4e3f0

// @f4 0x140d4e420
namespace f4m_140d4e420 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4700;
extern SingletonSource DAT_145aa5150;
Singleton* FUN_1425329c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e420()
{
    if (!DAT_145aa4700)
        DAT_145aa4700 = FUN_1425329c0(&DAT_145aa5150);
}
}   // namespace f4m_140d4e420

// @f4 0x140d4e450
namespace f4m_140d4e450 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4708;
extern SingletonSource DAT_145aa5250;
Singleton* FUN_14289a860(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e450()
{
    if (!DAT_145aa4708)
        DAT_145aa4708 = FUN_14289a860(&DAT_145aa5250);
}
}   // namespace f4m_140d4e450

// @f4 0x140d4e480
namespace f4m_140d4e480 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458de410;
extern SingletonSource DAT_145aa5010;
Singleton* FUN_142110430(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e480()
{
    if (!DAT_1458de410)
        DAT_1458de410 = FUN_142110430(&DAT_145aa5010);
}
}   // namespace f4m_140d4e480

// @f4 0x140d4e4b0
namespace f4m_140d4e4b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0890;
extern SingletonSource DAT_145ab3750;
Singleton* FUN_140694e90(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e4b0()
{
    if (!DAT_1458d0890)
        DAT_1458d0890 = FUN_140694e90(&DAT_145ab3750);
}
}   // namespace f4m_140d4e4b0

// @f4 0x140d4e4e0
namespace f4m_140d4e4e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f890;
extern SingletonSource DAT_145abc110;
Singleton* FUN_1409e5950(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e4e0()
{
    if (!DAT_145a5f890)
        DAT_145a5f890 = FUN_1409e5950(&DAT_145abc110);
}
}   // namespace f4m_140d4e4e0

// @f4 0x140d4e510
namespace f4m_140d4e510 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4720;
extern SingletonSource DAT_145ab3e10;
Singleton* FUN_140f244f0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e510()
{
    if (!DAT_145aa4720)
        DAT_145aa4720 = FUN_140f244f0(&DAT_145ab3e10);
}
}   // namespace f4m_140d4e510

// @f4 0x140d4e540
namespace f4m_140d4e540 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dc8;
extern SingletonSource DAT_145ab3a50;
Singleton* FUN_1410840e0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e540()
{
    if (!DAT_1459d9dc8)
        DAT_1459d9dc8 = FUN_1410840e0(&DAT_145ab3a50);
}
}   // namespace f4m_140d4e540

// @f4 0x140d4e5a0
namespace f4m_140d4e5a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da210;
extern SingletonSource DAT_145aa4780;
Singleton* FUN_141b27830(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e5a0()
{
    if (!DAT_1459da210)
        DAT_1459da210 = FUN_141b27830(&DAT_145aa4780);
}
}   // namespace f4m_140d4e5a0

// @f4 0x140d4e5d0
namespace f4m_140d4e5d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e0ae8;
extern SingletonSource DAT_145aa50b0;
Singleton* FUN_1424d6990(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e5d0()
{
    if (!DAT_1458e0ae8)
        DAT_1458e0ae8 = FUN_1424d6990(&DAT_145aa50b0);
}
}   // namespace f4m_140d4e5d0

// @f4 0x140d4e600
namespace f4m_140d4e600 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad0;
extern SingletonSource DAT_145aa8930;
Singleton* FUN_140630bd0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e600()
{
    if (!DAT_1458d0ad0)
        DAT_1458d0ad0 = FUN_140630bd0(&DAT_145aa8930);
}
}   // namespace f4m_140d4e600

// @f4 0x140d4e630
namespace f4m_140d4e630 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5fc90;
extern SingletonSource DAT_145abc3e0;
Singleton* FUN_14126f2c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e630()
{
    if (!DAT_145a5fc90)
        DAT_145a5fc90 = FUN_14126f2c0(&DAT_145abc3e0);
}
}   // namespace f4m_140d4e630

// @f4 0x140d4e660
namespace f4m_140d4e660 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a600f0;
extern SingletonSource DAT_145abc140;
Singleton* FUN_140a01d00(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e660()
{
    if (!DAT_145a600f0)
        DAT_145a600f0 = FUN_140a01d00(&DAT_145abc140);
}
}   // namespace f4m_140d4e660

// @f4 0x140d4e690
namespace f4m_140d4e690 {
struct GameUIModel;

extern GameUIModel* DAT_145a62f40;
extern GameUIModel DAT_145abc1b0;
GameUIModel* FUN_140a50d30(GameUIModel* storage);

void FUN_140d4e690()
{
    if (DAT_145a62f40 == 0)
    {
        DAT_145a62f40 = FUN_140a50d30(&DAT_145abc1b0);
    }
}
}   // namespace f4m_140d4e690

// @f4 0x140d4e6c0
namespace f4m_140d4e6c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d3308;
extern SingletonSource DAT_145abd8f0;
Singleton* FUN_141370d60(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e6c0()
{
    if (!DAT_1458d3308)
        DAT_1458d3308 = FUN_141370d60(&DAT_145abd8f0);
}
}   // namespace f4m_140d4e6c0

// @f4 0x140d4e6f0
namespace f4m_140d4e6f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a60168;
extern SingletonSource DAT_145abc260;
Singleton* FUN_140a02df0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e6f0()
{
    if (!DAT_145a60168)
        DAT_145a60168 = FUN_140a02df0(&DAT_145abc260);
}
}   // namespace f4m_140d4e6f0

// @f4 0x140d4e720
namespace f4m_140d4e720 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da118;
extern SingletonSource DAT_145abc160;
Singleton* FUN_140d45750(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e720()
{
    if (!DAT_1459da118)
        DAT_1459da118 = FUN_140d45750(&DAT_145abc160);
}
}   // namespace f4m_140d4e720

// @f4 0x140d4e750
namespace f4m_140d4e750 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a67e60;
extern SingletonSource DAT_145abc6b0;
Singleton* FUN_140b81da0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e750()
{
    if (!DAT_145a67e60)
        DAT_145a67e60 = FUN_140b81da0(&DAT_145abc6b0);
}
}   // namespace f4m_140d4e750

// @f4 0x140d4e780
namespace f4m_140d4e780 {
struct LookupTable;
struct LookupEntry;

extern LookupEntry* DAT_145a675a0;
extern LookupTable DAT_145abc6e0;

LookupEntry* FUN_140d45920(LookupTable* table);

// Fetches the cached entry from the table the first time it is needed.
void FUN_140d4e780()
{
    if (!DAT_145a675a0)
        DAT_145a675a0 = FUN_140d45920(&DAT_145abc6e0);
}
}   // namespace f4m_140d4e780

// @f4 0x140d4e7e0
namespace f4m_140d4e7e0 {
extern void* DAT_145a6ad70;
void* FUN_140d4c240();

void FUN_140d4e7e0()
{
    if (DAT_145a6ad70 == 0)
    {
        DAT_145a6ad70 = FUN_140d4c240();
    }
}
}   // namespace f4m_140d4e7e0

// @f4 0x140d4e800
namespace f4m_140d4e800 {
extern unsigned char DAT_145ab3af0[];
extern unsigned char DAT_145ab3af8[];
extern unsigned char DAT_145ab3b08[];
extern void* DAT_145a6bd90;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void FUN_140d4e800()
{
    if (DAT_145a6bd90 == 0)
    {
        DAT_145a6bd90 = DAT_145ab3af0;
        FUN_141b10fd0(DAT_145ab3af8);
        FUN_141b10d00(DAT_145ab3b08);
        DAT_145a6bd90 = DAT_145ab3af0;
    }
}
}   // namespace f4m_140d4e800

// @f4 0x140d4e850
namespace f4m_140d4e850 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6ab60;
extern SingletonSource DAT_145abd8d0;
Singleton* FUN_140c776f0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e850()
{
    if (!DAT_145a6ab60)
        DAT_145a6ab60 = FUN_140c776f0(&DAT_145abd8d0);
}
}   // namespace f4m_140d4e850

// @f4 0x140d4e880
namespace f4m_140d4e880 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f0;
extern SingletonSource DAT_145ab3170;
Singleton* FUN_140fc8fa0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e880()
{
    if (!DAT_1458d32f0)
        DAT_1458d32f0 = FUN_140fc8fa0(&DAT_145ab3170);
}
}   // namespace f4m_140d4e880

// @f4 0x140d4e8b0
namespace f4m_140d4e8b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad8;
extern SingletonSource DAT_145abc350;
Singleton* FUN_1412a7af0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e8b0()
{
    if (!DAT_1458d0ad8)
        DAT_1458d0ad8 = FUN_1412a7af0(&DAT_145abc350);
}
}   // namespace f4m_140d4e8b0

// @f4 0x140d4e8e0
namespace f4m_140d4e8e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a67210;
extern SingletonSource DAT_145aa5050;
Singleton* FUN_142113b00(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e8e0()
{
    if (!DAT_145a67210)
        DAT_145a67210 = FUN_142113b00(&DAT_145aa5050);
}
}   // namespace f4m_140d4e8e0

// @f4 0x140d4e910
namespace f4m_140d4e910 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458ceb30;
extern SingletonSource DAT_145abc020;
Singleton* FUN_140ca2560(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e910()
{
    if (!DAT_1458ceb30)
        DAT_1458ceb30 = FUN_140ca2560(&DAT_145abc020);
}
}   // namespace f4m_140d4e910

// @f4 0x140d4e940
namespace f4m_140d4e940 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ae8;
extern SingletonSource DAT_145abc740;
Singleton* FUN_1412ad040(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e940()
{
    if (!DAT_1458d0ae8)
        DAT_1458d0ae8 = FUN_1412ad040(&DAT_145abc740);
}
}   // namespace f4m_140d4e940

// @f4 0x140d4e970
namespace f4m_140d4e970 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bda8;
extern SingletonSource DAT_145aa51f0;
Singleton* FUN_1425309f0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e970()
{
    if (!DAT_145a6bda8)
        DAT_145a6bda8 = FUN_1425309f0(&DAT_145aa51f0);
}
}   // namespace f4m_140d4e970

// @f4 0x140d4e9a0
namespace f4m_140d4e9a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bd98;
extern SingletonSource DAT_145ab3e20;
Singleton* FUN_140f24d10(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e9a0()
{
    if (!DAT_145a6bd98)
        DAT_145a6bd98 = FUN_140f24d10(&DAT_145ab3e20);
}
}   // namespace f4m_140d4e9a0

// @f4 0x140d4e9d0
namespace f4m_140d4e9d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bdb0;
extern SingletonSource DAT_145aa5220;
Singleton* FUN_142531d60(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4e9d0()
{
    if (!DAT_145a6bdb0)
        DAT_145a6bdb0 = FUN_142531d60(&DAT_145aa5220);
}
}   // namespace f4m_140d4e9d0

// @f4 0x140d4ea00
namespace f4m_140d4ea00 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a65b00;
extern SingletonSource DAT_145ab37e0;
Singleton* FUN_140b7a8a0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4ea00()
{
    if (!DAT_145a65b00)
        DAT_145a65b00 = FUN_140b7a8a0(&DAT_145ab37e0);
}
}   // namespace f4m_140d4ea00

// @f4 0x140d4ea30
namespace f4m_140d4ea30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af8;
extern SingletonSource DAT_145ab3240;
Singleton* FUN_140756860(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4ea30()
{
    if (!DAT_1458d0af8)
        DAT_1458d0af8 = FUN_140756860(&DAT_145ab3240);
}
}   // namespace f4m_140d4ea30

// @f4 0x140d4ea60
namespace f4m_140d4ea60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cd038;
extern SingletonSource DAT_145ab3500;
Singleton* FUN_140767f70(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4ea60()
{
    if (!DAT_1458cd038)
        DAT_1458cd038 = FUN_140767f70(&DAT_145ab3500);
}
}   // namespace f4m_140d4ea60

// @f4 0x140d4ea90
namespace f4m_140d4ea90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af0;
extern SingletonSource DAT_145abc790;
Singleton* FUN_140c05b80(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4ea90()
{
    if (!DAT_1458d0af0)
        DAT_1458d0af0 = FUN_140c05b80(&DAT_145abc790);
}
}   // namespace f4m_140d4ea90

// @f4 0x140d4eac0
namespace f4m_140d4eac0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dd0;
extern SingletonSource DAT_145abd4e0;
Singleton* FUN_140c1ed60(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4eac0()
{
    if (!DAT_1459d9dd0)
        DAT_1459d9dd0 = FUN_140c1ed60(&DAT_145abd4e0);
}
}   // namespace f4m_140d4eac0

// @f4 0x140d4eaf0
namespace f4m_140d4eaf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da218;
extern SingletonSource DAT_145abbd70;
Singleton* FUN_140f42370(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4eaf0()
{
    if (!DAT_1459da218)
        DAT_1459da218 = FUN_140f42370(&DAT_145abbd70);
}
}   // namespace f4m_140d4eaf0

// @f4 0x140d4eb20
namespace f4m_140d4eb20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cee98;
extern SingletonSource DAT_145ab3bf0;
Singleton* FUN_140f02e70(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4eb20()
{
    if (!DAT_1458cee98)
        DAT_1458cee98 = FUN_140f02e70(&DAT_145ab3bf0);
}
}   // namespace f4m_140d4eb20

// @f4 0x140d4eb50
namespace f4m_140d4eb50 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5cd60;
extern SingletonSource DAT_145abbfd0;
Singleton* FUN_140f4d2e0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4eb50()
{
    if (!DAT_145a5cd60)
        DAT_145a5cd60 = FUN_140f4d2e0(&DAT_145abbfd0);
}
}   // namespace f4m_140d4eb50

// @f4 0x140d4eb80
namespace f4m_140d4eb80 {
extern int DAT_1438cce04;
extern int DAT_145abd6f0;
extern unsigned char DAT_145abd6d0[];
extern unsigned char DAT_145abd6d8[];
extern unsigned char DAT_145abd6e8[];
extern unsigned char DAT_145abd6f8[];
extern void* DAT_1458d0ae0;
void FUN_140d44f70(void*);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void FUN_140d4eb80()
{
    if (DAT_1458d0ae0 == 0)
    {
        DAT_1458d0ae0 = DAT_145abd6d0;
        FUN_141b10fd0(DAT_145abd6d8);
        FUN_141b10d00(DAT_145abd6e8);
        DAT_145abd6f0 = DAT_1438cce04;
        FUN_140d44f70(DAT_145abd6f8);
        DAT_1458d0ae0 = DAT_145abd6d0;
    }
}
}   // namespace f4m_140d4eb80

// @f4 0x140d4ebf0
namespace f4m_140d4ebf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4730;
extern SingletonSource DAT_145abd720;
Singleton* FUN_1412b5fd0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4ebf0()
{
    if (!DAT_145aa4730)
        DAT_145aa4730 = FUN_1412b5fd0(&DAT_145abd720);
}
}   // namespace f4m_140d4ebf0

// @f4 0x140d4ec20
namespace f4m_140d4ec20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73648;
extern SingletonSource DAT_145abd840;
Singleton* FUN_1412b8240(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4ec20()
{
    if (!DAT_145a73648)
        DAT_145a73648 = FUN_1412b8240(&DAT_145abd840);
}
}   // namespace f4m_140d4ec20

// @f4 0x140d4ec50
namespace f4m_140d4ec50 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da208;
extern SingletonSource DAT_145abd870;
Singleton* FUN_140d45ed0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4ec50()
{
    if (!DAT_1459da208)
        DAT_1459da208 = FUN_140d45ed0(&DAT_145abd870);
}
}   // namespace f4m_140d4ec50

// @f4 0x140d4ec80
namespace f4m_140d4ec80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e2a30;
extern SingletonSource DAT_145ab3b10;
Singleton* FUN_140fdfb40(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4ec80()
{
    if (!DAT_1458e2a30)
        DAT_1458e2a30 = FUN_140fdfb40(&DAT_145ab3b10);
}
}   // namespace f4m_140d4ec80

// @f4 0x140d4ecc0
namespace f4m_140d4ecc0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d4ecc0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[3](arg0);
    char* value3 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[1](arg0);
}
}   // namespace f4m_140d4ecc0

// @f4 0x140d4ed10
namespace f4m_140d4ed10 {
void FUN_141b15b20(char*);
extern char* DAT_145aa42a0;
extern void* DAT_142c172a8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140d4ed10()
{
    char* value1 = DAT_145aa42a0;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x50));
        uint32_t result3 = reinterpret_cast<uint32_t (*)(char*, uint32_t)>(DAT_142c172a8)(value2, 0);
        if (result3 == 0) {
            char* value4 = DAT_145aa42a0;
            FUN_141b15b20(value4);
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140d4ed10

// @f4 0x140d4ed80
namespace f4m_140d4ed80 {
class Enumerator {
public:
    virtual ~Enumerator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool Next(void* item);

    void FUN_140d4ed80();
};

// Steps the enumerator to its end, discarding every item.
void Enumerator::FUN_140d4ed80()
{
    char item[0x80];
    memset(item, 0, sizeof(item));
    while (Next(item)) {
    }
}
}   // namespace f4m_140d4ed80

// @f4 0x140d4edc0
namespace f4m_140d4edc0 {
extern void* DAT_145aa4728;
void FUN_140d48510(void*);

void FUN_140d4edc0()
{
    if (DAT_145aa4728 != 0)
    {
        FUN_140d48510(DAT_145aa4728);
        DAT_145aa4728 = 0;
    }
}
}   // namespace f4m_140d4edc0

// @f4 0x140d4edf0
namespace f4m_140d4edf0 {
extern "C" {
    void FUN_140d469a0(void* arg1);
}

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

void FUN_140d4edf0()
{
    uint64_t val = DAT_1459d75c8;

    if (val != 0)
    {
        FUN_140d469a0((void*)((uint8_t*)val + 8));
        DAT_1459d75c8 = 0;
    }
}
}   // namespace f4m_140d4edf0

// @f4 0x140d4ee20
namespace f4m_140d4ee20 {
// ActorMediator: the singleton object (destroyed through its virtual destructor).
class ActorMediator {
public:
    virtual ~ActorMediator();
};

extern ActorMediator* g_145aa4710;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<ActorMediator,BSTSingletonSDMOpStaticBuffer>
struct ActorMediatorSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ActorMediatorSDM::KillSDM()
{
    if (g_145aa4710) {
        g_145aa4710->~ActorMediator();
        g_145aa4710 = nullptr;
    }
}
}   // namespace f4m_140d4ee20

// @f4 0x140d4ee50
namespace f4m_140d4ee50 {
extern void* DAT_1459d75c0;
void FUN_140f8cc60(void*);

void FUN_140d4ee50()
{
    if (DAT_1459d75c0 != 0)
    {
        FUN_140f8cc60(DAT_1459d75c0);
        DAT_1459d75c0 = 0;
    }
}
}   // namespace f4m_140d4ee50

// @f4 0x140d4ee80
namespace f4m_140d4ee80 {
extern void* DAT_145a59110;
void FUN_140834f30(void*);

void FUN_140d4ee80()
{
    if (DAT_145a59110 != 0)
    {
        FUN_140834f30(DAT_145a59110);
        DAT_145a59110 = 0;
    }
}
}   // namespace f4m_140d4ee80

// @f4 0x140d4eec0
namespace f4m_140d4eec0 {
extern void* DAT_1458d4660;
void FUN_1401807a0(void*);

void FUN_140d4eec0()
{
    if (DAT_1458d4660 != 0)
    {
        FUN_1401807a0(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
}
}   // namespace f4m_140d4eec0

// @f4 0x140d4eef0
namespace f4m_140d4eef0 {
extern void* DAT_1458d4bd0;
void FUN_1402adad0(void*);

void FUN_140d4eef0()
{
    if (DAT_1458d4bd0 != 0)
    {
        FUN_1402adad0(DAT_1458d4bd0);
        DAT_1458d4bd0 = 0;
    }
}
}   // namespace f4m_140d4eef0

// @f4 0x140d4ef20
namespace f4m_140d4ef20 {
// BGSFootstepManager: the singleton object (destroyed through its virtual destructor).
class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();
};

extern BGSFootstepManager* g_145aa4718;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer>
struct BGSFootstepManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSFootstepManagerSDM::KillSDM()
{
    if (g_145aa4718) {
        g_145aa4718->~BGSFootstepManager();
        g_145aa4718 = nullptr;
    }
}
}   // namespace f4m_140d4ef20

// @f4 0x140d4ef50
namespace f4m_140d4ef50 {
extern void* DAT_1458d0a98;
void FUN_14018fe50(void*);

void FUN_140d4ef50()
{
    if (DAT_1458d0a98 != 0)
    {
        FUN_14018fe50(DAT_1458d0a98);
        DAT_1458d0a98 = 0;
    }
}
}   // namespace f4m_140d4ef50

// @f4 0x140d4ef80
namespace f4m_140d4ef80 {
// BGSImpactManager: the singleton object (destroyed through its virtual destructor).
class BGSImpactManager {
public:
    virtual ~BGSImpactManager();
};

extern BGSImpactManager* g_1459da120;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSImpactManager,BSTSingletonSDMOpStaticBuffer>
struct BGSImpactManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSImpactManagerSDM::KillSDM()
{
    if (g_1459da120) {
        g_1459da120->~BGSImpactManager();
        g_1459da120 = nullptr;
    }
}
}   // namespace f4m_140d4ef80

// @f4 0x140d4efb0
namespace f4m_140d4efb0 {
extern void* DAT_1458d4980;
void FUN_140d47e40(void*);

void FUN_140d4efb0()
{
    if (DAT_1458d4980 != 0)
    {
        FUN_140d47e40(DAT_1458d4980);
        DAT_1458d4980 = 0;
    }
}
}   // namespace f4m_140d4efb0

// @f4 0x140d4efe0
namespace f4m_140d4efe0 {
extern "C" void FUN_140d47280(void* self);
extern "C" void FUN_140d471b0(void* self);
extern "C" void* DAT_1458ceb20;

extern "C" void FUN_140d4efe0()
{
    void* p = DAT_1458ceb20;
    if (p != nullptr) {
        FUN_140d47280(reinterpret_cast<uint8_t*>(p) + 0x48);
        FUN_140d471b0(reinterpret_cast<uint8_t*>(p) + 0x18);
        DAT_1458ceb20 = nullptr;
    }
}
}   // namespace f4m_140d4efe0
