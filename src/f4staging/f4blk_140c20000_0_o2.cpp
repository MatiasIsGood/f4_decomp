// src/f4staging/f4blk_140c20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140c20040
namespace f4m_140c20040 {
uint8_t FUN_140e352d0(char*, char*, uint32_t, char*, uint64_t);
void FUN_1402f7b50(void*, char*, uint32_t);
void FUN_140e1bcd0(char*, char*, void*, uint32_t, uint32_t, uint64_t, uint8_t, uint8_t, uint8_t, uint8_t, uint8_t);
extern char* DAT_1459d75c8;
extern char* DAT_1459dcbb0;
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c20040(char* arg0)
{
    struct Local60 {
        uint64_t f0;
        char* f8;
    };
    Local60 out1;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1B0));
    if (value1 != 0) {
        char* value2 = DAT_145aa4388;
        char* value3 = *reinterpret_cast<char**>((value2 + 0x300));
        uint8_t result4 = FUN_140e352d0(value3, value2, 0x2B, value1, 0x0);
        if (result4 == 0) {
            char* value5 = *reinterpret_cast<char**>((arg0 + 0x1B0));
            char* value6 = DAT_1459dcbb0;
            if (value5 != value6) {
                FUN_1402f7b50(&out1, value5, 0);
                char* value8 = DAT_145aa4388;
                char* value9 = DAT_1459d75c8;
                FUN_140e1bcd0(value9, value8, &out1, 0, 0x1, 0x0, 0x0, 0x1, 0x1, 0x0, 0x0);
                char* value11 = out1.f8;
                if (value11 != 0) {
                    long value12 = _InterlockedDecrement(reinterpret_cast<long*>((value11 + 0x8)));
                    if (value12 == 0) {
                        char* value13 = *reinterpret_cast<char**>(value11);
                        (*reinterpret_cast<void (***)(char*, uint32_t)>(value11))[0](value11, 1);
                    }
                }
            }
            *reinterpret_cast<char**>((arg0 + 0x1B0)) = 0;
        }
    }
}
}   // namespace f4m_140c20040

// @f4 0x140c20120
namespace f4m_140c20120 {
void FUN_14204bd30();

void FUN_140c20120(void)
{
    FUN_14204bd30();
    return;
}
}   // namespace f4m_140c20120

// @f4 0x140c20130
namespace f4m_140c20130 {
// The sub-object's vtable: slot 1 reports readiness.  src: reasoned name
struct SubVtbl {
    void* m_pad00;                       // +0x00
    bool (*slot1)(void* self);           // +0x08
};

// The sub-object at +0x38.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVTable;   // +0x00
};

// The pipboy manager object.  src: RTTI (PipboyManager)
struct PipboyManager {
    uint8_t m_pad00[0x38];
    SubObject m_kSub38;      // +0x38
    uint8_t m_pad40[0x17c];
    uint8_t m_ucField1bc;    // +0x1bc
};

// Tells whether the manager is ready or flagged.  src: RTTI (PipboyManager,
// virtual function slot 1)
//
// Keeping the readiness result in a local bool makes cl branch to the shared
// `mov al, 1` tail and compare the flag byte against al (known zero) with
// `cmp byte [rbx+0x1bc], al`.
bool FUN_140c20130(PipboyManager* self)
{
    SubObject* pSub = &self->m_kSub38;
    bool bReady = pSub->m_pVTable->slot1(pSub);

    if (!bReady && self->m_ucField1bc == 0)
        return false;

    return true;
}
}   // namespace f4m_140c20130

