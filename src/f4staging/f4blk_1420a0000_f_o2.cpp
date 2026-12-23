// src/f4staging/f4blk_1420a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <type_traits>

// @f4 0x1420af0d0
namespace f4m_1420af0d0 {
// Largest value that fits a 32-bit vector index.
extern const double DAT_142d20df0;

struct CheckResult_1420af0d0
{
    bool Result;
};

union ValueData_1420af0d0
{
    int AsInt;
    double AsNumber;
    void* AsString;
};

struct MultinameValue_1420af0d0
{
    int Flags;
    unsigned int Unused04;
    unsigned __int64 Unused08;
    ValueData_1420af0d0 Data;
    unsigned __int64 Unused18;
};

struct Multiname_1420af0d0
{
    unsigned int Kind;
    unsigned int Unused04;
    unsigned __int64 Object;
    MultinameValue_1420af0d0 Name;
};

extern CheckResult_1420af0d0* FUN_1420af190(CheckResult_1420af0d0* result, void* str, unsigned long& ind);
extern double FUN_14293764e(double value, double* intPart);

// src: PC_PDB_2019 0x1420af0d0  Scaleform::GFx::AS3::GetVectorInd
CheckResult_1420af0d0* FUN_1420af0d0(CheckResult_1420af0d0* result, const Multiname_1420af0d0* prop_name, unsigned long& ind)
{
    bool ok = false;
    CheckResult_1420af0d0 nested;
    int value;
    double number;

    switch (prop_name->Name.Flags & 0x1f)
    {
    case 2:
        value = prop_name->Name.Data.AsInt;
        if (value < 0)
            break;
        ind = value;
        ok = true;
        break;
    case 3:
        value = prop_name->Name.Data.AsInt;
        ind = value;
        ok = true;
        break;
    case 4:
        {
            number = prop_name->Name.Data.AsNumber;
            if (number >= 0.0)
            {
                double whole;
                if (FUN_14293764e(number, &whole) == 0.0)
                {
                    if (number <= DAT_142d20df0)
                    {
                        ind = (unsigned long)(__int64)number;
                        ok = true;
                    }
                }
            }
        }
        break;
    case 10:
        ok = FUN_1420af190(&nested, prop_name->Name.Data.AsString, ind)->Result;
        break;
    default:
        break;
    }

    result->Result = ok;
    return result;
}
}   // namespace f4m_1420af0d0

// @f4 0x1420af190
namespace f4m_1420af190 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3 {

struct CheckResult { bool Result; CheckResult(bool r) : Result(r) {} };

extern "C" double FUN_142936e90(const char* s, char** end);

// src: PC_PDB_2019 0x1420af190
CheckResult GetVectorInd(ASStringNode* sn, unsigned long& ind)
{
    bool ok = false;
    if (sn && sn->Size)
    {
        const char* p = sn->pData;
        unsigned int size = sn->Size;
        if ((unsigned char)(p[0] - '0') <= 9)
        {
            bool valid = true;
            for (unsigned int i = 1; i < size; ++i)
            {
                char c = p[i];
                if ((unsigned char)(c - '0') > 9)
                {
                    if (c != '.')
                    {
                        valid = false;
                        break;
                    }
                    for (unsigned int j = i + 1; j < size; ++j)
                    {
                        if (p[j] != '0')
                        {
                            valid = false;
                            break;
                        }
                    }
                    break;
                }
            }
            if (valid)
            {
            char* end;
            double d = FUN_142936e90(p, &end);
            if (d <= 4294967295.0)
            {
                ind = (unsigned long)d;
                ok = true;
            }
            }
        }
    }
    return CheckResult(ok);
}

}}}
}   // namespace f4m_1420af190

// @f4 0x1420af290
namespace f4m_1420af290 {
struct UnkObject_1420af290 {
    uint8_t unk00[0x6a];
    uint16_t flags;                 
};

uint32_t FUN_1420af290(const UnkObject_1420af290* obj)
{
    return (obj->flags >> 14) & 1;
}
}   // namespace f4m_1420af290

// @f4 0x1420af2a0
namespace f4m_1420af2a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x270];
    void* m270; // +0x270
};


void* FUN_1420af2a0(Object* apArg1)
{
    return apArg1->m20->m28->m28->m270;
}
}   // namespace f4m_1420af2a0

// @f4 0x1420af2c0
namespace f4m_1420af2c0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class GASRefCountBase;

class Value
{
public:
    GASRefCountBase* GetWeakBase() const;

    unsigned long Flags;                    // +0x00
    unsigned int m_pad_0004;                // +0x04
    unsigned __int64 Bonus;                 // +0x08
    GASRefCountBase* pObject;               // +0x10
    GASRefCountBase* pWeakProxy;            // +0x18
};

