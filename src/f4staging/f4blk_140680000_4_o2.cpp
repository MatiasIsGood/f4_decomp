// src/f4staging/f4blk_140680000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140684010
namespace f4m_140684010 {
struct ModelKey {
    uint64_t value;
};

class ModelDatabase;
class ModelOwner;
ModelKey* FUN_1429347a0(ModelDatabase* database, ModelOwner* owner, uint32_t index);
ModelKey* FUN_142934a70(ModelDatabase* database, ModelOwner* owner, uint32_t index);

struct ModelIndexList {
    uint8_t unk00[0x10];
    ModelDatabase* database;
    uint8_t unk18[0x78];
    uint32_t flags;
    uint32_t unk94;
    union {
        uint8_t* heapBytes;
        uint8_t localBytes[8];
    };
    uint32_t count;

};

// Finds the listed model whose key equals key; indices below 0xb0 are primary, 0xb0 to 0xfe secondary.
ModelKey* FUN_140684010(ModelIndexList* list, ModelOwner* owner, const ModelKey* key) {
    for (uint32_t i = 0; i < list->count; ++i) {
        const uint8_t* bytes = (list->flags & 0x80000000) ? list->localBytes : list->heapBytes;
        uint32_t index = bytes[i];
        ModelKey* model;
        if (index < 0xb0) {
            model = FUN_1429347a0(list->database, owner, index);
        } else if (index < 0xff) {
            model = FUN_142934a70(list->database, owner, index - 0xb0);
        } else {
            continue;
        }
        if (model && model->value == key->value) {
            return model;
        }
    }
    return 0;
}
}   // namespace f4m_140684010

// @f4 0x1406840d0
namespace f4m_1406840d0 {
extern "C" void* DAT_142c4cc38;
extern "C" void* DAT_142ceb0a8;
extern "C" volatile long DAT_145c08e70;

struct FUN_1406840d0_Struct {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint32_t unk18;
};

extern "C" FUN_1406840d0_Struct* FUN_1406840d0(FUN_1406840d0_Struct* self, void* param)
{
    self->vtable = &DAT_142c4cc38;
    self->unk08 = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    self->unk10 = param;
    self->vtable = &DAT_142ceb0a8;
    uint32_t value = 0xFF;
    if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param) + 0x10) > 0) {
        value = 0;
    }
    self->unk18 = value;
    return self;
}
}   // namespace f4m_1406840d0

// @f4 0x140684110
namespace f4m_140684110 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long DAT_145c08e70;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void FUN_140684110(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&DAT_145c08e70); }
}   // namespace f4m_140684110

// @f4 0x1406841f0
#pragma push_macro("MemoryManager_1406841f0")
namespace f4m_1406841f0 {
// addr: 0x1406841f0
// src: Fallout BSFaceGenBaseMorphExtraData::AllocateBaseVerts (PC_PDB_2019 0x1406841f0)

#define MemoryManager_1406841f0 MemoryManager
class MemoryManager_1406841f0
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static MemoryManager_1406841f0* GetSingleton_1406841f0();
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980;

inline MemoryManager_1406841f0* MemoryManager_1406841f0::GetSingleton_1406841f0()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return (MemoryManager_1406841f0*)&DAT_1438cc980;
}

struct NiPoint3_1406841f0
{
    float x, y, z;
    static void* operator new[](unsigned __int64 size)
    {
        return MemoryManager_1406841f0::GetSingleton_1406841f0()->Allocate(size, 0, false);
    }
};

struct BSFaceGenBaseMorphExtraData_1406841f0
{
    char pad[24];
    NiPoint3_1406841f0* pBaseVerts;
    unsigned int iVertsCount;
    unsigned int iVertsModelCount;
};

void FUN_1406841f0(BSFaceGenBaseMorphExtraData_1406841f0* self)
{
    if (self->iVertsCount)
        self->pBaseVerts = new NiPoint3_1406841f0[self->iVertsCount];
    else
        self->pBaseVerts = 0;
}
}   // namespace f4m_1406841f0
#pragma pop_macro("MemoryManager_1406841f0")

// @f4 0x140684280
namespace f4m_140684280 {
extern "C" void FUN_141b0f450(void* self, void* arg);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_140684280(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, 0);
    }
}
}   // namespace f4m_140684280

// @f4 0x140684440
namespace f4m_140684440 {
// src: PC_PDB_2019 0x140684440
// BSFaceGenBaseMorphExtraData::BSFaceGenBaseMorphExtraData(BSGeometry* apMesh) (Shared/FaceGen/BSFaceGenMorphData.cpp):
// copies the base vertex positions of a dynamic face mesh (half floats) into the extra data.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class BSFixedString;
class NiPoint3;

extern const BSFixedString DAT_145a00ef0;   // the extra data's name

// src: PC_PDB_2019 (CompactingStore::Accessor)
namespace CompactingStore
{
    class Accessor
    {
    public:
        Accessor() throw();
        ~Accessor() throw();

