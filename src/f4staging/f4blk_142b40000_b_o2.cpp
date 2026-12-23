// src/f4staging/f4blk_142b40000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142b4b1c0
namespace f4m_142b4b1c0 {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Destroy();
    virtual void Register(IniSetting* setting);
};

extern IniSetting DAT_1438c5168;
extern IniSettingCollection* DAT_145edb528;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_140024120();
void FUN_142c08d60();
void FUN_142936bcc(void (*cleanup)());

void FUN_142b4b1c0()
{
    int32_t* context = &DAT_146a8c9c0;
    int32_t previous = DAT_146a8c9c0;
    *context = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(&DAT_1438c5168);
    *context = previous;
    return FUN_142936bcc(FUN_142c08d60);
}
}   // namespace f4m_142b4b1c0

// @f4 0x142b4b290
namespace f4m_142b4b290 {
extern char DAT_146722148;
void FUN_141b10910(void *object);

void FUN_142b4b290() { FUN_141b10910(&DAT_146722148); }
}   // namespace f4m_142b4b290

// @f4 0x142b4b2a0
namespace f4m_142b4b2a0 {
extern unsigned char DAT_1467220f0[];
void FUN_14284c680(void*);

void FUN_142b4b2a0()
{
    FUN_14284c680(DAT_1467220f0);
}
}   // namespace f4m_142b4b2a0

// @f4 0x142b4b2b0
namespace f4m_142b4b2b0 {
extern unsigned char DAT_146722150[];
void FUN_14284c680(void*);

void FUN_142b4b2b0()
{
    FUN_14284c680(DAT_146722150);
}
}   // namespace f4m_142b4b2b0

// @f4 0x142b4b2c0
namespace f4m_142b4b2c0 {
extern int DAT_1467222f4;

void FUN_142b4b2c0()
{
    DAT_1467222f4 = 0;
}
}   // namespace f4m_142b4b2c0

// @f4 0x142b4b2d0
namespace f4m_142b4b2d0 {
extern int DAT_1467222a4;

void FUN_142b4b2d0()
{
    DAT_1467222a4 = 0;
}
}   // namespace f4m_142b4b2d0

// @f4 0x142b4b2e0
namespace f4m_142b4b2e0 {
struct MemoryManager_142b4b2e0;
extern MemoryManager_142b4b2e0 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager_142b4b2e0* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager_142b4b2e0* manager, size_t size, uint32_t alignment, bool aligned);

extern uint32_t DAT_1438c78ac;
extern uint32_t DAT_1438c78b0;
extern uint32_t DAT_1438c78b4;
extern void* DAT_1438c78c8;

struct Object_142b4b2e0
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
};

struct Target_142b4b2e0;
extern Target_142b4b2e0 DAT_142c08df0;
void FUN_142936bcc(Target_142b4b2e0* target);

void FUN_142b4b2e0()
{
    uint32_t size = 1;
    uint32_t count = 0x1f;
    do {
        if (count-- == 0)
            break;
        size += size;
    } while (size < 0x4000);

    DAT_1438c78ac = size;
    DAT_1438c78b0 = size;
    DAT_1438c78b4 = size;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* buffer = FUN_141b0efd0(&DAT_1438cc980, (uint64_t)size * sizeof(Object_142b4b2e0), 0, false);
    DAT_1438c78c8 = buffer;
    if (buffer != 0) {
        uint32_t remaining = DAT_1438c78ac;
        if (remaining != 0) {
            Object_142b4b2e0* entry = (Object_142b4b2e0*)buffer;
            do {
                entry->unk10 = 0;
                ++entry;
            } while (--remaining != 0);
        }
    }

    FUN_142936bcc(&DAT_142c08df0);
}
}   // namespace f4m_142b4b2e0

// @f4 0x142b4b390
namespace f4m_142b4b390 {
void FUN_142936bcc(void (*)());
void FUN_142c08e00();

void FUN_142b4b390()
{
    FUN_142936bcc(FUN_142c08e00);
}
}   // namespace f4m_142b4b390