// src: PC_PDB_2019 0x1420af2c0
GASRefCountBase* Value::GetWeakBase() const
{
    switch (static_cast<int>(Flags & 0x1F))
    {
    case 0xB:
        return pObject;
    case 0x10:
    case 0x11:
        return pWeakProxy;
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
        return pObject;
    default:
        return nullptr;
    }
}
}
}
}
}   // namespace f4m_1420af2c0

// @f4 0x1420af2f0
namespace f4m_1420af2f0 {
// src: PC_PDB_2019 0x1420af2f0
namespace Scaleform {
namespace GFx {
class MouseState {
public:
    int GetWheelDelta() const;
};
}
}

int Scaleform::GFx::MouseState::GetWheelDelta() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x48);
}
}   // namespace f4m_1420af2f0

// @f4 0x1420af300
namespace f4m_1420af300 {
struct UnkObject_1420af300 {
    uint32_t flags;  
};

uint32_t FUN_1420af300(UnkObject_1420af300* obj)
{
    return (obj->flags >> 8) & 1;
}
}   // namespace f4m_1420af300

// @f4 0x1420af310
namespace f4m_1420af310 {
namespace Scaleform {
namespace Render {

template <typename T>
struct Matrix2x4Data {
    T m00;
    T m01;
    T m02;
    T m03;
    T m10;
    T m11;
    T m12;
    T m13;
};

template <typename T>
struct Matrix2x4 : Matrix2x4Data<T> {
};

} // namespace Render

namespace GFx {

struct DisplayObjectBase {
    Scaleform::Render::Matrix2x4<float> GetWorldMatrix() const;
};

} // namespace GFx
} // namespace Scaleform

void FUN_1421e6a90(void* self, Scaleform::Render::Matrix2x4<float>* matrix);

// src: PC_PDB_2019 0x1420af310
Scaleform::Render::Matrix2x4<float> Scaleform::GFx::DisplayObjectBase::GetWorldMatrix() const
{
    Scaleform::Render::Matrix2x4<float> matrix;
    matrix.m00 = 1.0f;
    matrix.m01 = 0.0f;
    matrix.m02 = 0.0f;
    matrix.m03 = 0.0f;
    matrix.m10 = 0.0f;
    matrix.m11 = 1.0f;
    matrix.m12 = 0.0f;
    matrix.m13 = 0.0f;
    FUN_1421e6a90((void*)this, &matrix);
    return matrix;
}
}   // namespace f4m_1420af310

// @f4 0x1420af610
namespace f4m_1420af610 {
// src: PC_PDB_2019 0x1420af610

namespace Scaleform { namespace GFx {

class MovieImpl;

namespace AS3 {

class FrameCounter
{
public:
    void QueueFrameActions();
};

// The object that owns the frame counter (offset 0x118).
struct FrameOwner
{
    int unk000, unk004, unk008, unk00c;
    int unk010, unk014, unk018, unk01c;
    int unk020, unk024, unk028, unk02c;
    int unk030, unk034, unk038, unk03c;
    int unk040, unk044, unk048, unk04c;
    int unk050, unk054, unk058, unk05c;
    int unk060, unk064, unk068, unk06c;
    int unk070, unk074, unk078, unk07c;
    int unk080, unk084, unk088, unk08c;
    int unk090, unk094, unk098, unk09c;
    int unk0a0, unk0a4, unk0a8, unk0ac;
    int unk0b0, unk0b4, unk0b8, unk0bc;
    int unk0c0, unk0c4, unk0c8, unk0cc;
    int unk0d0, unk0d4, unk0d8, unk0dc;
    int unk0e0, unk0e4, unk0e8, unk0ec;
    int unk0f0, unk0f4, unk0f8, unk0fc;
    int unk100, unk104, unk108, unk10c;
    int unk110, unk114;
    FrameCounter* pFrameCounter;   // +0x118
};

class MovieRoot
{
public:
    enum ActionLevel
    {
        ActionLevel_Queue = 0,
        ActionLevel_Base = 1,
        ActionLevel_Clip = 3
    };

    void ExecuteActionQueue(ActionLevel level);

