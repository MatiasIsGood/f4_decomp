// src/f4staging/f4blk_142b10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142b1a000
namespace f4m_142b1a000 {
struct StaticDispatchReceiver_142b1a000State {};
struct StaticDispatchReceiver_142b1a000Target {};
class StaticDispatchReceiver_142b1a000 : public StaticDispatchReceiver_142b1a000State, public StaticDispatchReceiver_142b1a000Target {
public:
    void FUN_1421cab80(void* event);
};

extern void (StaticDispatchReceiver_142b1a000::*DAT_14657e7b8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a000() {
    DAT_14657e7b8 = &StaticDispatchReceiver_142b1a000::FUN_1421cab80;
}
}   // namespace f4m_142b1a000

// @f4 0x142b1a030
namespace f4m_142b1a030 {
struct StaticDispatchReceiver_142b1a030State {};
struct StaticDispatchReceiver_142b1a030Target {};
class StaticDispatchReceiver_142b1a030 : public StaticDispatchReceiver_142b1a030State, public StaticDispatchReceiver_142b1a030Target {
public:
    void FUN_1421caba0(void* event);
};

extern void (StaticDispatchReceiver_142b1a030::*DAT_14657e7d8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a030() {
    DAT_14657e7d8 = &StaticDispatchReceiver_142b1a030::FUN_1421caba0;
}
}   // namespace f4m_142b1a030

// @f4 0x142b1a060
namespace f4m_142b1a060 {
struct StaticDispatchReceiver_142b1a060State {};
struct StaticDispatchReceiver_142b1a060Target {};
class StaticDispatchReceiver_142b1a060 : public StaticDispatchReceiver_142b1a060State, public StaticDispatchReceiver_142b1a060Target {
public:
    void FUN_1421cabd0(void* event);
};

extern void (StaticDispatchReceiver_142b1a060::*DAT_14657e7e8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a060() {
    DAT_14657e7e8 = &StaticDispatchReceiver_142b1a060::FUN_1421cabd0;
}
}   // namespace f4m_142b1a060

// @f4 0x142b1a090
namespace f4m_142b1a090 {
struct StaticDispatchReceiver_142b1a090State {};
struct StaticDispatchReceiver_142b1a090Target {};
class StaticDispatchReceiver_142b1a090 : public StaticDispatchReceiver_142b1a090State, public StaticDispatchReceiver_142b1a090Target {
public:
    void FUN_1421cac00(void* event);
};

extern void (StaticDispatchReceiver_142b1a090::*DAT_14657e7f8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a090() {
    DAT_14657e7f8 = &StaticDispatchReceiver_142b1a090::FUN_1421cac00;
}
}   // namespace f4m_142b1a090

// @f4 0x142b1a0c0
namespace f4m_142b1a0c0 {
struct StaticDispatchReceiver_142b1a0c0State {};
struct StaticDispatchReceiver_142b1a0c0Target {};
class StaticDispatchReceiver_142b1a0c0 : public StaticDispatchReceiver_142b1a0c0State, public StaticDispatchReceiver_142b1a0c0Target {
public:
    void FUN_1421cac10(void* event);
};

extern void (StaticDispatchReceiver_142b1a0c0::*DAT_14657e808)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a0c0() {
    DAT_14657e808 = &StaticDispatchReceiver_142b1a0c0::FUN_1421cac10;
}
}   // namespace f4m_142b1a0c0

// @f4 0x142b1a0f0
namespace f4m_142b1a0f0 {
struct StaticDispatchReceiver_142b1a0f0State {};
struct StaticDispatchReceiver_142b1a0f0Target {};
class StaticDispatchReceiver_142b1a0f0 : public StaticDispatchReceiver_142b1a0f0State, public StaticDispatchReceiver_142b1a0f0Target {
public:
    void FUN_1421cac20(void* event);
};

extern void (StaticDispatchReceiver_142b1a0f0::*DAT_14657e818)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a0f0() {
    DAT_14657e818 = &StaticDispatchReceiver_142b1a0f0::FUN_1421cac20;
}
}   // namespace f4m_142b1a0f0

// @f4 0x142b1a120
namespace f4m_142b1a120 {
struct StaticDispatchReceiver_142b1a120State {};
struct StaticDispatchReceiver_142b1a120Target {};
class StaticDispatchReceiver_142b1a120 : public StaticDispatchReceiver_142b1a120State, public StaticDispatchReceiver_142b1a120Target {
public:
    void FUN_1421cabe0(void* event);
};

extern void (StaticDispatchReceiver_142b1a120::*DAT_14657e828)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a120() {
    DAT_14657e828 = &StaticDispatchReceiver_142b1a120::FUN_1421cabe0;
}
}   // namespace f4m_142b1a120

// @f4 0x142b1a150
namespace f4m_142b1a150 {
struct StaticDispatchReceiver_142b1a150State {};
struct StaticDispatchReceiver_142b1a150Target {};
class StaticDispatchReceiver_142b1a150 : public StaticDispatchReceiver_142b1a150State, public StaticDispatchReceiver_142b1a150Target {
public:
    void FUN_1421cb170(void* event);
};

extern void (StaticDispatchReceiver_142b1a150::*DAT_14657e718)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a150() {
    DAT_14657e718 = &StaticDispatchReceiver_142b1a150::FUN_1421cb170;
}
}   // namespace f4m_142b1a150

// @f4 0x142b1a180
namespace f4m_142b1a180 {
struct StaticDispatchReceiver_142b1a180State {};
struct StaticDispatchReceiver_142b1a180Target {};
class StaticDispatchReceiver_142b1a180 : public StaticDispatchReceiver_142b1a180State, public StaticDispatchReceiver_142b1a180Target {
public:
    void FUN_1421c97f0(void* event);
};

extern void (StaticDispatchReceiver_142b1a180::*DAT_14657e738)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a180() {
    DAT_14657e738 = &StaticDispatchReceiver_142b1a180::FUN_1421c97f0;
}
}   // namespace f4m_142b1a180

// @f4 0x142b1a1b0
namespace f4m_142b1a1b0 {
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
    void FUN_1421ca210();
};

extern void (PmfOwner::*DAT_14657e758)();

// stores a pointer to member
void FUN_142b1a1b0()
{
    DAT_14657e758 = &PmfOwner::FUN_1421ca210;
}
}   // namespace f4m_142b1a1b0

// @f4 0x142b1a1e0
namespace f4m_142b1a1e0 {
struct StaticDispatchReceiver_142b1a1e0State {};
struct StaticDispatchReceiver_142b1a1e0Target {};
class StaticDispatchReceiver_142b1a1e0 : public StaticDispatchReceiver_142b1a1e0State, public StaticDispatchReceiver_142b1a1e0Target {
public:
    void FUN_1421c9800(void* event);
};

extern void (StaticDispatchReceiver_142b1a1e0::*DAT_14657e918)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a1e0() {
    DAT_14657e918 = &StaticDispatchReceiver_142b1a1e0::FUN_1421c9800;
}
}   // namespace f4m_142b1a1e0

// @f4 0x142b1a210
namespace f4m_142b1a210 {
struct StaticDispatchReceiver_142b1a210State {};
struct StaticDispatchReceiver_142b1a210Target {};
class StaticDispatchReceiver_142b1a210 : public StaticDispatchReceiver_142b1a210State, public StaticDispatchReceiver_142b1a210Target {
public:
    void FUN_1421c9610(void* event);
};

extern void (StaticDispatchReceiver_142b1a210::*DAT_14657e958)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a210() {
    DAT_14657e958 = &StaticDispatchReceiver_142b1a210::FUN_1421c9610;
}
}   // namespace f4m_142b1a210

// @f4 0x142b1a240
namespace f4m_142b1a240 {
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
    void FUN_1421c9920();
};

extern void (PmfOwner::*DAT_14657e978)();

// stores a pointer to member
void FUN_142b1a240()
{
    DAT_14657e978 = &PmfOwner::FUN_1421c9920;
}
}   // namespace f4m_142b1a240

// @f4 0x142b1a270
namespace f4m_142b1a270 {
struct StaticDispatchReceiver_142b1a270State {};
struct StaticDispatchReceiver_142b1a270Target {};
class StaticDispatchReceiver_142b1a270 : public StaticDispatchReceiver_142b1a270State, public StaticDispatchReceiver_142b1a270Target {
public:
    void FUN_1421c9a10(void* event);
};

extern void (StaticDispatchReceiver_142b1a270::*DAT_14657e998)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a270() {
    DAT_14657e998 = &StaticDispatchReceiver_142b1a270::FUN_1421c9a10;
}
}   // namespace f4m_142b1a270

// @f4 0x142b1a2a0
namespace f4m_142b1a2a0 {
struct StaticDispatchReceiver_142b1a2a0State {};
struct StaticDispatchReceiver_142b1a2a0Target {};
class StaticDispatchReceiver_142b1a2a0 : public StaticDispatchReceiver_142b1a2a0State, public StaticDispatchReceiver_142b1a2a0Target {
public:
    void FUN_1421c9fa0(void* event);
};

extern void (StaticDispatchReceiver_142b1a2a0::*DAT_14657e9b8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a2a0() {
    DAT_14657e9b8 = &StaticDispatchReceiver_142b1a2a0::FUN_1421c9fa0;
}
}   // namespace f4m_142b1a2a0

// @f4 0x142b1a2d0
namespace f4m_142b1a2d0 {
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
    void FUN_1421ca220();
};

extern void (PmfOwner::*DAT_14657e9d8)();

// stores a pointer to member
void FUN_142b1a2d0()
{
    DAT_14657e9d8 = &PmfOwner::FUN_1421ca220;
}
}   // namespace f4m_142b1a2d0

// @f4 0x142b1a300
namespace f4m_142b1a300 {
struct StaticDispatchReceiver_142b1a300State {};
struct StaticDispatchReceiver_142b1a300Target {};
class StaticDispatchReceiver_142b1a300 : public StaticDispatchReceiver_142b1a300State, public StaticDispatchReceiver_142b1a300Target {
public:
    void FUN_1421c9590(void* event);
};

extern void (StaticDispatchReceiver_142b1a300::*DAT_14657e938)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a300() {
    DAT_14657e938 = &StaticDispatchReceiver_142b1a300::FUN_1421c9590;
}
}   // namespace f4m_142b1a300

// @f4 0x142b1a330
namespace f4m_142b1a330 {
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
    void FUN_1421cac90();
};

extern void (PmfOwner::*DAT_14657ea38)();

// stores a pointer to member
void FUN_142b1a330()
{
    DAT_14657ea38 = &PmfOwner::FUN_1421cac90;
}
}   // namespace f4m_142b1a330

// @f4 0x142b1a360
namespace f4m_142b1a360 {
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
    void FUN_1421cb470();
};

extern void (PmfOwner::*DAT_14657ea58)();

// stores a pointer to member
void FUN_142b1a360()
{
    DAT_14657ea58 = &PmfOwner::FUN_1421cb470;
}
}   // namespace f4m_142b1a360

