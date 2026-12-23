// src/f4staging/f4blk_140280000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x14028f1a0
namespace f4m_14028f1a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void* FUN_140295fc0(void* source, int flags);

// Stand-in for TESRegionData (src: RTTI); its copy constructor is FUN_14028c4a0.
class TESRegionData_FUN_14028c4a0
{
public:
    TESRegionData_FUN_14028c4a0(const TESRegionData_FUN_14028c4a0& other) throw();
    virtual ~TESRegionData_FUN_14028c4a0();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x10 - 0x8];
};

class TESRegionDataObjects : public TESRegionData_FUN_14028c4a0
{
public:
    TESRegionDataObjects(const TESRegionDataObjects& other) throw() : TESRegionData_FUN_14028c4a0(other)
    {
        objects = FUN_140295fc0(other.objects, 0);
        flag = other.flag;
    }
    virtual ~TESRegionDataObjects();

    TESRegionData_FUN_14028c4a0* FUN_14028f1a0() const;

    void* objects;      // 0x10
    uint8_t flag;       // 0x18
};

TESRegionData_FUN_14028c4a0* TESRegionDataObjects::FUN_14028f1a0() const
{
    TESRegionDataObjects* copy = new TESRegionDataObjects(*this);
    return copy;
}
}   // namespace f4m_14028f1a0

// @f4 0x14028f240
namespace f4m_14028f240 {
struct FUN_14028c980_Object;

typedef FUN_14028c980_Object* (*FUN_14028c980_Vfunc20)(FUN_14028c980_Object*);
typedef void (*FUN_14028c980_Vfunc30)(FUN_14028c980_Object*, void*, uint32_t);

struct FUN_14028c980_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    FUN_14028c980_Vfunc20 func20;
    uint64_t unk28;
    FUN_14028c980_Vfunc30 func30;
};

struct FUN_14028c980_Object {
    FUN_14028c980_Vtable* vtable;
};

extern "C" FUN_14028c980_Object* FUN_14028f240(FUN_14028c980_Object* self, void* param)
{
    FUN_14028c980_Object* result = self->vtable->func20(self);
    FUN_14028c980_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}
}   // namespace f4m_14028f240

// @f4 0x14028f4e0
namespace f4m_14028f4e0 {
class TESRegionDataObjects;

bool FUN_14028f4e0(const TESRegionDataObjects*)
{
    return true;
}
}   // namespace f4m_14028f4e0

// @f4 0x14028f4f0
namespace f4m_14028f4f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14028f4f0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14028f4f0

