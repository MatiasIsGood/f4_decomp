// src/f4staging/f4blk_140130000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140137090
namespace f4m_140137090 {
void* FUN_141b3d6c0(size_t);void FUN_141b3d920(void*);
struct Array{void* vtable;unsigned* m_pBase;unsigned short m_usMaxSize,m_usSize,m_usESize;void FUN_140137090(unsigned short);};
    void Array::FUN_140137090(unsigned short uiMaxSize)

    {

        if (uiMaxSize == m_usMaxSize)

            return;

        unsigned short i;

        if (uiMaxSize < m_usSize)

        {

            for (i = uiMaxSize; i < m_usSize; i++)

            {

                if (m_pBase[i] != 0)

                {

                    m_pBase[i] = 0;

                    m_usESize--;

                }

            }

            m_usSize = (unsigned short)uiMaxSize;

        }

        unsigned* pSaveBase = m_pBase;

        m_usMaxSize = (unsigned short)uiMaxSize;

        if (uiMaxSize > 0)

        {

            m_pBase = (unsigned*)FUN_141b3d6c0(size_t(m_usMaxSize)*sizeof(unsigned));

            for (i = 0; i < m_usSize; i++)

                m_pBase[i] = pSaveBase[i];

            for (i = m_usSize; i < m_usMaxSize; i++)

                m_pBase[i] = 0;

        }

        else

        {

            m_pBase = 0;

        }

        FUN_141b3d920(pSaveBase);

    }
}   // namespace f4m_140137090

// @f4 0x1401371e0
namespace f4m_1401371e0 {
struct Self1401371e0 {
    long long unk00;
    int field08;
    int unk0C;
    long long field10;
};

// src: reasoned — set a dword at +8 and a qword at +0x10 on the second argument
void FUN_1401371e0(void* owner, Self1401371e0* self, int a, long long b)
{
    self->field08 = a;
    self->field10 = b;
}
}   // namespace f4m_1401371e0

// @f4 0x1401371f0
namespace f4m_1401371f0 {
// Reasoned: the index at 0x60, or the fallback at 0x180 when it is -1.
struct FUN_1401371f0_Object
{
    int64_t FUN_1401371f0() const;

    uint8_t unk000[0x60];
    int32_t index;    // 0x60
    uint8_t unk064[0x11c];
    int64_t fallback; // 0x180
};

int64_t FUN_1401371f0_Object::FUN_1401371f0() const
{
    if (index == -1)
        return fallback;
    return index;
}
}   // namespace f4m_1401371f0

// @f4 0x140137210
namespace f4m_140137210 {
extern "C" {
    struct VTable_140137210 {
        void* unk_0x00;
        void* unk_0x08;
        void* unk_0x10;
        void* unk_0x18;
        void* unk_0x20;
        void* unk_0x28;
        uint64_t (*func_0x30)(void*);
    };
}

void FUN_140137210(void* self) {
    VTable_140137210* vtable = *(VTable_140137210**)self;
    uint64_t result = vtable->func_0x30(self);
    uint64_t* field_ptr = (uint64_t*)((uint8_t*)self + 8);
    *field_ptr += result;
}
}   // namespace f4m_140137210

// @f4 0x140137230
namespace f4m_140137230 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f230(void*, void*, void*, int, uint8_t);
void FUN_141b0f450(void*, void*);

void FUN_140137230(void* object, void* object2)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f230(DAT_1438cc980, object, object2, 0, 0);
}
}   // namespace f4m_140137230