        void* pStore;       // 00
        void* pEntry;       // 08
    };
}

// src: PC_PDB_2019 (BSGraphics::Utility)
namespace BSGraphics
{
    namespace Utility
    {
        void ConvertHALFToNiPoint3Stream(const unsigned short* apSource, NiPoint3* apDest, unsigned int auiCount,
            unsigned int auiStride) throw();
    }
}

class BSDynamicTriShape;

// BSDynamicTriShape::LockDynamicDataForRead (src: PC_PDB_2019)
const unsigned short* FUN_141bc3460(BSDynamicTriShape* apShape) throw();

// src: PC_PDB_2019 (BSGeometry, reduced)
class BSGeometry
{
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
    virtual void Unk0A();
    virtual BSDynamicTriShape* IsDynamicTriShape();   // 0b

    char pad008[0x150 - 0x8];
    unsigned __int64 uiVertexDesc;   // 150
};

// src: PC_PDB_2019 (BSDynamicTriShape, reduced)
class BSDynamicTriShape : public BSGeometry
{
public:
    void UnlockDynamicData() throw();

    char pad158[0x164 - 0x158];
    unsigned short usNumVertices;    // 164 (BSTriShape)
};

// src: PC_PDB_2019 (NiExtraData, reduced)
class NiExtraData
{
public:
    NiExtraData(const BSFixedString& arName) throw();
    virtual ~NiExtraData();

    char pad08[0x18 - 0x8];
};

// src: PC_PDB_2019 (BSFaceGenBaseMorphExtraData)
class BSFaceGenBaseMorphExtraData : public NiExtraData
{
public:
    BSFaceGenBaseMorphExtraData(BSGeometry* apMesh);
    virtual ~BSFaceGenBaseMorphExtraData();

protected:
    void AllocateBaseVerts() throw();

    NiPoint3* pBaseVerts;               // 18
    unsigned int iVertsCount;           // 20
    unsigned int iVertsModelCount;      // 24
};

BSFaceGenBaseMorphExtraData::BSFaceGenBaseMorphExtraData(BSGeometry* apMesh) throw() : NiExtraData(DAT_145a00ef0)
{
    MemoryContextScope scope(0x50);
    BSDynamicTriShape* pDynamicShape = apMesh->IsDynamicTriShape();
    if (pDynamicShape) {
        iVertsCount = iVertsModelCount = pDynamicShape->usNumVertices;
        AllocateBaseVerts();
        CompactingStore::Accessor maccess;
        NiPoint3* pDest = pBaseVerts;
        const unsigned short* pSource = FUN_141bc3460(pDynamicShape);
        BSGraphics::Utility::ConvertHALFToNiPoint3Stream(pSource, pDest, iVertsCount,
            (unsigned int)(pDynamicShape->uiVertexDesc >> 2) & 0x3c);
        pDynamicShape->UnlockDynamicData();
    } else {
        pBaseVerts = 0;
        iVertsCount = 0;
        iVertsModelCount = 0;
    }
}
}   // namespace f4m_140684440

// @f4 0x140684540
namespace f4m_140684540 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142ceb188[];
void FUN_141b0f450(void*, void*);
void FUN_141b96670(Object*);

void FUN_140684540(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	apThis->pVtable = DAT_142ceb188;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	FUN_141b96670(apThis);
}
}   // namespace f4m_140684540

// @f4 0x1406845b0
namespace f4m_1406845b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_1406845b0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1406845b0

// @f4 0x1406845c0
namespace f4m_1406845c0 {
extern "C" void* FUN_141bc3460(void* self);
extern "C" void FUN_141bc3490(void* self);
extern "C" void FUN_141b16c20(void* self);
extern "C" void FUN_141b16ce0(void* self);
extern "C" void FUN_141d27930(void* self, void* a, uint32_t b, uint32_t c);

struct Cls_1406845c0 {
    uint8_t unk00[0x18];
    void* unk18;
    uint8_t unk20[4];
    uint32_t unk24;
};

struct Cls_1406845c0_b {
    uint8_t unk00[0x150];
    uint32_t unk150;
};

extern "C" void FUN_1406845c0(Cls_1406845c0* self, Cls_1406845c0_b* other)
{
    if (other == nullptr) {
        return;
    }
    void* rdi = FUN_141bc3460(other);
    uint64_t ebx = other->unk150;
    uint8_t local[0x10];
    ebx = (ebx >> 2) & 0x3c;
    FUN_141b16c20(local);
    FUN_141d27930(rdi, self->unk18, self->unk24, static_cast<uint32_t>(ebx));
    FUN_141bc3490(other);
    FUN_141b16ce0(local);
}
}   // namespace f4m_1406845c0

