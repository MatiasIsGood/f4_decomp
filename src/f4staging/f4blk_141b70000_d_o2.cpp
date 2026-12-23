// src/f4staging/f4blk_141b70000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b7d050
namespace f4m_141b7d050 {
extern "C" void FUN_141b716d0();
extern "C" void FUN_141b70390();
extern "C" void FUN_141b8eea0();
extern "C" void FUN_141b88110();
extern "C" void FUN_141b80780(void* self);
extern "C" void* DAT_145c07ed8;
extern "C" void* DAT_145c07ec8;
extern "C" void* DAT_145c07ec0;
extern "C" void* DAT_145c07ed0;
extern "C" void* DAT_145c07eb8;

extern "C" void FUN_141b7d050()
{
    FUN_141b716d0();
    FUN_141b70390();

    void* p = DAT_145c07ed8;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        DAT_145c07ed8 = nullptr;
    }

    p = DAT_145c07ec8;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        DAT_145c07ec8 = nullptr;
    }

    p = DAT_145c07ec0;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        DAT_145c07ec0 = nullptr;
    }

    FUN_141b8eea0();
    FUN_141b88110();

    p = DAT_145c07ed0;
    if (p != nullptr) {
        FUN_141b80780(reinterpret_cast<uint8_t*>(p) + 0x18);
        DAT_145c07ed0 = nullptr;
    }

    p = DAT_145c07eb8;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        DAT_145c07eb8 = nullptr;
    }
}
}   // namespace f4m_141b7d050

// @f4 0x141b7d100
namespace f4m_141b7d100 {
// mov byte ptr [rip -> DAT_14384767d], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_14384767d; }

void FUN_141b7d100(char v)
{
    DAT_14384767d = v;
}
}   // namespace f4m_141b7d100

// @f4 0x141b7d110
namespace f4m_141b7d110 {
namespace BSResource {

class Location;
struct GlobalLocations;

}

extern BSResource::GlobalLocations* DAT_145c07eb8;

void FUN_141b82040(BSResource::GlobalLocations* locations);
void FUN_141b826c0(BSResource::GlobalLocations* locations, BSResource::Location* location, uint32_t priority);

namespace BSResource {

// Adds a resource location (a folder or archive set) to the global search list at a priority.  src: modding community (CommonLibF4 + Address Library)
void RegisterLocation(Location* location, uint32_t priority)
{
    GlobalLocations* locations = DAT_145c07eb8;
    FUN_141b82040(locations);
    FUN_141b826c0(locations, location, priority);
}

}
}   // namespace f4m_141b7d110

// @f4 0x141b7d160
namespace f4m_141b7d160 {
namespace BSResource
{
    class Location;

    extern unsigned char DAT_145c07e98;
    extern void* DAT_145c07e90;
    extern void* DAT_145c07ea0;
    extern void* DAT_145c07ea8;
    extern unsigned int DAT_145c07eb0;
    extern void* DAT_145c07ec0;
    extern void* DAT_145c07ec8;
    extern unsigned char DAT_142bfdf30;
    extern unsigned char DAT_142e138c8[];

    extern "C" void __cdecl FUN_142936bcc(void (__cdecl*)());

    // src: PC_PDB_2019 0x141b7d160
    void GetLocationRoot(Location* const& arpLocation, bool abIncludeDevNull)
    {
        unsigned int state = DAT_145c07eb0;
        if ((state & 1) == 0)
        {
            DAT_145c07e98 = 0;
            DAT_145c07eb0 = state | 1;
            DAT_145c07e90 = (void*)&DAT_142e138c8;
            DAT_145c07ea0 = DAT_145c07ec0;
            DAT_145c07ea8 = DAT_145c07ec8;
            FUN_142936bcc((void (__cdecl*)())&DAT_142bfdf30);
        }
        Location* p = (Location*)&DAT_145c07e90;
        if (!abIncludeDevNull)
            p = (Location*)DAT_145c07ec0;
        const_cast<Location*&>(arpLocation) = p;
    }
}
}   // namespace f4m_141b7d160

