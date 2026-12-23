// src/f4staging/f4blk_1412a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1412a3040
namespace f4m_1412a3040 {
extern "C" void* DAT_145a679f0;
extern "C" void FUN_142572dd0(void* self);
extern "C" void FUN_1412a4290(const char* text);
extern "C" void* FUN_1414813f0();
extern "C" void FUN_1412a3140();
extern "C" void FUN_14292c700(void* self);

extern "C" void FUN_1412a3040()
{
    FUN_142572dd0(DAT_145a679f0);
    FUN_1412a4290("$Logging you in...");
    void* obj = FUN_1414813f0();
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8) = reinterpret_cast<void*>(&FUN_1412a3140);
    void* obj2 = FUN_1414813f0();
    FUN_14292c700(obj2);
}
}   // namespace f4m_1412a3040

// @f4 0x1412a3090
namespace f4m_1412a3090 {
extern int DAT_145adc110;
extern void* DAT_145adc118;
extern void* DAT_145adc108;
extern uint8_t DAT_145adbf9a;
extern uint8_t DAT_145adbf93;
extern uint8_t DAT_145adbf94;
extern void* DAT_143808b20;

void FUN_1420b1d20(void* a, void* b, int c, const char* name, void* d, void* e, uint8_t f);
void FUN_1412a3680();
void FUN_1412a4320();
void FUN_1412a2ed0(void* a);

void FUN_1412a3090(int code)
{
    if (code == 0)
    {
        int flags = DAT_145adc110;
        void* arg2 = DAT_145adc118;
        void* arg1 = DAT_145adc108;
        uint8_t match = (flags & 0x8f) == 0xa;
        DAT_145adbf9a = 1;
        FUN_1420b1d20(arg1, arg2, 0, "OnLoginSuccess", 0, 0, match);
        return;
    }

    if (code == 0x6e)
    {
        DAT_145adbf93 = 0;
        DAT_145adbf94 = 0;
        FUN_1412a3680();
        return;
    }

    unsigned int diff = (unsigned int)(code - 0x6b);
    if (diff > 1)
    {
        FUN_1412a4320();
        return;
    }

    void* arg = DAT_143808b20;
    DAT_145adbf93 = 1;
    DAT_145adbf9a = 0;
    FUN_1412a2ed0(arg);
    FUN_1412a3680();
}
}   // namespace f4m_1412a3090

// @f4 0x1412a32e0
namespace f4m_1412a32e0 {
extern "C" void* FUN_1414813f0();
extern "C" void FUN_142573150(void* owner, void* result, uint64_t value, void* callback);
extern "C" void FUN_1420b1d20(void* context, void* source, uint64_t mode, const char* action, void* args, uint64_t count, bool flag);
extern "C" void FUN_1420b9c80(void* object, void* arg, void* name);

extern void* DAT_145a679f0;
extern uint8_t DAT_145adbf92;
extern void* DAT_145adc128;
extern void* DAT_145adc138;
extern uint32_t DAT_145adc130;
extern uint8_t DAT_142d200d8;
extern uint8_t DAT_1412a3650;
extern char DAT_142d1f650[];
extern char DAT_142d1f668[];

struct AuthResult_1412a32e0
{
    uint8_t valid;
};

struct AuthProviderVtable_1412a32e0
{
    void* unk00;
    void (__fastcall *GetAuth)(void* provider, AuthResult_1412a32e0** result, uint64_t* size);
};

struct AuthProvider_1412a32e0
{
    AuthProviderVtable_1412a32e0* vtable;
};

struct AuthCallback_1412a32e0
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    AuthCallback_1412a32e0* unk18;
};

struct LogArg_1412a32e0
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

union Storage_1412a32e0
{
    AuthCallback_1412a32e0 callback;
    LogArg_1412a32e0 args[2];
};

class LoginFunctions
{
public:
    static void SteamAuthLinkCallback(int __formal);
};

