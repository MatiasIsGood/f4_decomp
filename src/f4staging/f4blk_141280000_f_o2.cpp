// src/f4staging/f4blk_141280000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>

// @f4 0x14128f020
namespace f4m_14128f020 {
// A runtime type information node; the base-type chain hangs off it.  // src: PDB 1.10.155
struct NiRTTI {
    const char* m_pcName;       // 0x00
    const NiRTTI* m_pkBaseRTTI; // 0x08
};

// An interned string holding an object's name.  // src: PDB 1.10.155
struct BSFixedString {
    const char* m_pcData; // 0x00
};

struct NiTimeController;
struct NiNode;
struct NiAVObject;

// A scene-graph object: reference count at 0x08, name at 0x10, parent node at 0x28.  // src: PDB 1.10.155
struct NiAVObject {
    void** m_pVtbl;                    // 0x00  ReleaseRef, DeleteThis, ...
    volatile long m_uiRefCount;        // 0x08
    int m_iPad0C;                      // 0x0C
    BSFixedString m_kName;             // 0x10
    NiTimeController* m_pkControllers; // 0x18
    void* pExtra;                      // 0x20
    NiNode* m_pkParent;                // 0x28
};

// One slot of the scatter table: the key, its value and the next slot in its chain.  // src: PDB 1.10.155
struct ScatterTableEntry {
    NiAVObject* m_pkKey;         // 0x00
    NiNode* m_pkValue;           // 0x08
    ScatterTableEntry* m_pkNext; // 0x10
};

// A map from scene-graph objects to their parent node.  // src: PDB 1.10.155
struct SceneGraphMap {
    unsigned int m_uiUnused00;         // 0x00
    unsigned int m_uiSize;             // 0x04
    unsigned int m_uiFree;             // 0x08
    unsigned int m_uiLastFree;         // 0x0C
    ScatterTableEntry* m_pkTerminator; // 0x10
    void* m_pScrapAllocator;           // 0x18
    ScatterTableEntry* m_pkTable;      // 0x20
};

// The traversal state a visitor points at: a flag, then the map it fills.  // src: reasoned
struct SceneGraphCollector {
    bool m_bFlag;         // 0x00
    char m_pad01[7];      // 0x01
    SceneGraphMap m_kMap; // 0x08
};

// The visitor handed to the scene-graph walk.  // src: reasoned
struct SceneGraphVisitor {
    SceneGraphCollector* m_pCollector; // 0x00
};

// The insert's previous-value functor when no previous value is wanted.  // src: PDB 1.10.155
struct NoOpPreviousValueFunctor {
};

// src: PDB 1.10.155
template <class T>
struct NiPointer {
    T* m_pObject; // 0x00
};

extern const char DAT_142d898b0[];    // "TritiumDot"
extern const char DAT_142d898c0[];    // "ScreenGlowEffect"
extern unsigned char DAT_145c0a1f8[]; // NiBillboardNode::ms_RTTI

extern const char* FUN_141b41fe0(BSFixedString* apString);                      // BSFixedString::QString
extern const char* FUN_140053f30(const char* apString, const char* apSubstring); // BSstristr
extern void FUN_141b10830(unsigned int* apuiCRC, __int64 ullData, __int64 ullCRC); // BSCRC32::GenerateCRC
extern bool FUN_141292470(SceneGraphMap* apMap, ScatterTableEntry* apTable, unsigned int auiHash,
    NiPointer<NiAVObject>* apKey, NiNode** apValue,
    NoOpPreviousValueFunctor* apFunctor); // SetAt
extern void FUN_141295a60(SceneGraphMap* apMap); // Rehash

// Records one walked scene-graph object in the map, under the names that mark it as a display glow.
__int64 __fastcall FUN_14128f020(SceneGraphVisitor* apVisitor, NiAVObject* apObject)
{
    unsigned int aiCRC;
    char cPrevious;
    NiNode* aValue;
    NiPointer<NiAVObject> aKey;

    if (((void* (__fastcall*)(NiAVObject*))(*(void***)apObject)[0xA0 / 8])(apObject) == nullptr
        && ((void* (__fastcall*)(NiAVObject*))(*(void***)apObject)[0x90 / 8])(apObject) == nullptr) {
        const NiRTTI* pRTTI =
            ((const NiRTTI* (__fastcall*)(NiAVObject*))(*(void***)apObject)[0x10 / 8])(apObject);
        for (; pRTTI != nullptr; pRTTI = pRTTI->m_pkBaseRTTI) {
            if (pRTTI == (const NiRTTI*)DAT_145c0a1f8)
                goto add_entry;
        }
        if (FUN_140053f30(FUN_141b41fe0(&apObject->m_kName), DAT_142d898b0) == nullptr
            && FUN_140053f30(FUN_141b41fe0(&apObject->m_kName), DAT_142d898c0) == nullptr)
            return 0;
    }

add_entry:
    aKey.m_pObject = apObject;
    aValue = apObject->m_pkParent;
    _InterlockedIncrement(&apObject->m_uiRefCount);

    SceneGraphMap* pMap = &apVisitor->m_pCollector->m_kMap;
    FUN_141b10830(&aiCRC, (__int64)apObject, 0);
    unsigned int uiHash = aiCRC;
    while (!FUN_141292470(pMap, pMap->m_pkTable, uiHash, &aKey, &aValue,
        (NoOpPreviousValueFunctor*)&cPrevious))
        FUN_141295a60(pMap);

    if (_InterlockedDecrement(&apObject->m_uiRefCount) == 0)
        ((void (__fastcall*)(NiAVObject*))(*(void***)apObject)[0x08 / 8])(apObject);

    return 0;
}
}   // namespace f4m_14128f020