// @f4 0x140137300
namespace f4m_140137300 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140137300(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140137300

// @f4 0x140137350
namespace f4m_140137350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140137350(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140137350

// @f4 0x1401373a0
namespace f4m_1401373a0 {
struct TESModel;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct TESModel
{
    uint8_t pad0[0xf];
    unsigned char mf;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    uint8_t pad0[0x80];
    unsigned char m80;
};

struct Object6
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct Object7
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct StackObj20
{
    void* m0;
    Object6* m8;
    void* m10;
    int m18;
};

struct StackObj40
{
    void* m0;
    Object7* m8;
    void* m10;
    int m18;
};

extern unsigned char DAT_142c54e70[];
extern unsigned char DAT_142c57c00[];
Object2* FUN_1400eb450(void*, TESModel*, int);
Object4* FUN_140137c20(void*);
void FUN_140160b60(void*, void*);
void FUN_140160c40(void*, void*, int);
void FUN_141ca7d50(void*);

void FUN_1401373a0(void* apThis, TESModel* apTESModel, unsigned int aTextureLoadLevel)
{
    StackObj40 queuedtex;
    StackObj20 queuedmat;
    if (apThis == 0)
        return;
    if (apTESModel == 0)
        goto L_115;
    unsigned int level = aTextureLoadLevel;
    TESModel* model = apTESModel;
    void* db = apThis;
    unsigned char flags = apTESModel->mf;
    (&queuedtex.m8)[0] = 0;
    (&queuedtex.m10)[0] = model;
    (&queuedtex.m0)[0] = DAT_142c54e70;
    (&queuedtex.m18)[0] = flags;
    Object2* result = FUN_1400eb450(&queuedtex, model, level);
    (&result->m0->m80)[0] = 0;
    FUN_140160c40(db, &queuedtex, level);
    unsigned char flags2 = model->mf;
    (&queuedmat.m0)[0] = DAT_142c57c00;
    (&queuedmat.m18)[0] = flags2;
    (&queuedmat.m8)[0] = 0;
    (&queuedmat.m10)[0] = model;
    Object4* result3 = FUN_140137c20(&queuedmat);
    (&result3->m0->m80)[0] = 0;
    FUN_140160b60(db, &queuedmat);
    Object6* ptr = queuedmat.m8;
    (&queuedmat.m0)[0] = DAT_142c57c00;
    if (ptr != 0)
    {
        FUN_141ca7d50(ptr);
        ptr = queuedmat.m8;
        if (ptr != 0)
        {
            long count0 = _InterlockedDecrement((long*)&ptr->m30);
            if (count0 == 0)
            {
                Object6* obj = ptr;
                obj->vf0(1);
            }
        }
    }
    Object7* ptr2 = queuedtex.m8;
    (&queuedtex.m0)[0] = DAT_142c54e70;
    if (ptr2 != 0)
    {
        FUN_141ca7d50(ptr2);
        ptr2 = queuedtex.m8;
        if (ptr2 != 0)
        {
            if (_InterlockedDecrement((long*)&ptr2->m30) == 0)
            {
                Object7* obj2 = ptr2;
                obj2->vf0(1);
            }
        }
    }
L_115: ;
}
}   // namespace f4m_1401373a0

// @f4 0x1401374d0
namespace f4m_1401374d0 {
extern "C" void FUN_1401373a0(void* self, void* a, uint32_t b);
extern "C" void FUN_141c8de20(void* self, void* a, void* b, uint32_t c);

struct Cls_1401374d0 {
    void* vtable;
};

extern "C" void FUN_1401374d0(Cls_1401374d0* self, void* a, uint8_t* b, void* d)
{
    uint32_t r8d = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(d) + 4);
    FUN_1401373a0(self, b, r8d);
    void** vt = *reinterpret_cast<void***>(self);
    uint8_t bl = b[0xF];
    void* result = reinterpret_cast<void* (*)(void*)>(vt[7])(self);
    FUN_141c8de20(result, a, d, bl);
}
}   // namespace f4m_1401374d0

// @f4 0x140137540
namespace f4m_140137540 {
struct FileSystem;

struct FilePath
{
    void* name;
    uint32_t hash;
};

char* FUN_141b7cd40(char* buffer, uint32_t capacity, const char* path, const char* prefix);
FilePath* FUN_141b6f0e0(FilePath* result, const char* path);
bool FUN_141b6d300(FileSystem* fileSystem, const FilePath* path);
extern FileSystem* DAT_1458cd0a0;

struct RelativeMeshPath
{
    char buffer[260];
    const char* path;

    explicit RelativeMeshPath(const char* source)
    {
        path = FUN_141b7cd40(buffer, sizeof(buffer), source, "meshes\\");
    }

    const char* GetPath() const { return path; }
};

bool FUN_140137540(const char* source)
{
    RelativeMeshPath meshPath(source);
    FileSystem* fileSystem = DAT_1458cd0a0;
    FilePath path;
    return FUN_141b6d300(fileSystem, FUN_141b6f0e0(&path, meshPath.GetPath()));
}
}   // namespace f4m_140137540

// @f4 0x1401375a0
namespace f4m_1401375a0 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

extern char DAT_1438cc980[];          // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& arString) throw();

    const char* pString;
};