// @f4 0x142b1a390
namespace f4m_142b1a390 {
struct StaticDispatchReceiver_142b1a390State {};
struct StaticDispatchReceiver_142b1a390Target {};
class StaticDispatchReceiver_142b1a390 : public StaticDispatchReceiver_142b1a390State, public StaticDispatchReceiver_142b1a390Target {
public:
    void FUN_1421cb4e0(void* event);
};

extern void (StaticDispatchReceiver_142b1a390::*DAT_14657ea78)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a390() {
    DAT_14657ea78 = &StaticDispatchReceiver_142b1a390::FUN_1421cb4e0;
}
}   // namespace f4m_142b1a390

// @f4 0x142b1a3c0
namespace f4m_142b1a3c0 {
struct StaticDispatchReceiver_142b1a3c0State {};
struct StaticDispatchReceiver_142b1a3c0Target {};
class StaticDispatchReceiver_142b1a3c0 : public StaticDispatchReceiver_142b1a3c0State, public StaticDispatchReceiver_142b1a3c0Target {
public:
    void FUN_1421cb540(void* event);
};

extern void (StaticDispatchReceiver_142b1a3c0::*DAT_14657ea98)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a3c0() {
    DAT_14657ea98 = &StaticDispatchReceiver_142b1a3c0::FUN_1421cb540;
}
}   // namespace f4m_142b1a3c0