// @f4 0x14028f500
namespace f4m_14028f500 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14028f500(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14028f500

// @f4 0x14028f590
namespace f4m_14028f590 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14028f590(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14028f590

// @f4 0x14028f5b0
namespace f4m_14028f5b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14028f5b0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14028f5b0

// @f4 0x14028f5e0
namespace f4m_14028f5e0 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142c6a288[];

void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

class TESRegionObjectList
{
public:
    virtual ~TESRegionObjectList();
};

class TESRegionDataObjects;

void FUN_14028c4d0(TESRegionDataObjects* data);

class TESRegionDataObjects
{
public:
    const void* const* vtable;     // 00
    uint64_t unk08;                // 08
    TESRegionObjectList* objects;  // 10

    void* ScalarDeletingDestructor(unsigned int flags);
};

// Deletes the owned object list, runs the TESRegionData base destructor and frees the block when asked to.
void* TESRegionDataObjects::ScalarDeletingDestructor(unsigned int flags)  // src: RTTI
{
    vtable = DAT_142c6a288;
    delete objects;
    FUN_14028c4d0(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14028f5e0

// @f4 0x14028f670
namespace f4m_14028f670 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int FUN_14028f670(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_14028f670

// @f4 0x14028f680
namespace f4m_14028f680 {
class TESRegionDataObjects;

unsigned int FUN_14028f680(const TESRegionDataObjects*)
{
    return 0x2u;
}
}   // namespace f4m_14028f680

// @f4 0x14028f690
namespace f4m_14028f690 {
struct Object_14028f690
{
    uint8_t unk00[0x10];
    uint64_t value; // 0x10
};

// Returns the 64-bit field at offset 0x10.
uint64_t FUN_14028f690(const Object_14028f690* object)
{
    return object->value;
}
}   // namespace f4m_14028f690

// @f4 0x14028f6a0
namespace f4m_14028f6a0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14028f6a0 {
    uint8_t unknown0[24];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_14028f6a0(Owner_14028f6a0* p, bool value) { p->value = value; }
}   // namespace f4m_14028f6a0

// @f4 0x14028f6b0
namespace f4m_14028f6b0 {
struct S {
    uint32_t a;
    uint32_t b;
    uint64_t c;
};

S* FUN_14028f6b0(S* self)
{
    self->a = 0;
    self->b = 0;
    self->c = 0xf;
    return self;
}
}   // namespace f4m_14028f6b0

// @f4 0x14028f6d0
namespace f4m_14028f6d0 {
// A small engine object: a pointer to its backing storage followed by a
// fixed inline capacity of 15 elements.
struct FUN_14028f6d0_Obj {
    void* storage;
    uint64_t capacity;
};

FUN_14028f6d0_Obj* FUN_14028f6d0(FUN_14028f6d0_Obj* self, void* storage) {
    self->storage = storage;
    self->capacity = 15;
    return self;
}
}   // namespace f4m_14028f6d0

// @f4 0x14028f6f0
namespace f4m_14028f6f0 {
struct FlagRecord
{
    uintptr_t header;
    uint32_t flags;
};

uint32_t FUN_14028f6f0(const FlagRecord* record)
{
    return record->flags & 0xF;
}
}   // namespace f4m_14028f6f0

// @f4 0x14028f700
namespace f4m_14028f700 {
struct ByteStream_14028f700 {
    uint64_t unk00;
    uint64_t unk08;
    const uint8_t* cursor;
};

struct Quad_14028f700 {
    uint8_t b0, b1, b2, b3;
};

struct Record_14028f700 {
    uint64_t head;
    Quad_14028f700 mid;
    Quad_14028f700 last;
};

static inline void ReadQuad(Quad_14028f700* dst, ByteStream_14028f700* stream)
{
    dst->b0 = *stream->cursor++;
    dst->b1 = *stream->cursor++;
    dst->b2 = *stream->cursor++;
    dst->b3 = *stream->cursor++;
}

void FUN_14028f700(Record_14028f700* out, ByteStream_14028f700* stream)
{
    union {
        uint32_t value;
        Quad_14028f700 quad;
    } head;
    head.value = 0;
    ReadQuad(&head.quad, stream);
    ReadQuad(&out->mid, stream);
    ReadQuad(&out->last, stream);
    out->head = head.value;
}
}   // namespace f4m_14028f700

// @f4 0x14028f820
namespace f4m_14028f820 {
// addr: 0x14028f820
// src: RTTI class TESRegionDataSound

void FUN_14028c4a0(void* self, const void* src);   // TESRegionData::TESRegionData(const TESRegionData&)
void FUN_141b10fd0(void* self);      // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(void* self);      // BSTArrayBase::BSTArrayBase
extern void* DAT_142c6a308[];        // TESRegionDataSound vftable

struct SoundArray_14028f820 {
    BSTArrayHeapAllocator alloc;   // +0x00
    BSTArrayBase base;             // +0x10
};

struct TESRegionDataSound_14028f820 {
    void* vtable;                  // +0x00
    uint64_t baseField08;          // +0x08
    void* pMusicType;              // +0x10
    SoundArray_14028f820 SoundsA;  // +0x18
};

TESRegionDataSound_14028f820* FUN_14028f820(TESRegionDataSound_14028f820* self, const TESRegionDataSound_14028f820* src) {
    FUN_14028c4a0(self, src);
    self->vtable = DAT_142c6a308;
    SoundArray_14028f820* pSounds = &self->SoundsA;
    FUN_141b10fd0(&pSounds->alloc);
    FUN_141b10d00(&pSounds->base);
    if (src->pMusicType != self->pMusicType) {
        self->pMusicType = src->pMusicType;
    }
    return self;
}
}   // namespace f4m_14028f820

// @f4 0x14028f950
namespace f4m_14028f950 {
// src: PC_PDB_2019 0x14028f950
// TESRegionDataSound::LoadRegionDataSound

enum CHUNK_ID
{
    kChunkRDSA = 0x41534452,  // "RDSA"
    kChunkRDMO = 0x4F4D4452   // "RDMO"
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, uint32_t uiSize);
};

class TESRegionSoundArray
{
public:
    uint64_t unk00;
};

void FUN_14028fdc0(TESRegionSoundArray* apArray, TESFile* apFile);

class TESRegionDataSound
{
public:
    bool LoadRegionDataSound(TESFile* apFile);

private:
    void* vtable;                      // 0x00
    uint64_t unk08;                    // 0x08
    uint64_t unk10;                    // 0x10
    TESRegionSoundArray regionSounds;  // 0x18
};

bool TESRegionDataSound::LoadRegionDataSound(TESFile* apFile)
{
    if (apFile)
    {
        switch (apFile->GetTESChunk())
        {
        case kChunkRDSA:
            FUN_14028fdc0(&this->regionSounds, apFile);
            break;
        case kChunkRDMO:
            {
                uint32_t value = 0;
                apFile->GetChunkData(&value, 4);
                if (value != this->unk10)
                {
                    this->unk10 = value;
                    return true;
                }
            }
            break;
        }

        return true;
    }

    return false;
}
}   // namespace f4m_14028f950

// @f4 0x14028f9e0
namespace f4m_14028f9e0 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

// src: RTTI
class BGSMusicType : public TESForm {
};

TESForm* FUN_140152c90(uint32_t formID);  // TESForm::GetFormByNumericID

// src: RTTI
class TESRegionData {
public:
    virtual ~TESRegionData();
    virtual void VirtualSlot01();
    virtual void InitItem(TESForm* region);

    uint8_t flags;     // 08
    uint8_t priority;  // 09
};

struct TESRegionDataSoundList {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

// Carries the owning region to each sound entry being resolved.
struct TESRegionDataSoundInitFunctor {
    TESRegionDataSoundInitFunctor(TESForm* region) : region(region) {}

    TESForm* region;
};

void FUN_14028ffc0(TESRegionDataSoundList* sounds, const TESRegionDataSoundInitFunctor& functor, bool flag);  // resolves the sound entries

// src: RTTI
class TESRegionDataSound : public TESRegionData {
public:
    void InitItem(TESForm* region);

    BGSMusicType* music;            // 10 (form ID until resolved)
    TESRegionDataSoundList sounds;  // 18
};

// Turns a form ID loaded into a pointer field into the form it names.
template <class T>
inline void ResolveFormID(T*& form, TESForm* owner)
{
    if (form) {
        uint32_t formID = (uint32_t)(uintptr_t)form;
        if (formID && owner) {
            TESForm::AddCompileIndex(formID, owner->GetFile(-1));
            form = dynamic_cast<T*>(FUN_140152c90(formID));
        }
    }
}

// src: reasoned name (vtable slot 2 of TESRegionData: resolves the form IDs loaded from the region's file)
void TESRegionDataSound::InitItem(TESForm* region)
{
    ResolveFormID(music, region);
    FUN_14028ffc0(&sounds, TESRegionDataSoundInitFunctor(region), false);
}
}   // namespace f4m_14028f9e0

// @f4 0x14028fa80
namespace f4m_14028fa80 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void** begin() { return size == 0 ? 0 : (void**)data; }
    void** end() { return size == 0 ? 0 : (void**)data + size; }
};

class PointerHolder_FUN_14028fa80 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    PointerArray items;
    void FUN_14028fa80();
};

void PointerHolder_FUN_14028fa80::FUN_14028fa80()
{
    PointerArray* a = &items;
    void** it = a->begin();
    void** last = a->end();
    while (it != last) {
        HeapFree(*it);
        ++it;
    }
    if (a->data) {
        a->Deallocate();
        a->size = 0;
    }
}
}   // namespace f4m_14028fa80

// @f4 0x14028fb50
namespace f4m_14028fb50 {
class TESRegionDataSound;

unsigned int FUN_14028fb50(const TESRegionDataSound*)
{
    return 0x7u;
}
}   // namespace f4m_14028fb50

// @f4 0x14028fb60
namespace f4m_14028fb60 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-ins for the BSTArray constructors, which BSTArray.h does not declare yet (see its notes).
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_14028fb60 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
};