// @f4 0x142b4b3a0
namespace f4m_142b4b3a0 {
void FUN_142936bcc(void (*)());
void FUN_142c08e10();

void FUN_142b4b3a0()
{
    FUN_142936bcc(FUN_142c08e10);
}
}   // namespace f4m_142b4b3a0

// @f4 0x142b4b3b0
namespace f4m_142b4b3b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_1467222a8[];
extern unsigned char DAT_1467222b8[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c08e20();

void FUN_142b4b3b0()
{
    FUN_141b10fd0(DAT_1467222a8);
    FUN_141b10d00(DAT_1467222b8);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_1467222a8;
        FUN_141b10d50(DAT_1467222b8, &tmp, 0x1000, 4);
    }
    FUN_142936bcc(FUN_142c08e20);
}
}   // namespace f4m_142b4b3b0

// @f4 0x142b4b410
namespace f4m_142b4b410 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator); // BSTArrayHeapAllocator constructor
void FUN_141b10d00(BSTArrayBase* base);               // BSTArrayBase constructor
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void FUN_142c08e80();                                 // destroys the array at exit
int  FUN_142936bcc(void (*function)());               // atexit

// src: modding community (BSTArray of 4-byte elements)
struct BSTArray_142b4b410 : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern BSTArrayHeapAllocator DAT_1467222d8; // the array's block
extern BSTArrayBase          DAT_1467222e8; // the array's size

// Start-up initialiser: constructs the global array with room for 4096 elements and registers its destructor.
int FUN_142b4b410()
{
    FUN_141b10fd0(&DAT_1467222d8);
    FUN_141b10d00(&DAT_1467222e8);
    FUN_141b10d50(&DAT_1467222e8, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&DAT_1467222d8), 0x1000, 4);
    return FUN_142936bcc(FUN_142c08e80);
}
}   // namespace f4m_142b4b410

// @f4 0x142b4b470
namespace f4m_142b4b470 {
extern "C" char DAT_1467222c0[];
extern "C" char DAT_1467222d0[];
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" char FUN_141b10d50(void* self,
                               const BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>& functor,
                               uint32_t capacity, uint32_t itemSize);
extern "C" void FUN_142c08ee0();
extern "C" int FUN_142936bcc(void (*fn)());

// Dynamic initialiser of the engine's shared 4-byte BSTArray: it constructs the
// heap allocator and the array base, reserves 0x1000 elements, and registers the
// array's destructor with the CRT.  src: reasoned name
void FUN_142b4b470()
{
    BSTArrayHeapAllocator* allocator = (BSTArrayHeapAllocator*)DAT_1467222c0;
    FUN_141b10fd0(allocator);

    BSTArrayBase* array = (BSTArrayBase*)DAT_1467222d0;
    FUN_141b10d00(array);

    FUN_141b10d50(array, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(allocator),
                  0x1000, 4);

    FUN_142936bcc(&FUN_142c08ee0);
}
}   // namespace f4m_142b4b470

// @f4 0x142b4b4d0
namespace f4m_142b4b4d0 {
void FUN_142936bcc(void (*)());
void FUN_142c08f40();

void FUN_142b4b4d0()
{
    FUN_142936bcc(FUN_142c08f40);
}
}   // namespace f4m_142b4b4d0

// @f4 0x142b4b4e0
namespace f4m_142b4b4e0 {
void FUN_142936bcc(void (*)());
void FUN_142c08f50();

void FUN_142b4b4e0()
{
    FUN_142936bcc(FUN_142c08f50);
}
}   // namespace f4m_142b4b4e0

// @f4 0x142b4b4f0
namespace f4m_142b4b4f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1438c7888;   // INISetting "bUsePreCulledObjects:Display"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c08f60();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUsePreCulledObjects:Display": registers it with the INISettingCollection.
// src: STRING "bUsePreCulledObjects:Display" (the key of the setting at DAT_1438c7888)
void InitINISetting_bUsePreCulledObjects_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438c7888);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c08f60);
}
}   // namespace f4m_142b4b4f0