// src: PC_PDB_2019 0x1412a32e0
void LoginFunctions::SteamAuthLinkCallback(int)
{
    Storage_1412a32e0 storage;
    AuthProvider_1412a32e0* provider = (AuthProvider_1412a32e0*)FUN_1414813f0();
    AuthResult_1412a32e0* strAuthID;
    uint64_t AuthIDSize;

    provider->vtable->GetAuth(provider, &strAuthID, &AuthIDSize);

    if (strAuthID && strAuthID->valid)
    {
        storage.callback.unk00 = &DAT_142d200d8;
        storage.callback.unk08 = &DAT_1412a3650;
        storage.callback.unk18 = &storage.callback;
        FUN_142573150(DAT_145a679f0, strAuthID, AuthIDSize, &storage.callback);
        return;
    }

    if (!DAT_145adbf92)
        return;

    LogArg_1412a32e0* args = storage.args;
    args[1].unk10 = DAT_142d1f650;
    args[1].unk18 = args[0].unk18;
    bool flag = (DAT_145adc130 & 0x8f) == 0xa;
    args[1].unk08 = 6;
    args[0].unk00 = 0;
    args[0].unk08 = 0;
    args[1].unk00 = 0;

    FUN_1420b1d20(DAT_145adc128, DAT_145adc138, 0, DAT_142d1f668, args, 2, flag);

    LogArg_1412a32e0* current = args + 2;
    int count = 1;
    do
    {
        uint32_t bits = current[-1].unk08;
        --current;
        if ((uint8_t)(bits >> 6) & 1)
        {
            FUN_1420b9c80(current->unk00, current, current->unk10);
            current->unk00 = 0;
        }
        current->unk08 = 0;
        --count;
    } while (count >= 0);
}
}   // namespace f4m_1412a32e0

// @f4 0x1412a3450
namespace f4m_1412a3450 {
struct MovieContext;

struct MovieObjectInterface {
    const void* dispatch;
    MovieContext* context;
};

struct MovieValue {
    MovieObjectInterface* interface;
    uint32_t type;
    void* data;

    MovieValue() : interface(nullptr), type(0) {}
};

extern MovieValue DAT_145adc108;

void FUN_1412c1230(MovieContext*, MovieValue*);
bool FUN_1420b1d20(MovieObjectInterface*, void*, MovieValue*, const char*,
                   const MovieValue*, size_t, bool);
void FUN_1420b9c80(MovieObjectInterface*, MovieValue*, void*);

void FUN_1412a3450(int32_t status)
{
    if (status == 0 && ((DAT_145adc108.type & 0x8fu) - 8u) <= 3u) {
        MovieValue message;
        FUN_1412c1230(DAT_145adc108.interface->context, &message);
        FUN_1420b1d20(DAT_145adc108.interface, DAT_145adc108.data, nullptr,
                       "SetMotd", &message, 1, (DAT_145adc108.type & 0x8f) == 10);

        if (static_cast<uint8_t>(message.type >> 6) & 1) {
            FUN_1420b9c80(message.interface, &message, message.data);
        }
    }
}
}   // namespace f4m_1412a3450

// @f4 0x1412a3510
namespace f4m_1412a3510 {
extern "C" void* DAT_145a679f0;
extern "C" void* DAT_142d201d8;
extern "C" void FUN_1412a3450();
extern "C" void FUN_142576700(void* self, void* func);

struct FuncImpl_1412a3510 {
    void* vtable;
    void* callable;
    uint64_t unk10;
    void* self;
};

extern "C" void FUN_1412a3510()
{
    void* self = DAT_145a679f0;
    FuncImpl_1412a3510 impl;
    impl.vtable = &DAT_142d201d8;
    impl.callable = reinterpret_cast<void*>(&FUN_1412a3450);
    impl.self = &impl;
    FUN_142576700(self, &impl);
}
}   // namespace f4m_1412a3510

// @f4 0x1412a3560
namespace f4m_1412a3560 {
void FUN_142576830(char*, void*);
extern char DAT_1412a45e0[];
extern char DAT_142d8b658[];
extern char* DAT_145a679f0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412a3560()
{
    struct Local20 {
        char* f0;
        char* f8;
        uint64_t unused10;
        void* f18;
    };
    Local20 out1;
    char* value1 = DAT_145a679f0;
    out1.f0 = DAT_142d8b658;
    out1.f8 = DAT_1412a45e0;
    out1.f18 = &out1;
    FUN_142576830(value1, &out1);
}
}   // namespace f4m_1412a3560