    int unk000, unk004, unk008, unk00c;
    int unk010, unk014, unk018, unk01c;
    int unk020, unk024, unk028, unk02c;
    int unk030, unk034, unk038, unk03c;
    int unk040, unk044, unk048, unk04c;
    int unk050, unk054, unk058, unk05c;
    int unk060, unk064, unk068, unk06c;
    int unk070, unk074, unk078, unk07c;
    int unk080, unk084, unk088, unk08c;
    int unk090, unk094, unk098, unk09c;
    int unk0a0, unk0a4, unk0a8, unk0ac;
    int unk0b0, unk0b4, unk0b8, unk0bc;
    int unk0c0, unk0c4, unk0c8, unk0cc;
    int unk0d0, unk0d4, unk0d8, unk0dc;
    int unk0e0, unk0e4, unk0e8, unk0ec;
    int unk0f0, unk0f4, unk0f8, unk0fc;
    int unk100, unk104, unk108, unk10c;
    int unk110, unk114, unk118, unk11c;
    int unk120, unk124, unk128, unk12c;
    int unk130, unk134, unk138, unk13c;
    int unk140, unk144, unk148, unk14c;
    int unk150, unk154;
    FrameOwner* pFrameOwner;   // +0x158
};

}   // namespace AS3

// The slot of a GFx value that refers to a display object.
struct ValueInfo
{
    int unk00, unk04, unk08, unk0c;
    int unk10, unk14, unk18, unk1c;
    int unk20, unk24, unk28, unk2c;
    int unk30, unk34, unk38, unk3c;
    int unk40, unk44, unk48, unk4c;
    int unk50, unk54, unk58, unk5c;
    int unk60, unk64, unk68, unk6c;
    unsigned char unk70;
    char unk71, unk72, unk73, unk74, unk75, unk76, unk77;
    int unk78;
};

struct ValueData
{
    int unk00, unk04, unk08, unk0c;
    int unk10, unk14, unk18, unk1c;
    int unk20, unk24;
    ValueInfo* pInfo;      // +0x28
    int unk30, unk34, unk38, unk3c;
    int unk40, unk44, unk48, unk4c;
    int unk50, unk54, unk58, unk5c;
    void* pDisplay;        // +0x60
};

// The display object a value refers to: its vtable slots and the flags word.
class DisplayObject
{
public:
    virtual void unk000();
    virtual void unk001();
    virtual void unk002();
    virtual void unk003();
    virtual void unk004();
    virtual void unk005();
    virtual void unk006();
    virtual void unk007();
    virtual void unk008();
    virtual void unk009();
    virtual void unk010();
    virtual void unk011();
    virtual void unk012();
    virtual void unk013();
    virtual void unk014();
    virtual void unk015();
    virtual void unk016();
    virtual void unk017();
    virtual void unk018();
    virtual void unk019();
    virtual void unk020();
    virtual void unk021();
    virtual void unk022();
    virtual void unk023();
    virtual void unk024();
    virtual void unk025();
    virtual void unk026();
    virtual void unk027();
    virtual void unk028();
    virtual void unk029();
    virtual void unk030();
    virtual void unk031();
    virtual void unk032();
    virtual void unk033();
    virtual void unk034();
    virtual void unk035();
    virtual void unk036();
    virtual void unk037();
    virtual void unk038();
    virtual void unk039();
    virtual void unk040();
    virtual void unk041();
    virtual void unk042();
    virtual void unk043();
    virtual void unk044();
    virtual void unk045();
    virtual void unk046();
    virtual void unk047();
    virtual void unk048();
    virtual void unk049();
    virtual void unk050();
    virtual void unk051();
    virtual void unk052();
    virtual void unk053();
    virtual void unk054();
    virtual void unk055();
    virtual void unk056();
    virtual void unk057();
    virtual void unk058();
    virtual void unk059();
    virtual void unk060();
    virtual void unk061();
    virtual void unk062();
    virtual void unk063();
    virtual void unk064();
    virtual void unk065();
    virtual void unk066();
    virtual void unk067();
    virtual void unk068();
    virtual void unk069();
    virtual void unk070();
    virtual void unk071();
    virtual void unk072();
    virtual void unk073();
    virtual void unk074();
    virtual void unk075();
    virtual void unk076();
    virtual void unk077();
    virtual void unk078();
    virtual void unk079();
    virtual void unk080();
    virtual void unk081();
    virtual void unk082();
    virtual void unk083();
    virtual void unk084();
    virtual void unk085();
    virtual void unk086();
    virtual void unk087();
    virtual void unk088();
    virtual void unk089();
    virtual void unk090();
    virtual void unk091();
    virtual void unk092();
    virtual void unk093();
    virtual void unk094();
    virtual void unk095();
    virtual void unk096();
    virtual void unk097();
    virtual void unk098();
    virtual void unk099();
    virtual void unk100();
    virtual void unk101();
    virtual void unk102();
    virtual void unk103();
    virtual void unk104();
    virtual void unk105();
    virtual void unk106();
    virtual void unk107();
    virtual void unk108();
    virtual void unk109();
    virtual void GotoFrame(int frame);
    virtual void unk111();
    virtual void unk112();
    virtual void unk113();
    virtual void SetPlaying(int play);

    int unk08, unk0c, unk10, unk14;
    int unk18, unk1c, unk20, unk24;
    int unk28, unk2c, unk30, unk34;
    int unk38, unk3c, unk40, unk44;
    int unk48, unk4c, unk50, unk54;
    int unk58, unk5c, unk60, unk64;
    short unk68;
    unsigned short unk6a;
};

class MovieImpl
{
public:
    int unk00, unk04, unk08, unk0c;
    int unk10, unk14;
    AS3::MovieRoot* pMovieRoot;   // +0x18
};

namespace Value {

class ObjectInterface
{
public:
    virtual void unk00();
    MovieImpl* pMovieRoot;    // +0x08

