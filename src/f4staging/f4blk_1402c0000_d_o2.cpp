// src/f4staging/f4blk_1402c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x1402cd100
namespace f4m_1402cd100 {
// Retry helper: builds a key from a value, then asks the owner object to
// accept the key, advancing it once per attempt until it is accepted.

struct Unk1402cd100 {
    uint8_t pad[0xd8];
    void* field_d8;
};

extern void FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t arg);
extern bool FUN_1402cbc20(Unk1402cd100* self, void* field, uint32_t key, uint32_t* value, void* extra,
                          void* result);
extern void FUN_1402ccea0(Unk1402cd100* self);

void FUN_1402cd100(Unk1402cd100* self, uint32_t* value, void* extra)
{
    uint32_t key;
    uint8_t result;

    FUN_141b107a0(&key, *value, 0);
    uint32_t id = key;
    if (!FUN_1402cbc20(self, self->field_d8, id, value, extra, &result)) {
        do {
            FUN_1402ccea0(self);
        } while (!FUN_1402cbc20(self, self->field_d8, id, value, extra, &result));
    }
}
}   // namespace f4m_1402cd100

// @f4 0x1402cd190
namespace f4m_1402cd190 {
extern "C" void FUN_141b11be0(void* alloc);
extern "C" void FUN_141b10fc0(BSTArrayBase* base);

namespace bst_ss_1402cd190 {

struct ScrapAlloc {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct InnerSmallAlloc {
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heapData;
        uint64_t inlineData[3];
    };
    __forceinline void* Data() {
        return (capacityAndFlags & 0x80000000u) ? static_cast<void*>(inlineData) : heapData;
    }
};
struct InnerSmallArr {
    InnerSmallAlloc alloc;
    BSTArrayBase base;
    __forceinline ~InnerSmallArr() {
        if (alloc.Data()) {
            FUN_141b11be0(&alloc);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};
struct Elem {
    uint64_t f00[6];
    InnerSmallArr arr30;
};
struct Arr {
    ScrapAlloc alloc;
    BSTArrayBase base;
};

} // namespace bst_ss_1402cd190

extern "C" bool FUN_141b112d0(bst_ss_1402cd190::ScrapAlloc* alloc, uint32_t count, uint32_t itemSize);
extern "C" bool FUN_141b11360(bst_ss_1402cd190::ScrapAlloc* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void FUN_1402cc9f0(bst_ss_1402cd190::Arr* self, uint32_t startIdx, uint32_t count);
extern "C" void FUN_1402ccbb0(bst_ss_1402cd190::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool FUN_1402cd190(bst_ss_1402cd190::Arr* self, uint32_t newSize) {
    using namespace bst_ss_1402cd190;
    bool ok = true;
    if (newSize == 0) {
        Elem* p = static_cast<Elem*>(self->alloc.data);
        if (p) {
            uint32_t cnt = self->base.size;
            for (uint32_t i = 0; i < cnt; ++i) {
                p[i].~Elem();
            }
            self->base.size = 0;
        }
    } else if (newSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        if (newSize > self->alloc.capacity) {
            if (self->alloc.capacity == 0) {
                ok = FUN_141b112d0(&self->alloc, newSize, 0x58);
            } else {
                ok = FUN_141b11360(&self->alloc, newSize, oldSize, 0, 0, 0x58);
            }
            if (ok) {
                FUN_1402cc9f0(self, self->base.size, newSize - self->base.size);
            }
        } else if (newSize < oldSize) {
            FUN_1402ccbb0(self, newSize, oldSize - newSize);
        } else {
            FUN_1402cc9f0(self, oldSize, newSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = newSize;
    }
    return ok;
}
}   // namespace f4m_1402cd190

// @f4 0x1402cd340
namespace f4m_1402cd340 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402cd340(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402cd340

// @f4 0x1402cd390
namespace f4m_1402cd390 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402cd390(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402cd390

// @f4 0x1402cd3e0
namespace f4m_1402cd3e0 {
uint64_t FUN_140324310();
uint64_t FUN_1401b2cf0(uint64_t);
uint64_t FUN_140169a30(uint64_t);
uint64_t FUN_140049920(uint64_t);

extern unsigned char DAT_142c4c1b8[];
extern unsigned char DAT_142c6c4d8[];
extern unsigned char DAT_142c6c818[];
extern unsigned char DAT_142c6c868[];
extern unsigned char DAT_142c6c8a8[];

uint64_t FUN_1402cd3e0(uint64_t arg1)
{
    FUN_140324310();
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c4c1b8);
    FUN_1401b2cf0(arg1 + 0x70);
    FUN_140169a30(arg1 + 0x78);
    FUN_140049920(arg1 + 0x88);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6c4d8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 8;
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c6c818);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = reinterpret_cast<uintptr_t>(DAT_142c6c868);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = reinterpret_cast<uintptr_t>(DAT_142c6c8a8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa0) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_1402cd3e0

// @f4 0x1402cd480
namespace f4m_1402cd480 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields98AndA0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 152) = 0;
    *reinterpret_cast<uint64_t*>(fields + 160) = 0;
}
}   // namespace f4m_1402cd480

// @f4 0x1402cd4a0
namespace f4m_1402cd4a0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_CUSD = 0x44535543,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_GNAM = 0x4D414E47,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, uint32_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class BGSSoundDescriptorForm;
class TESObjectMISC;
class TESGlobal;

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESValueForm
{
public:
    virtual ~TESValueForm();

    int32_t m_value;                                // 08
};

class BGSCraftingUseSound
{
public:
    virtual ~BGSCraftingUseSound();

    BGSSoundDescriptorForm* m_craftingUseSound;     // 08
};

class BGSComponent : public TESBoundObject, public TESFullName, public TESValueForm, public BGSCraftingUseSound
{
public:
    bool Load(TESFile* file);

    TESObjectMISC* m_scrapItem;                     // 98
    TESGlobal* m_modScrapScalar;                    // a0
};

// src: RTTI (BGSComponent vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSComponent::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 8)
        return false;
    FUN_140154520(file);
    FUN_140153d70(false);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_DATA:
            FUN_1401523a0(file, 0, 0);
            break;
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->FUN_140159870(file);
            break;
        case CHUNK_CUSD: {
            uint32_t formID = 0;
            if (file->FUN_1401317f0(&formID, 4))
                m_craftingUseSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_SNAM: {
            uint32_t formID;
            file->FUN_1401317f0(&formID, 4);
            m_craftingUseSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_MNAM: {
            uint32_t formID = 0;
            if (file->FUN_1401317f0(&formID, 4))
                m_scrapItem = (TESObjectMISC*)(uintptr_t)formID;
            break;
        }
        case CHUNK_GNAM: {
            uint32_t formID = 0;
            if (file->FUN_1401317f0(&formID, 4))
                m_modScrapScalar = (TESGlobal*)(uintptr_t)formID;
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_1402cd4a0

// @f4 0x1402cd7c0
namespace f4m_1402cd7c0 {
class TESFile;
class TESObjectMISC;
class TESGlobal;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
};

class TESObjectMISC : public TESForm
{
};

class TESGlobal : public TESForm
{
};

TESForm* FUN_140152c90(uint32_t formId);

// src: RTTI (class name), virtual function slot 22
class BGSComponent : public TESForm
{
public:
    void FUN_1402cd7c0();

    char pad08[0x98 - 0x08];
    union
    {
        uint32_t scrapItemId;           // 0x98
        TESObjectMISC* scrapItem;
    };
    union
    {
        uint32_t modScrapScalarId;      // 0xa0
        TESGlobal* modScrapScalar;
    };
};

void BGSComponent::FUN_1402cd7c0()
{
    uint32_t id = scrapItemId;
    if (id)
    {
        AddCompileIndex(id, GetFile(-1));
        scrapItem = dynamic_cast<TESObjectMISC*>(FUN_140152c90(id));
    }
    id = modScrapScalarId;
    if (id)
    {
        AddCompileIndex(id, GetFile(-1));
        modScrapScalar = dynamic_cast<TESGlobal*>(FUN_140152c90(id));
    }
}
}   // namespace f4m_1402cd7c0

// @f4 0x1402cd880
namespace f4m_1402cd880 {
struct Settings1402cd880 {
    uint8_t unk00[0x30];
    float value;
};

struct Owner1402cd880 {
    uint8_t unk00[0xa0];
    Settings1402cd880* settings;
};

extern const float DAT_142c48d60;

// The value from the owner's settings, or the default when it has none.
float FUN_1402cd880(Owner1402cd880* owner)
{
    if (owner->settings)
        return owner->settings->value;
    return DAT_142c48d60;
}
}   // namespace f4m_1402cd880

// @f4 0x1402cd8b0
namespace f4m_1402cd8b0 {
extern "C" void* FUN_1402cd8b0(void* self, uint32_t type)
{
    if (type == 0x53554343)
    {
        if (self != nullptr)
        {
            return reinterpret_cast<uint8_t*>(self) + 0x88;
        }
    }
    return nullptr;
}
}   // namespace f4m_1402cd8b0

// @f4 0x1402cd8d0
namespace f4m_1402cd8d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1402cd8d0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402cd8d0

// @f4 0x1402cd8e0
namespace f4m_1402cd8e0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402cd8e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402cd8e0

// @f4 0x1402cd960
namespace f4m_1402cd960 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402cd960(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402cd960

// @f4 0x1402cd9f0
namespace f4m_1402cd9f0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402cd9f0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402cd9f0

// @f4 0x1402cda10
namespace f4m_1402cda10 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1402cda10(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1402cda10

// @f4 0x1402cda60
namespace f4m_1402cda60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402cda60(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402cda60

// @f4 0x1402cdab0
namespace f4m_1402cdab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402cdab0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402cdab0

// @f4 0x1402cdb10
namespace f4m_1402cdb10 {
extern "C" bool FUN_1401317f0(void* self, uint32_t* out, uint32_t size);

extern "C" bool FUN_1402cdb10(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = FUN_1401317f0(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}
}   // namespace f4m_1402cdb10

// @f4 0x1402cdb50
namespace f4m_1402cdb50 {
extern "C" bool FUN_1401317f0(void* self, uint32_t* out, uint32_t size);

extern "C" bool FUN_1402cdb50(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = FUN_1401317f0(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}
}   // namespace f4m_1402cdb50

// @f4 0x1402cdbe0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectMISC_DEFINED")
namespace f4m_1402cdbe0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectMISC_DEFINED
#define F4_FORM_REFERENCE_TESObjectMISC_DEFINED
class TESObjectMISC : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1402cdbe0(FormReference<TESObjectMISC>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESObjectMISC*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402cdbe0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectMISC_DEFINED")

// @f4 0x1402cdc60
namespace f4m_1402cdc60 {
class TESForm;
class BGSComponent;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSComponent, 8>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(8, this);
}
}   // namespace f4m_1402cdc60

// @f4 0x1402cdcd0
namespace f4m_1402cdcd0 {
class TESForm;
class BGSComponent;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSComponent, 8>::~ConcreteFormFactory()
{
    FUN_140151c30(8);
    FUN_140151af0(this);
}
}   // namespace f4m_1402cdcd0

// @f4 0x1402cdd30
namespace f4m_1402cdd30 {
struct Member70
{
	char data[0x8];
};

struct Member78
{
	char data[0x10];
};

struct Member88
{
	char data[0x8];
};

struct Object
{
	char pad00[0x68];
	void** pVtable68;
	Member70 k70;
	Member78 k78;
	Member88 k88;
};
void FUN_140049940(void* apThis);
void FUN_140169a50(void* apThis);
void FUN_141b427e0(void* apThis);
extern void* DAT_142c4bf38[];
void FUN_140324400(Object* apThis);

void FUN_1402cdd30(Object* apThis)
{
	FUN_140049940(&apThis->k88);
	FUN_140169a50(&apThis->k78);
	FUN_141b427e0(&apThis->k70);
	apThis->pVtable68 = DAT_142c4bf38;
	FUN_140324400(apThis);
}
}   // namespace f4m_1402cdd30

// @f4 0x1402cdd70
namespace f4m_1402cdd70 {
// src: RTTI
class TESObjectMISC : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESObjectMISC.
TESObjectMISC* FUN_1402cdd70(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESObjectMISC*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1402cdd70

// @f4 0x1402cddd0
namespace f4m_1402cddd0 {
struct MemoryManager;

struct ComponentFactory
{
    const void* const* vtable;
};

extern const void* const DAT_142c6c8e8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(ComponentFactory* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeFactory(ComponentFactory* factory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, factory, false);
}

ComponentFactory* FUN_1402cddd0(ComponentFactory* factory, uint32_t deletionFlags)
{
    const uint8_t componentFormType = 8;
    factory->vtable = DAT_142c6c8e8;
    FUN_140151c30(componentFormType);
    FUN_140151af0(factory);
    if (deletionFlags & 1)
        FreeFactory(factory);
    return factory;
}
}   // namespace f4m_1402cddd0

// @f4 0x1402cde40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402cde40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSComponent;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSComponent, 8>* FUN_1402cde40(ConcreteFormFactory<BGSComponent, 8>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSComponent, 8>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402cde40
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402cdeb0
namespace f4m_1402cdeb0 {
extern "C" void FUN_140049940(void* p);
extern "C" void FUN_140169a50(void* p);
extern "C" void FUN_141b427e0(void* p);
extern "C" void FUN_140324400(void* p);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* a, void* b, void* c);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

struct BaseFormComponent {
    BaseFormComponent() {}
    virtual void f();
};

void* FUN_1402cdeb0(void* p, int flags) {
    FUN_140049940((char*)p + 0x88);
    FUN_140169a50((char*)p + 0x78);
    FUN_141b427e0((char*)p + 0x70);
    ((BaseFormComponent*)((char*)p + 0x68))->BaseFormComponent::BaseFormComponent();
    FUN_140324400(p);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1402cdeb0

// @f4 0x1402cdf40
namespace f4m_1402cdf40 {
class MemoryManager;
class BGSComponent;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSComponent* FUN_1402cd3e0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSComponent, static_cast<ENUM_FORM_ID>(8)> {
public:
    virtual BGSComponent* FUN_1402cdf40();
};

// src: RTTI identifies the form factory specialization.
BGSComponent* ConcreteFormFactory<BGSComponent, static_cast<ENUM_FORM_ID>(8)>::FUN_1402cdf40()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xa8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1402cd3e0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402cdf40

// @f4 0x1402cdf90
namespace f4m_1402cdf90 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSComponent factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSComponentFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8);
}
}   // namespace f4m_1402cdf90

// @f4 0x1402cdfa0
namespace f4m_1402cdfa0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402cdfa0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402cdfa0

// @f4 0x1402cdfb0
namespace f4m_1402cdfb0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSComponent factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSComponentFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402cdfb0

// @f4 0x1402cdfc0
namespace f4m_1402cdfc0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402cdfc0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402cdfc0

// @f4 0x1402cdfd0
namespace f4m_1402cdfd0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSComponent factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_1402cdfd0(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(109);
}
}   // namespace f4m_1402cdfd0

// @f4 0x1402cdfe0
namespace f4m_1402cdfe0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void FUN_1402cdfe0(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_1402cdfe0

// @f4 0x1402cdff0
namespace f4m_1402cdff0 {
// src: PC_PDB_2019 0x1402cdff0 (class layout from the same build)
extern char DAT_1436e0a20[];   // the scatter table's empty-sentinel ("deadbeef")

class BGSSoundDescriptorForm;
struct BSTScatterTableDefaultHashPolicy {};

class BGSSoundDescriptor
{
public:
    BGSSoundDescriptor() : unk08(0), unk10(0) {}
    virtual ~BGSSoundDescriptor();

    uint64_t unk08;   // 08
    uint32_t unk10;   // 10
};

template <class T, class HashPolicy>
class BSTSet
{
public:
    BSTSet() : unk0C(0), unk10(0), unk14(0), unk18((void*)DAT_1436e0a20), unk28(0) {}

    uint64_t unk00;        // 00
    uint32_t unk08;        // 08
    uint32_t unk0C;   // 0C
    uint32_t unk10;       // 10
    uint32_t unk14;   // 14
    void* unk18;       // 18
    uint64_t unk20;        // 20
    void* unk28;        // 28
};

class BGSCompoundSoundDef : public BGSSoundDescriptor
{
public:
    BGSCompoundSoundDef();

    BSTSet<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy> kChildDescriptors;   // 18
};

BGSCompoundSoundDef::BGSCompoundSoundDef()
{
}
}   // namespace f4m_1402cdff0
