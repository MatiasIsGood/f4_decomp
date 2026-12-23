// src/f4staging/f4blk_1404a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1404a59c0
namespace f4m_1404a59c0 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_140821370(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_1404a59c0(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_140821370(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_1404a59c0

// @f4 0x1404a5b20
namespace f4m_1404a5b20 {
// The constructor of ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 99 (0x63); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSCameraShot;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404a5b20 {
public:
    IFormFactory_1404a5b20(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404a5b20();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1404a5b20* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404a5b20 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404a5b20(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404a5b20

// @f4 0x1404a5ec0
namespace f4m_1404a5ec0 {
// The destructor of ConcreteFormFactory<BGSCameraShot, 99>: clears the factory slot of form type 99 (0x63), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404a5ec0 {
public:
    virtual ~FormFactoryBase_1404a5ec0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSCameraShot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404a5ec0 {
public:
    void FUN_1404a5ec0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1404a5ec0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSCameraShot, 99>::FUN_1404a5ec0();
}   // namespace f4m_1404a5ec0

// @f4 0x1404a5ef0
namespace f4m_1404a5ef0 {
class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
};

namespace BSModelDB { struct DBTraits {}; }

namespace BSResource {
template <class D> class EntryDB;
template <class D, class DB> struct EntryDBTraits { struct CArgs {}; };
struct EntryBase {};
template <class T, class A> class Entry : public EntryBase {};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T> class EntryQueue {
    unsigned int lock;
    T* head;
    T** tail;
public:
    void Push(T* apEntry);
};
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

namespace BSSpring {
template<class T> struct SpringState { T position, velocity; float time; };
}

namespace BSResource {
template <class T, uint32_t N> class EntryBucketQueue {
public:
    EntryQueue<T> buckets[N];
    volatile uint32_t step;  // CommonLibF4 BSResource_EntryBucketQueue.h:13
    void Push(T* entry, uint32_t delay) {
        delay += step;  // Q14: accumulate the absolute step before wrapping it.
        buckets[delay & (N - 1)].Push(entry);
    }
};
template <class D> class EntryDB {
public:
    uint8_t pad[0x88700];
    EntryBucketQueue<ModelEntry, 512> releaseQueue;
    void Release(ModelEntry* entry) {
        if (EntryDBBaseUtil::ReleaseEntryAction(entry))
            releaseQueue.Push(entry, 511);
    }
};
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

namespace BSResource {
template <class T, class DB> class RHandleType {
public:
    T* pEntry;
    ~RHandleType() { if (pEntry) DAT_1458cd0a0->Release(pEntry); }
};
}

class BGSCameraShotContext {
public:
    ~BGSCameraShotContext();
    BSSpring::SpringState<NiPoint3> LocationSpring;
    BSSpring::SpringState<NiPoint3> LocationRadiusSpring;
    BSSpring::SpringState<float> LocationPitchSpring;
    BSSpring::SpringState<NiPoint3> TargetSpring;
    BSSpring::SpringState<NiPoint3> TargetOffscreenSpring;
    BSSpring::SpringState<NiPoint3> TargetRefrPosSpring;
    BSSpring::SpringState<NiPoint3> RotationOffsetSpring;
    NiPoint3A RefrRelativeLocationPos;
    NiPointer<NiAVObject> spLocationNode;
    NiAVObject* pPrevLocationNode;
    NiPointer<NiAVObject> spTargetNode;
    NiAVObject* pPrevTargetNode;
    unsigned int hAttackerRef;
    unsigned int hTargetRef;
    NiPointer<NiNode> spCameraNode;
    NiPointer<NiAVObject> spImagespaceTarget;
    BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > hCameraHandle;
    BSFixedString PrevCameraModel;
    int eCamUser;
    float fTargetOffscreenBorder;
    float fCameraPosPitch;
    float fCameraPosYaw;
    char cCameraHasRotation;
    bool bResetSprings;
    bool bReferenceRelative;
    bool bSynchronizedAnimActive;
    bool bEnableFOVChange;
    NiPoint3 CurrentCameraPos;
};

// src: PC_PDB_2019 0x1404a5ef0
BGSCameraShotContext::~BGSCameraShotContext()
{
}
}   // namespace f4m_1404a5ef0