    bool GotoAndPlay(void* pdata, unsigned int frame, bool stop);
};

bool ObjectInterface::GotoAndPlay(void* pdata, unsigned int frame, bool stop)
{
    AS3::MovieRoot* pRoot = pMovieRoot->pMovieRoot;
    ValueData* pData = (ValueData*)pdata;
    ValueInfo* pInfo = pData->pInfo;

    // Only values that wrap a live display object can be moved.
    bool isObject = ((pInfo->unk70 >> 5) & 1) == 0;
    if ((unsigned)(pInfo->unk78 - 17) >= 12 || !isObject)
        return false;

    DisplayObject* pObject = (DisplayObject*)pData->pDisplay;
    bool canPlay = ((pObject->unk6a >> 10) & 1) != 0;
    if (!canPlay)
        return false;

    pObject->GotoFrame((int)frame - 1);
    pObject->SetPlaying(stop ? 1 : 0);

    pRoot->pFrameOwner->pFrameCounter->QueueFrameActions();
    pRoot->ExecuteActionQueue(AS3::MovieRoot::ActionLevel_Queue);
    pRoot->ExecuteActionQueue(AS3::MovieRoot::ActionLevel_Base);
    pRoot->ExecuteActionQueue(AS3::MovieRoot::ActionLevel_Clip);
    return true;
}

}
}}
}   // namespace f4m_1420af610