// Stand-in for TESRegionData (src: RTTI); its copy constructor is FUN_14028c4a0.
class TESRegionData_FUN_14028c4a0
{
public:
    TESRegionData_FUN_14028c4a0(const TESRegionData_FUN_14028c4a0& other) throw();
    virtual ~TESRegionData_FUN_14028c4a0();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x10 - 0x8];
};

// src: RTTI (class name)
class TESRegionDataSound : public TESRegionData_FUN_14028c4a0
{
public:
    TESRegionDataSound(const TESRegionDataSound& other) throw() : TESRegionData_FUN_14028c4a0(other)
    {
        SetMusic(other.music);
    }
    virtual ~TESRegionDataSound();

    void SetMusic(void* newMusic)
    {
        if (newMusic != music)
            music = newMusic;
    }

    TESRegionData_FUN_14028c4a0* FUN_14028fb60() const;

    void* music;                        // 0x10
    BSTArray_14028fb60<void*> sounds;   // 0x18
};

// Virtual slot 4: a copy of this region data (the sound list starts empty).
TESRegionData_FUN_14028c4a0* TESRegionDataSound::FUN_14028fb60() const
{
    return new TESRegionDataSound(*this);
}
}   // namespace f4m_14028fb60

// @f4 0x14028fc10
namespace f4m_14028fc10 {
struct FUN_14028c980_Object;

typedef FUN_14028c980_Object* (*FUN_14028c980_Vfunc20)(FUN_14028c980_Object*);
typedef void (*FUN_14028c980_Vfunc30)(FUN_14028c980_Object*, void*, uint32_t);

struct FUN_14028c980_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    FUN_14028c980_Vfunc20 func20;
    uint64_t unk28;
    FUN_14028c980_Vfunc30 func30;
};