// @f4 0x140c20170
namespace f4m_140c20170 {
class Object_140c20170 {
public:
    virtual ~Object_140c20170();
    uint8_t pad08[0x1c];
    mutable int32_t handled;
    uint8_t pad28[0x8];
    int32_t idCode;
    uint8_t pad34[0x4];
};

// src: RTTI
class ThumbstickEvent : public Object_140c20170 {
public:
    float fXValue;
    float fYValue;
    int32_t ePrevDir;
    int32_t eCurrDir;
};

class EventSink_140c20170 {
public:
    virtual ~EventSink_140c20170();
};

class Object2_140c20170 {
public:
    virtual ~Object2_140c20170();
    virtual bool unk00(const Object_140c20170* apEvent);
    virtual void unk08(const void* apEvent);
    virtual void unk10(const void* apEvent);
    // src: PC_PDB_2019 0x14128b8b0
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    bool bInputEventHandlingEnabled;
};

class Object3_140c20170 : public Object2_140c20170 {
public:
    uint8_t pad10[0x130];
};

struct Point2_140c20170 {
    float x;
    float y;
    Point2_140c20170(float afX, float afY) : x(afX), y(afY) {}
    Point2_140c20170& operator=(const Point2_140c20170& aRhs)
    {
        x = aRhs.x;
        y = aRhs.y;
        return *this;
    }
};

// src: PC_PDB_2019 0x140c21580
class PipboyManager : public EventSink_140c20170, public Object2_140c20170 {
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    uint8_t pad18[0x14];
    Point2_140c20170 NewInput;
    uint8_t pad34[0xc];
    Object3_140c20170 _3DModelManager;
    uint8_t pad180[0x45];
    bool bPipboyExamineDirtyFlag;

protected:
    void SmoothInput();  // src: PC_PDB_2019 0x140c21580
    void SetInputGraphVariables();  // src: PC_PDB_2019 0x140c20fb0
};

// src: PC_PDB_2019 0x140c20170
void PipboyManager::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (_3DModelManager.unk00(apEvent)) {
        _3DModelManager.HandleEvent(apEvent);
        return;
    }
    if (apEvent->idCode == 12) {
        NewInput = Point2_140c20170(apEvent->fXValue, apEvent->fYValue);
        SmoothInput();
        SetInputGraphVariables();
        bPipboyExamineDirtyFlag = true;
        apEvent->handled = 2;
    }
}
}   // namespace f4m_140c20170

// @f4 0x140c203b0
namespace f4m_140c203b0 {
typedef uint64_t (*MemberCallback140c203b0_1d)(uint64_t);
typedef uint64_t (*MemberCallback140c203b0_3e)(uint64_t, uint64_t);

uint64_t FUN_140c203b0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    const uint64_t callResult291 = (*reinterpret_cast<const MemberCallback140c203b0_1d*>(value151 + 0x8))((arg1 + 0x38));
    if (!(static_cast<uint8_t>(callResult291) == 0)) {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
        return (*reinterpret_cast<const MemberCallback140c203b0_3e*>(value361 + 0x40))(arg1 + 0x38, arg2);
    } else {
        const uint8_t value661 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1bc);
        if (!(value661 == 0)) {
            *reinterpret_cast<uint32_t*>(arg2 + 0x24) = 2;
        }
        return callResult291;
    }
}
}   // namespace f4m_140c203b0

// @f4 0x140c205e0
namespace f4m_140c205e0 {
void FUN_140ae5bc0(void*, int);
void FUN_140ae5c10(void*);
void* FUN_140ae5ca0(void*);
void* FUN_14204bd30();

void FUN_140c205e0(void*, uint8_t value2)
{
    void* result = FUN_140ae5ca0(FUN_14204bd30());
    if (result != 0) {
        if (value2 != 0) {
            FUN_140ae5bc0(result, 0);
            return;
        }
        FUN_140ae5c10(result);
    }
}
}   // namespace f4m_140c205e0

// @f4 0x140c20630
namespace f4m_140c20630 {
uint64_t FUN_14204bd30();
uint64_t FUN_140ae5ca0(uint64_t);

uint64_t FUN_140c20630()
{
    const uint64_t callResult1 = FUN_14204bd30();
    const uint64_t callResult2 = FUN_140ae5ca0(callResult1);
    if (!(callResult2 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult2 + 0x4c);
        return static_cast<uint64_t>(static_cast<uint32_t>(value3));
    }
    return callResult2;
}
}   // namespace f4m_140c20630

// @f4 0x140c20660
namespace f4m_140c20660 {
// addr: 0x140c20660
// src: public symbol PC_PDB_2019 0x140c20660
// PipboyManager::Revert(BGSLoadGameBuffer*)

struct NiPoint2_140c20660
{
    float x;
    float y;

