// src/f4staging/f4blk_142920000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14292c030
namespace f4m_14292c030 {
struct MemoryManager;
struct Object;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_14292b870(Object* object);

Object* FUN_14292c030(Object* object, uint32_t flags)
{
    FUN_14292b870(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14292c030

// @f4 0x14292c090
namespace f4m_14292c090 {
class BSGameDataSystemUtility;

void FUN_14292c090(BSGameDataSystemUtility*)
{
}
}   // namespace f4m_14292c090

// @f4 0x14292c0a0
namespace f4m_14292c0a0 {
class BSGameDataSystemUtility;

void FUN_14292c0a0(BSGameDataSystemUtility*)
{
}
}   // namespace f4m_14292c0a0

// @f4 0x14292c0b0
namespace f4m_14292c0b0 {
class BSGameDataSystemUtility;

void FUN_14292c0b0(BSGameDataSystemUtility*)
{
}
}   // namespace f4m_14292c0b0

// @f4 0x14292c0c0
namespace f4m_14292c0c0 {
class BSGameDataSystemUtility;

void FUN_14292c0c0(BSGameDataSystemUtility*)
{
}
}   // namespace f4m_14292c0c0

// @f4 0x14292c0d0
namespace f4m_14292c0d0 {
class BSGameDataSystemUtility;

void FUN_14292c0d0(BSGameDataSystemUtility*)
{
}
}   // namespace f4m_14292c0d0

// @f4 0x14292c0e0
namespace f4m_14292c0e0 {
class BSGameDataSystemUtility;

void FUN_14292c0e0(BSGameDataSystemUtility*)
{
}
}   // namespace f4m_14292c0e0

// @f4 0x14292c0f0
namespace f4m_14292c0f0 {
class BSGameDataSystemUtility;

void FUN_14292c0f0(BSGameDataSystemUtility*)
{
}
}   // namespace f4m_14292c0f0

// @f4 0x14292c100
namespace f4m_14292c100 {
class BSGameDataSystemUtility;

void FUN_14292c100(BSGameDataSystemUtility*)
{
}
}   // namespace f4m_14292c100

// @f4 0x14292c110
namespace f4m_14292c110 {
struct Obj { uint8_t unknown0[8]; };
extern int DAT_146733c10;
extern Obj DAT_146733990;
extern void* DAT_142c0bd50;
void FUN_14292c270(Obj* obj);
void FUN_142936bcc(void* reg);
// Returns the singleton, constructing it on first use.
Obj* FUN_14292c110()
{
    if (!(DAT_146733c10 & 1)) {
        DAT_146733c10 |= 1;
        FUN_14292c270(&DAT_146733990);
        FUN_142936bcc(&DAT_142c0bd50);
    }
    return &DAT_146733990;
}
}   // namespace f4m_14292c110

// @f4 0x14292c160
namespace f4m_14292c160 {
extern uint8_t DAT_1430a1e08[];

void FUN_14292c160(uint64_t *argument1)

{
  *argument1 = (uint64_t)DAT_1430a1e08;
  if (argument1[0x48] != 0) {
    argument1[0x48] = 0;
  }
  return;
}
}   // namespace f4m_14292c160

// @f4 0x14292c190
namespace f4m_14292c190 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void FUN_14292c190(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_14292c190

// @f4 0x14292c1a0
namespace f4m_14292c1a0 {
struct Object_14292c1a0
{
    void FUN_14292c1a0();

    uint8_t unk00[0x8];
    void* first; // 0x08
    uint8_t unk10[0x10];
    void* second; // 0x20
};

// Clears both pointers.
void Object_14292c1a0::FUN_14292c1a0()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_14292c1a0

// @f4 0x14292c1c0
namespace f4m_14292c1c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
};


void FUN_14292c1c0(Object* apArg1)
{
    apArg1->vf19();
}
}   // namespace f4m_14292c1c0

// @f4 0x14292c1d0
namespace f4m_14292c1d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
};


void FUN_14292c1d0(Object* apArg1)
{
    apArg1->vf20();
}
}   // namespace f4m_14292c1d0

// @f4 0x14292c1e0
namespace f4m_14292c1e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};


void FUN_14292c1e0(Object* apArg1)
{
    apArg1->vf21();
}
}   // namespace f4m_14292c1e0

// @f4 0x14292c1f0
namespace f4m_14292c1f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
};