// @f4 0x142b4b550
namespace f4m_142b4b550 {
extern float DAT_1438c7998;
extern float DAT_142c54434;
extern float DAT_146722310;

void FUN_142b4b550()
{
	DAT_146722310 = DAT_142c54434 * DAT_1438c7998;
}
}   // namespace f4m_142b4b550

// @f4 0x142b4b570
namespace f4m_142b4b570 {
void FUN_142936bcc(void (*)());
void FUN_142c08fa0();

void FUN_142b4b570()
{
    FUN_142936bcc(FUN_142c08fa0);
}
}   // namespace f4m_142b4b570

// @f4 0x142b4b580
namespace f4m_142b4b580 {
extern float DAT_1438c7998;
extern float DAT_142c66a6c;
extern float DAT_146722314;

void FUN_142b4b580()
{
	DAT_146722314 = DAT_142c66a6c * DAT_1438c7998;
}
}   // namespace f4m_142b4b580

// @f4 0x142b4b5a0
namespace f4m_142b4b5a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146722300;
extern TypeInfo DAT_145c08ec0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the ShadowSceneNode type by name.  src: STRING "ShadowSceneNode"
void FUN_142b4b5a0()
{
    FUN_141ba6400(&DAT_146722300, "ShadowSceneNode", &DAT_145c08ec0);
}
}   // namespace f4m_142b4b5a0

// @f4 0x142b4b620
namespace f4m_142b4b620 {
struct GlobalObject;
extern GlobalObject DAT_146722320;
void FUN_141cf06f0(GlobalObject* object);
void FUN_142c08ff0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142b4b620()
{
    FUN_141cf06f0(&DAT_146722320);
    return FUN_142936bcc(FUN_142c08ff0);
}
}   // namespace f4m_142b4b620

// @f4 0x142b4b650
namespace f4m_142b4b650 {
extern unsigned char DAT_146722bf0[];
extern unsigned char DAT_146722c00[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c09010();

void FUN_142b4b650()
{
    FUN_141b10fd0(DAT_146722bf0);
    FUN_141b10d00(DAT_146722c00);
    FUN_142936bcc(FUN_142c09010);
}
}   // namespace f4m_142b4b650

// @f4 0x142b4b680
namespace f4m_142b4b680 {
extern uint64_t DAT_146722c28;

void FUN_142b4b680()
{
    int i = 15;
    uint64_t* p = &DAT_146722c28;
    for (; i >= 0; --i)
    {
        p[-1] = 0;
        p[0] = 0;
        p += 2;
    }
}
}   // namespace f4m_142b4b680

// @f4 0x142b4b6b0
namespace f4m_142b4b6b0 {
// The thread-local memory-context id the CRT guards around collection updates.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// The preference-setting collection: its ensure-singleton helper, the singleton pointer,
// the setting object being registered, and the setting's atexit destructor.
void FUN_14010a0a0();
extern void* DAT_145b5be58;
extern unsigned char DAT_1438c7b20[];
void FUN_142c09090();
int FUN_142936bcc(void (*fp)());

// The collection stand-in: the second dispatch-table slot adds a setting object.
struct PrefCollection {
    virtual void v0();
    virtual void Add(void* setting);
};

// Registers the static preference setting: the thread's memory context is guarded while the
// collection ensures its singleton and takes the setting, then the destructor is handed to
// atexit so the registration survives until the module unloads.
// src: STRING "bLensFlare:ImageSpace" (the setting's key, read from the object this registers)
int InitINIPrefSetting_bLensFlare_ImageSpace() {
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    ((PrefCollection*)DAT_145b5be58)->Add(DAT_1438c7b20);
    DAT_146a8c9c0 = uiSaved;
    return FUN_142936bcc(FUN_142c09090);
}
}   // namespace f4m_142b4b6b0

// @f4 0x142b4b780
namespace f4m_142b4b780 {
void FUN_142936bcc(void (*)());
void FUN_142c09110();

void FUN_142b4b780()
{
    FUN_142936bcc(FUN_142c09110);
}
}   // namespace f4m_142b4b780

// @f4 0x142b4b790
namespace f4m_142b4b790 {
void FUN_142936bcc(void (*)());
void FUN_142c09130();

void FUN_142b4b790()
{
    FUN_142936bcc(FUN_142c09130);
}
}   // namespace f4m_142b4b790

// @f4 0x142b4b7a0
namespace f4m_142b4b7a0 {
void FUN_142936bcc(void (*)());
void FUN_142c09140();

void FUN_142b4b7a0()
{
    FUN_142936bcc(FUN_142c09140);
}
}   // namespace f4m_142b4b7a0

// @f4 0x142b4b7b0
namespace f4m_142b4b7b0 {
class BSFixedString;

extern BSFixedString DAT_146722d70;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c09150();

// src: The initializer's string literal supplies the name.
void InitializeUTNTFixedString()
{
    FUN_141b41d40(&DAT_146722d70, "UTNT");
    FUN_142936bcc(FUN_142c09150);
}
}   // namespace f4m_142b4b7b0

// @f4 0x142b4b860
namespace f4m_142b4b860 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146722d90;
extern TypeInfo DAT_146721890;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGrassShaderProperty type by name.  src: STRING "BSGrassShaderProperty"
void FUN_142b4b860()
{
    FUN_141ba6400(&DAT_146722d90, "BSGrassShaderProperty", &DAT_146721890);
}
}   // namespace f4m_142b4b860