    NiPoint2_140c20660& operator=(const NiPoint2_140c20660& other)
    {
        x = other.x;
        y = other.y;
        return *this;
    }
};

extern NiPoint2_140c20660 DAT_143845a70;
extern uint32_t DAT_1438cce04;
extern uint32_t DAT_142c5c8e0;

struct BGSLoadGameBuffer_140c20660;

// BSTValueEventSource<IsPipboyActiveEvent>::SetValueIfDifferent, InventoryInterface::Handle::operator=
extern bool FUN_140c23040(void* self, const bool& value);
extern void* FUN_1401a34e0(void* self, const uint32_t& value);
class IsPipboyActiveEvent_140c20660;

template <class T>
class BSTValueEventSource_140c20660
{
public:
    bool SetValueIfDifferent(const bool& value)
    {
        return FUN_140c23040(this, value);
    }
    uint8_t pad00[0x18];
};

class InventoryInterface_140c20660
{
public:
    class Handle_140c20660
    {
    public:
        Handle_140c20660& operator=(const uint32_t& value)
        {
            return *static_cast<Handle_140c20660*>(FUN_1401a34e0(this, value));
        }
        uint32_t value;
    };
};

class PipboyManager_140c20660
{
public:
    void FUN_140c20660(BGSLoadGameBuffer_140c20660* buffer);

    uint8_t pad00[0x24];
    NiPoint2_140c20660 inputVector;
    NiPoint2_140c20660 newInput;
    uint8_t pad34[0x180 - 0x34];
    uint64_t field180;
    uint64_t field188;
    uint8_t pad190[0x1a8 - 0x190];
    uint32_t field1a8;
    uint8_t pad1ac[4];
    uint64_t field1b0;
    uint32_t field1b8;
    InventoryInterface_140c20660::Handle_140c20660 inspectHandle;
    uint32_t field1c0;
    uint32_t field1c4;
    BSTValueEventSource_140c20660<IsPipboyActiveEvent_140c20660> pipboyActive;
    uint16_t field1e0;
};

void PipboyManager_140c20660::FUN_140c20660(BGSLoadGameBuffer_140c20660* __formal)
{
    inputVector = DAT_143845a70;
    newInput = DAT_143845a70;
    field180 = 0;
    field188 = 0;
    field1a8 = 0;
    field1c4 = 0;
    bool active = false;
    pipboyActive.SetValueIfDifferent(active);
    field1e0 = 0;
    field1b0 = 0;
    field1b8 = DAT_1438cce04;
    inspectHandle = DAT_142c5c8e0;
    field1c0 = 0;
}
}   // namespace f4m_140c20660

// @f4 0x140c20720
namespace f4m_140c20720 {
struct PipBoyScreen;

int FUN_141b12de0(int arg0, int arg1);
void FUN_140c20840(PipBoyScreen* screen);
void FUN_140c208a0(PipBoyScreen* screen);
void FUN_140c20900(PipBoyScreen* screen);
void FUN_140c20960(PipBoyScreen* screen);
void FUN_1412be2b0(const char* name);
extern int DAT_143730fb8;
extern int DAT_143730fd0;

void FUN_140c20720(PipBoyScreen* screen, int mode)
{
    int value = FUN_141b12de0(0, 100);
    switch (mode) {
    case 0:
        FUN_140c20960(screen);
        break;
    case 1:
        if (value < DAT_143730fb8) {
            FUN_140c20900(screen);
        } else {
            FUN_140c208a0(screen);
        }
        FUN_1412be2b0("UIPipBoyScreenBurstStatic");
        break;
    case 2:
        if (value < DAT_143730fd0) {
            FUN_140c20960(screen);
        } else {
            FUN_140c20840(screen);
        }
        FUN_1412be2b0("UIPipBoyScreenBurstStatic");
        break;
    case 3:
        if (value < DAT_143730fb8) {
            FUN_140c20900(screen);
        }
        break;
    case 4:
        FUN_140c20960(screen);
        FUN_1412be2b0("UIPipBoyScreenBurstStatic");
        break;
    }
}
}   // namespace f4m_140c20720

