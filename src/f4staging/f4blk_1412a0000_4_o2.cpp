// src/f4staging/f4blk_1412a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1412a4060
namespace f4m_1412a4060 {
extern "C" void* FUN_1414813f0();
extern "C" void FUN_14292c700(void* self);
extern "C" void FUN_1420b1d20(void* a, void* b, void* c, const char* name, void* d, void* e, uint8_t f);
extern "C" void FUN_1412a32e0();
extern "C" void FUN_1412a39c0();
extern "C" void FUN_1412a4320();

extern "C" uint8_t DAT_145adbf92;
extern "C" uint8_t DAT_145adbf93;
extern "C" uint8_t DAT_145adbf94;
extern "C" uint32_t DAT_145adc110;
extern "C" void* DAT_145adc118;
extern "C" void* DAT_145adc108;

extern "C" void FUN_1412a4060(int mode)
{
    if (mode == 0) {
        if (DAT_145adbf92 != 0) {
            DAT_145adbf92 = 0;
            void* p = FUN_1414813f0();
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xa8) = reinterpret_cast<void*>(&FUN_1412a32e0);
            void* q = FUN_1414813f0();
            FUN_14292c700(q);
        }
        uint32_t flags = DAT_145adc110 & 0x8f;
        void* rdx = DAT_145adc118;
        void* rcx = DAT_145adc108;
        uint8_t al = (flags == 0xa) ? 1 : 0;
        FUN_1420b1d20(rcx, rdx, nullptr, "OnLoginSuccess", nullptr, nullptr, al);
        return;
    }
    if (mode == 0x6e) {
        DAT_145adbf93 = 0;
        DAT_145adbf92 = 0;
        DAT_145adbf94 = 1;
        void* p = FUN_1414813f0();
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xa8) = reinterpret_cast<void*>(&FUN_1412a32e0);
        void* q = FUN_1414813f0();
        FUN_14292c700(q);
        FUN_1412a39c0();
        return;
    }
    FUN_1412a4320();
}
}   // namespace f4m_1412a4060

// @f4 0x1412a4130
namespace f4m_1412a4130 {
struct Manager_1412a4130
{
    char pad[0xa8];
    void (*callback)();         // 0xa8
};

extern void* DAT_145a679f0;
extern uint8_t DAT_145adbf9a;

void FUN_142572dd0(void* object);
void FUN_1412a4290(const char* text);
Manager_1412a4130* FUN_1414813f0();
void FUN_14292c700(Manager_1412a4130* manager);
void FUN_1412a3140();
void FUN_1412a4320(int code);

void FUN_1412a4130(int code)
{
    if (code == 0)
    {
        DAT_145adbf9a = 1;
        FUN_142572dd0(DAT_145a679f0);
        FUN_1412a4290("$Logging you in...");
        FUN_1414813f0()->callback = FUN_1412a3140;
        FUN_14292c700(FUN_1414813f0());
    }
    else
    {
        FUN_1412a4320(code);
    }
}
}   // namespace f4m_1412a4130

// @f4 0x1412a4320
namespace f4m_1412a4320 {
struct MenuValueInterface
{
    bool FUN_1420b1d20(void* object, void* result, const char* method, const void* args, uint64_t count, bool isDisplayObject) throw();
};

struct StoredValue {
    void* owner;
    uint32_t type;
    void* payload;
    bool IsManaged() const { return ((type >> 6) & 1) == 1; }
};

struct UiManager;

extern MenuValueInterface* DAT_145adc108;
extern uint32_t DAT_145adc110;
extern void* DAT_145adc118;
extern MenuValueInterface* DAT_145adc128;
extern uint32_t DAT_145adc130;
extern void* DAT_145adc138;
extern UiManager* DAT_145a679f0;
extern const char DAT_142d8b178[];

const char* FUN_142576d70(int menuId);
void FUN_142576cb0(unsigned int a, unsigned int b, long long menuId, const void* bindings, const char* name);
int FUN_142572dd0(UiManager* manager);
void FUN_1420b9c80(void* owner, StoredValue* value, const void* payload);

void FUN_1412a4320(int menuId)
{
    const char* name = FUN_142576d70(menuId);
    FUN_142576cb0(0, 0, menuId, DAT_142d8b178, name);
    DAT_145adc108->FUN_1420b1d20(DAT_145adc118, 0, "BackToLogin", 0, 0, (DAT_145adc110 & 0x8f) == 10);
    StoredValue arg = {0, 6, const_cast<char*>(name)};
    DAT_145adc128->FUN_1420b1d20(DAT_145adc138, 0, "ShowLoginScreen_AfterFailure", &arg, 1, (DAT_145adc130 & 0x8f) == 10);
    FUN_142572dd0(DAT_145a679f0);
    if (arg.IsManaged())
        FUN_1420b9c80(arg.owner, &arg, arg.payload);
}
}   // namespace f4m_1412a4320