// @f4 0x141b7d1f0
namespace f4m_141b7d1f0 {
extern void* DAT_145c07eb8;
void FUN_141b83860(void*, void*);

void FUN_141b7d1f0(void* apArg1)
{
    FUN_141b83860(DAT_145c07eb8, apArg1);
}
}   // namespace f4m_141b7d1f0

// @f4 0x141b7d210
namespace f4m_141b7d210 {
// src: reasoned; the global at 0x145c07eb8 (an enable flag at +8, vtable slot 2 runs it)
class Runner_145c07eb8 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    bool enabled;  // 08
};

extern Runner_145c07eb8* DAT_145c07eb8;

// src: reasoned; runs the global runner (slot 2) when it is enabled. Name unknown.
void FUN_141b7d210()
{
    Runner_145c07eb8* runner = DAT_145c07eb8;
    if (runner->enabled) {
        runner->Slot02();
    }
}
}   // namespace f4m_141b7d210

// @f4 0x141b7d230
namespace f4m_141b7d230 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct NameTable {
    uint8_t state[0x10];
};

struct NameRegistry {
    uint8_t unk00[0x18];
    NameTable table;        // +0x18
};

extern NameRegistry* DAT_145c07ec0;

void FUN_141b41ca0(BSFixedString* name);
void FUN_141b82a50(NameRegistry* registry, BSFixedString* name, void* arg);
bool FUN_141b7e4e0(NameTable* table, BSFixedString* name);
void FUN_141b7ea70(NameTable* table, BSFixedString* name);

void FUN_141b7d230(void* arg)
{
    ContextSave save(9);
    NameRegistry* registry = DAT_145c07ec0;
    void* storage[1];
    BSFixedString* name = (BSFixedString*)storage;
    FUN_141b41ca0(name);
    FUN_141b82a50(registry, name, arg);
    if (!FUN_141b7e4e0(&registry->table, name))
        FUN_141b7ea70(&registry->table, name);
    name->~BSFixedString();
    save.Restore();
}
}   // namespace f4m_141b7d230

// @f4 0x141b7d2e0
namespace f4m_141b7d2e0 {
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_141b82a50(void* self, void* a, void* b);
extern "C" int FUN_141b7e930(void* self, void* a);
extern "C" void FUN_141b83380(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_145c07ec0;

struct Cls_141b7d2e0 {
    uint8_t unk00[0x18];
};

extern "C" void FUN_141b7d2e0(Cls_141b7d2e0* self)
{
    void* rdi = DAT_145c07ec0;
    uint8_t buf[8];
    FUN_141b41ca0(buf);
    FUN_141b82a50(rdi, buf, self);
    int idx = FUN_141b7e930(reinterpret_cast<uint8_t*>(rdi) + 0x18, buf);
    if (idx != -1) {
        FUN_141b83380(reinterpret_cast<uint8_t*>(rdi) + 0x18, static_cast<uint32_t>(idx), 1);
    }
    FUN_141b41e60(buf);
}
}   // namespace f4m_141b7d2e0

// @f4 0x141b7d3d0
namespace f4m_141b7d3d0 {
extern void* DAT_145c07ed0;
void FUN_141b83770(void*, int, void*);

void FUN_141b7d3d0(int apArg1, void* apArg2)
{
    FUN_141b83770(DAT_145c07ed0, apArg1, apArg2);
}
}   // namespace f4m_141b7d3d0

// @f4 0x141b7d440
namespace f4m_141b7d440 {
void FUN_141b7ec90();

void FUN_141b7d440(void)
{
    FUN_141b7ec90();
    return;
}
}   // namespace f4m_141b7d440

// @f4 0x141b7d450
namespace f4m_141b7d450 {
struct TableOwner;

void** FUN_141b71700(TableOwner** outOwner);
bool FUN_141b71e30(void* item, TableOwner* owner, void* arg);
void ClearTables(TableOwner* owner);

int FUN_141b7d450(TableOwner* owner, void* arg)
{
    TableOwner* table;
    void** entry = FUN_141b71700(&table);
    int found = !FUN_141b71e30(*entry, owner, arg);
    ClearTables(table);
    return found;
}
}   // namespace f4m_141b7d450

// @f4 0x141b7d650
namespace f4m_141b7d650 {
namespace BSResource { class Location; class LocationTree; struct Info; }

extern "C" unsigned char DAT_142e138c8[];
extern "C" unsigned char DAT_142c5bb68[];
extern "C" BSResource::Location* DAT_145c07ec0;
typedef int (*LocationTreeGetInfoFn)(BSResource::LocationTree*, const char*, BSResource::Info*, void*);
extern "C" LocationTreeGetInfoFn DAT_142e13900;
typedef void (*LocationUnmountFn)(BSResource::Location*);
extern "C" LocationUnmountFn DAT_142c5bb78;

namespace BSResource
{

class ID
{
public:
    unsigned __int64 uiFile;
    unsigned __int64 uiExtension;
};

struct Info
{
    unsigned __int64 uiCreateTime;
    unsigned __int64 uiModifyTime;
    unsigned __int64 uiFileSize;
};

class Location
{
public:
    Location() : bMounted(false) {}