// @f4 0x14128f170
namespace f4m_14128f170 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14128f170(void* p0, char* p1, char* p2)
{
    char* v1 = *reinterpret_cast<char**>(p2);
    char* v2 = *reinterpret_cast<char**>(p1);
    (*reinterpret_cast<void (***)(char*, char*)>(p2))[61](p2, v2);
    return 1;
}
}   // namespace f4m_14128f170

// @f4 0x14128f1a0
namespace f4m_14128f1a0 {
struct Object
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
    virtual void unknown1e8(void* value);
};

int FUN_14128f1a0(void* const& source, Object* object)
{
    object->unknown1e8(source);
    return 1;
}
}   // namespace f4m_14128f1a0

// @f4 0x14128f7f0
namespace f4m_14128f7f0 {
struct Object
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
    virtual void unknown1d0(void* value, bool flag);
};

int FUN_14128f7f0(void* context, void* const& value, Object* object)
{
    object->unknown1d0(value, true);
    return 1;
}
}   // namespace f4m_14128f7f0

// @f4 0x14128f820
namespace f4m_14128f820 {
struct Object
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
    virtual void unknown1d0(uint64_t value, bool flag);
};

int FUN_14128f820(const uint64_t& value, Object* object)
{
    object->unknown1d0(value, true);
    return 1;
}
}   // namespace f4m_14128f820

// @f4 0x14128fb60
namespace f4m_14128fb60 {
extern "C" void* FUN_140ae5ca0(void* self);
extern "C" uint8_t DAT_145adbdb0;

struct Cls_14128fb60 {
    uint8_t unk00[0xc0];
    uint8_t unkC0[0x3c];
    uint32_t f0fc;
    uint32_t f100;
};

extern "C" int FUN_14128fb60(void* self, Cls_14128fb60* obj)
{
    void* result = FUN_140ae5ca0(&obj->unkC0);
    if (result != nullptr) {
        uint8_t cl;
        if (DAT_145adbdb0 != 0 || obj->f0fc - obj->f100 != 0) {
            cl = 0;
        } else {
            cl = 1;
        }
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x4d) = cl;
    }
    return 1;
}
}   // namespace f4m_14128fb60

// @f4 0x14128fbc0
namespace f4m_14128fbc0 {
extern "C" void* FUN_140ae5ca0(void* self);
extern "C" uint8_t DAT_145adbdb0;

struct Cls_14128fbc0 {
    uint8_t unk00[0xc0];
    uint8_t unkC0[0x3c];
    uint32_t f0fc;
    uint32_t f100;
};

extern "C" int FUN_14128fbc0(Cls_14128fbc0* self)
{
    uint8_t* result = static_cast<uint8_t*>(FUN_140ae5ca0(&self->unkC0));
    if (result != nullptr) {
        uint8_t flag;
        if (DAT_145adbdb0 != 0 || self->f0fc - self->f100 != 0) {
            flag = 0;
        } else {
            flag = 1;
        }
        result[0x4d] = flag;
    }
    return 1;
}
}   // namespace f4m_14128fbc0

// @f4 0x14128fc50
namespace f4m_14128fc50 {
// src: PC_PDB_2019 0x14128fc50 (a lambda's operator())
// Queues the first-person model of a form: folds the FNV-1a hash of the form's model name into the queued file's
// checksum, then requests "<model>_1.nif" (falling back to the third-person model) and adds the handle to the queue.

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* manager, int32_t* state);              // MemoryManager::UpdateInitState
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);  // MemoryManager::Deallocate

inline void MemoryManagerFree(void* memory) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// std::string as laid out by VC++ 2012, released through the game's memory manager.
struct ModelNameString {
    union {
        char buffer[16];
        char* pointer;
    };
    size_t size;      // 10
    size_t capacity;  // 18

    ModelNameString() {
        capacity = 15;
        size = 0;
        buffer[0] = 0;
    }