// @f4 0x140c20840
namespace f4m_140c20840 {
extern "C" void* FUN_14204bd30();
extern "C" void* FUN_140ae5ca0(void* self);
extern "C" void* FUN_140ae6a40(void* self);

extern "C" float DAT_1437848f8;
extern "C" float DAT_143784910;

extern "C" void FUN_140c20840()
{
    void* obj = FUN_140ae5ca0(FUN_14204bd30());
    if (obj != nullptr) {
        float one = DAT_1437848f8;
        float four = DAT_143784910;
        void* result = FUN_140ae6a40(obj);
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x44) = one;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x48) = four;
    }
}
}   // namespace f4m_140c20840

// @f4 0x140c208a0
namespace f4m_140c208a0 {
extern "C" void* FUN_14204bd30();
extern "C" void* FUN_140ae5ca0(void* self);
extern "C" void* FUN_140ae6a40(void* self);

extern "C" float DAT_143784928;
extern "C" float DAT_143784940;

extern "C" void FUN_140c208a0()
{
    void* obj = FUN_140ae5ca0(FUN_14204bd30());
    if (obj != nullptr) {
        float one = DAT_143784928;
        float four = DAT_143784940;
        void* result = FUN_140ae6a40(obj);
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x44) = one;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x48) = four;
    }
}
}   // namespace f4m_140c208a0

// @f4 0x140c20900
namespace f4m_140c20900 {
extern "C" void* FUN_14204bd30();
extern "C" void* FUN_140ae5ca0(void* self);
extern "C" void* FUN_140ae6a40(void* self);
extern "C" float DAT_143784a60;
extern "C" float DAT_143784a78;

struct Cls_140c20900 {
    uint8_t unk00[0x4c];
    uint32_t u4c;
    uint8_t unk50[0xc];
    float f5c;
    float f60;
};

extern "C" void FUN_140c20900()
{
    void* a = FUN_14204bd30();
    void* b = FUN_140ae5ca0(a);
    if (b != nullptr) {
        float f6 = DAT_143784a60;
        float f7 = DAT_143784a78;
        Cls_140c20900* c = static_cast<Cls_140c20900*>(FUN_140ae6a40(b));
        c->f5c = f6;
        c->f60 = f7;
        c->u4c = 0;
    }
}
}   // namespace f4m_140c20900

// @f4 0x140c20960
namespace f4m_140c20960 {
extern "C" void* FUN_14204bd30();
extern "C" void* FUN_140ae5ca0(void* self);
extern "C" void* FUN_140ae6a40(void* self);
extern "C" float DAT_143784aa8;
extern "C" float DAT_143784a90;

extern "C" void FUN_140c20960()
{
    void* a = FUN_14204bd30();
    void* b = FUN_140ae5ca0(a);
    if (b != nullptr) {
        float f6 = DAT_143784aa8;
        float f7 = DAT_143784a90;
        void* c = FUN_140ae6a40(b);
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(c) + 0x58) = f6;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(c) + 0x64) = f7;
    }
}
}   // namespace f4m_140c20960

// @f4 0x140c209c0
namespace f4m_140c209c0 {
char* FUN_14204bd30();
char* FUN_140ae5ca0(char*);
char* FUN_140ae6a40(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c209c0()
{
    char* result1 = FUN_14204bd30();
    char* result2 = FUN_140ae5ca0(result1);
    if (result2 != 0) {
        char* result3 = FUN_140ae6a40(result2);
        *reinterpret_cast<uint32_t*>((result3 + 0x50)) = 0;
    }
}
}   // namespace f4m_140c209c0

// @f4 0x140c209f0
namespace f4m_140c209f0 {
char* FUN_14204bd30();
char* FUN_140ae5ca0(char*);
char* FUN_140ae6a40(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c209f0()
{
    char* result1 = FUN_14204bd30();
    char* result2 = FUN_140ae5ca0(result1);
    if (result2 != 0) {
        char* result3 = FUN_140ae6a40(result2);
        *reinterpret_cast<uint32_t*>((result3 + 0x54)) = 0;
    }
}
}   // namespace f4m_140c209f0