// @f4 0x142b4b880
namespace f4m_142b4b880 {
void FUN_142936bcc(void (*)());
void FUN_142c091b0();

void FUN_142b4b880()
{
    FUN_142936bcc(FUN_142c091b0);
}
}   // namespace f4m_142b4b880

// @f4 0x142b4b890
namespace f4m_142b4b890 {
void FUN_142936bcc(void (*)());
void FUN_142c091c0();

void FUN_142b4b890()
{
    FUN_142936bcc(FUN_142c091c0);
}
}   // namespace f4m_142b4b890

// @f4 0x142b4bbb0
namespace f4m_142b4bbb0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146723040;
extern TypeInfo DAT_145c0a460;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderAccumulator type by name.  src: STRING "BSShaderAccumulator"
void FUN_142b4bbb0()
{
    FUN_141ba6400(&DAT_146723040, "BSShaderAccumulator", &DAT_145c0a460);
}
}   // namespace f4m_142b4bbb0

// @f4 0x142b4bbd0
namespace f4m_142b4bbd0 {
void FUN_142936bcc(void (*)());
void FUN_142c093a0();

void FUN_142b4bbd0()
{
    FUN_142936bcc(FUN_142c093a0);
}
}   // namespace f4m_142b4bbd0

// @f4 0x142b4bbe0
namespace f4m_142b4bbe0 {
extern int DAT_143848ca0;
extern int DAT_143848ca4;
extern int DAT_143848ca8;
extern int DAT_143848cac;
extern int DAT_146723070;
extern int DAT_146723074;
extern int DAT_146723078;
extern int DAT_14672307c;

int FUN_142b4bbe0()
{
    DAT_146723070 = DAT_143848ca0;
    DAT_146723074 = DAT_143848ca4;
    DAT_146723078 = DAT_143848ca8;
    DAT_14672307c = DAT_143848cac;
    return DAT_143848cac;
}
}   // namespace f4m_142b4bbe0

// @f4 0x142b4bc20
namespace f4m_142b4bc20 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1438c8278;   // INISetting "bForceLowDetailWater:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c093b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceLowDetailWater:Water": registers it with the INISettingCollection.
// src: STRING "bForceLowDetailWater:Water" (the key of the setting at DAT_1438c8278)
void InitINISetting_bForceLowDetailWater_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438c8278);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c093b0);
}
}   // namespace f4m_142b4bc20