namespace BSModelDB
{
    class BSModelProcessor;
}

extern BSModelDB::BSModelProcessor* DAT_1458d3370;   // BSTSingletonExplicit<BSModelDB::BSModelProcessor>::pInstanceS

// src: PC_PDB_2019 (BSTSingletonExplicit<T>)
template <class T>
class BSTSingletonExplicit
{
public:
    BSTSingletonExplicit() { DAT_1458d3370 = static_cast<T*>(this); }
};

namespace BSModelDB
{
    // src: PC_PDB_2019 (BSModelDB::BSModelProcessor)
    class __declspec(novtable) BSModelProcessor : public BSTSingletonExplicit<BSModelProcessor>
    {
    public:
        virtual ~BSModelProcessor();

        static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory);
    };

    void InitSDM() throw();
}

extern const void* const DAT_142c57be8[];   // TESModelDB::`anonymous namespace'::TESProcessor vftable

namespace TESModelDB
{
    namespace
    {
        // src: PC_PDB_2019 (TESModelDB::`anonymous namespace'::TESProcessor)
        class __declspec(novtable) TESProcessor : public BSModelDB::BSModelProcessor
        {
        public:
            TESProcessor() throw()
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142c57be8;
            }
        };
    }

    void InitSDM();
}

extern BSFixedString DAT_145e4fcc8;   // the error marker model name

// src: PC_PDB_2019 0x1401375a0
void TESModelDB::InitSDM()
{
    MemoryContextScope scope(0x10);
    new TESProcessor();
    DAT_145e4fcc8 = BSFixedString("Meshes\\Marker_Error.NIF");
    BSModelDB::InitSDM();
}
}   // namespace f4m_1401375a0

// @f4 0x140137680
namespace f4m_140137680 {
uint64_t FUN_141c8dd00();
class DispatchInterface140137680_21 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_1458d3370;

uint64_t FUN_140137680()
{
    const uint64_t callResult1 = FUN_141c8dd00();
    const uint64_t value2 = DAT_1458d3370;
    if (value2 == 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface140137680_21*>(value2)->Invoke(1);
}
}   // namespace f4m_140137680

// @f4 0x1401376b0
namespace f4m_1401376b0 {
// Stand-ins (Q5 flagged until include/ has the classes).
class P2_1401376b0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void* Slot7();
};

struct P3_1401376b0 {
    uint32_t u00;       // +0x00
    uint32_t f4;        // +0x04
};

extern void FUN_1401373a0(void*, void*, uint32_t);
extern void* FUN_141c8e510(void*, void*, void*);

void* FUN_1401376b0(void* p1, P2_1401376b0* p2, P3_1401376b0* p3)
{
    void* v = p2->Slot7();
    FUN_1401373a0(p2, p1, p3->f4);
    return FUN_141c8e510(p1, v, p3);
}
}   // namespace f4m_1401376b0

// @f4 0x140137710
namespace f4m_140137710 {
extern "C" void FUN_1401373a0(void* self, void* arg2, uint32_t arg3);
extern "C" void FUN_141c8e510(void* self, void* arg2, void* arg3);

extern "C" void FUN_140137710(void* self, void* arg2, void* arg3, void* arg4)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg4) + 4);
    FUN_1401373a0(arg2, self, count);
    FUN_141c8e510(self, arg3, arg4);
}
}   // namespace f4m_140137710

