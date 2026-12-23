// src/f4staging/f4blk_140490000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"

// @f4 0x14049f000
namespace f4m_14049f000 {
class TESForm;
class BGSAcousticSpace;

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
ConcreteFormFactory<BGSAcousticSpace, 19>::~ConcreteFormFactory()
{
    FUN_140151c30(19);
    FUN_140151af0(this);
}
}   // namespace f4m_14049f000

// @f4 0x14049f060
namespace f4m_14049f060 {
// src: RTTI
class BGSReverbParameters : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSReverbParameters.
BGSReverbParameters* FUN_14049f060(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSReverbParameters*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14049f060

// @f4 0x14049f090
namespace f4m_14049f090 {
// src: RTTI
class TESRegion : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESRegion.
TESRegion* FUN_14049f090(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESRegion*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14049f090

// @f4 0x14049f0c0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14049f0c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSAcousticSpace;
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

ConcreteFormFactory<BGSAcousticSpace, 19>* FUN_14049f0c0(ConcreteFormFactory<BGSAcousticSpace, 19>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAcousticSpace, 19>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14049f0c0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14049f130
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14049f130 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSAcousticSpace;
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

ConcreteFormFactory<BGSAcousticSpace, 19>* FUN_14049f130(ConcreteFormFactory<BGSAcousticSpace, 19>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAcousticSpace, 19>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14049f130
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14049f1a0
namespace f4m_14049f1a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140324400(void* object);

// src: RTTI (BGSAcousticSpace, vtable slot 0 is its scalar deleting destructor)
class BGSAcousticSpace
{
public:
	virtual ~BGSAcousticSpace() { FUN_140324400(this); }

	void* FUN_14049f1a0(unsigned int flags);
};

void* BGSAcousticSpace::FUN_14049f1a0(unsigned int flags)
{
	this->BGSAcousticSpace::~BGSAcousticSpace();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14049f1a0

// @f4 0x14049f200
namespace f4m_14049f200 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

extern const void* DAT_142c8af98[];

class BGSAcousticSpace
{
public:
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    const void* const* templateItemsVtable;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* loopingSound;
    void* soundRegion;
    void* reverbType;
    uint16_t unk80;
    uint8_t unk82;

    BGSAcousticSpace* FUN_140324310();
};

template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual T* DoCreate();
};

// src: RTTI
template <>
BGSAcousticSpace* ConcreteFormFactory<BGSAcousticSpace, 0x13>::DoCreate()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    BGSAcousticSpace* form = static_cast<BGSAcousticSpace*>(DAT_1438cc980.Allocate(0x88, 0, false));
    if (form)
    {
        form->FUN_140324310();
        form->formType = 0x13;
        form->vtable = DAT_142c8af98;
        form->loopingSound = 0;
        form->soundRegion = 0;
        form->reverbType = 0;
        form->unk80 = 0;
        form->unk82 = 0;
        return form;
    }
    return 0;
}
}   // namespace f4m_14049f200

// @f4 0x14049f290
namespace f4m_14049f290 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAcousticSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAcousticSpaceFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x13);
}
}   // namespace f4m_14049f290

// @f4 0x14049f2a0
namespace f4m_14049f2a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14049f2a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14049f2a0

// @f4 0x14049f2b0
namespace f4m_14049f2b0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAcousticSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAcousticSpaceFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_14049f2b0

// @f4 0x14049f2c0
namespace f4m_14049f2c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14049f2c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14049f2c0

// @f4 0x14049f2d0
namespace f4m_14049f2d0 {
class AcousticSpaceFormFactory
{
public:
    unsigned int FUN_14049f2d0() const;
};

// The factory's registered object type for BGSAcousticSpace.
unsigned int AcousticSpaceFormFactory::FUN_14049f2d0() const
{
    return 64;
}
}   // namespace f4m_14049f2d0

// @f4 0x14049f2e0
namespace f4m_14049f2e0 {
struct Obj {
    char m_pad[0x82];
    unsigned char m_value;
};

void FUN_14049f2e0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_14049f2e0

// @f4 0x14049f2f0
namespace f4m_14049f2f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void FUN_14049f2f0(UnkObject* self, void* value) {
    self->unk68 = value;
}
}   // namespace f4m_14049f2f0

// @f4 0x14049f300
namespace f4m_14049f300 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void FUN_14049f300(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace f4m_14049f300

// @f4 0x14049f310
namespace f4m_14049f310 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void FUN_14049f310(UnkObject* self, void* value) {
    self->unk78 = value;
}
}   // namespace f4m_14049f310

// @f4 0x14049f320
namespace f4m_14049f320 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x12];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    void* m28; // +0x28
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
};