// @f4 0x142b4bc80
namespace f4m_142b4bc80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146723080;
extern TypeInfo DAT_146721890;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSWaterShaderProperty type by name.  src: STRING "BSWaterShaderProperty"
void FUN_142b4bc80()
{
    FUN_141ba6400(&DAT_146723080, "BSWaterShaderProperty", &DAT_146721890);
}
}   // namespace f4m_142b4bc80

// @f4 0x142b4bca0
namespace f4m_142b4bca0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146723090;
extern TypeInfo DAT_146721890;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBloodSplatterShaderProperty type by name.  src: STRING "BSBloodSplatterShaderProperty"
void FUN_142b4bca0()
{
    FUN_141ba6400(&DAT_146723090, "BSBloodSplatterShaderProperty", &DAT_146721890);
}
}   // namespace f4m_142b4bca0

// @f4 0x142b4bcc0
namespace f4m_142b4bcc0 {
void FUN_142936bcc(void (*)());
void FUN_142c093f0();

void FUN_142b4bcc0()
{
    FUN_142936bcc(FUN_142c093f0);
}
}   // namespace f4m_142b4bcc0

// @f4 0x142b4bcd0
namespace f4m_142b4bcd0 {
void FUN_142936bcc(void (*)());
void FUN_142c09400();

void FUN_142b4bcd0()
{
    FUN_142936bcc(FUN_142c09400);
}
}   // namespace f4m_142b4bcd0

// @f4 0x142b4bce0
namespace f4m_142b4bce0 {
void FUN_142936bcc(void (*)());
void FUN_142c09420();

void FUN_142b4bce0()
{
    FUN_142936bcc(FUN_142c09420);
}
}   // namespace f4m_142b4bce0

// @f4 0x142b4bd70
namespace f4m_142b4bd70 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467230e8;
extern TypeInfo DAT_146099ff8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebrisInstanceNode type by name.  src: STRING "DebrisInstanceNode"
void FUN_142b4bd70()
{
    FUN_141ba6400(&DAT_1467230e8, "DebrisInstanceNode", &DAT_146099ff8);
}
}   // namespace f4m_142b4bd70

// @f4 0x142b4bd90
namespace f4m_142b4bd90 {
void FUN_142936bcc(void (*)());
void FUN_142c09480();

void FUN_142b4bd90()
{
    FUN_142936bcc(FUN_142c09480);
}
}   // namespace f4m_142b4bd90

// @f4 0x142b4bda0
namespace f4m_142b4bda0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467230f8;
extern TypeInfo DAT_146733698;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebrisInstanceGroup type by name.  src: STRING "DebrisInstanceGroup"
void FUN_142b4bda0()
{
    FUN_141ba6400(&DAT_1467230f8, "DebrisInstanceGroup", &DAT_146733698);
}
}   // namespace f4m_142b4bda0

// @f4 0x142b4bdc0
namespace f4m_142b4bdc0 {
void FUN_142936bcc(void (*)());
void FUN_142c09490();

void FUN_142b4bdc0()
{
    FUN_142936bcc(FUN_142c09490);
}
}   // namespace f4m_142b4bdc0