    void* pVtable;
    bool bMounted;
};

class LocationTree : public Location
{
public:
    LocationTree() : pLhs(nullptr), pRhs(nullptr)
    {
        pVtable = DAT_142e138c8;
    }

    Location* pLhs;
    Location* pRhs;
};

struct Cursor;

struct ReaderPointer
{
    Cursor* pPtr;
};

}

void FUN_141b6f0e0(BSResource::ID* apId, const char* apNameText);
BSResource::ReaderPointer* FUN_141b71700(BSResource::ReaderPointer* apOut);
bool FUN_141b72000(BSResource::Cursor* apCursor, const BSResource::ID* apId);
void FUN_141b715e0(BSResource::Cursor* apCursor);

namespace BSResource
{

// src: PC_PDB_2019 0x141b7d650
bool Exists(const char* apNameText, Location* apOptionalStart)
{
    ID id;
    FUN_141b6f0e0(&id, apNameText);

    ReaderPointer reader;
    bool bFound = FUN_141b72000(FUN_141b71700(&reader)->pPtr, &id);
    FUN_141b715e0(reader.pPtr);
    if (!bFound)
    {
        Info scratch;
        // The two timestamps come back from the lookup; the size field is cleared on its own.
        memset(&scratch, 0, 16);
        LocationTree tree;
        scratch.uiFileSize = 0;
        tree.pLhs = apOptionalStart;
        tree.pRhs = DAT_145c07ec0;

        int iError = DAT_142e13900(&tree, apNameText, &scratch, nullptr);

        tree.pVtable = DAT_142c5bb68;
        if (tree.bMounted)
            DAT_142c5bb78(&tree);

        // Q14: the conditional expression keeps the success test as the plain comparison it is.
        return iError == 0 ? true : false;
    }
    return bFound;
}

}
}   // namespace f4m_141b7d650

// @f4 0x141b7d8a0
namespace f4m_141b7d8a0 {
struct ResourceId
{
    uint32_t directoryHash;
    uint32_t fileHash;
    uint32_t extensionHash;
};

struct RegistryContext;
struct ResourceProvider;

struct RegistryLock
{
    RegistryContext* context;
};

ResourceId* FUN_141b6f0e0(ResourceId* id, const char* path);
RegistryLock* FUN_141b71750(RegistryLock* lock);
void FUN_141b717a0(RegistryLock* lock, const ResourceId* id, const char* path, ResourceProvider* provider);
void FUN_141b71640(RegistryContext* context);

void FUN_141b7d8a0(const char* path, ResourceProvider* provider)
{
    ResourceId id;
    ResourceId* key = FUN_141b6f0e0(&id, path);
    RegistryLock lock;
    RegistryLock* acquired = FUN_141b71750(&lock);
    FUN_141b717a0(acquired, key, path, provider);
    FUN_141b71640(lock.context);
}
}   // namespace f4m_141b7d8a0

// @f4 0x141b7d900
namespace f4m_141b7d900 {
// The two vtables below belong to BSResource::LocationTree and BSResource::Location;
// their identities come from the RTTI vtable symbols in the executable.
extern "C" {
    extern char DAT_142e138c8[];        // LocationTree vftable
    extern char DAT_142c5bb68[];        // Location vftable
    extern void* DAT_145c07ec0;
    extern void (*DAT_142c5bb78)(void*);
    void FUN_141b6f6c0(void* a1, void* a2);
}

struct LocationNode {
    char* vtable;      // 0x00
    bool flag;         // 0x08
    void* arg2;        // 0x10
    void* global;      // 0x18
};

void FUN_141b7d900(char* a1, void* a2)
{
    if (a1 && *a1) {
        LocationNode node;
        node.arg2 = a2;
        node.vtable = DAT_142e138c8;
        node.flag = false;
        node.global = DAT_145c07ec0;
        FUN_141b6f6c0(a1, &node);
        node.vtable = DAT_142c5bb68;
        if (node.flag)
            DAT_142c5bb78(&node);
    }
}
}   // namespace f4m_141b7d900

// @f4 0x141b7d970
namespace f4m_141b7d970 {
uint64_t FUN_141b6f6c0(uint64_t, uint64_t);
extern uint64_t (*DAT_142c5bb78)(uint64_t);

extern unsigned char DAT_142e138c8[];
extern uint64_t DAT_145c07ec0;
extern unsigned char DAT_142c5bb68[];

uint64_t FUN_141b7d970(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint8_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142e138c8);
    const uint64_t value3 = DAT_145c07ec0;
    localState1.value2 = 0;
    localState1.value4 = value3;
    FUN_141b6f6c0(arg1, reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value7 = localState1.value2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c5bb68);
    if (value7 == 0) {
        return reinterpret_cast<uintptr_t>(DAT_142c5bb68);
    }
    const uint64_t callResult2 = DAT_142c5bb78(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace f4m_141b7d970

// @f4 0x141b7d9d0
namespace f4m_141b7d9d0 {
// src: reasoned; a two-word value passed by value
struct Pair_141b7d9d0 {
    void* first;
    void* second;
    Pair_141b7d9d0(void* first, void* second) : first(first), second(second) {}
};

void* FUN_141b7fcc0(void* object, const Pair_141b7d9d0& pair);

// src: reasoned; FUN_141b7fcc0 with the two values packed into a pair. Name unknown.
void* FUN_141b7d9d0(void* object, void* first, void* second)
{
    return FUN_141b7fcc0(object, Pair_141b7d9d0(first, second));
}
}   // namespace f4m_141b7d9d0

// @f4 0x141b7da00
namespace f4m_141b7da00 {
// src: reasoned; a two-word value passed by value
struct Pair_141b7da00 {
    void* first;
    void* second;
    Pair_141b7da00(void* first, void* second) : first(first), second(second) {}
};

void* FUN_141b7fb70(void* object, const Pair_141b7da00& pair);

// src: reasoned; FUN_141b7fb70 with the two values packed into a pair. Name unknown.
void* FUN_141b7da00(void* object, void* first, void* second)
{
    return FUN_141b7fb70(object, Pair_141b7da00(first, second));
}
}   // namespace f4m_141b7da00

// @f4 0x141b7da30
namespace f4m_141b7da30 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Object* DAT_145c07ed8;

void FUN_141b83130(uint8_t* field, void* object);

void FUN_141b7da30(void* object)
{
    FUN_141b83130(&DAT_145c07ed8->unknown010, object);
}
}   // namespace f4m_141b7da30

// @f4 0x141b7da50
namespace f4m_141b7da50 {
extern void *DAT_145c07ed8;
void FUN_141b83900(void *adjusted, void *object);

void FUN_141b7da50(void *object) {
  char *adjusted = static_cast<char *>(DAT_145c07ed8) + 0x10;
  FUN_141b83900(adjusted, object);
}
}   // namespace f4m_141b7da50

// @f4 0x141b7da70
namespace f4m_141b7da70 {
extern "C" {
    extern void* DAT_145c07ec0;
    extern uint8_t DAT_142e13ae8;
    extern uint8_t DAT_142e138c8;
    extern uint8_t DAT_142e13828;
    extern uint8_t DAT_142c5bb68;
    extern void (*DAT_142c5bb78)(void* context);
}

void FUN_141b71750(void** child);
uint64_t FUN_14125a350();
void FUN_141b71640(void* child);

struct Context_141b7da70 {
    void* vptr;            
    bool flag;             
    void* unk10;           
    void* unk18;           
    void* unk20;           
    void* child;           
    void* unk30;           
    uint64_t unk38;        
};

struct VisitorView_141b7da70 {
    virtual void unk00_141b7da70();                            
    virtual void unk08_141b7da70();                            
    virtual void unk10_141b7da70();                            
    virtual void unk18_141b7da70();                            
    virtual void unk20_141b7da70();                            
    virtual void visit_141b7da70(void* value, void* out);      
};

void FUN_141b7da70(void* value, void* arg2, void* arg3)
{
    Context_141b7da70 context;
    context.flag = false;
    context.vptr = &DAT_142e138c8;
    context.unk10 = arg3;
    context.unk18 = DAT_145c07ec0;
    context.unk20 = &DAT_142e13ae8;
    FUN_141b71750(&context.child);
    context.unk30 = arg2;
    context.unk38 = FUN_14125a350();
    ((VisitorView_141b7da70*)&context)->visit_141b7da70(value, &context.unk20);
    context.unk20 = &DAT_142e13ae8;
    FUN_141b71640(context.child);
    context.unk20 = &DAT_142e13828;
    context.vptr = &DAT_142c5bb68;
    if (context.flag)
        DAT_142c5bb78(&context);
}
}   // namespace f4m_141b7da70

// @f4 0x141b7db30
namespace f4m_141b7db30 {
// src: reasoned; a two-word value passed by value
struct Pair_141b7db30 {
    void* first;
    void* second;
    Pair_141b7db30(void* first, void* second) : first(first), second(second) {}
};

void* FUN_141b7fa20(void* object, const Pair_141b7db30& pair);

// src: reasoned; FUN_141b7fa20 with the two values packed into a pair. Name unknown.
void* FUN_141b7db30(void* object, void* first, void* second)
{
    return FUN_141b7fa20(object, Pair_141b7db30(first, second));
}
}   // namespace f4m_141b7db30

// @f4 0x141b7db60
namespace f4m_141b7db60 {
extern void* DAT_145c07eb8;
void FUN_141b82040(void*);

void FUN_141b7db60()
{
    FUN_141b82040(DAT_145c07eb8);
}
}   // namespace f4m_141b7db60

// @f4 0x141b7db80
namespace f4m_141b7db80 {
// Does nothing (an empty override or callback).
void UnitTestBSResource()
{
}
}   // namespace f4m_141b7db80

// @f4 0x141b7db90
namespace f4m_141b7db90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141b7db90(uint32_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
}
}   // namespace f4m_141b7db90

// @f4 0x141b7dbe0
namespace f4m_141b7dbe0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b7dbe0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b7dbe0

// @f4 0x141b7dc30
namespace f4m_141b7dc30 {
namespace BSResource
{
    class RemapTable
    {
    public:
        char TableA[256];
    };