struct FUN_14028c980_Object {
    FUN_14028c980_Vtable* vtable;
};

extern "C" FUN_14028c980_Object* FUN_14028fc10(FUN_14028c980_Object* self, void* param)
{
    FUN_14028c980_Object* result = self->vtable->func20(self);
    FUN_14028c980_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}
}   // namespace f4m_14028fc10

// @f4 0x14028fdb0
namespace f4m_14028fdb0 {
class TESRegionDataSound;

bool FUN_14028fdb0(const TESRegionDataSound*)
{
    return true;
}
}   // namespace f4m_14028fdb0

// @f4 0x14028ff40
namespace f4m_14028ff40 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
};

void* FUN_14082f6b0(uint32_t formId);

union FormRef_14028ff40
{
    uint32_t id;
    void* form;
};

int FUN_14028ff40(TESForm** owner, FormRef_14028ff40** slot, bool* failed)
{
    FormRef_14028ff40* ref = *slot;
    TESForm* form = *owner;
    uint32_t id = 0;
    bool* f = failed;
    id = ref->id;
    if (id && form)
    {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        ref->form = FUN_14082f6b0(id);
        if (!ref->form)
            *f = true;
    }
    return 1;
}
}   // namespace f4m_14028ff40

// @f4 0x14028ffc0
namespace f4m_14028ffc0 {
extern "C" void* __fastcall FUN_140153690(void* obj, int32_t idx);
extern "C" void __fastcall FUN_1401549f0(uint32_t* outId, void* res);
extern "C" void* __fastcall FUN_14082f6b0(uint32_t id);

union Elem_14028ffc0 { uint32_t id; void* ptr; };
struct Ctx_14028ffc0 { void* obj; };

struct Array_14028ffc0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_14028ffc0** Data() const { return static_cast<Elem_14028ffc0**>(data); }

    Elem_14028ffc0** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem_14028ffc0*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem_14028ffc0** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_14028ffc0*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx_14028ffc0* ctx, bool fastRemove);
};

struct EndIter_14028ffc0 {
    Elem_14028ffc0** ptr;
    EndIter_14028ffc0(const Array_14028ffc0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_14028ffc0() {}
};

// Resolves stored handle pointers and removes entries that fail to resolve.
// src: reasoned name
void Array_14028ffc0::ForEachRemovable(Ctx_14028ffc0* ctx, bool fastRemove) {
    Elem_14028ffc0** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_14028ffc0(this).ptr && result == 1) {
        Elem_14028ffc0* entry = *it;
        void* obj = ctx->obj;
        uint32_t formId = 0;
        formId = entry->id;
        bool removeItem = false;
        if (formId != 0 && obj != 0) {
            void* tmp = FUN_140153690(obj, -1);
            FUN_1401549f0(&formId, tmp);
            void* resolved = FUN_14082f6b0(formId);
            entry->ptr = resolved;
            if (!resolved) {
                removeItem = true;
            }
        }
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_14028ffc0