void FUN_14292c1f0(Object* apArg1)
{
    apArg1->vf22();
}
}   // namespace f4m_14292c1f0

// @f4 0x14292c200
namespace f4m_14292c200 {
class BSSaveDataSystemUtility;

int FUN_14292c200(const BSSaveDataSystemUtility*)
{
    return 0;
}
}   // namespace f4m_14292c200

// @f4 0x14292c210
namespace f4m_14292c210 {
struct Object_14292c210 {
    char pad00[0x28];
    char name[0x104];  // 28
};

// Copies the name into out (MAX_PATH bytes); false when it is empty.
bool FUN_14292c210(Object_14292c210* object, char* out)
{
    if (strlen(object->name)) {
        strcpy_s(out, 0x104, object->name);
        return true;
    }
    return false;
}
}   // namespace f4m_14292c210

// @f4 0x14292c270
namespace f4m_14292c270 {
struct FileTime { uint32_t dwLowDateTime; uint32_t dwHighDateTime; };
template <int N> struct FixedLengthMemoryManagementPol { char storage[N]; };
template <int N> struct BSStaticStringT : FixedLengthMemoryManagementPol<N> {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
};
class BSSaveDataSystemUtilityFile;
class BSSaveDataSystemUtility {
public:
    struct SaveDataEntry {
        char cName[260];
        FileTime LastModifiedTime;
        bool NeedsSynchronization;
        BSStaticStringT<260> Metadata;
        SaveDataEntry() : NeedsSynchronization(false) {
            cName[0] = 0;
            memset(&LastModifiedTime, 0, sizeof(LastModifiedTime));
        }
    };
    virtual ~BSSaveDataSystemUtility();
    void* pSaveDataEventCallback;
    bool bIsActive;
    uint64_t FilterID;
    BSSaveDataSystemUtilityFile* pSaveDataFile;
    SaveDataEntry MostRecentEntry;
    int eCurrentOperation;
    int eSaveResult;
    int eLoadResult;
    int eDeleteResult;
    int eResultFailedReason;
    unsigned int uiInsufficientSpaceFileSize;
    void* pDeleteCompleteCallback;
    void* pfnTranslateFileIDToPlayerIDFunc;
    void* pfnTranslatePlayerIDToPlayerNameSuffixFunc;
    BSSaveDataSystemUtility();
};

// src: PC_PDB_2019 0x14292c270
BSSaveDataSystemUtility::BSSaveDataSystemUtility()
    : pSaveDataEventCallback(0), bIsActive(false), FilterID(0), pSaveDataFile(0),
      eCurrentOperation(0), pDeleteCompleteCallback(0)
{}
}   // namespace f4m_14292c270

// @f4 0x14292c2c0
namespace f4m_14292c2c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned layout: a handle the utility owns, cleared when it is destroyed
struct SaveDataHandle {
    void* handle;

    ~SaveDataHandle()
    {
        if (handle) {
            handle = 0;
        }
    }
};

// src: RTTI (.?AVBSSaveDataSystemUtility@@); fields from this function
class BSSaveDataSystemUtility {
public:
    virtual ~BSSaveDataSystemUtility() {}

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    SaveDataHandle unk240;  // 240 (cleared on destruction)
};