// @f4 0x140137770
namespace f4m_140137770 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140137770(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140137770

// @f4 0x1401377f0
namespace f4m_1401377f0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401377f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401377f0

// @f4 0x140137880
namespace f4m_140137880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140137880(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140137880

// @f4 0x1401378d0
namespace f4m_1401378d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401378d0(ManagedObject* const& object)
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
}   // namespace f4m_1401378d0

// @f4 0x140137950
namespace f4m_140137950 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140137950(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140137950

// @f4 0x140137970
namespace f4m_140137970 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140137970(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140137970

// @f4 0x140137a50
namespace f4m_140137a50 {
struct Object {
    uint8_t unknown000[0x108];
    void* unknown108;
};

void* FUN_141b7cd40(Object* object, int size, const char* name, const char* directory);

Object* FUN_140137a50(Object* object, const char* name)
{
    object->unknown108 = FUN_141b7cd40(object, 0x104, name, "meshes\\");
    return object;
}
}   // namespace f4m_140137a50

// @f4 0x140137a80
namespace f4m_140137a80 {
struct Object;

struct Object
{
	char pad00[0x108];
	unsigned __int64 u108;
};

unsigned __int64 FUN_141b7cd40(Object*, unsigned int, unsigned __int64, unsigned __int64);

Object* FUN_140137a80(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_141b7cd40(apThis, 0x104, auiArg1, auiArg2);
	apThis->u108 = r0;
	return apThis;
}
}   // namespace f4m_140137a80

// @f4 0x140137af0
namespace f4m_140137af0 {
namespace BSMaterialDB
{
    // Handles of queued material loads; counted, deleted through its virtual destructor.
    class QueuedHandles
    {
    public:
        virtual ~QueuedHandles();

        uint8_t unk08[0x28];
        volatile long refCount;  // 0x30
    };
}

void FUN_141ca7d50(BSMaterialDB::QueuedHandles* handles);

// Owns a set of queued resource handles and cancels them when destroyed.  src: RTTI
template <class Handles>
class BSAutoQueuedResourceCollection
{
public:
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (handles)
            FUN_141ca7d50(handles);
        Handles* held = handles;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    Handles* handles;  // 0x08
};

// The material database's queued collection.
class MaterialQueueCollection : public BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>
{
public:
    void FUN_140137af0();
};

// Destructor: cancels the queued handles and drops the reference to them.
void MaterialQueueCollection::FUN_140137af0()
{
    this->BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>::~BSAutoQueuedResourceCollection();
}
}   // namespace f4m_140137af0

// @f4 0x140137ba0
namespace f4m_140137ba0 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140137ba0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140137ba0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140137ba0

// @f4 0x140137c20
namespace f4m_140137c20 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* FUN_141c9d210(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner137c20
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& FUN_140137c20();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwner137c20::FUN_140137c20()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xd0, 0, false);
		RefObjectCountAt30* object = memory ? FUN_141c9d210(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_140137c20

// @f4 0x140137ce0
namespace f4m_140137ce0 {
extern "C" void* DAT_142c57c00;
extern "C" void FUN_141ca7d50(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct RefCounted_140137ce0 {
    virtual void Release(int flag);
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Cls_140137ce0 {
    void* vtable;
    RefCounted_140137ce0* unk08;
};

extern "C" Cls_140137ce0* FUN_140137ce0(Cls_140137ce0* self, uint32_t flags)
{
    self->vtable = &DAT_142c57c00;
    RefCounted_140137ce0* p = self->unk08;
    if (p != nullptr) {
        FUN_141ca7d50(p);
    }
    RefCounted_140137ce0* q = self->unk08;
    if (q != nullptr) {
        if (_InterlockedDecrement(&q->refCount) == 0) {
            q->Release(1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140137ce0

// @f4 0x140137d70
namespace f4m_140137d70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141c8dc60(void* object);

void* FUN_140137d70(void* object, unsigned int flags)
{
    FUN_141c8dc60(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140137d70

// @f4 0x140137dd0
namespace f4m_140137dd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141c8dc60(void* object);

void* FUN_140137dd0(void* object, unsigned int flags)
{
    FUN_141c8dc60(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140137dd0

// @f4 0x140137e50
namespace f4m_140137e50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0xc0];
    Object4* mc0; // +0xc0
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object4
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
    virtual void* vf41(void*, int);
};

struct Object5
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct StackObj30
{
    float m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    __int64 m10; // +0x10
    int m18; // +0x18
};


extern int DAT_1436d9b50;
extern int DAT_1438cce00;
extern unsigned char DAT_1436d4010;
extern unsigned char DAT_1438cc980[];
void* FUN_1401cec80(void*, void*, void*, Object*);
void* FUN_1401cfac0(void*, float, int);
void* FUN_141b0efd0(void*, int, int, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41fe0(void*);
void* FUN_141ba3be0(void*, void*);
Object2* FUN_141c0f840(void*);
void* FUN_141c8dc80(void*, void*, void*, Object*, void*);
Object7* FUN_1427d0560(void*, void*);
void* FUN_1427d1d40(void*, int);

void FUN_140137e50(void* apThis, Object5* arArgs, void* apNameText, Object* arNode, Object6* aruiFlags)
{
    StackObj30 tmp;
    void* value18;
    void* result;
    Object2* result2;
    void* value6;
    Object4* value3;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    Object7* value17;
    void* result7;
    void* result8;
    Object7* result9;
    Object3* value15;
    void* value14;
    void* result10;
    void* value22;
    void* result11;
    void* result12;
    void* result13;
    result = FUN_1401cec80(arNode->m0, arArgs, apNameText, arNode);
    if (DAT_1436d4010 != 0)
    {
        result2 = (Object2*)FUN_141c0f840(arNode->m0);
        value6 = result2->mc0;
        if (result2 != 0 && result2->mc0 != 0)
        {
            value3 = result2->mc0;
            result3 = FUN_141b41fe0(&arNode->m0->m10);
            if (result3 != 0)
            {
                result4 = value3->vf41(&arNode->m0->m10, 0);
            }
            value6 = value3;
        }
    }
    result5 = FUN_141c8dc80(apThis, arArgs, apNameText, arNode, aruiFlags);
    if ((arArgs->m8 & 1) != 0)
    {
        aruiFlags->m0 = 2;
    }
    result6 = arNode->m0->vf6();
    value17 = (Object7*)result6;
    if ((arArgs->m8 & 0x10) != 0)
    {
        if (result6 != 0)
        {
            value18 = result6;
            goto L_12a;
        }
        if (DAT_1438cce00 != 2)
        {
            result7 = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        result8 = FUN_141b0efd0(DAT_1438cc980, 0x1c0, 0x10, 1);
        Object7* value13;
        if (result8 != 0)
        {
            result9 = (Object7*)(FUN_1427d0560(result8, arNode->m0));
            value13 = result9;
        }
        else
        {
            value13 = 0;
        }
        if ((void*)arNode->m0 != (void*)value13)
        {
            value15 = arNode->m0;
            if (value13 != 0)
            {
                value14 = arNode->m0;
                _InterlockedIncrement((long*)&value13->m8);
                value15 = (Object3*)value14;
            }
            arNode->m0 = (Object3*)value13;
            if (value15 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value15->m8);
                if (count0 == 0)
                {
                    result10 = value15->vf1();
                }
            }
        }
        value17 = value13;
    }
    value22 = value17;
    if (value17 != 0)
    {
        value18 = value17;
        L_12a: ;
        tmp.m8 = 0;
        tmp.m10 = 8;
        tmp.m18 = 0;
        tmp.m0 = 0.0f;
        result11 = FUN_141ba3be0(value18, &tmp);
        result12 = FUN_1401cfac0(value18, (float)((__int64)((unsigned int)DAT_1436d9b50)), 0);
        result13 = FUN_1427d1d40(value18, arArgs->m0);
        value22 = value18;
    }
}
}   // namespace f4m_140137e50