// @f4 0x1420af6f0
namespace f4m_1420af6f0 {
struct FrameCounterHolder_1420af6f0
{
    uint8_t unk00[0x118];                    
    void* frameCounter;                      
};

struct MovieRoot_1420af6f0
{
    uint8_t unk00[0x158];                    
    FrameCounterHolder_1420af6f0* holder;    
};

struct MovieImpl_1420af6f0
{
    uint8_t unk00[0x18];                     
    MovieRoot_1420af6f0* pRoot;              
};

struct ObjectInterface_1420af6f0
{
    void* unk00;                             
    MovieImpl_1420af6f0* pMovieRoot;         
};

struct State_1420af6f0
{
    uint8_t unk00[0x70];                     
    uint8_t flags;                           
    uint8_t unk71[7];                        
    int32_t type;                            
};

struct DisplayObject_1420af6f0
{
    void** vtbl;                             
    uint8_t unk08[0x62];                     
    uint16_t flags;                          
};

struct PData_1420af6f0
{
    uint8_t unk00[0x28];                     
    State_1420af6f0* state;                  
    uint8_t unk30[0x30];                     
    DisplayObject_1420af6f0* display;        
};

typedef bool (*ResolveFrameFn_1420af6f0)(DisplayObject_1420af6f0* self, void* frame, uint32_t* frameNum, bool advance);
typedef void (*GotoFrameFn_1420af6f0)(DisplayObject_1420af6f0* self, uint32_t frameNum);
typedef void (*SetPlayStateFn_1420af6f0)(DisplayObject_1420af6f0* self, int stop);

extern "C" void FUN_1420c34e0(void* frameCounter);
extern "C" void FUN_142093d60(MovieRoot_1420af6f0* root, uint32_t level);

// src: PC_PDB_2019 0x1420af6f0
bool FUN_1420af6f0(ObjectInterface_1420af6f0* object, PData_1420af6f0* pdata, void* frame, bool stop)
{
    MovieImpl_1420af6f0* movie = object->pMovieRoot;
    uint32_t type = (uint32_t)pdata->state->type;
    MovieRoot_1420af6f0* root = movie->pRoot;
    if ((uint32_t)(type - 0x11) < 0xc)
    {
        uint8_t flagBits = pdata->state->flags;
        uint8_t shifted = flagBits >> 5;
        uint8_t inverted = ~shifted;
        if ((inverted & 1) != 0)
        {
            DisplayObject_1420af6f0* display = pdata->display;
            uint16_t displayFlags = display->flags;
            uint8_t bitFlags = (uint8_t)(displayFlags >> 10);
            if ((bitFlags & 1) != 0)
            {
                uint32_t frameNum;
                if (((ResolveFrameFn_1420af6f0)display->vtbl[0x360 / 8])(display, frame, &frameNum, true))
                {
                    ((GotoFrameFn_1420af6f0)display->vtbl[0x370 / 8])(display, frameNum);
                    ((SetPlayStateFn_1420af6f0)display->vtbl[0x390 / 8])(display, stop != 0);
                    FUN_1420c34e0(root->holder->frameCounter);
                    FUN_142093d60(root, 0);
                    FUN_142093d60(root, 1);
                    FUN_142093d60(root, 3);
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_1420af6f0

// @f4 0x1420af7f0
namespace f4m_1420af7f0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420af7f0() {
}
}   // namespace f4m_1420af7f0

// @f4 0x1420af800
namespace f4m_1420af800 {
struct GotoFrameTarget
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
};

struct StageObject
{
    uint8_t unknown000[0x110];
    GotoFrameTarget* target;
};

void FUN_1420af800(StageObject* object, unsigned int frame)
{
    GotoFrameTarget* target = object->target;
    if (target != NULL)
        target->unknown370();
}
}   // namespace f4m_1420af800

// @f4 0x1420af820
namespace f4m_1420af820 {
struct CheckResult
{
    unsigned char m0;
    CheckResult() {}
};

CheckResult FUN_142078dc0(int* val_res, void* l, void* r);

CheckResult FUN_1420af820(bool& result, void* l, void* r)
{
    CheckResult res;
    int val_res = 0;
    res = FUN_142078dc0(&val_res, r, l);
    result = val_res == 1;
    return res;
}
}   // namespace f4m_1420af820

// @f4 0x1420af870
namespace f4m_1420af870 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

Object* FUN_142078dc0(void*, void*);

void* FUN_1420af870(Object3* apArg1, Object2* apArg2)
{
    int tmp;
    char tmp2;
    tmp = 0;
    int value = (FUN_142078dc0(&tmp2, &tmp))->m0;
    apArg2->m0 = (tmp == 2);
    apArg1->m0 = value;
    return apArg1;
}
}   // namespace f4m_1420af870

// @f4 0x1420af9d0
namespace f4m_1420af9d0 {
// src: reasoned
struct PoolEntry_1420af9d0 {
    char pad[0xa];
    unsigned short flags;
};

bool FUN_1420af9d0(char* self)
{
    char* p = *(char**)(self + 0x48);
    if (p) {
        char* page = (char*)((unsigned long long)p & 0xfffffffffffff000ULL);
        long long idx = (p - page - 0x38) / 0x38;
        char* table = *(char**)(page + 0x20);
        PoolEntry_1420af9d0** slots = (PoolEntry_1420af9d0**)(table + 0x28);
        PoolEntry_1420af9d0* e = slots[(unsigned)idx];
        if (((unsigned char)(e->flags >> 9)) & 1) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1420af9d0

// @f4 0x1420afa30
namespace f4m_1420afa30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct AvmDisplayObj
{
    uint8_t unknown000[0x8];
    void* pAS3CollectiblePtr;
    void* pAS3RawPtr;
};

bool FUN_1420afa30(const AvmDisplayObj* object)
{
    return object->pAS3RawPtr != nullptr || object->pAS3CollectiblePtr != nullptr;
}
}   // namespace f4m_1420afa30

// @f4 0x1420afa50
namespace f4m_1420afa50 {
struct Object;

struct Object
{
    uint8_t pad0[0x6d];
    unsigned char m6d; // +0x6d
};


bool FUN_1420afa50(Object* apArg1)
{
    return (apArg1->m6d != 0);
}
}   // namespace f4m_1420afa50

// @f4 0x1420afa60
namespace f4m_1420afa60 {
struct UnkObject_1420afa60 {
    uint8_t unk00[0x62];
    uint16_t flags;                 
};

uint32_t FUN_1420afa60(const UnkObject_1420afa60* obj)
{
    return (obj->flags >> 7) & 1;
}
}   // namespace f4m_1420afa60

// @f4 0x1420afa70
namespace f4m_1420afa70 {
// src: PC_PDB_2019 0x1420afa70

namespace Scaleform
{
    namespace GFx
    {
        // The packed flags of a character position record.
        class CharPosInfoFlags
        {
        public:
            bool HasBlendMode() const;

            unsigned short Flags;
        };

        // src: PC_PDB_2019 0x1420afa70
        bool CharPosInfoFlags::HasBlendMode() const
        {
            return ((Flags >> 7) & 1) != 0;
        }
    }
}
}   // namespace f4m_1420afa70

// @f4 0x1420afa80
namespace f4m_1420afa80 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


bool FUN_1420afa80(Object* apArg1)
{
    return (apArg1->m20 != 0);
}
}   // namespace f4m_1420afa80

// @f4 0x1420afa90
namespace f4m_1420afa90 {
struct UnkObject_1420afa90 {
    uint8_t unk00[0x62];
    uint16_t unk62;
};

uint32_t FUN_1420afa90(const UnkObject_1420afa90* obj)
{
    return (obj->unk62 >> 8) & 1;
}
}   // namespace f4m_1420afa90

// @f4 0x1420afaa0
namespace f4m_1420afaa0 {
struct UnkObject_1420afaa0 {
    uint16_t flags;                 
};

uint32_t FUN_1420afaa0(const UnkObject_1420afaa0* obj)
{
    return (obj->flags >> 8) & 1;
}
}   // namespace f4m_1420afaa0

// @f4 0x1420afab0
namespace f4m_1420afab0 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};


bool FUN_1420afab0(Object* apArg1)
{
    return (apArg1->m88 != 0);
}
}   // namespace f4m_1420afab0

// @f4 0x1420afac0
namespace f4m_1420afac0 {
// src: PC_PDB_2019 0x1420afac0

namespace Scaleform
{
    namespace GFx
    {
        // The packed flags of a character position record.
        class CharPosInfoFlags
        {
        public:
            unsigned short Flags;
        };

        // The placement record of one character; its flags word sits at 0x62.
        class CharPosInfo
        {
        public:
            bool HasCxform() const;

        private:
            uint8_t m_reserved[0x62];
            CharPosInfoFlags Flags;
        };

        // src: PC_PDB_2019 0x1420afac0
        bool CharPosInfo::HasCxform() const
        {
            return ((Flags.Flags >> 3) & 1) != 0;
        }
    }
}
}   // namespace f4m_1420afac0

// @f4 0x1420afad0
namespace f4m_1420afad0 {
struct Flags_1420afad0
{
    uint16_t value;                 
};

uint32_t FUN_1420afad0(const Flags_1420afad0* self)
{
    return (self->value >> 3) & 1;
}
}   // namespace f4m_1420afad0

// @f4 0x1420afae0
namespace f4m_1420afae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};


bool FUN_1420afae0(Object* apArg1)
{
    return (apArg1->m14 > 0);
}
}   // namespace f4m_1420afae0