// src: RTTI (slot 0 of BSSaveDataSystemUtility's vtable: its scalar deleting destructor, written out). Runs the
// destructor, which clears the pointer at +0x240, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSaveDataSystemUtility* object, unsigned int flags)
{
    object->BSSaveDataSystemUtility::~BSSaveDataSystemUtility();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14292c2c0

// @f4 0x14292c330
namespace f4m_14292c330 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_14292c330(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14292c330

// @f4 0x14292c340
namespace f4m_14292c340 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_14292c340(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14292c340

// @f4 0x14292c350
namespace f4m_14292c350 {
class BSSaveDataSystemUtility;

void FUN_14292c350(BSSaveDataSystemUtility*)
{
}
}   // namespace f4m_14292c350

// @f4 0x14292c360
namespace f4m_14292c360 {
class BSSaveDataSystemUtility;

void FUN_14292c360(BSSaveDataSystemUtility*)
{
}
}   // namespace f4m_14292c360

// @f4 0x14292c370
namespace f4m_14292c370 {
class BSSaveDataSystemUtility;

bool FUN_14292c370(const BSSaveDataSystemUtility*)
{
    return true;
}
}   // namespace f4m_14292c370

// @f4 0x14292c380
namespace f4m_14292c380 {
class BSSaveDataSystemUtility;

int FUN_14292c380(const BSSaveDataSystemUtility*)
{
    return 0;
}
}   // namespace f4m_14292c380

// @f4 0x14292c390
namespace f4m_14292c390 {
class BSSaveDataSystemUtility;

bool FUN_14292c390(const BSSaveDataSystemUtility*)
{
    return true;
}
}   // namespace f4m_14292c390

// @f4 0x14292c3a0
namespace f4m_14292c3a0 {
class BSSaveDataSystemUtility;

bool FUN_14292c3a0(const BSSaveDataSystemUtility*)
{
    return true;
}
}   // namespace f4m_14292c3a0

// @f4 0x14292c3b0
namespace f4m_14292c3b0 {
class BSSaveDataSystemUtility;

void FUN_14292c3b0(BSSaveDataSystemUtility*)
{
}
}   // namespace f4m_14292c3b0

// @f4 0x14292c3c0
namespace f4m_14292c3c0 {
class BSSaveDataSystemUtility;

void FUN_14292c3c0(BSSaveDataSystemUtility*)
{
}
}   // namespace f4m_14292c3c0

// @f4 0x14292c3d0
namespace f4m_14292c3d0 {
class BSSaveDataSystemUtility;

bool FUN_14292c3d0(const BSSaveDataSystemUtility*)
{
    return false;
}
}   // namespace f4m_14292c3d0

// @f4 0x14292c3e0
namespace f4m_14292c3e0 {
class BSSaveDataSystemUtility;

int FUN_14292c3e0(const BSSaveDataSystemUtility*)
{
    return 0;
}
}   // namespace f4m_14292c3e0

// @f4 0x14292c3f0
namespace f4m_14292c3f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_14292c3f0(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14292c3f0

// @f4 0x14292c400
namespace f4m_14292c400 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_14292c400(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14292c400

// @f4 0x14292c410
namespace f4m_14292c410 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_14292c410(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14292c410

// @f4 0x14292c420
namespace f4m_14292c420 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_14292c420(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14292c420

// @f4 0x14292c430
namespace f4m_14292c430 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_14292c430(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14292c430

// @f4 0x14292c440
namespace f4m_14292c440 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_14292c440(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14292c440

// @f4 0x14292c450
namespace f4m_14292c450 {
// Copies text into a MAX_PATH (260) character buffer.
void FUN_14292c450(char* buffer, const char* text)
{
    strcpy_s(buffer, 0x104, text);
}
}   // namespace f4m_14292c450

// @f4 0x14292c460
namespace f4m_14292c460 {
class BSSaveDataSystemUtility;

void FUN_14292c460(BSSaveDataSystemUtility*)
{
}
}   // namespace f4m_14292c460

// @f4 0x14292c470
namespace f4m_14292c470 {
struct CallbackVtbl_14292c470
{
    void* copied[4];
    void (*DeleteThis)(void* impl, bool local);
};

struct StoredCallback_14292c470
{
    unsigned char opaque[0x18];
    void* _Impl;
};

// src: RTTI (class name)
class BSSystemUtility
{
public:
    virtual ~BSSystemUtility();

    char pad08[0xc0 - 0x8];
    StoredCallback_14292c470 callback;      // 0xc0
};

BSSystemUtility::~BSSystemUtility()
{
    StoredCallback_14292c470* cb = &callback;
    void* impl = cb->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl_14292c470* vtbl = *(CallbackVtbl_14292c470**)impl;
        bool local = (impl != (void*)cb);
        vtbl->DeleteThis(impl, local);
        cb->_Impl = nullptr;
    }
    impl = cb->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl_14292c470* vtbl = *(CallbackVtbl_14292c470**)impl;
        bool local = (impl != (void*)cb);
        vtbl->DeleteThis(impl, local);
        cb->_Impl = nullptr;
    }
}
}   // namespace f4m_14292c470

// @f4 0x14292c4d0
namespace f4m_14292c4d0 {
struct BSSysInfoSystemUtility;
struct BSGameDataSystemUtility;
struct BSCacheDriveSystemUtility;

struct BSDiscBootSystemUtility {
    virtual ~BSDiscBootSystemUtility();
    virtual void Initialize(const char* defaultTitleID, unsigned int defaultParentalLevel, bool allowDiscEjectChange);
};

struct BSSaveDataSystemUtility {
    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
};

struct BSSystemUtilitiesStrings {
    virtual ~BSSystemUtilitiesStrings();
    virtual void Initialize();
};

BSSysInfoSystemUtility& FUN_14292cf20();
BSGameDataSystemUtility& FUN_14292ca40();
BSDiscBootSystemUtility& FUN_14292d470();
BSSaveDataSystemUtility& FUN_14292c110();
BSSystemUtilitiesStrings& FUN_14292d4c0();
BSCacheDriveSystemUtility& FUN_14292d2d0();
void FUN_14292cf90(BSSysInfoSystemUtility*);
void FUN_14292b9c0(BSGameDataSystemUtility*);
void FUN_14292d340(BSCacheDriveSystemUtility*, bool);

struct BSSystemUtility {
    virtual ~BSSystemUtility();
    virtual void Update();
    virtual void Shutdown();
    virtual void InitializePlatform(const char* title, const char* defaultTitleID,
        unsigned int defaultParentalLevel, bool allowDiscEjectChange, bool clearCacheDrive);
    void Destroy();
    void Initialize(const char*, const char*, unsigned int, bool, bool, const void*, const void*);

    char titleName[128];
    const void* networkId;
    const void* networkSignature;
};

// src: PC_PDB_2019 0x14292c4d0
void BSSystemUtility::Initialize(const char* title, const char* defaultTitleID,
    unsigned int defaultParentalLevel, bool allowDiscEjectChange, bool clearCacheDrive,
    const void* titleNetworkId, const void* titleNetworkSignature)
{
    Destroy();
    if (title) {
        size_t length = strlen(title);
        const size_t maxLength = sizeof(titleName) - 1;
        length = length > maxLength ? maxLength : length;
        strncpy_s(titleName, length + 1, title, length);
    }

    networkId = titleNetworkId;
    networkSignature = titleNetworkSignature;
    FUN_14292cf90(&FUN_14292cf20());
    FUN_14292b9c0(&FUN_14292ca40());
    FUN_14292d470().Initialize(defaultTitleID, defaultParentalLevel, allowDiscEjectChange);
    FUN_14292c110().Initialize();
    FUN_14292d4c0().Initialize();
    FUN_14292d340(&FUN_14292d2d0(), clearCacheDrive);
    InitializePlatform(title, defaultTitleID, defaultParentalLevel, allowDiscEjectChange,
        clearCacheDrive);
}
}   // namespace f4m_14292c4d0

// @f4 0x14292c5f0
namespace f4m_14292c5f0 {
class Resettable_14292c5f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Reset();       // 0x10
};

struct Manager_14292c5f0;
struct Pool_14292c5f0;

Manager_14292c5f0* FUN_14292cf20() throw();
void FUN_14292cfa0(Manager_14292c5f0* manager) throw();
Resettable_14292c5f0* FUN_14292d470() throw();
Resettable_14292c5f0* FUN_14292c110() throw();
Resettable_14292c5f0* FUN_14292d4c0() throw();
Pool_14292c5f0* FUN_14292ca40() throw();
void FUN_14292b9f0(Pool_14292c5f0* pool) throw();
Pool_14292c5f0* FUN_14292d2d0() throw();
void FUN_14292d3a0(Pool_14292c5f0* pool) throw();

class Owner_14292c5f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Clear();       // 0x20
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void Finish(uint32_t flag);     // 0x98

    void FUN_14292c5f0();

    uint8_t block[0x80];            // 0x08
    char pad88[0x98 - 0x88];
    uint64_t v98;                   // 0x98
    uint64_t va0;                   // 0xa0
    char padA8[0xb8 - 0xa8];
    uint32_t vb8;                   // 0xb8
    uint8_t vbc;                    // 0xbc
    char padBd[0xe0 - 0xbd];
    uint32_t ve0;                   // 0xe0
    uint8_t ve4;                    // 0xe4
};

void Owner_14292c5f0::FUN_14292c5f0()
{
    ve4 = 0;
    FUN_14292cfa0(FUN_14292cf20());
    FUN_14292d470()->Reset();
    FUN_14292c110()->Reset();
    FUN_14292d4c0()->Reset();
    FUN_14292b9f0(FUN_14292ca40());
    FUN_14292d3a0(FUN_14292d2d0());
    memset(block, 0, sizeof(block));
    vbc = 0;
    vb8 = 0;
    v98 = 0;
    va0 = 0;
    Clear();
    ve0 = 0;
    Finish(0);
}
}   // namespace f4m_14292c5f0

// @f4 0x14292c6c0
namespace f4m_14292c6c0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FUN_14292c6c0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_14292c6c0

// @f4 0x14292c6d0
namespace f4m_14292c6d0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void FUN_14292c6d0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s6();
    return;
}
}   // namespace f4m_14292c6d0

// @f4 0x14292c6e0
namespace f4m_14292c6e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void FUN_14292c6e0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s7();
    return;
}
}   // namespace f4m_14292c6e0

// @f4 0x14292c6f0
namespace f4m_14292c6f0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void FUN_14292c6f0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_14292c6f0

// @f4 0x14292c700
namespace f4m_14292c700 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
};