// @f4 0x142b1a3f0
namespace f4m_142b1a3f0 {
struct StaticDispatchReceiver_142b1a3f0State {};
struct StaticDispatchReceiver_142b1a3f0Target {};
class StaticDispatchReceiver_142b1a3f0 : public StaticDispatchReceiver_142b1a3f0State, public StaticDispatchReceiver_142b1a3f0Target {
public:
    void FUN_1421ca8b0(void* event);
};

extern void (StaticDispatchReceiver_142b1a3f0::*DAT_14657e9f8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a3f0() {
    DAT_14657e9f8 = &StaticDispatchReceiver_142b1a3f0::FUN_1421ca8b0;
}
}   // namespace f4m_142b1a3f0

// @f4 0x142b1a420
namespace f4m_142b1a420 {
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
    void FUN_1421ca980();
};

extern void (PmfOwner::*DAT_14657ea18)();

// stores a pointer to member
void FUN_142b1a420()
{
    DAT_14657ea18 = &PmfOwner::FUN_1421ca980;
}
}   // namespace f4m_142b1a420

// @f4 0x142b1a450
namespace f4m_142b1a450 {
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
    void FUN_1421cb190();
};

extern void (PmfOwner::*DAT_14657eac8)();

// stores a pointer to member
void FUN_142b1a450()
{
    DAT_14657eac8 = &PmfOwner::FUN_1421cb190;
}
}   // namespace f4m_142b1a450

// @f4 0x142b1a480
namespace f4m_142b1a480 {
struct StaticDispatchReceiver_142b1a480State {};
struct StaticDispatchReceiver_142b1a480Target {};
class StaticDispatchReceiver_142b1a480 : public StaticDispatchReceiver_142b1a480State, public StaticDispatchReceiver_142b1a480Target {
public:
    void FUN_1421c9730(void* event);
};

extern void (StaticDispatchReceiver_142b1a480::*DAT_14657e478)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a480() {
    DAT_14657e478 = &StaticDispatchReceiver_142b1a480::FUN_1421c9730;
}
}   // namespace f4m_142b1a480