// @f4 0x140684650
namespace f4m_140684650 {
extern "C" void* FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b41fc0(void* self, void* str);
extern "C" char DAT_142ceb634;
extern "C" char DAT_145a00ef0;

extern "C" void FUN_140684650()
{
    char buffer[8];
    void* str = FUN_141b41d40(buffer, &DAT_142ceb634);
    FUN_141b41fc0(&DAT_145a00ef0, str);
    FUN_141b41e60(buffer);
}
}   // namespace f4m_140684650

// @f4 0x140684690
namespace f4m_140684690 {
// The engine's fixed string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const char* pString);
    ~BSFixedString();
    void* m_pData;   // +0x00
};

// The global fixed string.  src: data in the executable
extern "C" BSFixedString DAT_145a00ef0;

// Swaps the two fixed strings.  src: traced callee
extern "C" void FUN_141b41fc0(BSFixedString* pFirst, BSFixedString* pSecond);

// Swaps the global string with an empty one.  src: reasoned name
void FUN_140684690()
{
    FUN_141b41fc0(&DAT_145a00ef0, &BSFixedString(NULL));
}
}   // namespace f4m_140684690

// @f4 0x140684710
namespace f4m_140684710 {
struct Node_140684710;
struct Leaf_140684710;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140684710 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140684710* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140684710* AsLeaf();
};