// @f4 0x1412a35b0
namespace f4m_1412a35b0 {
void FUN_142576700(char*, void*);
void FUN_142576830(char*, void*);
extern char DAT_1412a3450[];
extern char DAT_1412a45e0[];
extern char DAT_142d201d8[];
extern char DAT_142d8b658[];
extern char* DAT_145a679f0;
extern uint32_t DAT_145adbf9c;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412a35b0(uint32_t arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint64_t unused10;
        void* f18;
    };
    Local20 out1;
    DAT_145adbf9c = arg0;
    char* value1 = DAT_145a679f0;
    out1.f0 = DAT_142d201d8;
    out1.f8 = DAT_1412a3450;
    out1.f18 = &out1;
    FUN_142576700(value1, &out1);
    char* value3 = DAT_145a679f0;
    out1.f0 = DAT_142d8b658;
    out1.f8 = DAT_1412a45e0;
    out1.f18 = &out1;
    FUN_142576830(value3, &out1);
}
}   // namespace f4m_1412a35b0

// @f4 0x1412a3650
namespace f4m_1412a3650 {
namespace BSPlatform {
enum BNetResult : int;
}
namespace LoginFunctions {
void PopulateEULA();
}
extern bool DAT_145adbf91;      // the license text has to be shown
extern bool DAT_145adbf93;      // the login has to be repeated
extern bool DAT_145adbf9a;      // the Steam account is linked
void FUN_1412a3040();           // logs out and in again

// Called when linking the Steam account ends; result 0 is success.
void FUN_1412a3650(BSPlatform::BNetResult result)
{
    if (result == 0)
    {
        DAT_145adbf9a = true;
        if (DAT_145adbf91)
            LoginFunctions::PopulateEULA();
        else if (DAT_145adbf93)
            FUN_1412a3040();
    }
}
}   // namespace f4m_1412a3650

// @f4 0x1412a3680
namespace f4m_1412a3680 {
extern const void* DAT_142d8b698[];

struct LegalDocumentsCallback
{
    const void* const* vtable;
    void* unk08;
    void* unk10;
    LegalDocumentsCallback* impl;

    LegalDocumentsCallback() : vtable(DAT_142d8b698) { impl = this; }
    LegalDocumentsCallback(const LegalDocumentsCallback& other);
};

struct PlatformLegalService
{
    void FUN_142573ab0(bool required, LegalDocumentsCallback callback);
};

extern PlatformLegalService* DAT_145a679f0;
extern uint64_t DAT_145b5b6d8;
extern bool DAT_145adbf9b;
extern bool DAT_145adbf91;
extern float DAT_145adbfa0;
extern const float DAT_142c4b194;

void FUN_1412a4290(const char* text);

void FUN_1412a3680()
{
    FUN_1412a4290("$Loading EULA...");
    DAT_145a679f0->FUN_142573ab0(true, LegalDocumentsCallback());
    DAT_145adbf9b = true;
    DAT_145adbfa0 = DAT_145b5b6d8 * DAT_142c4b194;
    DAT_145adbf91 = false;
}
}   // namespace f4m_1412a3680

// @f4 0x1412a39c0
#pragma push_macro("EulaArray_140b6be60")
#pragma push_macro("ObjectInterface_140b6be60")
#pragma push_macro("Value_140b6be60")
namespace f4m_1412a39c0 {
// addr: 0x140b6be60
// src: RTTI, PC_PDB_2019 0x140b6be60

#define Value_140b6be60 Value
#define ObjectInterface_140b6be60 ObjectInterface
#define EulaArray_140b6be60 EulaArray

namespace Scaleform {
namespace GFx {
class Value_140b6be60 {
public:
    class ObjectInterface_140b6be60 {
    public:
        bool Invoke(void* data, Value_140b6be60* result, const char* name, const Value_140b6be60* args, size_t argCount, bool isDisplayObject);
    };

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool Invoke(const char* name) { return pObjectInterface->Invoke(pData, 0, name, 0, 0, IsDisplayObject()); }

