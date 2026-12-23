// src/f4staging/f4blk_140390000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x140398010
namespace f4m_140398010 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140398010(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140398010

// @f4 0x140398030
namespace f4m_140398030 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140398030(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140398030

// @f4 0x140398150
namespace f4m_140398150 {
// src: PC_PDB_2019 0x140398150
class NiAVObject;
// src: reasoned
template <class T>
struct NiPointer {
    T* m_pObject;
    NiPointer(T* p) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
};

class NiObject {
public:
    virtual ~NiObject();                       // src: reasoned
    volatile long m_uiRefCount;                // src: reasoned
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }  // src: reasoned
protected:
    NiObject();
};

// src: PC_PDB_2019 0x140398150
class NiAVObject : public NiObject {
public:
    uint8_t pad[0x100];  // src: reasoned
};

// src: PC_PDB_2019 0x140398150
class ImageSpaceModifierInstance : public NiObject {
public:
    float fStrength;          // src: PC_PDB_2019 0x140398150
    NiPointer<NiAVObject> spTarget;     // src: PC_PDB_2019 0x140398150
    float fAge;               // src: PC_PDB_2019 0x140398150
    uint32_t uiFlags;         // src: PC_PDB_2019 0x140398150
    ImageSpaceModifierInstance(float afStrength, NiAVObject* apTarget);
};

// src: PC_PDB_2019 0x140398150
ImageSpaceModifierInstance::ImageSpaceModifierInstance(float afStrength, NiAVObject* apTarget)
    : fStrength(afStrength), spTarget(apTarget), fAge(0.0f), uiFlags(0) {
}
}   // namespace f4m_140398150

// @f4 0x1403981b0
namespace f4m_1403981b0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1403981b0_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1403981b0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142c84808[];
extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;

uint64_t FUN_1403981b0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c84808);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface1403981b0_31*>(value231)->Invoke();
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value521 == 0)) {
        const uint32_t atomicValue611 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue611 != 0)) {
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface1403981b0_46*>(value521)->Invoke();
        }
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&DAT_145c08e70);
    return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
}
}   // namespace f4m_1403981b0