// @f4 0x1412a4420
namespace f4m_1412a4420 {
extern unsigned char DAT_145adbf90;
extern unsigned char DAT_145adc178[];
void FUN_140044040(void*, void*, int);

void FUN_1412a4420(void* apArg1, void* apArg2)
{
    FUN_140044040(DAT_145adc178, apArg2, 0);
    DAT_145adbf90 = 1;
}
}   // namespace f4m_1412a4420

// @f4 0x1412a4450
namespace f4m_1412a4450 {
struct MovieObjectInterface;

struct MovieValue
{
    MovieObjectInterface* interface;
    uint32_t type;
    union
    {
        const char* text;
        bool boolean;
        void* managedData;
    };

    explicit MovieValue(const char* value) : interface(0), type(6), text(value) {}
    explicit MovieValue(bool value) : interface(0), type(2), boolean(value) {}

    void Release();
};

extern MovieValue DAT_145adc108;
extern MovieValue DAT_145adc128;
extern bool DAT_145adbf90;
extern const char* DAT_145adc178;
extern bool DAT_143808990;
extern bool DAT_143808991;

bool FUN_1420b1d20(MovieObjectInterface* interface, void* object, MovieValue* result,
                   const char* method, const MovieValue* arguments, size_t count,
                   bool displayObject);
void FUN_1420b9c80(MovieObjectInterface* interface, MovieValue* value, void* data);

inline void MovieValue::Release()
{
    if (static_cast<uint8_t>(type >> 6) & 1)
    {
        FUN_1420b9c80(interface, this, managedData);
    }
}

inline void Invoke(const MovieValue& receiver, const char* method, const MovieValue& argument)
{
    FUN_1420b1d20(receiver.interface, receiver.managedData, 0, method, &argument, 1,
                   (receiver.type & 0x8f) == 10);
}

void FUN_1412a4450()
{
    if (DAT_145adbf90)
    {
        const char* textBuffer = "";
        if (DAT_145adc178)
        {
            textBuffer = DAT_145adc178;
        }
        MovieValue text(textBuffer);
        Invoke(DAT_145adc108, "onVKBTextEntered", text);
        Invoke(DAT_145adc128, "onVKBTextEntered", text);
        DAT_145adbf90 = false;
        text.Release();
    }
    if (DAT_143808990)
    {
        MovieValue access(DAT_143808991);
        Invoke(DAT_145adc108, "SetCreationClubAccess", access);
        DAT_143808990 = false;
        access.Release();
    }
}
}   // namespace f4m_1412a4450

// @f4 0x1412a4700
namespace f4m_1412a4700 {
extern unsigned char DAT_145adc148[];

void FUN_140b58330(void*, void*);
void FUN_1412a3700();

void FUN_1412a4700(void*, uint32_t value2, void*, void* object)
{
    FUN_140b58330(object, DAT_145adc148);
    if (value2 == 0) {
        FUN_1412a3700();
    }
}
}   // namespace f4m_1412a4700

// @f4 0x1412a4740
namespace f4m_1412a4740 {
extern unsigned char DAT_145adc148[];

void FUN_140b58330(void*, void*);
void FUN_1412a3700();

void FUN_1412a4740(uint32_t value, void*, void* object)
{
    FUN_140b58330(object, DAT_145adc148);
    if (value == 0) {
        FUN_1412a3700();
    }
}
}   // namespace f4m_1412a4740

// @f4 0x1412a49b0
namespace f4m_1412a49b0 {
extern "C" void __fastcall FUN_1420b9c30(void* p, void* dst, uint64_t f10);

struct _1412a49b0_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _1412a49b0_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _1412a49b0_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _1412a49b0_Obj(const _1412a49b0_Obj& o);
};

_1412a49b0_Obj::_1412a49b0_Obj(const _1412a49b0_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        FUN_1420b9c30(p, this, a3);
    }
}
}   // namespace f4m_1412a49b0