void FUN_14292c700(Object* apArg1)
{
    apArg1->vf22();
}
}   // namespace f4m_14292c700

// @f4 0x14292c710
namespace f4m_14292c710 {
// src: PC_PDB_2019 0x14292c710
class BSSystemUtility
{
public:
    void DisplayNoUserWarningDialog();

private:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();

    // src: reasoned from the warning dialog wrapper
    virtual void DisplayNoUserWarningDialogImpl();
};

// src: PC_PDB_2019 0x14292c710
void BSSystemUtility::DisplayNoUserWarningDialog()
{
    DisplayNoUserWarningDialogImpl();
}
}   // namespace f4m_14292c710

// @f4 0x14292c720
namespace f4m_14292c720 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void FUN_14292c720(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s11();
    return;
}
}   // namespace f4m_14292c720

// @f4 0x14292c730
namespace f4m_14292c730 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void FUN_14292c730(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s10();
    return;
}
}   // namespace f4m_14292c730

// @f4 0x14292c740
namespace f4m_14292c740 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void FUN_14292c740(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s12();
    return;
}
}   // namespace f4m_14292c740

// @f4 0x14292c750
namespace f4m_14292c750 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void FUN_14292c750(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace f4m_14292c750

// @f4 0x14292c760
namespace f4m_14292c760 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
};