extern unsigned char DAT_142c8b388[];
void FUN_140151e30(void*);
void FUN_14072aa00(void*);

void* FUN_14049f320(Object* apArg1)
{
    FUN_140151e30(apArg1);
    apArg1->m0 = DAT_142c8b388;
    FUN_14072aa00(&apArg1->m20);
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m40 = 0;
    apArg1->m38 = 0;
    (&apArg1->m48)[0] = 0;
    apArg1->m50 = 0;
    apArg1->m1a = 0x64;
    return apArg1;
}
}   // namespace f4m_14049f320

// @f4 0x14049f4d0
namespace f4m_14049f4d0 {
// Sets a camera path form's data to its defaults: no path flags, no parent or previous path.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// src: RTTI (BGSCameraPath)
class BGSCameraPath
{
public:
    void FUN_14049f4d0();

    unsigned char unknown000[0x38];
    int8_t dataFlags;                    // data.flags (PATH_DATA)
    unsigned char unknown039[0xF];
    BGSCameraPath* parentPath;
    BGSCameraPath* prevPath;
};

void BGSCameraPath::FUN_14049f4d0()
{
    dataFlags = 0;
    parentPath = 0;
    prevPath = 0;
}
}   // namespace f4m_14049f4d0

// @f4 0x14049f4f0
namespace f4m_14049f4f0 {
extern unsigned char DAT_1438cc980[];     // MemoryManager cbuffer
extern unsigned DAT_1438cce00;            // MemoryManager uiinitFence
extern "C" __declspec(thread) unsigned char DAT_146a8c6f9;

void FUN_141b0f450(void* manager, unsigned* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class BGSCameraShot;
class BGSCameraPath;
typedef BSSimpleList<BGSCameraShot*> ShotNode;
void FUN_1404a1aa0(ShotNode* list, void (*func)(BGSCameraShot*, void*), void* arg);

class TESForm
{
public:
    virtual ~TESForm();
    virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void ClearData();    // slot 8

    char pad08[8];
    uint32_t flags;              // 0x10
    char pad14[0x20 - 0x14];
    bool IsFlagBit3() const { return (flags >> 3) & 1; }
};

class NiFormArray
{
public:
    int GetIndexForForm(TESForm* form);
};

class TESCondition
{
public:
    void ClearAllConditionItems();
    void* head;
};

class BGSCameraPath : public TESForm
{
public:
    virtual void ClearData();
    void RemoveChildAtIndex(unsigned int idx);

    TESCondition Conditions;        // 0x20
    ShotNode ShotList;              // 0x28
    char pad38[8];
    NiFormArray* pChildPaths;       // 0x40
    BGSCameraPath* pParentPath;     // 0x48
};

// src: PC_PDB_2019 0x14049f4f0
void BGSCameraPath::ClearData()
{
    if (DAT_146a8c6f9 && IsFlagBit3())
    {
        BGSCameraPath* parent = pParentPath;
        if (parent && parent->pChildPaths)
            parent->RemoveChildAtIndex(parent->pChildPaths->GetIndexForForm(this));
    }
    Conditions.ClearAllConditionItems();
    while (ShotList.m_pkNext)
    {
        ShotNode* node = ShotList.m_pkNext;
        ShotNode* next = node->m_pkNext;
        node->m_pkNext = 0;
        ShotNode* cur = ShotList.m_pkNext;
        if (cur)
        {
            FUN_1404a1aa0(cur, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, cur, false);
        }
        ShotList.m_pkNext = next;
    }
    ShotList.m_item = 0;
}
}   // namespace f4m_14049f4f0

// @f4 0x14049f5f0
namespace f4m_14049f5f0 {
class BGSCameraPath;
class NiFormArray;
class TESForm;
class TESFile;
class BGSCameraShot;
struct BSTDefaultScatterTable;
extern class TESForm * FUN_140152600(TESForm *self, bool abCreateEditorID, void * apCopyMap);
extern void FUN_141b10830(unsigned int & aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void FUN_1401e2210(void *self);
extern class NiFormArray * FUN_1404a0280(BGSCameraPath *self);
extern void FUN_1401e2400(void *self, unsigned int uiMaxSize);

template<class K, class V, class Traits> class BSTHashMap {
    struct Entry { K key; V value; Entry* next; };
    unsigned header[3], capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
public:
    bool GetAt(K key, V& value) const {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<uintptr_t>(key), 0);
        Entry* found = 0;
        if (entries) {
            Entry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists)
            value = found->value;
        return exists;
    }
};
typedef BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable> CopyMap;
class TESForm {
public:
    virtual ~TESForm();
    virtual unsigned GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(void*);
    virtual void CopyComponent(void*, TESForm*);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool, CopyMap*);
    unsigned char formState[24];
};

class NiFormArray {
public:
    void* vtable;
    TESForm** data;
    unsigned capacity, size, effectiveSize;
    void SetAt(unsigned index, TESForm* form) {
        if (index >= size) {
            size = index + 1;
            if (form)
                ++effectiveSize;
        } else if (form) {
            if (!data[index])
                ++effectiveSize;
        } else if (data[index]) {
            --effectiveSize;
        }
        data[index] = form;
    }
};

class BGSCameraPath : public TESForm {
public:
    void* Conditions;
    BSSimpleList<BGSCameraShot*> ShotList;
    unsigned char data;
    NiFormArray* pChildPaths;
    BGSCameraPath *pParentPath, *pPrevPath;
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, CopyMap* apCopyMap);
};