// @f4 0x142b4bdd0
namespace f4m_142b4bdd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146723108;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderDismembermentExtraData type by name.  src: STRING "BSShaderDismembermentExtraData"
void FUN_142b4bdd0()
{
    FUN_141ba6400(&DAT_146723108, "BSShaderDismembermentExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142b4bdd0

// @f4 0x142b4bdf0
namespace f4m_142b4bdf0 {
class BSFixedString;

extern BSFixedString DAT_146723118;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c094a0();

// src: The initializer's string literal supplies the name.
void InitializeDISFixedString()
{
    FUN_141b41d40(&DAT_146723118, "DIS");
    FUN_142936bcc(FUN_142c094a0);
}
}   // namespace f4m_142b4bdf0

// @f4 0x142b4be20
namespace f4m_142b4be20 {
class BSFixedString;

extern BSFixedString DAT_146723138;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c094b0();

// src: The initializer's string literal supplies the name.
void InitializeSMEDFixedString()
{
    FUN_141b41d40(&DAT_146723138, "SMED");
    FUN_142936bcc(FUN_142c094b0);
}
}   // namespace f4m_142b4be20

// @f4 0x142b4be50
namespace f4m_142b4be50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146723128;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderMaterialExtraData type by name.  src: STRING "BSShaderMaterialExtraData"
void FUN_142b4be50()
{
    FUN_141ba6400(&DAT_146723128, "BSShaderMaterialExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142b4be50

// @f4 0x142b4be70
namespace f4m_142b4be70 {
void FUN_142936bcc(void (*)());
void FUN_142c094c0();

void FUN_142b4be70()
{
    FUN_142936bcc(FUN_142c094c0);
}
}   // namespace f4m_142b4be70

// @f4 0x142b4be80
namespace f4m_142b4be80 {
void FUN_142936bcc(void (*)());
void FUN_142c094d0();

void FUN_142b4be80()
{
    FUN_142936bcc(FUN_142c094d0);
}
}   // namespace f4m_142b4be80

// @f4 0x142b4be90
namespace f4m_142b4be90 {
class BSFixedString;

extern BSFixedString DAT_146723160;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c094e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b4be90()
{
    FUN_141b41d40(&DAT_146723160, "EditorMarker");
    FUN_142936bcc(FUN_142c094e0);
}
}   // namespace f4m_142b4be90

// @f4 0x142b4bf50
namespace f4m_142b4bf50 {
class BSFixedString;

extern BSFixedString DAT_146723180;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c09560();

// src: The initializer's string literal supplies the name.
void InitializePCDFixedString()
{
    FUN_141b41d40(&DAT_146723180, "PCD");
    FUN_142936bcc(FUN_142c09560);
}
}   // namespace f4m_142b4bf50

// @f4 0x142b4bf80
namespace f4m_142b4bf80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146723170;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPackedCombinedGeomDataExtra type by name.  src: STRING "BSPackedCombinedGeomDataExtra"
void FUN_142b4bf80()
{
    FUN_141ba6400(&DAT_146723170, "BSPackedCombinedGeomDataExtra", &DAT_145c08e90);
}
}   // namespace f4m_142b4bf80

// @f4 0x142b4bfa0
namespace f4m_142b4bfa0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146723188;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPackedCombinedSharedGeomDataExtra type by name.  src: STRING "BSPackedCombinedSharedGeomDataExtra"
void FUN_142b4bfa0()
{
    FUN_141ba6400(&DAT_146723188, "BSPackedCombinedSharedGeomDataExtra", &DAT_145c08e90);
}
}   // namespace f4m_142b4bfa0

// @f4 0x142b4bfc0
namespace f4m_142b4bfc0 {
void FUN_142936bcc(void (*)());
void FUN_142c09570();

void FUN_142b4bfc0()
{
    FUN_142936bcc(FUN_142c09570);
}
}   // namespace f4m_142b4bfc0

// @f4 0x142b4bfd0
namespace f4m_142b4bfd0 {
void FUN_142936bcc(void (*)());
void FUN_142c095a0();

void FUN_142b4bfd0()
{
    FUN_142936bcc(FUN_142c095a0);
}
}   // namespace f4m_142b4bfd0

// @f4 0x142b4bfe0
namespace f4m_142b4bfe0 {
void FUN_142936bcc(void (*)());
void FUN_142c095b0();

void FUN_142b4bfe0()
{
    FUN_142936bcc(FUN_142c095b0);
}
}   // namespace f4m_142b4bfe0

// @f4 0x142b4bff0
namespace f4m_142b4bff0 {
extern unsigned char DAT_1467239c8[];
extern unsigned char DAT_1467239d8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c095c0();

void FUN_142b4bff0()
{
    FUN_141b10fd0(DAT_1467239c8);
    FUN_141b10d00(DAT_1467239d8);
    FUN_142936bcc(FUN_142c095c0);
}
}   // namespace f4m_142b4bff0