void FUN_14292c760(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s15();
    return;
}
}   // namespace f4m_14292c760

// @f4 0x14292c770
namespace f4m_14292c770 {
// src: PC_PDB_2019 0x14292c770
class BSSystemUtility
{
public:
    bool GetAdditionalContentIsInstalled(unsigned int aDLCIndex) const;

private:
    // src: reasoned from virtual dispatch order. Earlier slots are unidentified.
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual bool GetAdditionalContentIsInstalledImpl(unsigned int aDLCIndex) const;
};

// src: PC_PDB_2019 0x14292c770
bool BSSystemUtility::GetAdditionalContentIsInstalled(unsigned int aDLCIndex) const
{
    return GetAdditionalContentIsInstalledImpl(aDLCIndex);
}
}   // namespace f4m_14292c770

// @f4 0x14292c780
namespace f4m_14292c780 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
};


void FUN_14292c780(Object* apArg1)
{
    apArg1->vf16();
}
}   // namespace f4m_14292c780

// @f4 0x14292c790
namespace f4m_14292c790 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void FUN_14292c790(Object* apArg1)
{
    apArg1->vf17();
}
}   // namespace f4m_14292c790

// @f4 0x14292c7a0
namespace f4m_14292c7a0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
};


void FUN_14292c7a0(Object* apArg1)
{
    apArg1->vf18();
}
}   // namespace f4m_14292c7a0

// @f4 0x14292c7b0
namespace f4m_14292c7b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
};


void FUN_14292c7b0(Object* apArg1)
{
    apArg1->vf20();
}
}   // namespace f4m_14292c7b0

// @f4 0x14292c7c0
namespace f4m_14292c7c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};


void FUN_14292c7c0(Object* apArg1)
{
    apArg1->vf21();
}
}   // namespace f4m_14292c7c0