struct Node_140684710 {
    uint8_t unk00[0x128];
    Object_140684710** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1406849c0(void* visitor, Leaf_140684710* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_140684710(Object_140684710* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140684710* leaf = object->AsLeaf()) {
            result = FUN_1406849c0(visitor, leaf);
        } else if (Node_140684710* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140684710* child = node->children[i];
                result = FUN_140684710(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140684710

// @f4 0x1406847e0
namespace f4m_1406847e0 {
void FUN_141b10d00(void*);

void* FUN_1406847e0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1406847e0

// @f4 0x140684810
namespace f4m_140684810 {
void FUN_141b10d00(void*);

void* FUN_140684810(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140684810

// @f4 0x1406848a0
namespace f4m_1406848a0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_1406848a0();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_1406848a0()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1406848a0

// @f4 0x1406848e0
namespace f4m_1406848e0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_1406848e0();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_1406848e0()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1406848e0

// @f4 0x140684930
namespace f4m_140684930 {
// Unregisters the creator held by an ownership wrapper around an auto-registering
// factory creator and clears the wrapper's handle.
// src: reasoned, from the neighbouring auto-register creator code and the
// factory manager's registration guard used here.

class CombatObjectBase;
template <class T, class TManager>
class BSTCreateFactoryManager;

// The factory manager's registration guard state word, and the manager object.
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Takes the guard for the manager once, then adds or removes a creator.
void FUN_141b0f450(void* manager, int32_t* guardState);
void FUN_141b0f2e0(void* manager, void* creator, bool remove);

// Wrapper that owns the creator it registers with the manager.
class CreatorHolder {
public:
    void FUN_140684930();

    void* owner;        // unread by this function
    void* creator;      // registered with the factory manager
};

void CreatorHolder::FUN_140684930()
{
    void* creator = this->creator;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, creator, false);
    this->creator = 0;
}
}   // namespace f4m_140684930

// @f4 0x140684bc0
namespace f4m_140684bc0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

inline void* GetMemoryManager_140684bc0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct NiExtraData_FUN_141b96670 {
    virtual ~NiExtraData_FUN_141b96670() throw();
    char unknown[0x10];
};

struct BSFaceGenBaseMorphExtraData : NiExtraData_FUN_141b96670 {
    void* morphData;

    ~BSFaceGenBaseMorphExtraData() throw()
    {
        void* buffer = morphData;
        if (buffer) {
            void* manager = GetMemoryManager_140684bc0();
            FUN_141b0f2e0(manager, buffer, false);
        }
    }

    static void operator delete(void* memory)
    {
        FUN_141b0f2e0(GetMemoryManager_140684bc0(), memory, false);
    }

    void* FUN_140684bc0(uint32_t flags);
};

void* BSFaceGenBaseMorphExtraData::FUN_140684bc0(uint32_t flags)
{
    this->BSFaceGenBaseMorphExtraData::~BSFaceGenBaseMorphExtraData();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace f4m_140684bc0

// @f4 0x140684c70
namespace f4m_140684c70 {
extern char DAT_142c4cc38;
extern long DAT_145c08e70;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140684c70 {
public:
    void* vtbl;         // +0x00

    Cls140684c70* FUN_140684c70(int flags);
};

Cls140684c70* Cls140684c70::FUN_140684c70(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140684c70

// @f4 0x140684cd0
namespace f4m_140684cd0 {
extern char DAT_142c4cc38;
extern long DAT_145c08e70;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140684cd0 {
public:
    void* vtbl;         // +0x00

    Cls140684cd0* FUN_140684cd0(int flags);
};

Cls140684cd0* Cls140684cd0::FUN_140684cd0(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140684cd0

// @f4 0x140684d30
namespace f4m_140684d30 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406835c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140684d30(void* object, uint32_t flags)
{
    FUN_1406835c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140684d30

// @f4 0x140684d90
namespace f4m_140684d90 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

extern "C" void FUN_141b0f450(uint64_t* manager, int* state);

struct Object_140684d90 {
    void* unk00;                     
    void* block;                     
};

Object_140684d90* FUN_140684d90(Object_140684d90* object, int flags)
{
    void* block = object->block;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
    object->block = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140684d90

// @f4 0x140684e50
namespace f4m_140684e50 {
// src: PDB 1.10.155

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;

    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() {
        return (capacity & 0x80000000u) ? static_cast<void*>(storage.local) : storage.heap;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_140684e50(T&& item);
};

template <>
uint32_t BSTArray<uint8_t, BSTSmallArrayHeapAllocator<4>>::Add_140684e50(uint8_t&& item) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>> func(this);
    uint32_t idx = AddUninitialized(func, GetCapacity(), sizeof(uint8_t));
    ::new (static_cast<uint8_t*>(GetData()) + idx) uint8_t(item);
    return idx;
}
}   // namespace f4m_140684e50

// @f4 0x140684ec0
namespace f4m_140684ec0 {
extern const void* const DAT_142cbbb98[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize1(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142cbbb98, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x1);
}
}   // namespace f4m_140684ec0

// @f4 0x140684f00
namespace f4m_140684f00 {
// FUN_140684f00: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140684f00 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_140684f00 {
    void FUN_140684f00(bool a_freeMemory);

    SmallArrayAllocator_140684f00 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_140684f00::FUN_140684f00(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140684f00

// @f4 0x140684f50
namespace f4m_140684f50 {
struct NiRTTI;
extern const NiRTTI DAT_145a00eb0;

class BSFaceGenBaseMorphExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenBaseMorphExtraData::GetRTTI() const
{
    return &DAT_145a00eb0;
}
}   // namespace f4m_140684f50

// @f4 0x140684f60
namespace f4m_140684f60 {
struct NiRTTI;
extern const NiRTTI DAT_145a00ec0;

class BSFaceGenMorphData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenMorphData::GetRTTI() const
{
    return &DAT_145a00ec0;
}
}   // namespace f4m_140684f60

// @f4 0x140684f70
namespace f4m_140684f70 {
struct NiRTTI;
extern const NiRTTI DAT_145a00ee0;

class BSFaceGenMorphDataHair {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenMorphDataHair::GetRTTI() const
{
    return &DAT_145a00ee0;
}
}   // namespace f4m_140684f70

// @f4 0x140684f80
namespace f4m_140684f80 {
struct NiRTTI;
extern const NiRTTI DAT_145a00ed0;

class BSFaceGenMorphDataHead {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenMorphDataHead::GetRTTI() const
{
    return &DAT_145a00ed0;
}
}   // namespace f4m_140684f80

// @f4 0x140684f90
namespace f4m_140684f90 {
class BSFaceGenMorphData;

int FUN_140684f90(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684f90

// @f4 0x140684fa0
namespace f4m_140684fa0 {
class BSFaceGenMorphData;

int FUN_140684fa0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fa0

// @f4 0x140684fb0
namespace f4m_140684fb0 {
class BSFaceGenMorphData;

int FUN_140684fb0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fb0

// @f4 0x140684fc0
namespace f4m_140684fc0 {
class BSFaceGenMorphData;

int FUN_140684fc0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fc0

// @f4 0x140684fd0
namespace f4m_140684fd0 {
class BSFaceGenMorphData;

int FUN_140684fd0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fd0

// @f4 0x140684fe0
namespace f4m_140684fe0 {
class BSFaceGenMorphData;

int FUN_140684fe0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fe0

// @f4 0x140684ff0
namespace f4m_140684ff0 {
class BSFaceGenMorphData;

int FUN_140684ff0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684ff0