// src: PC_PDB_2019 0x14049f5f0
TESForm* BGSCameraPath::CreateDuplicateForm(bool abCreateEditorID, CopyMap* apCopyMap)
{
    BGSCameraPath* duplicate = dynamic_cast<BGSCameraPath*>(FUN_140152600(this, abCreateEditorID, apCopyMap));
    TESForm* mapped = 0;
    if (!apCopyMap->GetAt(pParentPath, mapped) || !mapped)
        mapped = pParentPath;
    duplicate->pParentPath = static_cast<BGSCameraPath*>(mapped);
    mapped = 0;
    if (!apCopyMap->GetAt(pPrevPath, mapped) || !mapped)
        mapped = pPrevPath;
    duplicate->pPrevPath = static_cast<BGSCameraPath*>(mapped);
    if (pChildPaths) {
        FUN_1401e2210(pChildPaths);
        unsigned count = pChildPaths->size;
        NiFormArray* children = FUN_1404a0280(duplicate);
        FUN_1401e2400(children, count);
        for (unsigned i = 0; i < count; ++i) {
            TESForm* child = pChildPaths->data[i]->CreateDuplicateForm(abCreateEditorID, apCopyMap);
            children->SetAt(i, child);
        }
    }
    return duplicate;
}
}   // namespace f4m_14049f5f0

// @f4 0x14049f810
namespace f4m_14049f810 {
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
    CHUNK_CTDA = 0x41445443,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_ANAM = 0x4D414E41,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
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
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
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
    virtual bool Load(TESFile* file);                             // slot 9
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
    void FUN_1401523a0(TESFile* file, void* data, uint16_t size); // copies the chunk into data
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

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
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

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: modding community (BSSimpleList)
template <class T>
class BSSimpleList
{
public:
    struct Node
    {
        Node(T item) : m_item(item), m_next(0) {}
        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }

        T m_item;       // 00
        Node* m_next;   // 08
    };

    __forceinline void PushBack(T item)
    {
        Node* last = &m_head;
        while (last->m_next)
            last = last->m_next;
        if (last->m_item)
            last->m_next = new Node(item);
        else
            last->m_item = item;
    }

    Node m_head;        // 00
};

// src: symbol map (TESCondition::Load)
class TESCondition
{
public:
    void Load(TESFile* file);

    void* m_head;       // 00
};

template <class T>
class NiTMallocInterface
{
};

// src: symbol map (NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >::Compact)
template <class T, class Allocator>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void Compact();

    T RemoveAt(uint32_t index)
    {
        T element = 0;
        if (index < m_size) {
            element = m_data[index];
            m_data[index] = 0;
            if (element)
                --m_count;
            if (index == m_size - 1)
                --m_size;
        }
        return element;
    }

    T* m_data;              // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
    uint32_t m_count;       // 18
    uint32_t m_growBy;      // 1c
};

// src: symbol map (NiFormArray)
class NiFormArray : public NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >
{
public:
    int32_t GetIndexForForm(TESForm* form);
};

class BGSCameraPath;
class BGSCameraShot;

// src: symbol map (BGSCameraPathManager)
class BGSCameraPathManager
{
public:
    static BGSCameraPath* GetDefaultPath();
    NiFormArray* GetRootPathArray();
    void AddLoadedPath(BGSCameraPath* path);
};

extern BGSCameraPathManager* DAT_1459d9850;                      // the camera path manager