    // src: PC_PDB_2019 0x141b7dc30
    const char* SkipPrefix(const char* apNameText, const char* apPrefix, const RemapTable& arTable);
}

// src: PC_PDB_2019 0x141b7dc30
const char* BSResource::SkipPrefix(const char* apNameText, const char* apPrefix, const RemapTable& arTable)
{
    const char* pResult = apNameText;
    const char* pName = apNameText;
    const char* pPrefix = apPrefix;
    int eState = 0;

    while (eState != 2)
    {
        int c = *pName++;
        if (c == 0)
        {
            break;
        }
        if (arTable.TableA[c & 0xFF] == arTable.TableA[*pPrefix & 0xFF])
        {
            ++pPrefix;
            if (*pPrefix == '\0')
            {
                pResult = pName;
                eState = 2;
            }
            else if (eState == 0)
            {
                eState = 1;
            }
        }
        else if (eState == 1)
        {
            pPrefix = apPrefix;
            eState = 0;
        }
    }

    return pResult;
}
}   // namespace f4m_141b7dc30

// @f4 0x141b7dd00
namespace f4m_141b7dd00 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
};

void FUN_141b717a0(void*, unsigned __int64, unsigned __int64, unsigned __int64);
void FUN_141b719d0(void*, unsigned __int64);