// @f4 0x14292c7d0
namespace f4m_14292c7d0 {
// The object whose mode changes.  src: reasoned name
struct ModeOwner {
    uint8_t m_pad00[0xa0];
    void (*m_callback)(uint32_t mode);  // +0xa0
    uint8_t m_padA8[0x14];
    uint8_t m_modeBC;                   // +0xbc
};

// Notifies the owner when the mode changes, then records the new mode.
// src: reasoned name
void SetMode(ModeOwner* self, uint8_t mode)
{
    if (mode != self->m_modeBC && self->m_callback != 0)
        self->m_callback(mode);

    self->m_modeBC = mode;
}
}   // namespace f4m_14292c7d0

// @f4 0x14292c830
namespace f4m_14292c830 {
class Object_14292c830 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void SetActive(bool active);  // slot 19
    char pad08[0xd8];
    int32_t users;  // E0
};

// Adds or removes a user and reports whether any are left (slot 19).
void FUN_14292c830(Object_14292c830* object, bool add)
{
    object->users += add ? 1 : -1;
    object->SetActive(object->users > 0);
}
}   // namespace f4m_14292c830

// @f4 0x14292c860
namespace f4m_14292c860 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_1430a1ef8[];

uint64_t FUN_14292c860(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_1430a1ef8);
    *reinterpret_cast<uint64_t*>((arg1 + 8) + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 8) + 0x88) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 8) + 0x90) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 8) + 0x98) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 8) + 0xa8) = 0;
    *reinterpret_cast<uint8_t*>((arg1 + 8) + 0xac) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 8) + 0xb0) = 0;
    *reinterpret_cast<uint16_t*>((arg1 + 8) + 0xb4) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 8) + 0xd0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 8) + 0xd8) = 0;
    *reinterpret_cast<uint16_t*>((arg1 + 8) + 0xdc) = static_cast<uint16_t>(0);
    FUN_142936d38((arg1 + 8), 0, 0x80);
    return arg1;
}
}   // namespace f4m_14292c860

// @f4 0x14292c8f0
namespace f4m_14292c8f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb8];
    unsigned char mc0; // +0xc0
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(bool);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1430a1ef8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);

Object* FUN_14292c8f0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_1430a1ef8;
    Object2* sub = (Object2*)&apArg1->mc0;
    if (sub->m18 != 0)
    {
        sub->m18->vf4(((void*)sub->m18 != (void*)sub));
        sub->m18 = 0;
    }
    if (sub->m18 != 0)
    {
        sub->m18->vf4(((void*)sub->m18 != (void*)sub));
        sub->m18 = 0;
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14292c8f0

// @f4 0x14292c9a0
namespace f4m_14292c9a0 {
class BSSystemUtility;

void FUN_14292c9a0(BSSystemUtility*)
{
}
}   // namespace f4m_14292c9a0

// @f4 0x14292c9b0
namespace f4m_14292c9b0 {
class BSSystemUtility;

void FUN_14292c9b0(BSSystemUtility*)
{
}
}   // namespace f4m_14292c9b0

// @f4 0x14292c9c0
namespace f4m_14292c9c0 {
class BSSystemUtility;

void FUN_14292c9c0(BSSystemUtility*)
{
}
}   // namespace f4m_14292c9c0

// @f4 0x14292c9d0
namespace f4m_14292c9d0 {
class BSSystemUtility;

bool FUN_14292c9d0(const BSSystemUtility*)
{
    return false;
}
}   // namespace f4m_14292c9d0

// @f4 0x14292c9e0
namespace f4m_14292c9e0 {
class BSSystemUtility;

bool FUN_14292c9e0(const BSSystemUtility*)
{
    return false;
}
}   // namespace f4m_14292c9e0

// @f4 0x14292c9f0
namespace f4m_14292c9f0 {
class BSSystemUtility;

bool FUN_14292c9f0(const BSSystemUtility*)
{
    return false;
}
}   // namespace f4m_14292c9f0

// @f4 0x14292ca00
namespace f4m_14292ca00 {
class BSSystemUtility;

bool FUN_14292ca00(const BSSystemUtility*)
{
    return false;
}
}   // namespace f4m_14292ca00

// @f4 0x14292ca10
namespace f4m_14292ca10 {
class BSSystemUtility;

void FUN_14292ca10(BSSystemUtility*)
{
}
}   // namespace f4m_14292ca10

// @f4 0x14292ca20
namespace f4m_14292ca20 {
class BSSystemUtility;

void FUN_14292ca20(BSSystemUtility*)
{
}
}   // namespace f4m_14292ca20

// @f4 0x14292ca30
namespace f4m_14292ca30 {
class BSSystemUtility;

void FUN_14292ca30(BSSystemUtility*)
{
}
}   // namespace f4m_14292ca30

// @f4 0x14292ca40
namespace f4m_14292ca40 {
extern int DAT_146734300;
extern unsigned char DAT_1430a1fb8[];
extern void* DAT_146733c20;
void FUN_14292bd50(void*);
void FUN_142936bcc(void (*)());
void FUN_142c0bda0();

void* FUN_14292ca40()
{
    if ((DAT_146734300 & 1) == 0)
    {
        DAT_146734300 = DAT_146734300 | 1;
        FUN_14292bd50(&DAT_146733c20);
        DAT_146733c20 = DAT_1430a1fb8;
        FUN_142936bcc(FUN_142c0bda0);
    }
    return &DAT_146733c20;
}
}   // namespace f4m_14292ca40

// @f4 0x14292caa0
namespace f4m_14292caa0 {
struct DispatchObject14292caa0 { const void* dispatch; };
extern const char DAT_1430a1fb8[];
void FUN_14292bd50(DispatchObject14292caa0* self);

DispatchObject14292caa0* FUN_14292caa0(DispatchObject14292caa0* self)
{
    FUN_14292bd50(self);
    self->dispatch = DAT_1430a1fb8;
    return self;
}
}   // namespace f4m_14292caa0

// @f4 0x14292caf0
namespace f4m_14292caf0 {
class Object_14292caf0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Release(bool flag);  // slot 3
};

// When asked to, calls slot 3 with false.
void FUN_14292caf0(Object_14292caf0* object, bool release)
{
    if (release) {
        object->Release(false);
    }
}
}   // namespace f4m_14292caf0