// @f4 0x140398250
namespace f4m_140398250 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140398250(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140398250

// @f4 0x1403982d0
namespace f4m_1403982d0 {
extern "C" bool FUN_141b42020(void* a, void* b);

struct Cls_1403982d0 {
    void* unk00;
    void* unk08;
};

extern "C" int FUN_1403982d0(Cls_1403982d0* self, void* obj)
{
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        void* result = reinterpret_cast<void* (__fastcall*)(void*)>(vtable[0x1d0 / 8])(obj);
        if (FUN_141b42020(self->unk08, result)) {
            self->unk00 = obj;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1403982d0

// @f4 0x140398330
namespace f4m_140398330 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403981b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140398330(void* object, uint32_t flags)
{
    FUN_1403981b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140398330

// @f4 0x140398390
namespace f4m_140398390 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403981b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140398390(void* object, uint32_t flags)
{
    FUN_1403981b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140398390

// @f4 0x1403983f0
namespace f4m_1403983f0 {
// FUN_1403983f0: ImageSpaceModifierInstanceForm, virtual function slot 0 (the deleting
// destructor). Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class ImageSpaceModifierInstanceForm
{
public:
    virtual ImageSpaceModifierInstanceForm* FUN_1403983f0(unsigned int a_flags);

    void FUN_140396450();
};

ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::FUN_1403983f0(unsigned int a_flags)
{
    FUN_140396450();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1403983f0

// @f4 0x140398450
namespace f4m_140398450 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403981b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140398450(void* object, uint32_t flags)
{
    FUN_1403981b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140398450

// @f4 0x1403984b0
namespace f4m_1403984b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403981b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403984b0(void* object, uint32_t flags)
{
    FUN_1403981b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403984b0

// @f4 0x140398510
namespace f4m_140398510 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ReferencedObject
{
    void* vtable;
    long referenceCount;

    void AddRef() { _InterlockedIncrement(&referenceCount); }
};

struct ObjectPointer
{
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject& source) : object(&source)
    {
        source.AddRef();
        object = &source;
    }

    explicit ObjectPointer(const ObjectPointer& source) : object(source.object)
    {
        ReferencedObject* incoming = source.object;
        if (incoming)
            incoming->AddRef();
        object = incoming;
    }
};

struct ObjectNode
{
    ObjectPointer value;
    ObjectNode* next;

    explicit ObjectNode(const ObjectPointer& source) : value(source), next(0) {}
};

typedef ObjectNode* (*NodeFactory)(ObjectPointer* value, void* context);

void FUN_140398510(ObjectNode* head, const ObjectPointer& value, NodeFactory factory, void* context)
{
    ReferencedObject* object = value.object;
    if (object)
    {
        ObjectNode* tail = head;
        while (tail->next)
            tail = tail->next;

        if (tail->value.object)
        {
            if (factory)
            {
                ObjectPointer retained(*object);
                tail->next = factory(&retained, context);
            }
            else
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(ObjectNode), 0, false);
                tail->next = storage ? new (storage) ObjectNode(value) : 0;
            }
        }
        else
        {
            object->AddRef();
            tail->value.object = object;
        }
    }
}
}   // namespace f4m_140398510

// @f4 0x140398650
namespace f4m_140398650 {
class NiRTTI;
class ImageSpaceModifierInstance;
extern const NiRTTI DAT_145c08e80;

// src: RTTI identifies the receiver of FUN_140398650. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* ImageSpaceModifierInstance_GetRTTI(const ImageSpaceModifierInstance*)
{
    return &DAT_145c08e80;
}
}   // namespace f4m_140398650

// @f4 0x140398660
namespace f4m_140398660 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool FUN_140398660(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_140398660

// @f4 0x140398680
namespace f4m_140398680 {
class ImageSpaceModifierInstance;

bool FUN_140398680(const ImageSpaceModifierInstance*)
{
    return false;
}
}   // namespace f4m_140398680

// @f4 0x140398690
namespace f4m_140398690 {
class ImageSpaceModifierInstance;

int FUN_140398690(const ImageSpaceModifierInstance*)
{
    return 0;
}
}   // namespace f4m_140398690

// @f4 0x1403986a0
namespace f4m_1403986a0 {
class ImageSpaceModifierInstanceForm;

ImageSpaceModifierInstanceForm* FUN_1403986a0(ImageSpaceModifierInstanceForm* self)
{
    return self;
}
}   // namespace f4m_1403986a0

// @f4 0x1403986b0
namespace f4m_1403986b0 {
struct Record_1403986b0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
};
bool FUN_1403986b0(const Record_1403986b0* record, unsigned int mask)
{
    return (record->unk24 & mask) != 0;
}
}   // namespace f4m_1403986b0

// @f4 0x1403986c0
namespace f4m_1403986c0 {
// BSSimpleList<NiPointer<ImageSpaceModifierInstance> >::Remove
// src: PC_PDB_2019 0x1403986c0
// src: New Vegas twin BSSimpleList<T>::Remove (fnv_decomp staging/blk_00c80000_o2.cpp), CC0

// MemoryManager's singleton storage and its init fence.
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager_1403986c0()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class ImageSpaceModifierInstance : public NiRefObject
{
public:
	void DecRefCount()
	{
		unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount);
		if (!uiCount)
			DeleteThis();
	}
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(const NiPointer& arPtr);   // out of line in the game
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
	bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }

	T* m_pObject;
};

// BSSimpleList<T> (layout as include/BSSimpleList.h: m_item +0, m_pkNext +8). Written here because the shared header
// does not declare the destructor (0x140106170 for this T), the heap operator delete or Remove yet; the delete-expression
// (out-of-line destructor + MemoryManager free) is what the game's code needs.
template <class T>
class BSSimpleList
{
public:
	~BSSimpleList();
	void Remove(const T& item, void (*apDeallocateFn)(BSSimpleList<T>*, void*), void* apArg);
	void operator delete(void* apMemory) { GetMemoryManager_1403986c0().Deallocate(apMemory, false); }

	T m_item;
	BSSimpleList<T>* m_pkNext;
};



// src: PC_PDB_2019 0x1403986c0
template <class T>
void BSSimpleList<T>::Remove(const T& item, void (*apDeallocateFn)(BSSimpleList<T>*, void*), void* apArg)
{
	if (!item)
		return;
	if (!this->m_pkNext && !this->m_item)
		return;

	BSSimpleList<T>* pPrev = this;
	BSSimpleList<T>* pNode = this;
	for (; pNode; pPrev = pNode, pNode = pNode->m_pkNext)
	{
		if (pNode->m_item == item)
			break;
	}
	if (!pNode)
		return;

	if (pNode == this)
	{
		BSSimpleList<T>* pNext = this->m_pkNext;
		if (pNext)
		{
			this->m_pkNext = pNext->m_pkNext;
			this->m_item = pNext->m_item;
			pNext->m_pkNext = 0;
			if (apDeallocateFn)
				apDeallocateFn(pNext, apArg);
			else
				delete pNext;
		}
		else
		{
			this->m_item = 0;
		}
	}
	else
	{
		pPrev->m_pkNext = pNode->m_pkNext;
		pNode->m_pkNext = 0;
		if (apDeallocateFn)
			apDeallocateFn(pNode, apArg);
		else
			delete pNode;
	}
}

template void BSSimpleList<NiPointer<ImageSpaceModifierInstance> >::Remove(const NiPointer<ImageSpaceModifierInstance>&, void (*)(BSSimpleList<NiPointer<ImageSpaceModifierInstance> >*, void*), void*);
}   // namespace f4m_1403986c0

// @f4 0x140398910
namespace f4m_140398910 {
extern "C" void FUN_140152220(void* self);
extern "C" void FUN_1401690c0(void* self);
extern "C" void FUN_14048f3f0(void* self);
extern "C" void FUN_14015fd60(void* self);
extern "C" void FUN_140152030(void* self);
extern "C" void* DAT_142c85008;

struct TESClimate_140398910 {
    void* vtable;
    uint8_t unk08[0x18];
    uint8_t unk20[0x30];
    uint8_t unk50[0x30];
    uint8_t unk80[0x10];
};

extern "C" void FUN_140398910(TESClimate_140398910* self)
{
    self->vtable = &DAT_142c85008;
    FUN_140152220(self);
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x80;
    int edi = 1;
    do {
        rbx -= 0x10;
        FUN_1401690c0(rbx);
        --edi;
    } while (edi >= 0);
    FUN_14048f3f0(reinterpret_cast<uint8_t*>(self) + 0x50);
    FUN_14015fd60(reinterpret_cast<uint8_t*>(self) + 0x20);
    FUN_140152030(self);
}
}   // namespace f4m_140398910

// @f4 0x140398980
namespace f4m_140398980 {
struct ClimateMoonFlags {
  uint8_t moons : 2;
  uint8_t phaseLength : 4;
  uint8_t extraFlags : 2;
};
// src: RTTI for TESClimate, reasoned reset of packed timing and moon settings.
void ResetClimateTiming(void *climate) {
  uint8_t *data = static_cast<uint8_t *>(climate);
  *reinterpret_cast<uint32_t *>(data + 0x80) = 0;
  *reinterpret_cast<uint16_t *>(data + 0x84) = 0;
  ClimateMoonFlags *moon = reinterpret_cast<ClimateMoonFlags *>(data + 0x85);
  moon->phaseLength = 0;
  moon->moons = 3;
}
}   // namespace f4m_140398980

// @f4 0x1403989b0
namespace f4m_1403989b0 {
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
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_GNAM = 0x4D414E47,
    CHUNK_WLST = 0x54534C57,
    CHUNK_TNAM = 0x4D414E54,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_HNAM = 0x4D414E48,
    CHUNK_INAM = 0x4D414E49,
    CHUNK_JNAM = 0x4D414E4A,
    CHUNK_KNAM = 0x4D414E4B,
    CHUNK_LNAM = 0x4D414E4C,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_NNAM = 0x4D414E4E,
    CHUNK_ONAM = 0x4D414E4F,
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
    void FUN_141b0ecc0(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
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
    virtual void vf008();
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

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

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
    void FUN_140169570(TESFile* file);                            // loads the texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESClimate;

struct WeatherList
{
    void FUN_14048f7f0(TESFile* file, TESClimate* climate);      // loads WLST

    uint8_t pad00[0x10];
};

struct ClimateTiming
{
    uint8_t m_values[6];
};

class Sky
{
public:
    uint8_t pad000[0x40];
    TESClimate* m_currentClimate;   // 40
    uint8_t pad048[0x394 - 0x48];
    uint32_t m_flags;               // 394
};

Sky* FUN_140128cb0();                                             // Sky singleton

class TESClimate : public TESForm
{
public:
    bool Load(TESFile* file);

    TESModel m_skyModel;            // 20
    WeatherList m_weathers;         // 50
    TESTexture m_textures[2];       // 60 sun, glare
    ClimateTiming m_timing;         // 80
};

// src: RTTI (TESClimate vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESClimate::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x3a)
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
        case CHUNK_MODL:
            m_skyModel.FUN_1401600f0(file);
            break;
        // texture chunks FNAM..PNAM by index; only the sun (FNAM) and glare (GNAM) slots exist
        case CHUNK_FNAM:
        case CHUNK_GNAM:
        case CHUNK_HNAM:
        case CHUNK_INAM:
        case CHUNK_JNAM:
        case CHUNK_KNAM:
        case CHUNK_LNAM:
        case CHUNK_MNAM:
        case CHUNK_NNAM:
        case CHUNK_ONAM:
        case CHUNK_PNAM: {
            const int index = chunk - CHUNK_FNAM;
            if (index < 2)
                m_textures[index].FUN_140169570(file);
            break;
        }
        case CHUNK_WLST:
            m_weathers.FUN_14048f7f0(file, this);
            break;
        case CHUNK_TNAM:
            file->FUN_1401317f0(&m_timing, sizeof(m_timing));
            if (this == FUN_140128cb0()->m_currentClimate)
                FUN_140128cb0()->m_flags |= 0x7e00;
            break;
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
    FUN_140153d70(true);
    return true;
}
}   // namespace f4m_1403989b0

// @f4 0x140398e70
namespace f4m_140398e70 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140398e70(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140398e70

// @f4 0x140398ef0
namespace f4m_140398ef0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140398ef0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140398ef0

// @f4 0x140398f80
namespace f4m_140398f80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140398f80(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140398f80

// @f4 0x140398fd0
namespace f4m_140398fd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140398fd0(ManagedObject* const& object)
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
}   // namespace f4m_140398fd0