void FUN_141b7dd00(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_141b717a0(&apThis->k18, apThis->u8, auiArg1, auiArg2);
	FUN_141b719d0(&apThis->k18, apThis->u10);
}
}   // namespace f4m_141b7dd00

// @f4 0x141b7dd40
namespace f4m_141b7dd40 {
struct Location {
    const void* vftable; // 0x00
    bool bMounted;       // 0x08
    void* pLhs;          // 0x10
    void* pRhs;          // 0x18
};

typedef unsigned int (__fastcall *DoGetInfoFn)(void* self, const char* name, void* result, void* extra);
typedef void (__fastcall *DoUnmountFn)(void* self);

extern "C" const unsigned char DAT_142e138c8[];
extern "C" const unsigned char DAT_142c5bb68[];
extern "C" DoGetInfoFn DAT_142e13900;
extern "C" DoUnmountFn DAT_142c5bb78;
extern "C" void* DAT_145c07ec0;

// BSResource::GetInfo  // src: PDB 1.10.155
unsigned int GetInfo(const char* apNameText, void* arResult, void* apOptionalStart)
{
    Location locs;
    locs.pLhs = apOptionalStart;
    locs.vftable = DAT_142e138c8;
    locs.bMounted = false;
    locs.pRhs = DAT_145c07ec0;

    unsigned int info = DAT_142e13900(&locs, apNameText, arResult, nullptr);

    locs.vftable = DAT_142c5bb68;
    if (locs.bMounted)
        DAT_142c5bb78(&locs);

    return info;
}
}   // namespace f4m_141b7dd40