// @f4 0x1420afaf0
namespace f4m_1420afaf0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
};


bool FUN_1420afaf0(Object* apArg1)
{
    return (apArg1->m18->m120 != 0);
}
}   // namespace f4m_1420afaf0

// @f4 0x1420afb10
namespace f4m_1420afb10 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
};


bool FUN_1420afb10(Object* apArg1)
{
    return (apArg1->m120 != 0);
}
}   // namespace f4m_1420afb10

// @f4 0x1420afb20
namespace f4m_1420afb20 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct ThunkInfo
{
    void* Method;
    const void* ArgType;
    const char* Name;
    const char* NamespaceName;

    unsigned __int64 NsKind : 4;
    unsigned __int64 CodeType_ : 2;
    unsigned __int64 MinArgNum_ : 3;
    unsigned __int64 MaxArgNum_ : 12;
    unsigned __int64 Ellipsis_ : 1;
    unsigned __int64 DefArgNum_ : 10;

    const void* DefArgValue;

    bool HasEllipsis() const;
};

// src: PC_PDB_2019 0x1420afb20
bool ThunkInfo::HasEllipsis() const
{
    return Ellipsis_ != 0;
}

}
}
}
}   // namespace f4m_1420afb20

// @f4 0x1420afb30
namespace f4m_1420afb30 {
struct Object_1420afb30
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
};

bool FUN_1420afb30(Object_1420afb30* entries, int index)
{
    return entries[index].unk00 != 0;
}
}   // namespace f4m_1420afb30

// @f4 0x1420afb50
namespace f4m_1420afb50 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420afb50()
{
    return false;
}
}   // namespace f4m_1420afb50