    void Release() {
        if (capacity >= 16) {
            MemoryManagerFree(pointer);
        }
    }

    const char* Data() const { return capacity >= 16 ? pointer : buffer; }
};

ModelNameString* FUN_1402627d0(ModelNameString* text, const char* value, size_t length);  // basic_string::assign

BSFixedString* FUN_141b41ca0(BSFixedString* text);  // BSFixedString::BSFixedString
void FUN_141b41e60(BSFixedString* text);            // BSFixedString::~BSFixedString

struct TESModel;

struct TESModelVtbl {
    void* unknownSlots[7];
    const char* (*GetModel)(TESModel* model);  // 38
};

// Constructed and destroyed explicitly through the game's TESModel constructor and destructor.
struct TESModel {
    TESModelVtbl* vtable;      // 00
    uint8_t unknown08[0x28];
};

void FUN_14015fd20(TESModel* model);                    // TESModel::TESModel
void FUN_14015fd60(TESModel* model);                    // TESModel::~TESModel
void FUN_140160010(TESModel* model, const char* name);  // TESModel::SetModel

class TESModelSource {
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual const char* GetModelName();  // 40
};

class TESForm {
public:
    uint8_t unknown00[0x20];
    TESModelSource modelSource;  // 20
    uint8_t unknown28[0x20];
    TESModel model;              // 48
};

struct ModelHandle {
    void* entry;
};

struct ModelRequestArgs {
    uint8_t unknown00[0x8];
    uint8_t flags;  // 08
};

class QueuedModelFile {
public:
    uint8_t unknown00[0xb8];
    uint64_t nameChecksum;  // b8
};

int FUN_1401374d0(TESModel* model, ModelHandle& handle, QueuedModelFile* file, const ModelRequestArgs& args);  // TESModelDB::Request
void FUN_1402e6710(QueuedModelFile* collection, ModelHandle& handle, bool queued, BSFixedString& name);       // BSQueuedResourceCollection::Add
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);                                        // FormatTextBuffer
char* FUN_140127220(char* text, const char* search);                                                         // BSstristr

inline uint64_t HashModelName(const char* text, size_t length) {
    uint64_t hash = 0xcbf29ce484222325ull;
    for (size_t index = 0; index < length; ++index) {
        hash = (hash ^ static_cast<uint8_t>(text[index])) * 0x100000001b3ull;
    }
    return hash;
}

struct QueueFirstPersonModel {
    QueuedModelFile* file;       // 00
    void* unused08;              // 08
    ModelRequestArgs* args;      // 10
    ModelHandle* handle;         // 18

    int FUN_14128fc50(TESForm* form);
};

int QueueFirstPersonModel::FUN_14128fc50(TESForm* form) {
    {
        const char* name = form->modelSource.GetModelName();
        ModelNameString modelName;
        FUN_1402627d0(&modelName, name, *name == 0 ? 0 : strlen(name));
        uint64_t hash = HashModelName(modelName.Data(), modelName.size);
        file->nameChecksum += (hash >> 32) ^ hash;
        modelName.Release();
    }

    TESModel firstPersonModModel;
    FUN_14015fd20(&firstPersonModModel);
    char cmodelName[0x106];
    FUN_1400431d0(cmodelName, sizeof(cmodelName), "%s", form->model.vtable->GetModel(&form->model));
    char* extension = FUN_140127220(cmodelName, ".nif");
    if (extension) {
        *extension = 0;
        strcat_s(cmodelName, sizeof(cmodelName), "_1.nif");
    }
    FUN_140160010(&firstPersonModModel, cmodelName);
    args->flags &= ~4;
    int error = FUN_1401374d0(&firstPersonModModel, *handle, file, *args);
    if (error != 0 && error != 6) {
        args->flags |= 4;
        error = FUN_1401374d0(&form->model, *handle, file, *args);
    }
    if (error == 0 || error == 6) {
        ModelHandle& queuedHandle = *handle;
        BSFixedString emptyName;
        FUN_1402e6710(file, queuedHandle, error == 6, *FUN_141b41ca0(&emptyName));
        FUN_141b41e60(&emptyName);
    }
    FUN_14015fd60(&firstPersonModModel);
    return 1;
}
}   // namespace f4m_14128fc50

// @f4 0x14128fe70
namespace f4m_14128fe70 {
void FUN_140046a20(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14128fe70(char* p0, void* p1, void* p2)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    FUN_140046a20((v1 + 0xB8), p2);
    return 1;
}
}   // namespace f4m_14128fe70

// @f4 0x14128feb0
namespace f4m_14128feb0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14128feb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14128feb0

// @f4 0x14128ff30
namespace f4m_14128ff30 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14128ff30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14128ff30

// @f4 0x14128ffb0
namespace f4m_14128ffb0 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14128ffb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14128ffb0