// @f4 0x141b7ddd0
namespace f4m_141b7ddd0 {
namespace BSResource
{
class ArchiveFoundStreamCB;
class Location;

namespace Archive2
{
class Manager;

// src: PC_PDB_2019 0x141b6f6c0
void Register(const char* apPath, Location* location, ArchiveFoundStreamCB* callback) throw(); // Q14: Preserves the cleanup layout.
}

extern Archive2::Manager* DAT_145c07ec0; // src: PC_PDB_2019, pinstanceS

// src: RTTI
class Location
{
public:
    Location() : mounted(false) {}

    virtual ~Location()
    {
        Unmount();
    }

    void Unmount()
    {
        if (mounted)
            DoUnmount();
    }

    virtual void DoMount(); // src: reasoned from the location lifecycle
    virtual void DoUnmount(); // src: reasoned from the location lifecycle

private:
    bool mounted; // src: reasoned from conditional cleanup
};

namespace
{
// src: RTTI
struct LocationTree : Location
{
    LocationTree(Location* root, Archive2::Manager* archiveManager)
        : root(root), archiveManager(archiveManager)
    {
    }

    Location* root; // src: reasoned from the tree location
    Archive2::Manager* archiveManager; // src: reasoned from archive registration
};
}
}

// src: reasoned from the closure's captures and archive registration
struct RegisterArchivePath
{
    BSResource::Location* root;
    BSResource::ArchiveFoundStreamCB* callback;

    void operator()(const char* apPath) const;
};

// src: PC_PDB_2019 0x141b7ddd0
void RegisterArchivePath::operator()(const char* apPath) const
{
    const RegisterArchivePath registration = *this;
    if (apPath && *apPath)
    {
        BSResource::LocationTree tree(registration.root, BSResource::DAT_145c07ec0);
        BSResource::Archive2::Register(apPath, &tree, registration.callback);
    }
}
}   // namespace f4m_141b7ddd0