// @f4 0x1412a4cf0
namespace f4m_1412a4cf0 {
extern unsigned int DAT_145adc110;
extern unsigned __int64 DAT_145adc118;
extern unsigned __int64 DAT_145adc108;
extern unsigned int DAT_145adc130;
extern unsigned __int64 DAT_145adc138;
extern unsigned __int64 DAT_145adc128;
void FUN_1420b9c80(unsigned __int64, void*, unsigned __int64);

void FUN_1412a4cf0()
{
	if (((unsigned char)(DAT_145adc110 >> 6) & 1))
	{
	FUN_1420b9c80(DAT_145adc108, &DAT_145adc108, DAT_145adc118);
	DAT_145adc108 = 0;
	}
	unsigned int v0 = DAT_145adc130;
	DAT_145adc110 = 1;
	if (((unsigned char)(v0 >> 6) & 1))
	{
	FUN_1420b9c80(DAT_145adc128, &DAT_145adc128, DAT_145adc138);
	DAT_145adc128 = 0;
	}
	DAT_145adc130 = 1;
}
}   // namespace f4m_1412a4cf0

// @f4 0x1412a4d80
namespace f4m_1412a4d80 {
char* FUN_14204b970();
void FUN_14204f7c0(char*, uint32_t, char*, uint8_t);
extern char DAT_145adbfe8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412a4d80(char* arg0, uint8_t arg1)
{
    char* result1 = FUN_14204b970();
    FUN_14204f7c0(result1, 6, DAT_145adbfe8, arg1);
}
}   // namespace f4m_1412a4d80

// @f4 0x1412a4dc0
namespace f4m_1412a4dc0 {
// The menu object the call returns.  src: reasoned name
extern "C" void* FUN_14204b970();

// Registers the table entry for the menu.  src: reasoned name
extern "C" void FUN_14204f7c0(void* menu, int32_t type, void* table, uint8_t flag);

// The table the entry is registered in.  src: reasoned name
extern "C" uint8_t DAT_145adbfe8[];

// Registers the menu in the given table, forwarding the flag.  src: reasoned name
void FUN_1412a4dc0(uint8_t flag)
{
    FUN_14204f7c0(FUN_14204b970(), 6, DAT_145adbfe8, flag);
}
}   // namespace f4m_1412a4dc0

// @f4 0x1412a4e10
namespace f4m_1412a4e10 {
struct Result1;

struct Result1
{
	void** pVtable;
	unsigned int u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458d0ae8;
extern char DAT_142c4bb83[];
extern char DAT_142d216d8[];
extern void* DAT_142d8b120[];
void FUN_141b0f450(void*, void*);
void FUN_1412ada10(unsigned __int64, void*, void*, Result1*, unsigned int, unsigned char);

void FUN_1412a4e10()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = DAT_142d8b120;
	}
	FUN_1412ada10(DAT_1458d0ae8, DAT_142c4bb83, DAT_142d216d8, r1, 6, 0);
}
}   // namespace f4m_1412a4e10

// @f4 0x1412a4ec0
namespace f4m_1412a4ec0 {
extern unsigned char DAT_145adbfe0[];

void* FUN_14204b970();
void FUN_14204f7c0(void*, int, void*, int);

void FUN_1412a4ec0(void*, uint8_t value2)
{
    if (value2 == 0) {
        FUN_14204f7c0(FUN_14204b970(), 6, DAT_145adbfe0, 0);
    }
}
}   // namespace f4m_1412a4ec0

// @f4 0x1412a4f00
namespace f4m_1412a4f00 {
extern unsigned char DAT_145adbfe0[];

void* FUN_14204b970();
void FUN_14204f7c0(void*, int, void*, int);

void FUN_1412a4f00(uint8_t value)
{
    if (value == 0) {
        FUN_14204f7c0(FUN_14204b970(), 6, DAT_145adbfe0, 0);
    }
}
}   // namespace f4m_1412a4f00

// @f4 0x1412a4f60
namespace f4m_1412a4f60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1412a4f60(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1412a4f60

// @f4 0x1412a4fe0
namespace f4m_1412a4fe0 {
struct Resource;
struct ResourceRegistry;

struct ResourceManager
{
    uint8_t managerState[0x200];
    uint8_t registryStorage;
};

struct ResourceVisitor
{
    uint32_t category;
};

extern ResourceManager* DAT_1438ccfd0;
void FUN_140006a20(ResourceRegistry* registry, Resource* resource, uint32_t category);

bool FUN_1412a4fe0(const ResourceVisitor* visitor, Resource* const* entry)
{
    Resource* resource = *entry;
    if (resource)
    {
        ResourceRegistry* registry = reinterpret_cast<ResourceRegistry*>(&DAT_1438ccfd0->registryStorage);
        FUN_140006a20(registry, resource, visitor->category);
    }
    return false;
}
}   // namespace f4m_1412a4fe0