// @f4 0x14292ccc0
namespace f4m_14292ccc0 {
// Strings in the game image.
extern const char DAT_142db6390[];   // "Data\\%s"
extern const char DAT_1430a2000[];   // "%s*.ba2"
extern const char DAT_142c4bb83[];   // empty default

extern "C" {
char* FUN_141b41fe0(const void* fixedString);   // BSFixedString::QString
void FUN_141b458a0(const char* path, void* rootName, void* extension);  // FilePathUtilities::SplitExt
void FUN_1400431d0(char* dest, unsigned int destLen, const char* format, const char* text);  // BSsprintf
void* FUN_141b41d40(void* fixedString, const char* text);  // BSFixedString::BSFixedString
void FUN_141b41e60(void* fixedString);                     // BSFixedString::~BSFixedString
void FUN_140046a20(void* array, const void* item);         // BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add
char FUN_14292bc20(const char* fileName);                  // BSGameDataSystemUtility::ShouldRegisterArchive
__declspec(dllimport) void* FindFirstFileA(const char* fileName, void* findData);
__declspec(dllimport) int FindNextFileA(void* handle, void* findData);
__declspec(dllimport) int FindClose(void* handle);
}

// A fixed-capacity path string (BSStringT<char,260> shape).
struct BSStaticString {
    char text[260];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

// The parts of WIN32_FIND_DATAA the archive search uses.
struct BSFindData {
    uint32_t dwFileAttributes;
    uint32_t ftCreationTime[2];
    uint32_t ftLastAccessTime[2];
    uint32_t ftLastWriteTime[2];
    uint32_t nFileSizeHigh;
    uint32_t nFileSizeLow;
    uint32_t dwReserved0;
    uint32_t dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
};

// The dynamic array of registered archive names.  // src: RTTI (BSTArray layout)
class BSFixedStringArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// The utility object that owns the archive list.  // src: PDB 1.10.155 (BSWin32GameDataSystemUtility)
struct BSWin32GameDataSystemUtility {
    char unknown_000[0x6b0];
    BSFixedStringArray registeredArchives;  // 0x6b0
};

// What the archive search captures.
struct ArchiveSearchContext {
    char* searchPath;                 // 0x00, buffer for "%s*.ba2"
    BSFindData* findData;             // 0x08, receives the first match
    char* archivePath;                // 0x10, buffer for "Data\%s"
    BSWin32GameDataSystemUtility* utility;  // 0x18
};

// Adds every archive in the game data folder to the utility's registered list.
// <lambda_c2bc34709639fb47a42d508d7cb786f6>::operator()  // src: PC_PDB_2019 0x14292ccc0
int FUN_14292ccc0(ArchiveSearchContext* context, const BSFixedString* arRegisteredESM)
{
    BSStaticString rootName;
    BSStaticString extension;
    rootName.pString = nullptr;
    rootName.sLen = 0;
    extension.pString = nullptr;
    extension.sLen = 0;
    FUN_141b458a0(FUN_141b41fe0(arRegisteredESM), &rootName, &extension);

    const char* root = rootName.pString != nullptr ? rootName.pString : DAT_142c4bb83;
    FUN_1400431d0(context->searchPath, 0x104, DAT_1430a2000, root);

    void* handle = FindFirstFileA(context->searchPath, context->findData);
    if (handle != (void*)-1) {
        do {
            if (FUN_14292bc20(context->findData->cFileName)) {
                FUN_1400431d0(context->archivePath, 0x104, DAT_142db6390, context->findData->cFileName);

                BSFixedString archiveName;
                const BSFixedString* pArchiveName = (const BSFixedString*)FUN_141b41d40(&archiveName, context->archivePath);

                BSFixedStringArray* archives = &context->utility->registeredArchives;
                int found = -1;
                for (unsigned int i = 0; i < archives->size && found == -1; ++i) {
                    if (static_cast<BSFixedString*>(archives->data)[i].pData == pArchiveName->pData)
                        found = i;
                }
                if (found == -1)
                    FUN_140046a20(archives, pArchiveName);
                FUN_141b41e60(&archiveName);
            }
        } while (FindNextFileA(handle, context->findData));
    }
    FindClose(handle);
    return 1;
}
}   // namespace f4m_14292ccc0

// @f4 0x14292ce40
namespace f4m_14292ce40 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14292ccc0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14292ce40(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14292ccc0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14292ce40

// @f4 0x14292ceb0
namespace f4m_14292ceb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_14292b870(void* object);

// src: RTTI (BSWin32GameDataSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSWin32GameDataSystemUtility
{
public:
	virtual ~BSWin32GameDataSystemUtility() { FUN_14292b870(this); }

	void* FUN_14292ceb0(unsigned int flags);
};

void* BSWin32GameDataSystemUtility::FUN_14292ceb0(unsigned int flags)
{
	this->BSWin32GameDataSystemUtility::~BSWin32GameDataSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292ceb0

// @f4 0x14292cf20
namespace f4m_14292cf20 {
extern int DAT_146734360;
extern unsigned char DAT_146734310[];
void FUN_14292d050(void*);
void FUN_142936bcc(void (*)());
void FUN_142c0bdc0();

void* FUN_14292cf20()
{
    if ((DAT_146734360 & 1) == 0)
    {
        DAT_146734360 = DAT_146734360 | 1;
        FUN_14292d050(DAT_146734310);
        FUN_142936bcc(FUN_142c0bdc0);
    }
    return DAT_146734310;
}
}   // namespace f4m_14292cf20

// @f4 0x14292cf70
namespace f4m_14292cf70 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a2100[];
}

void FUN_14292cf70(void* self)
{
    *(void**)self = DAT_1430a2100;
}
}   // namespace f4m_14292cf70

// @f4 0x14292cf90
namespace f4m_14292cf90 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void FUN_14292cf90(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_14292cf90

// @f4 0x14292cfa0
namespace f4m_14292cfa0 {
class Object_14292cfa0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Notify();  // slot 2
    uint32_t state;  // 08
};

// Sets the state to 20 and calls slot 2.
void FUN_14292cfa0(Object_14292cfa0* object)
{
    object->state = 20;
    object->Notify();
}
}   // namespace f4m_14292cfa0

// @f4 0x14292cfc0
namespace f4m_14292cfc0 {
// Returns the index of a name in the 21-entry lookup table, or 20 when not found.
extern const char* DAT_1430a2050[21];

int FUN_14292cfc0(const char* name)
{
    int index = 20;
    const char* const* entry = DAT_1430a2050;
    for (int i = 0; i < 21; ++i)
    {
        if (index != 20)
            break;
        if (_stricmp(entry[i], name) == 0)
            index = i;
    }
    return index;
}
}   // namespace f4m_14292cfc0