// src: RTTI (BGSCameraPath)
class BGSCameraPath : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    TESCondition m_conditions;              // 20 CTDA
    BSSimpleList<BGSCameraShot*> m_shots;   // 28 SNAM
    uint8_t m_flags;                        // 38 DATA
    NiFormArray* m_children;                // 40
    BGSCameraPath* m_parent;                // 48 ANAM
    BGSCameraPath* m_previous;              // 50 ANAM
};

// src: reasoned name (ANAM: parent and previous path form IDs)
union PathIDs { uint64_t all; struct { uint32_t parent; uint32_t previous; } id; };

// src: symbol map (BGSCameraPath::Load)
bool BGSCameraPath::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x64)
        return false;
    if (this == BGSCameraPathManager::GetDefaultPath()) {
        NiFormArray* roots = DAT_1459d9850->GetRootPathArray();
        const int32_t index = roots->GetIndexForForm(this);
        if (index != -1) {
            roots->RemoveAt(index);
            roots->Compact();
        }
    }
    FUN_140154520(file);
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
        case CHUNK_DATA:
            FUN_1401523a0(file, &m_flags, sizeof(m_flags));
            break;
        case CHUNK_CTDA:
            m_conditions.Load(file);
            break;
        case CHUNK_SNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            BGSCameraShot* shot = (BGSCameraShot*)(uintptr_t)formID;
            if (shot)
                m_shots.PushBack(shot);
            break;
        }
        case CHUNK_ANAM: {
            PathIDs ids;
            memset(&ids, 0, sizeof(ids));
            file->FUN_1401317f0(&ids, sizeof(ids));
            m_parent = (BGSCameraPath*)(uintptr_t)ids.id.parent;
            m_previous = (BGSCameraPath*)(uintptr_t)ids.id.previous;
            DAT_1459d9850->AddLoadedPath(this);
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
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
}   // namespace f4m_14049f810

// @f4 0x14049fb80
namespace f4m_14049fb80 {
class TESFile;
class MemoryManager;

class TESForm {
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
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
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    TESFile *GetFile(int aiIndex) const;
    void SetInitialized(bool abInit);
    static void AddCompileIndex(unsigned int &aiID, TESFile *apFile);
    static TESForm *GetFormByNumericID(unsigned int aiSearchID);
    bool GetInitialized() const { return ((uiFormFlags >> 3) & 1) != 0; }

    void *pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usChangeFlags;
    unsigned char cFormType;
    unsigned char cSubTypeID;
};

class TESCondition {
public:
    void InitItem(TESForm *apOwner);
    void *pHead;
};

class BGSCameraShot : public TESForm {};

typedef BSSimpleList<BGSCameraShot *> ShotListT;
extern void FUN_1404a1970(ShotListT *self, BGSCameraShot *const &item, void *apDeallocateFn, void *apArg);
extern void FUN_1404a1aa0(ShotListT *self, void *apDeallocateFn, void *apArg);

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired);
static __forceinline MemoryManager *GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

class BGSCameraPath : public TESForm {
public:
    virtual void InitItemImpl();

    TESCondition Conditions;
    ShotListT ShotList;
};

// src: PC_PDB_2019 0x14049fb80
void BGSCameraPath::InitItemImpl() {
    if (GetInitialized())
        return;
    Conditions.InitItem(this);
    ShotListT *pnode = &ShotList;
    ShotListT *pprev = 0;
    while (pnode && (pnode->m_pkNext || pnode->m_item)) {
        unsigned int tempint = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(pnode->m_item));
        AddCompileIndex(tempint, GetFile(-1));
        BGSCameraShot *pshot = dynamic_cast<BGSCameraShot *>(GetFormByNumericID(tempint));
        if (!pshot) {
            if (pprev) {
                FUN_1404a1970(pprev, pnode->m_item, 0, 0);
                pnode = pprev->m_pkNext;
            } else {
                ShotListT *pnext = pnode->m_pkNext;
                if (pnext) {
                    pnode->m_pkNext = pnext->m_pkNext;
                    pnode->m_item = pnext->m_item;
                    pnext->m_pkNext = 0;
                    FUN_1404a1aa0(pnext, 0, 0);
                    FUN_141b0f2e0(GetMemoryManager(), pnext, false);
                } else {
                    pnode->m_item = 0;
                }
            }
            vf57();
        } else {
            pnode->m_item = pshot;
            pprev = pnode;
            pnode = pnode->m_pkNext;
        }
    }
    SetInitialized(true);
}
}   // namespace f4m_14049fb80