    ObjectInterface_140b6be60* pObjectInterface;
    uint32_t Type;
    void* pData;
};
}
}

// BSTArrayBase::SetAllocSize
bool FUN_141b10f40(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

extern uint32_t DAT_145adc158;
extern Scaleform::GFx::Value_140b6be60 DAT_145adc128;

struct EulaArray_140b6be60 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    void AddZeros(uint32_t n)
    {
        uint32_t newSize = base.size + n;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        if (FUN_141b10f40(&base, functor, alloc.capacity, newSize, 1)) {
            char* text = static_cast<char*>(alloc.data) + base.size;
            for (uint32_t i = 0; i < n; ++i)
                new (&text[i]) char();
            base.size += n;
        }
    }
};
extern EulaArray_140b6be60 DAT_145adc160;

namespace ModManager {
void FUN_1412a39c0();
}

void ModManager::FUN_1412a39c0()
{
    if (DAT_145adc160.alloc.data) {
        DAT_145adc160.alloc.Deallocate();
        DAT_145adc160.base.size = 0;
    }
    DAT_145adc160.AddZeros(DAT_145adc158);
    DAT_145adc128.Invoke("onEULAPopulated");
}
}   // namespace f4m_1412a39c0
#pragma pop_macro("EulaArray_140b6be60")
#pragma pop_macro("ObjectInterface_140b6be60")
#pragma pop_macro("Value_140b6be60")

// @f4 0x1412a3ac0
namespace f4m_1412a3ac0 {
void FUN_142573cc0(char*, uint32_t, void*);
extern char DAT_142d8b6d8[];
extern char* DAT_145a679f0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412a3ac0(uint32_t arg0)
{
    struct Local20 {
        char* f0;
        uint32_t f8;
        uint32_t unusedC;
        uint64_t unused10;
        void* f18;
    };
    Local20 out1;
    out1.f8 = arg0;
    char* value1 = DAT_145a679f0;
    out1.f0 = DAT_142d8b6d8;
    out1.f18 = &out1;
    FUN_142573cc0(value1, arg0, &out1);
}
}   // namespace f4m_1412a3ac0

// @f4 0x1412a3b00
namespace f4m_1412a3b00 {
void* FUN_1414813f0();
void FUN_1412a32e0();
void FUN_14292c700(void* object);

struct Object
{
    uint8_t unknown000[0xa8];
    void* handler;
};

void FUN_1412a3b00()
{
    Object* first = static_cast<Object*>(FUN_1414813f0());
    first->handler = FUN_1412a32e0;
    Object* second = static_cast<Object*>(FUN_1414813f0());
    FUN_14292c700(second);
}
}   // namespace f4m_1412a3b00

// @f4 0x1412a3b30
namespace f4m_1412a3b30 {
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void* pObject, Value* pRetVal, const char* pMethodName,
                    const Value* pArgs, unsigned __int64 uiNumArgs, bool abArg);
        void ObjectRelease(Value* pValue, void* pData);
    };

    ObjectInterface* m_pInterface;   // 0x00
    unsigned int m_uiType;           // 0x08
    char m_pad00c[4];                // 0x0c
    void* m_pData;                   // 0x10
};
}}

extern "C" Scaleform::GFx::Value::ObjectInterface* DAT_145adc128;
extern "C" void* DAT_145adc138;
extern "C" unsigned int DAT_145adc130;
extern "C" void* DAT_14377fe90;

namespace LoginFunctions
{
    // src: PC_PDB_2019 0x1412a3b30
    void DoStandardLogin(bool gotoQuickAccounts)
    {
        if (gotoQuickAccounts)
        {
            DAT_145adc128->Invoke(DAT_145adc138, NULL, "ShowNewAccountPage", NULL, 0,
                                  (DAT_145adc130 & 0x8f) == 0xa);
            return;
        }

        Scaleform::GFx::Value usernameVal;
        usernameVal.m_pInterface = NULL;
        usernameVal.m_uiType = 6;
        usernameVal.m_pData = DAT_14377fe90;

        DAT_145adc128->Invoke(DAT_145adc138, NULL, "ShowLoginScreen", &usernameVal, 1,
                              (DAT_145adc130 & 0x8f) == 0xa);

        const bool bNeedsRelease = ((usernameVal.m_uiType >> 6) & 1) != 0;
        if (bNeedsRelease)
            usernameVal.m_pInterface->ObjectRelease(&usernameVal, usernameVal.m_pData);
    }
}
}   // namespace f4m_1412a3b30