// @f4 0x1420afb54
namespace f4m_1420afb54 {
namespace Scaleform {
namespace GFx {
class EventId;
namespace AS3 {

struct AvmDisplayObjPrimaryBase_1420afb54 {
    virtual ~AvmDisplayObjPrimaryBase_1420afb54();
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
    char pad[0x30];
};

struct AvmDisplayObjSecondaryBase_1420afb54 {
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

class AvmDisplayObj : public AvmDisplayObjPrimaryBase_1420afb54, public AvmDisplayObjSecondaryBase_1420afb54 {
public:
    // src: RTTI 0x1420afb54
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420afb54() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420afb54<Scaleform::GFx::AS3::AvmDisplayObj>();
}   // namespace f4m_1420afb54

// @f4 0x1420afb60
namespace f4m_1420afb60 {
namespace Scaleform {
namespace GFx {
class EventId;

namespace AS3 {
// src: reasoned from the two event dispatch interfaces
class EventDispatcher
{
public:
    virtual bool HasEventHandler(const EventId& event) const = 0;

private:
    std::aligned_storage<64, 8>::type dispatcherState;
};

class EventHandlerInterface
{
public:
    virtual bool HasEventHandler(const EventId& event) const = 0;
};

// src: PC_PDB_2019 0x1420afb60
class AvmDisplayObj : public EventDispatcher, public EventHandlerInterface
{
public:
    virtual bool HasEventHandler(const EventId& event) const override;
};

AvmDisplayObj displayObject;
}
}
}
}   // namespace f4m_1420afb60

// @f4 0x1420afb70
namespace f4m_1420afb70 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420afb70()
{
    return false;
}
}   // namespace f4m_1420afb70

// @f4 0x1420afb80
namespace f4m_1420afb80 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420afb80()
{
    return false;
}
}   // namespace f4m_1420afb80

// @f4 0x1420afb84
namespace f4m_1420afb84 {
namespace Scaleform {
namespace GFx {
class EventId;
namespace AS3 {

struct AvmButtonPrimaryBase_1420afb84 {
    virtual ~AvmButtonPrimaryBase_1420afb84();
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
    char pad[0x30];
};

struct AvmButtonSecondaryBase_1420afb84 {
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

class AvmButton : public AvmButtonPrimaryBase_1420afb84, public AvmButtonSecondaryBase_1420afb84 {
public:
    // src: RTTI 0x1420afb84
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420afb84() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420afb84<Scaleform::GFx::AS3::AvmButton>();
}   // namespace f4m_1420afb84

// @f4 0x1420afb90
namespace f4m_1420afb90 {
namespace Scaleform {
namespace GFx {
class EventId;
namespace AS3 {

struct AvmButtonPrimaryBase_1420afb90 {
    virtual ~AvmButtonPrimaryBase_1420afb90();
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
    char pad[0x40];
};

struct AvmButtonSecondaryBase_1420afb90 {
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

class AvmButton : public AvmButtonPrimaryBase_1420afb90, public AvmButtonSecondaryBase_1420afb90 {
public:
    // src: RTTI 0x1420afb90
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420afb90() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420afb90<Scaleform::GFx::AS3::AvmButton>();
}   // namespace f4m_1420afb90

// @f4 0x1420afba0
namespace f4m_1420afba0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420afba0()
{
    return false;
}
}   // namespace f4m_1420afba0

// @f4 0x1420afba4
namespace f4m_1420afba4 {
// src: PC_PDB_2019 0x1420afba4
// The tentative TraitInfo::HasDefaultValue label does not describe the thunk.
// src: reasoned from the two virtual interfaces and secondary base displacement.
struct PrimaryInterface
{
    virtual void FUN_1420afba0() = 0;
    unsigned char kind;
    long name_ind;
    long SlotId;
    long Ind;
    struct ValueDetail
    {
        long index;
        long type;
    } default_value;
    struct MetaInfo
    {
        long* indices;
        size_t size;
        size_t capacity;
    } meta_info;
};

struct SecondaryInterface
{
    virtual void FUN_1420afba0() = 0;
};

struct CompleteObject : PrimaryInterface, SecondaryInterface
{
    virtual void FUN_1420afba0();
};

CompleteObject instance;
}   // namespace f4m_1420afba4

// @f4 0x1420afbb0
namespace f4m_1420afbb0 {
struct ThunkPrimaryBase_1420afbb0 {
    virtual ~ThunkPrimaryBase_1420afbb0();
    virtual void FUN_1420afba0();
    char pad[0x40];
};

struct ThunkSecondaryBase_1420afbb0 {
    virtual void FUN_1420afba0();
};

class ThunkOwner_1420afbb0 : public ThunkPrimaryBase_1420afbb0, public ThunkSecondaryBase_1420afbb0 {
public:
    // src: REASONED 0x1420afbb0
    virtual void FUN_1420afba0();
};

template <class T>
void InstantiateVtable_1420afbb0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420afbb0<ThunkOwner_1420afbb0>();
}   // namespace f4m_1420afbb0

// @f4 0x1420afbbc
namespace f4m_1420afbbc {
struct ThunkPrimaryBase_1420afbbc {
    virtual ~ThunkPrimaryBase_1420afbbc();
    virtual void FUN_1420afba0();
    char pad[0x48];
};

struct ThunkSecondaryBase_1420afbbc {
    virtual void FUN_1420afba0();
};

class ThunkOwner_1420afbbc : public ThunkPrimaryBase_1420afbbc, public ThunkSecondaryBase_1420afbbc {
public:
    virtual void FUN_1420afba0();
};

template <class T>
void InstantiateVtable_1420afbbc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420afbbc<ThunkOwner_1420afbbc>();
}   // namespace f4m_1420afbbc

// @f4 0x1420afbd0
namespace f4m_1420afbd0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420afbd0()
{
    return false;
}
}   // namespace f4m_1420afbd0

// @f4 0x1420afbd4
namespace f4m_1420afbd4 {
struct ThunkPrimaryBase_1420afbd4 {
    virtual ~ThunkPrimaryBase_1420afbd4();
    virtual void FUN_1420afbd0();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420afbd4 {
    virtual void FUN_1420afbd0();
};

class ThunkOwner_1420afbd4 : public ThunkPrimaryBase_1420afbd4, public ThunkSecondaryBase_1420afbd4 {
public:
    // src: REASONED 0x1420afbd4
    virtual void FUN_1420afbd0();
};

template <class T>
void InstantiateVtable_1420afbd4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420afbd4<ThunkOwner_1420afbd4>();
}   // namespace f4m_1420afbd4

// @f4 0x1420afbe0
namespace f4m_1420afbe0 {
struct ThunkPrimaryBase_1420afbe0 {
    virtual ~ThunkPrimaryBase_1420afbe0();
    virtual void FUN_1420afbd0();
    char pad[0x40];
};

struct ThunkSecondaryBase_1420afbe0 {
    virtual void FUN_1420afbd0();
};

class ThunkOwner_1420afbe0 : public ThunkPrimaryBase_1420afbe0, public ThunkSecondaryBase_1420afbe0 {
public:
    // src: REASONED 0x1420afbe0
    virtual void FUN_1420afbd0();
};

template <class T>
void InstantiateVtable_1420afbe0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420afbe0<ThunkOwner_1420afbe0>();
}   // namespace f4m_1420afbe0

// @f4 0x1420afbf0
namespace f4m_1420afbf0 {
struct UnkObject_1420afbf0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;   
};

uint32_t FUN_1420afbf0(UnkObject_1420afbf0* obj)
{
    return (obj->flags >> 0x19) & 1;
}
}   // namespace f4m_1420afbf0

// @f4 0x1420afc00
namespace f4m_1420afc00 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420afc00()
{
    return true;
}
}   // namespace f4m_1420afc00

// @f4 0x1420afc10
namespace f4m_1420afc10 {
struct Object_1420afc10
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
};

struct Holder_1420afc10
{
    uint64_t unk00;
    uint64_t unk08;
    Object_1420afc10* object;   
};

void FUN_1420afc10(Holder_1420afc10* holder)
{
    uint64_t raw = (uint64_t)holder->object;
    if (raw == 0)
        raw = holder->unk08;

    if ((raw & 1) != 0)
        raw -= 1;

    if (raw == 0)
        return;

    uint64_t raw2 = (uint64_t)holder->object;
    if (raw2 == 0)
        raw2 = holder->unk08;

    if ((raw2 & 1) != 0)
        raw2 -= 1;

    Object_1420afc10* object = (Object_1420afc10*)raw2;
    object->unka8();
}
}   // namespace f4m_1420afc10

// @f4 0x1420afc50
namespace f4m_1420afc50 {
namespace Scaleform
{
	namespace GFx
	{
		class SpriteDef
		{
		public:
			bool HasFrame_down() const;