// @f4 0x141b7de60
namespace f4m_141b7de60 {
// src: PC_PDB_2019 0x141b7de60 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145c07ec0;
extern uint8_t DAT_142c5bb68[];
extern uint8_t DAT_142e138c8[];
extern uint8_t* DAT_142c5bb78;
void FUN_141b6f6c0(uint8_t*, uint8_t*, uint8_t*);

void FUN_141b7de60(uint8_t* a0, uint64_t a1)
{
    uint64_t l28[4];
    uint64_t t0;
    uint8_t t1;
    t0 = *(uint64_t*)(a0 + 0x8);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)DAT_142e138c8;
    *(uint64_t*)((uint8_t*)l28 + 0x10) = *(uint64_t*)(a0);
    *(uint64_t*)((uint8_t*)l28 + 0x18) = DAT_145c07ec0;
    *(uint8_t*)((uint8_t*)l28 + 0x8) = (uint8_t)0x0;
    FUN_141b6f6c0((uint8_t*)a1, ((uint8_t*)l28), (uint8_t*)t0);
    t1 = *(uint8_t*)((uint8_t*)l28 + 0x8);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)DAT_142c5bb68;
    if ((t1 != (uint8_t)0x0)) {
        ((void (*)(uint8_t*))DAT_142c5bb78)(((uint8_t*)l28));
    }
}
}   // namespace f4m_141b7de60

// @f4 0x141b7ded0
namespace f4m_141b7ded0 {
extern void* DAT_142e13ae8[]; // the vtable

struct FUN_141b7ded0_Member
{
    void FUN_141b71750(); // constructor
    uint64_t data;
};

void* FUN_14125a350();

// Reasoned: an object holding an owner pointer and a value fetched at construction.
struct FUN_141b7ded0_Object
{
    FUN_141b7ded0_Object* FUN_141b7ded0(void* owner);

    void**               vtable; // 0x00
    FUN_141b7ded0_Member member; // 0x08
    void*                owner;  // 0x10
    void*                value;  // 0x18
};

// Constructor.
FUN_141b7ded0_Object* FUN_141b7ded0_Object::FUN_141b7ded0(void* o)
{
    vtable = DAT_142e13ae8;
    member.FUN_141b71750();
    owner = o;
    value = FUN_14125a350();
    return this;
}
}   // namespace f4m_141b7ded0

// @f4 0x141b7df20
namespace f4m_141b7df20 {
uint64_t FUN_141b71640(uint64_t);

extern unsigned char DAT_142e13ae8[];
extern unsigned char DAT_142e13828[];

uint64_t FUN_141b7df20(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e13ae8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_141b71640(value2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e13828);
    return reinterpret_cast<uintptr_t>(DAT_142e13828);
}
}   // namespace f4m_141b7df20

// @f4 0x141b7df80
namespace f4m_141b7df80 {
extern "C" uint8_t DAT_142e13ae8[];
extern "C" void*   FUN_14125a350(void* self);

// src: reasoned name
struct Self
{
    void*   m_pVtable;   // 0x00
    void*   m_pField8;   // 0x08
    uint8_t m_auGap10[8];
    void*   m_pField18;  // 0x18
};

// src: reasoned name — installs the vtable and the two members.
Self* FUN_141b7df80(Self* self)
{
    void** slot = &self->m_pVtable;
    *slot = DAT_142e13ae8;
    self->m_pField8 = NULL;
    self->m_pField18 = FUN_14125a350(self);
    return self;
}
}   // namespace f4m_141b7df80

// @f4 0x141b7dfd0
namespace f4m_141b7dfd0 {
extern "C" void* FUN_141b7dc30(void* self, void* a, void* b);
extern "C" void FUN_141b6f0e0(void* self, const char* name);
extern "C" void FUN_141b717a0(void* self, void* id, void* a, void* b);
extern "C" void FUN_141b82bb0(void* self, void* a);
extern "C" void* DAT_145c07ed8;

struct Cls_141b7dfd0 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    void* unk10;
    void* unk18;
};

struct ID_141b7dfd0 {
    uint8_t unk00[0x10];
};

extern "C" void FUN_141b7dfd0(Cls_141b7dfd0* self, void* a, void* b)
{
    void* r = FUN_141b7dc30(a, self->unk10, self->unk18);
    ID_141b7dfd0 id;
    FUN_141b6f0e0(&id, static_cast<const char*>(r));
    FUN_141b717a0(self->unk08, &id, a, b);
    void* base = DAT_145c07ed8;
    void* args[3];
    args[0] = a;
    args[1] = &id;
    args[2] = b;
    FUN_141b82bb0(static_cast<uint8_t*>(base) + 0x10, args);
}
}   // namespace f4m_141b7dfd0