// @f4 0x142b1a4b0
namespace f4m_142b1a4b0 {
struct StaticDispatchReceiver_142b1a4b0State {};
struct StaticDispatchReceiver_142b1a4b0Target {};
class StaticDispatchReceiver_142b1a4b0 : public StaticDispatchReceiver_142b1a4b0State, public StaticDispatchReceiver_142b1a4b0Target {
public:
    void FUN_1421c9f40(void* event);
};

extern void (StaticDispatchReceiver_142b1a4b0::*DAT_14657e4a8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a4b0() {
    DAT_14657e4a8 = &StaticDispatchReceiver_142b1a4b0::FUN_1421c9f40;
}
}   // namespace f4m_142b1a4b0

// @f4 0x142b1a4e0
namespace f4m_142b1a4e0 {
struct StaticDispatchReceiver_142b1a4e0State {};
struct StaticDispatchReceiver_142b1a4e0Target {};
class StaticDispatchReceiver_142b1a4e0 : public StaticDispatchReceiver_142b1a4e0State, public StaticDispatchReceiver_142b1a4e0Target {
public:
    void FUN_1421caa60(void* event);
};

extern void (StaticDispatchReceiver_142b1a4e0::*DAT_14657e4c8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a4e0() {
    DAT_14657e4c8 = &StaticDispatchReceiver_142b1a4e0::FUN_1421caa60;
}
}   // namespace f4m_142b1a4e0

// @f4 0x142b1a510
namespace f4m_142b1a510 {
struct StaticDispatchReceiver_142b1a510State {};
struct StaticDispatchReceiver_142b1a510Target {};
class StaticDispatchReceiver_142b1a510 : public StaticDispatchReceiver_142b1a510State, public StaticDispatchReceiver_142b1a510Target {
public:
    void FUN_1421cab00(void* event);
};

extern void (StaticDispatchReceiver_142b1a510::*DAT_14657e4e8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a510() {
    DAT_14657e4e8 = &StaticDispatchReceiver_142b1a510::FUN_1421cab00;
}
}   // namespace f4m_142b1a510

// @f4 0x142b1a540
namespace f4m_142b1a540 {
struct StaticDispatchReceiver_142b1a540State {};
struct StaticDispatchReceiver_142b1a540Target {};
class StaticDispatchReceiver_142b1a540 : public StaticDispatchReceiver_142b1a540State, public StaticDispatchReceiver_142b1a540Target {
public:
    void FUN_1421c9760(void* event);
};

extern void (StaticDispatchReceiver_142b1a540::*DAT_14657e568)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a540() {
    DAT_14657e568 = &StaticDispatchReceiver_142b1a540::FUN_1421c9760;
}
}   // namespace f4m_142b1a540

// @f4 0x142b1a570
namespace f4m_142b1a570 {
struct StaticDispatchReceiver_142b1a570State {};
struct StaticDispatchReceiver_142b1a570Target {};
class StaticDispatchReceiver_142b1a570 : public StaticDispatchReceiver_142b1a570State, public StaticDispatchReceiver_142b1a570Target {
public:
    void FUN_1421c9f70(void* event);
};

extern void (StaticDispatchReceiver_142b1a570::*DAT_14657e588)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a570() {
    DAT_14657e588 = &StaticDispatchReceiver_142b1a570::FUN_1421c9f70;
}
}   // namespace f4m_142b1a570

// @f4 0x142b1a5a0
namespace f4m_142b1a5a0 {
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
    void FUN_1421ca280();
};

extern void (PmfOwner::*DAT_14657e598)();

// stores a pointer to member
void FUN_142b1a5a0()
{
    DAT_14657e598 = &PmfOwner::FUN_1421ca280;
}
}   // namespace f4m_142b1a5a0

// @f4 0x142b1a5d0
namespace f4m_142b1a5d0 {
struct StaticDispatchReceiver_142b1a5d0State {};
struct StaticDispatchReceiver_142b1a5d0Target {};
class StaticDispatchReceiver_142b1a5d0 : public StaticDispatchReceiver_142b1a5d0State, public StaticDispatchReceiver_142b1a5d0Target {
public:
    void FUN_1421caa90(void* event);
};

extern void (StaticDispatchReceiver_142b1a5d0::*DAT_14657e5b8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a5d0() {
    DAT_14657e5b8 = &StaticDispatchReceiver_142b1a5d0::FUN_1421caa90;
}
}   // namespace f4m_142b1a5d0

// @f4 0x142b1a600
namespace f4m_142b1a600 {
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
    void FUN_1421ca0b0();
};

extern void (PmfOwner::*DAT_14657e608)();

// stores a pointer to member
void FUN_142b1a600()
{
    DAT_14657e608 = &PmfOwner::FUN_1421ca0b0;
}
}   // namespace f4m_142b1a600

// @f4 0x142b1a630
namespace f4m_142b1a630 {
struct StaticDispatchReceiver_142b1a630State {};
struct StaticDispatchReceiver_142b1a630Target {};
class StaticDispatchReceiver_142b1a630 : public StaticDispatchReceiver_142b1a630State, public StaticDispatchReceiver_142b1a630Target {
public:
    void FUN_1421cae20(void* event);
};

extern void (StaticDispatchReceiver_142b1a630::*DAT_14657e628)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a630() {
    DAT_14657e628 = &StaticDispatchReceiver_142b1a630::FUN_1421cae20;
}
}   // namespace f4m_142b1a630

// @f4 0x142b1a660
namespace f4m_142b1a660 {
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
    void FUN_1421ca010();
};

extern void (PmfOwner::*DAT_14657e6a8)();

// stores a pointer to member
void FUN_142b1a660()
{
    DAT_14657e6a8 = &PmfOwner::FUN_1421ca010;
}
}   // namespace f4m_142b1a660

// @f4 0x142b1a690
namespace f4m_142b1a690 {
struct StaticDispatchReceiver_142b1a690State {};
struct StaticDispatchReceiver_142b1a690Target {};
class StaticDispatchReceiver_142b1a690 : public StaticDispatchReceiver_142b1a690State, public StaticDispatchReceiver_142b1a690Target {
public:
    void FUN_1421caac0(void* event);
};

extern void (StaticDispatchReceiver_142b1a690::*DAT_14657e6e8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a690() {
    DAT_14657e6e8 = &StaticDispatchReceiver_142b1a690::FUN_1421caac0;
}
}   // namespace f4m_142b1a690

// @f4 0x142b1a6c0
namespace f4m_142b1a6c0 {
struct StaticDispatchReceiver_142b1a6c0State {};
struct StaticDispatchReceiver_142b1a6c0Target {};
class StaticDispatchReceiver_142b1a6c0 : public StaticDispatchReceiver_142b1a6c0State, public StaticDispatchReceiver_142b1a6c0Target {
public:
    void FUN_1421cabf0(void* event);
};

extern void (StaticDispatchReceiver_142b1a6c0::*DAT_14657e838)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a6c0() {
    DAT_14657e838 = &StaticDispatchReceiver_142b1a6c0::FUN_1421cabf0;
}
}   // namespace f4m_142b1a6c0

// @f4 0x142b1a6f0
namespace f4m_142b1a6f0 {
struct StaticDispatchReceiver_142b1a6f0State {};
struct StaticDispatchReceiver_142b1a6f0Target {};
class StaticDispatchReceiver_142b1a6f0 : public StaticDispatchReceiver_142b1a6f0State, public StaticDispatchReceiver_142b1a6f0Target {
public:
    void FUN_1421cb5d0(void* event);
};

extern void (StaticDispatchReceiver_142b1a6f0::*DAT_14657e848)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a6f0() {
    DAT_14657e848 = &StaticDispatchReceiver_142b1a6f0::FUN_1421cb5d0;
}
}   // namespace f4m_142b1a6f0

// @f4 0x142b1a720
namespace f4m_142b1a720 {
struct StaticDispatchReceiver_142b1a720State {};
struct StaticDispatchReceiver_142b1a720Target {};
class StaticDispatchReceiver_142b1a720 : public StaticDispatchReceiver_142b1a720State, public StaticDispatchReceiver_142b1a720Target {
public:
    void FUN_1421cb5e0(void* event);
};

extern void (StaticDispatchReceiver_142b1a720::*DAT_14657e858)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a720() {
    DAT_14657e858 = &StaticDispatchReceiver_142b1a720::FUN_1421cb5e0;
}
}   // namespace f4m_142b1a720

// @f4 0x142b1a750
namespace f4m_142b1a750 {
struct StaticDispatchReceiver_142b1a750State {};
struct StaticDispatchReceiver_142b1a750Target {};
class StaticDispatchReceiver_142b1a750 : public StaticDispatchReceiver_142b1a750State, public StaticDispatchReceiver_142b1a750Target {
public:
    void FUN_1421cb600(void* event);
};

extern void (StaticDispatchReceiver_142b1a750::*DAT_14657e878)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a750() {
    DAT_14657e878 = &StaticDispatchReceiver_142b1a750::FUN_1421cb600;
}
}   // namespace f4m_142b1a750

// @f4 0x142b1a780
namespace f4m_142b1a780 {
struct StaticDispatchReceiver_142b1a780State {};
struct StaticDispatchReceiver_142b1a780Target {};
class StaticDispatchReceiver_142b1a780 : public StaticDispatchReceiver_142b1a780State, public StaticDispatchReceiver_142b1a780Target {
public:
    void FUN_1421cb610(void* event);
};

extern void (StaticDispatchReceiver_142b1a780::*DAT_14657e888)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a780() {
    DAT_14657e888 = &StaticDispatchReceiver_142b1a780::FUN_1421cb610;
}
}   // namespace f4m_142b1a780

// @f4 0x142b1a7b0
namespace f4m_142b1a7b0 {
struct StaticDispatchReceiver_142b1a7b0State {};
struct StaticDispatchReceiver_142b1a7b0Target {};
class StaticDispatchReceiver_142b1a7b0 : public StaticDispatchReceiver_142b1a7b0State, public StaticDispatchReceiver_142b1a7b0Target {
public:
    void FUN_1421cb620(void* event);
};

extern void (StaticDispatchReceiver_142b1a7b0::*DAT_14657e898)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a7b0() {
    DAT_14657e898 = &StaticDispatchReceiver_142b1a7b0::FUN_1421cb620;
}
}   // namespace f4m_142b1a7b0

// @f4 0x142b1a7e0
namespace f4m_142b1a7e0 {
struct StaticDispatchReceiver_142b1a7e0State {};
struct StaticDispatchReceiver_142b1a7e0Target {};
class StaticDispatchReceiver_142b1a7e0 : public StaticDispatchReceiver_142b1a7e0State, public StaticDispatchReceiver_142b1a7e0Target {
public:
    void FUN_1421cb640(void* event);
};

extern void (StaticDispatchReceiver_142b1a7e0::*DAT_14657e8b8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a7e0() {
    DAT_14657e8b8 = &StaticDispatchReceiver_142b1a7e0::FUN_1421cb640;
}
}   // namespace f4m_142b1a7e0

// @f4 0x142b1a810
namespace f4m_142b1a810 {
struct StaticDispatchReceiver_142b1a810State {};
struct StaticDispatchReceiver_142b1a810Target {};
class StaticDispatchReceiver_142b1a810 : public StaticDispatchReceiver_142b1a810State, public StaticDispatchReceiver_142b1a810Target {
public:
    void FUN_1421cb670(void* event);
};

extern void (StaticDispatchReceiver_142b1a810::*DAT_14657e8c8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a810() {
    DAT_14657e8c8 = &StaticDispatchReceiver_142b1a810::FUN_1421cb670;
}
}   // namespace f4m_142b1a810

// @f4 0x142b1a840
namespace f4m_142b1a840 {
struct StaticDispatchReceiver_142b1a840State {};
struct StaticDispatchReceiver_142b1a840Target {};
class StaticDispatchReceiver_142b1a840 : public StaticDispatchReceiver_142b1a840State, public StaticDispatchReceiver_142b1a840Target {
public:
    void FUN_1421cb6a0(void* event);
};

extern void (StaticDispatchReceiver_142b1a840::*DAT_14657e8d8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a840() {
    DAT_14657e8d8 = &StaticDispatchReceiver_142b1a840::FUN_1421cb6a0;
}
}   // namespace f4m_142b1a840

// @f4 0x142b1a870
namespace f4m_142b1a870 {
struct StaticDispatchReceiver_142b1a870State {};
struct StaticDispatchReceiver_142b1a870Target {};
class StaticDispatchReceiver_142b1a870 : public StaticDispatchReceiver_142b1a870State, public StaticDispatchReceiver_142b1a870Target {
public:
    void FUN_1421cb680(void* event);
};

extern void (StaticDispatchReceiver_142b1a870::*DAT_14657e8e8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a870() {
    DAT_14657e8e8 = &StaticDispatchReceiver_142b1a870::FUN_1421cb680;
}
}   // namespace f4m_142b1a870

// @f4 0x142b1a8a0
namespace f4m_142b1a8a0 {
struct StaticDispatchReceiver_142b1a8a0State {};
struct StaticDispatchReceiver_142b1a8a0Target {};
class StaticDispatchReceiver_142b1a8a0 : public StaticDispatchReceiver_142b1a8a0State, public StaticDispatchReceiver_142b1a8a0Target {
public:
    void FUN_1421cb690(void* event);
};

extern void (StaticDispatchReceiver_142b1a8a0::*DAT_14657e8f8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a8a0() {
    DAT_14657e8f8 = &StaticDispatchReceiver_142b1a8a0::FUN_1421cb690;
}
}   // namespace f4m_142b1a8a0

// @f4 0x142b1a8d0
namespace f4m_142b1a8d0 {
struct StaticDispatchReceiver_142b1a8d0State {};
struct StaticDispatchReceiver_142b1a8d0Target {};
class StaticDispatchReceiver_142b1a8d0 : public StaticDispatchReceiver_142b1a8d0State, public StaticDispatchReceiver_142b1a8d0Target {
public:
    void FUN_1421cb180(void* event);
};

extern void (StaticDispatchReceiver_142b1a8d0::*DAT_14657e728)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a8d0() {
    DAT_14657e728 = &StaticDispatchReceiver_142b1a8d0::FUN_1421cb180;
}
}   // namespace f4m_142b1a8d0

// @f4 0x142b1a900
namespace f4m_142b1a900 {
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
    void FUN_1421ca740();
};

extern void (PmfOwner::*DAT_14657e928)();

// stores a pointer to member
void FUN_142b1a900()
{
    DAT_14657e928 = &PmfOwner::FUN_1421ca740;
}
}   // namespace f4m_142b1a900

// @f4 0x142b1a930
namespace f4m_142b1a930 {
struct StaticDispatchReceiver_142b1a930State {};
struct StaticDispatchReceiver_142b1a930Target {};
class StaticDispatchReceiver_142b1a930 : public StaticDispatchReceiver_142b1a930State, public StaticDispatchReceiver_142b1a930Target {
public:
    void FUN_1421c95c0(void* event);
};

extern void (StaticDispatchReceiver_142b1a930::*DAT_14657e948)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a930() {
    DAT_14657e948 = &StaticDispatchReceiver_142b1a930::FUN_1421c95c0;
}
}   // namespace f4m_142b1a930

// @f4 0x142b1a960
namespace f4m_142b1a960 {
struct StaticDispatchReceiver_142b1a960State {};
struct StaticDispatchReceiver_142b1a960Target {};
class StaticDispatchReceiver_142b1a960 : public StaticDispatchReceiver_142b1a960State, public StaticDispatchReceiver_142b1a960Target {
public:
    void FUN_1421c9640(void* event);
};

extern void (StaticDispatchReceiver_142b1a960::*DAT_14657e968)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a960() {
    DAT_14657e968 = &StaticDispatchReceiver_142b1a960::FUN_1421c9640;
}
}   // namespace f4m_142b1a960

// @f4 0x142b1a990
namespace f4m_142b1a990 {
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
    void FUN_1421c9960();
};

extern void (PmfOwner::*DAT_14657e988)();

// stores a pointer to member
void FUN_142b1a990()
{
    DAT_14657e988 = &PmfOwner::FUN_1421c9960;
}
}   // namespace f4m_142b1a990

// @f4 0x142b1a9c0
namespace f4m_142b1a9c0 {
struct StaticDispatchReceiver_142b1a9c0State {};
struct StaticDispatchReceiver_142b1a9c0Target {};
class StaticDispatchReceiver_142b1a9c0 : public StaticDispatchReceiver_142b1a9c0State, public StaticDispatchReceiver_142b1a9c0Target {
public:
    void FUN_1421c9a20(void* event);
};

extern void (StaticDispatchReceiver_142b1a9c0::*DAT_14657e9a8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a9c0() {
    DAT_14657e9a8 = &StaticDispatchReceiver_142b1a9c0::FUN_1421c9a20;
}
}   // namespace f4m_142b1a9c0

// @f4 0x142b1a9f0
namespace f4m_142b1a9f0 {
struct StaticDispatchReceiver_142b1a9f0State {};
struct StaticDispatchReceiver_142b1a9f0Target {};
class StaticDispatchReceiver_142b1a9f0 : public StaticDispatchReceiver_142b1a9f0State, public StaticDispatchReceiver_142b1a9f0Target {
public:
    void FUN_1421c9fd0(void* event);
};

extern void (StaticDispatchReceiver_142b1a9f0::*DAT_14657e9c8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1a9f0() {
    DAT_14657e9c8 = &StaticDispatchReceiver_142b1a9f0::FUN_1421c9fd0;
}
}   // namespace f4m_142b1a9f0

// @f4 0x142b1aa20
namespace f4m_142b1aa20 {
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
    void FUN_1421cad10();
};

extern void (PmfOwner::*DAT_14657ea48)();

// stores a pointer to member
void FUN_142b1aa20()
{
    DAT_14657ea48 = &PmfOwner::FUN_1421cad10;
}
}   // namespace f4m_142b1aa20

// @f4 0x142b1aa50
namespace f4m_142b1aa50 {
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
    void FUN_1421cb4b0();
};

extern void (PmfOwner::*DAT_14657ea68)();

// stores a pointer to member
void FUN_142b1aa50()
{
    DAT_14657ea68 = &PmfOwner::FUN_1421cb4b0;
}
}   // namespace f4m_142b1aa50

// @f4 0x142b1aa80
namespace f4m_142b1aa80 {
struct StaticDispatchReceiver_142b1aa80State {};
struct StaticDispatchReceiver_142b1aa80Target {};
class StaticDispatchReceiver_142b1aa80 : public StaticDispatchReceiver_142b1aa80State, public StaticDispatchReceiver_142b1aa80Target {
public:
    void FUN_1421cb510(void* event);
};

extern void (StaticDispatchReceiver_142b1aa80::*DAT_14657ea88)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1aa80() {
    DAT_14657ea88 = &StaticDispatchReceiver_142b1aa80::FUN_1421cb510;
}
}   // namespace f4m_142b1aa80

// @f4 0x142b1aab0
namespace f4m_142b1aab0 {
struct StaticDispatchReceiver_142b1aab0State {};
struct StaticDispatchReceiver_142b1aab0Target {};
class StaticDispatchReceiver_142b1aab0 : public StaticDispatchReceiver_142b1aab0State, public StaticDispatchReceiver_142b1aab0Target {
public:
    void FUN_1421cb570(void* event);
};

extern void (StaticDispatchReceiver_142b1aab0::*DAT_14657eaa8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1aab0() {
    DAT_14657eaa8 = &StaticDispatchReceiver_142b1aab0::FUN_1421cb570;
}
}   // namespace f4m_142b1aab0

// @f4 0x142b1aae0
namespace f4m_142b1aae0 {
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
    void FUN_1421ca250();
};

extern void (PmfOwner::*DAT_14657e9e8)();

// stores a pointer to member
void FUN_142b1aae0()
{
    DAT_14657e9e8 = &PmfOwner::FUN_1421ca250;
}
}   // namespace f4m_142b1aae0

// @f4 0x142b1ab10
namespace f4m_142b1ab10 {
struct StaticDispatchReceiver_142b1ab10State {};
struct StaticDispatchReceiver_142b1ab10Target {};
class StaticDispatchReceiver_142b1ab10 : public StaticDispatchReceiver_142b1ab10State, public StaticDispatchReceiver_142b1ab10Target {
public:
    void FUN_1421ca8e0(void* event);
};

extern void (StaticDispatchReceiver_142b1ab10::*DAT_14657ea08)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ab10() {
    DAT_14657ea08 = &StaticDispatchReceiver_142b1ab10::FUN_1421ca8e0;
}
}   // namespace f4m_142b1ab10

// @f4 0x142b1ab40
namespace f4m_142b1ab40 {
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
    void FUN_1421ca9c0();
};

extern void (PmfOwner::*DAT_14657ea28)();

// stores a pointer to member
void FUN_142b1ab40()
{
    DAT_14657ea28 = &PmfOwner::FUN_1421ca9c0;
}
}   // namespace f4m_142b1ab40

// @f4 0x142b1ab70
namespace f4m_142b1ab70 {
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
    void FUN_1421c9a30();
};

extern void (PmfOwner::*DAT_14657eab8)();

// stores a pointer to member
void FUN_142b1ab70()
{
    DAT_14657eab8 = &PmfOwner::FUN_1421c9a30;
}
}   // namespace f4m_142b1ab70

// @f4 0x142b1aba0
namespace f4m_142b1aba0 {
struct StaticDispatchReceiver_142b1aba0State {};
struct StaticDispatchReceiver_142b1aba0Target {};
class StaticDispatchReceiver_142b1aba0 : public StaticDispatchReceiver_142b1aba0State, public StaticDispatchReceiver_142b1aba0Target {
public:
    void FUN_1421c9670(void* event);
};

extern void (StaticDispatchReceiver_142b1aba0::*DAT_14657e528)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1aba0() {
    DAT_14657e528 = &StaticDispatchReceiver_142b1aba0::FUN_1421c9670;
}
}   // namespace f4m_142b1aba0

// @f4 0x142b1abd0
namespace f4m_142b1abd0 {
struct StaticDispatchReceiver_142b1abd0State {};
struct StaticDispatchReceiver_142b1abd0Target {};
class StaticDispatchReceiver_142b1abd0 : public StaticDispatchReceiver_142b1abd0State, public StaticDispatchReceiver_142b1abd0Target {
public:
    void FUN_1421c9830(void* event);
};

extern void (StaticDispatchReceiver_142b1abd0::*DAT_14657e548)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1abd0() {
    DAT_14657e548 = &StaticDispatchReceiver_142b1abd0::FUN_1421c9830;
}
}   // namespace f4m_142b1abd0

// @f4 0x142b1ac00
namespace f4m_142b1ac00 {
struct StaticDispatchReceiver_142b1ac00State {};
struct StaticDispatchReceiver_142b1ac00Target {};
class StaticDispatchReceiver_142b1ac00 : public StaticDispatchReceiver_142b1ac00State, public StaticDispatchReceiver_142b1ac00Target {
public:
    void FUN_1421c9860(void* event);
};

extern void (StaticDispatchReceiver_142b1ac00::*DAT_14657e5f8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ac00() {
    DAT_14657e5f8 = &StaticDispatchReceiver_142b1ac00::FUN_1421c9860;
}
}   // namespace f4m_142b1ac00

// @f4 0x142b1ac30
namespace f4m_142b1ac30 {
struct StaticDispatchReceiver_142b1ac30State {};
struct StaticDispatchReceiver_142b1ac30Target {};
class StaticDispatchReceiver_142b1ac30 : public StaticDispatchReceiver_142b1ac30State, public StaticDispatchReceiver_142b1ac30Target {
public:
    void FUN_1421cadf0(void* event);
};

extern void (StaticDispatchReceiver_142b1ac30::*DAT_14657e618)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ac30() {
    DAT_14657e618 = &StaticDispatchReceiver_142b1ac30::FUN_1421cadf0;
}
}   // namespace f4m_142b1ac30

// @f4 0x142b1ac60
namespace f4m_142b1ac60 {
struct StaticDispatchReceiver_142b1ac60State {};
struct StaticDispatchReceiver_142b1ac60Target {};
class StaticDispatchReceiver_142b1ac60 : public StaticDispatchReceiver_142b1ac60State, public StaticDispatchReceiver_142b1ac60Target {
public:
    void FUN_1421cae50(void* event);
};

extern void (StaticDispatchReceiver_142b1ac60::*DAT_14657e638)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ac60() {
    DAT_14657e638 = &StaticDispatchReceiver_142b1ac60::FUN_1421cae50;
}
}   // namespace f4m_142b1ac60

// @f4 0x142b1ac90
namespace f4m_142b1ac90 {
struct StaticDispatchReceiver_142b1ac90State {};
struct StaticDispatchReceiver_142b1ac90Target {};
class StaticDispatchReceiver_142b1ac90 : public StaticDispatchReceiver_142b1ac90State, public StaticDispatchReceiver_142b1ac90Target {
public:
    void FUN_1421cab90(void* event);
};

extern void (StaticDispatchReceiver_142b1ac90::*DAT_14657e7c8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ac90() {
    DAT_14657e7c8 = &StaticDispatchReceiver_142b1ac90::FUN_1421cab90;
}
}   // namespace f4m_142b1ac90

// @f4 0x142b1acc0
namespace f4m_142b1acc0 {
struct StaticDispatchReceiver_142b1acc0State {};
struct StaticDispatchReceiver_142b1acc0Target {};
class StaticDispatchReceiver_142b1acc0 : public StaticDispatchReceiver_142b1acc0State, public StaticDispatchReceiver_142b1acc0Target {
public:
    void FUN_1421cb630(void* event);
};

extern void (StaticDispatchReceiver_142b1acc0::*DAT_14657e8a8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1acc0() {
    DAT_14657e8a8 = &StaticDispatchReceiver_142b1acc0::FUN_1421cb630;
}
}   // namespace f4m_142b1acc0

// @f4 0x142b1acf0
namespace f4m_142b1acf0 {
struct StaticDispatchReceiver_142b1acf0State {};
struct StaticDispatchReceiver_142b1acf0Target {};
class StaticDispatchReceiver_142b1acf0 : public StaticDispatchReceiver_142b1acf0State, public StaticDispatchReceiver_142b1acf0Target {
public:
    void FUN_1421c98a0(void* event);
};

extern void (StaticDispatchReceiver_142b1acf0::*DAT_14657e748)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1acf0() {
    DAT_14657e748 = &StaticDispatchReceiver_142b1acf0::FUN_1421c98a0;
}
}   // namespace f4m_142b1acf0

// @f4 0x142b1ad20
namespace f4m_142b1ad20 {
struct StaticDispatchReceiver_142b1ad20State {};
struct StaticDispatchReceiver_142b1ad20Target {};
class StaticDispatchReceiver_142b1ad20 : public StaticDispatchReceiver_142b1ad20State, public StaticDispatchReceiver_142b1ad20Target {
public:
    void FUN_1421c9560(void* event);
};

extern void (StaticDispatchReceiver_142b1ad20::*DAT_14657e518)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ad20() {
    DAT_14657e518 = &StaticDispatchReceiver_142b1ad20::FUN_1421c9560;
}
}   // namespace f4m_142b1ad20

// @f4 0x142b1ad50
namespace f4m_142b1ad50 {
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
    void FUN_1421ca2b0();
};

extern void (PmfOwner::*DAT_14657e648)();

// stores a pointer to member
void FUN_142b1ad50()
{
    DAT_14657e648 = &PmfOwner::FUN_1421ca2b0;
}
}   // namespace f4m_142b1ad50

// @f4 0x142b1ad80
namespace f4m_142b1ad80 {
struct StaticDispatchReceiver_142b1ad80State {};
struct StaticDispatchReceiver_142b1ad80Target {};
class StaticDispatchReceiver_142b1ad80 : public StaticDispatchReceiver_142b1ad80State, public StaticDispatchReceiver_142b1ad80Target {
public:
    void FUN_1421cab50(void* event);
};

extern void (StaticDispatchReceiver_142b1ad80::*DAT_14657e788)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ad80() {
    DAT_14657e788 = &StaticDispatchReceiver_142b1ad80::FUN_1421cab50;
}
}   // namespace f4m_142b1ad80

// @f4 0x142b1adb0
namespace f4m_142b1adb0 {
struct StaticDispatchReceiver_142b1adb0State {};
struct StaticDispatchReceiver_142b1adb0Target {};
class StaticDispatchReceiver_142b1adb0 : public StaticDispatchReceiver_142b1adb0State, public StaticDispatchReceiver_142b1adb0Target {
public:
    void FUN_1421cb5f0(void* event);
};

extern void (StaticDispatchReceiver_142b1adb0::*DAT_14657e868)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1adb0() {
    DAT_14657e868 = &StaticDispatchReceiver_142b1adb0::FUN_1421cb5f0;
}
}   // namespace f4m_142b1adb0

// @f4 0x142b1ade0
namespace f4m_142b1ade0 {
// A class with two bases, so its member pointers carry an adjustment.
struct BaseA142b1ade0 {
    int a;
};
struct BaseB142b1ade0 {
    int b;
};
struct Handler142b1ade0 : BaseA142b1ade0, BaseB142b1ade0 {
    void FUN_1421ca710();
};

// The global member-function pointer.
extern void (Handler142b1ade0::*DAT_14657e658)();

// Static initializer: point the global member-function pointer at FUN_1421ca710.
void FUN_142b1ade0()
{
    DAT_14657e658 = &Handler142b1ade0::FUN_1421ca710;
}
}   // namespace f4m_142b1ade0

// @f4 0x142b1ae10
namespace f4m_142b1ae10 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1421c9540();
};

extern void (Handler::*DAT_14657e908)();

void FUN_142b1ae10()
{
    DAT_14657e908 = &Handler::FUN_1421c9540;
}
}   // namespace f4m_142b1ae10

// @f4 0x142b1ae40
namespace f4m_142b1ae40 {
void FUN_142326510();

void FUN_142b1ae40(void)
{
    FUN_142326510();
    return;
}
}   // namespace f4m_142b1ae40

// @f4 0x142b1ae50
namespace f4m_142b1ae50 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1ae50()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1ae50

// @f4 0x142b1ae90
namespace f4m_142b1ae90 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1ae90()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1ae90

// @f4 0x142b1aed0
namespace f4m_142b1aed0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1aed0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1aed0

// @f4 0x142b1af10
namespace f4m_142b1af10 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1af10()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1af10

// @f4 0x142b1af50
namespace f4m_142b1af50 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1af50()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1af50

// @f4 0x142b1af90
namespace f4m_142b1af90 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1af90()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1af90

// @f4 0x142b1afd0
namespace f4m_142b1afd0 {
void FUN_142c01700();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b1afd0()
{
    FUN_142936bcc(FUN_142c01700);
}
}   // namespace f4m_142b1afd0

// @f4 0x142b1afe0
namespace f4m_142b1afe0 {
void FUN_142c01710();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b1afe0()
{
    FUN_142936bcc(FUN_142c01710);
}
}   // namespace f4m_142b1afe0

// @f4 0x142b1aff0
namespace f4m_142b1aff0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1aff0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1aff0