			uint8_t unk00[0x58];
			uint8_t Flags;  // 58
		};

		// src: PC_PDB_2019 0x1420afc50
		bool SpriteDef::HasFrame_down() const
		{
			return ((Flags >> 1) & 1) != 0;
		}
	}
}
}   // namespace f4m_1420afc50

// @f4 0x1420afc60
namespace f4m_1420afc60 {
// src: PC_PDB_2019 0x1420afc60

namespace Scaleform
{
    namespace GFx
    {
        // A sprite definition; its flags byte sits at 0x58.
        class SpriteDef
        {
        public:
            bool HasFrame_over() const;

        private:
            uint8_t m_reserved[0x58];
            unsigned char Flags;
        };

        // src: PC_PDB_2019 0x1420afc60
        bool SpriteDef::HasFrame_over() const
        {
            return ((Flags >> 2) & 1) != 0;
        }
    }
}
}   // namespace f4m_1420afc60

// @f4 0x1420afc70
namespace f4m_1420afc70 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};


int FUN_1420afc70(Object* apArg1)
{
    return apArg1->m58 & 1;
}
}   // namespace f4m_1420afc70

// @f4 0x1420afc80
namespace f4m_1420afc80 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum
    {
        Mask_IndirectTransform = 0x8000
    };

    bool HasIndirectTransform() const;

    char           Unknown000[0x68];
    unsigned short ClipDepth;
    unsigned short Flags;
};

// src: PC_PDB_2019 0x1420afc80
// True when the object is drawn through an indirect transform (top flag bit).
bool DisplayObjectBase::HasIndirectTransform() const
{
    return (Flags & Mask_IndirectTransform) != 0;
}

} }
}   // namespace f4m_1420afc80

// @f4 0x1420afc90
namespace f4m_1420afc90 {
namespace Scaleform
{
    namespace GFx
    {
        class DisplayObject
        {
        public:
            bool HasInstanceBasedName() const;

            uint8_t  m_unk000[0x88];  // 0x000
            uint16_t m_flags;         // 0x088
        };

        bool DisplayObject::HasInstanceBasedName() const
        {
            return (m_flags >> 1) & 1;
        }
    }
}
}   // namespace f4m_1420afc90

// @f4 0x1420afca0
namespace f4m_1420afca0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420afca0()
{
    return false;
}
}   // namespace f4m_1420afca0
