// src/f4staging/f4blk_142210000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142219050
namespace f4m_142219050 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object4* m40; // +0x40
    Object3* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142ed0780[];
void FUN_14206c290(void*);
void FUN_1420c6790(void*);
void FUN_1421aca00(void*);

void FUN_142219050(Object* apArg1)
{
    apArg1->m0 = DAT_142ed0780;
    if (apArg1->m50 != 0)
    {
        if ((((unsigned __int64)apArg1->m50) & 1) != 0)
        {
            apArg1->m50 = (Object2*)((uint8_t*)apArg1->m50 - 1);
        }
        else
        {
            if ((apArg1->m50->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m50;
                apArg1->m50->m20 = apArg1->m50->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object3*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                FUN_1420c6790(value5);
            }
        }
    }
    void* value7 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        FUN_1421aca00(value7);
    }
    FUN_14206c290(apArg1);
}
}   // namespace f4m_142219050

// @f4 0x1422190e0
namespace f4m_1422190e0 {
struct RefCounted_1422190e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;          
    uint32_t unk24;
};

struct Holder_1422190e0
{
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
    void* ptr50;                
    void* ptr58;                
};

void FUN_1420c6790(RefCounted_1422190e0* object);
void FUN_14206bcd0(Holder_1422190e0* holder);

static inline void Release_1422190e0(void** slot, RefCounted_1422190e0* object)
{
    if ((reinterpret_cast<uintptr_t>(object) & 1) != 0)
    {
        *slot = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(object) - 1);
    }
    else
    {
        uint32_t count = object->refCount;
        if ((count & 0x3fffff) != 0)
        {
            object->refCount = count - 1;
            FUN_1420c6790(object);
        }
    }
}

void FUN_1422190e0(Holder_1422190e0* holder)
{
    RefCounted_1422190e0* first = static_cast<RefCounted_1422190e0*>(holder->ptr58);
    if (first != 0)
        Release_1422190e0(&holder->ptr58, first);

    RefCounted_1422190e0* second = static_cast<RefCounted_1422190e0*>(holder->ptr50);
    if (second != 0)
        Release_1422190e0(&holder->ptr50, second);

    FUN_14206bcd0(holder);
}
}   // namespace f4m_1422190e0

// @f4 0x142219160
namespace f4m_142219160 {
// src: PC_PDB_2019 0x142219160

// EventDispatcher's destructor restores this class's vftable, releases the
// EventDispatcherImpl held at 0x48, then lets the base class destructor free
// the rest of the object.

extern char DAT_142ed0c60;                  // EventDispatcher vftable
extern void FUN_14206c290(void* pobject);   // base class destructor

namespace Scaleform
{
    template <class T>
    class AutoPtr
    {
    public:
        ~AutoPtr();

        T* pObject;
    };

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_events
    {
        class EventDispatcher
        {
        public:
            struct EventDispatcherImpl;

            char* m_vtable;     // 0x00
            void* unk08;        // 0x08
            void* unk10;        // 0x10
            void* unk18;        // 0x18
            void* unk20;        // 0x20
            void* unk28;        // 0x28
            void* unk30;        // 0x30
            void* unk38;        // 0x38
            void* m_vm;         // 0x40
            AutoPtr<EventDispatcherImpl> pImpl;   // 0x48
        };
    } } } }
}

using namespace Scaleform::GFx::AS3::Instances::fl_events;

void FUN_142219160(EventDispatcher* pthis)
{
    pthis->m_vtable = &DAT_142ed0c60;
    pthis->pImpl.~AutoPtr();
    FUN_14206c290(pthis);
}
}   // namespace f4m_142219160

// @f4 0x142219190
namespace f4m_142219190 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1422197f0(void*);

void FUN_142219190(Object* apArg1)
{
    FUN_1422197f0(&apArg1->m8);
    FUN_1422197f0(apArg1);
}
}   // namespace f4m_142219190

// @f4 0x1422191b0
namespace f4m_1422191b0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422191b0 : public Traits {
    virtual ~TraitsSub_1422191b0();
};

TraitsSub_1422191b0::~TraitsSub_1422191b0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422191b0

// @f4 0x142219220
namespace f4m_142219220 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219220 : public Traits {
    virtual ~TraitsSub_142219220();
};

TraitsSub_142219220::~TraitsSub_142219220() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219220

// @f4 0x1422192a0
namespace f4m_1422192a0 {
// src: PC_PDB_2019 0x1422192a0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			namespace Instances
			{
				namespace fl_events
				{
					class Event
					{
					public:
						virtual ~Event();
					};

					class __declspec(novtable) FocusEvent : public Event
					{
					public:
						~FocusEvent();

						char m_pad[0x60];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x1422192a0
Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::~FocusEvent()
{
}
}   // namespace f4m_1422192a0

// @f4 0x1422192f0
namespace f4m_1422192f0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422192f0 : public Traits {
    virtual ~TraitsSub_1422192f0();
};

TraitsSub_1422192f0::~TraitsSub_1422192f0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422192f0

// @f4 0x142219360
namespace f4m_142219360 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219360 : public Traits {
    virtual ~TraitsSub_142219360();
};

TraitsSub_142219360::~TraitsSub_142219360() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219360

// @f4 0x1422193f0
namespace f4m_1422193f0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422193f0 : public Traits {
    virtual ~TraitsSub_1422193f0();
};

TraitsSub_1422193f0::~TraitsSub_1422193f0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422193f0

// @f4 0x1422194f0
namespace f4m_1422194f0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422194f0 : public Traits {
    virtual ~TraitsSub_1422194f0();
};

TraitsSub_1422194f0::~TraitsSub_1422194f0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422194f0

// @f4 0x142219560
namespace f4m_142219560 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219560 : public Traits {
    virtual ~TraitsSub_142219560();
};

TraitsSub_142219560::~TraitsSub_142219560() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219560

// @f4 0x1422195c0
namespace f4m_1422195c0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422195c0 : public Traits {
    virtual ~TraitsSub_1422195c0();
};

TraitsSub_1422195c0::~TraitsSub_1422195c0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422195c0

// @f4 0x142219640
namespace f4m_142219640 {
extern "C" void FUN_1421aca00(void* node);
extern "C" void FUN_142219050(void* self);

// A reference-counted string node: the count at +0x18.
struct IMEStringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    int m_refCount;  // 18
};

// An IME event: the string node pointer at +0x60.
struct IMEEvent {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    IMEStringNode* m_stringNode;  // 60
};

// Drops the event's string node reference (freeing the node at zero), then runs the base destructor.
void FUN_142219640(IMEEvent* self) {
    IMEStringNode* node = self->m_stringNode;
    if (--node->m_refCount == 0) {
        FUN_1421aca00(node);
    }
    FUN_142219050(self);
}
}   // namespace f4m_142219640

// @f4 0x142219670
namespace f4m_142219670 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219670 : public Traits {
    virtual ~TraitsSub_142219670();
};

TraitsSub_142219670::~TraitsSub_142219670() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219670

// @f4 0x1422196f0
namespace f4m_1422196f0 {
// addr: 0x1422196f0
// src: reasoned name

struct Node_1422196f0
{
    char pad000[0x18];
    int refCount;
};

struct Owner_1422196f0
{
    char pad000[0x60];
    Node_1422196f0* second;
    char pad068[8];
    Node_1422196f0* first;
};

extern void FUN_1421aca00(Node_1422196f0* node);
extern void FUN_142219050(Owner_1422196f0* owner);

void FUN_1422196f0(Owner_1422196f0* owner)
{
    Node_1422196f0* node = owner->first;
    if (--node->refCount == 0)
        FUN_1421aca00(node);

    node = owner->second;
    if (--node->refCount == 0)
        FUN_1421aca00(node);

    FUN_142219050(owner);
}
}   // namespace f4m_1422196f0

// @f4 0x142219730
namespace f4m_142219730 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219730 : public Traits {
    virtual ~TraitsSub_142219730();
};

TraitsSub_142219730::~TraitsSub_142219730() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219730

// @f4 0x1422197f0
namespace f4m_1422197f0 {
// Scaleform SDK shapes (Kernel/SF_Hash.h, SF_Array.h), reduced to what this destructor needs.

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};


extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

typedef long long SPInt;
typedef unsigned long long UPInt;

// src: Scaleform SDK (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
};

// src: Scaleform SDK (AllocatorLH)
template <class T, int SID>
struct AllocatorLH
{
};

// src: Scaleform SDK (ArrayDataBase, reduced)
template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    ~ArrayDataBase();

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: Scaleform SDK (ArrayLH, reduced)
template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayDataBase<T, AllocatorLH<T, SID>, SizePolicy>
{
public:
    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
};

namespace GFx {

// src: Scaleform SDK (ASStringNode, reduced)
struct ASStringNode
{
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

// src: Scaleform SDK (ASString, reduced)
class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

// src: Scaleform SDK (HashNode / HashsetEntry, reduced)
template <class C, class U>
struct HashNode
{
    C First;
    U Second;
};

template <class C>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

// src: Scaleform SDK (ASStringHash<U>, reduced: HashSetBase storage and iteration)
template <class U>
class ASStringHash
{
public:
    typedef HashNode<ASString, U> Node;
    typedef HashsetEntry<Node> Entry;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    ~ASStringHash() { Clear(); }

    Entry& E(UPInt index) const { return ((Entry*)(pTable + 1))[index]; }

    void Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            DAT_146577eb0->Free(pTable);
            pTable = 0;
        }
    }

    struct Iterator
    {
        Iterator(const ASStringHash* h, SPInt index) : pHash(h), Index(index) {}

        Node* operator->() const { return &pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool IsEnd() const
        {
            return pHash == 0 || pHash->pTable == 0 || Index > (SPInt)pHash->pTable->SizeMask;
        }

        const ASStringHash* pHash;
        SPInt Index;
    };

    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt i0 = 0;
        UPInt n = pTable->SizeMask;
        while (i0 <= n && E(i0).IsEmpty())
            i0++;
        return Iterator(this, i0);
    }

    TableType* pTable;
};

namespace AS3 { namespace Instances { namespace fl_events {

// src: PC_PDB_2019 (EventDispatcher, reduced)
class EventDispatcher
{
public:
    struct Listener;

    struct ListenersHash : public ASStringHash<ArrayLH<Listener, 2, ArrayDefaultPolicy>*>
    {
        ~ListenersHash() throw();
    };
};

// src: PC_PDB_2019 0x1422197f0
EventDispatcher::ListenersHash::~ListenersHash() throw()
{
    for (Iterator it = Begin(); !it.IsEnd(); ++it)
        delete it->Second;
}

}}} // AS3::Instances::fl_events
} // GFx
} // Scaleform
}   // namespace f4m_1422197f0

// @f4 0x142219920
namespace f4m_142219920 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219920 : public Traits {
    virtual ~TraitsSub_142219920();
};

TraitsSub_142219920::~TraitsSub_142219920() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219920

// @f4 0x1422199a0
namespace f4m_1422199a0 {
// src: PC_PDB_2019 0x1422199a0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			namespace Instances
			{
				namespace fl_events
				{
					class Event
					{
					public:
						virtual ~Event();
					};

					class __declspec(novtable) MouseEvent : public Event
					{
					public:
						~MouseEvent();

						char m_pad[0x60];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x1422199a0
Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::~MouseEvent()
{
}
}   // namespace f4m_1422199a0

// @f4 0x1422199f0
namespace f4m_1422199f0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422199f0 : public Traits {
    virtual ~TraitsSub_1422199f0();
};

TraitsSub_1422199f0::~TraitsSub_1422199f0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422199f0

// @f4 0x142219a70
namespace f4m_142219a70 {
// addr: 0x142219a70
// src: reasoned name (symbol map: ?ReleaseNode@ASStringNode@GFx@Scaleform@@QEAAXXZ,
//      ??1Event@fl_events@Instances@AS3@GFx@Scaleform@@UEAA@XZ)

struct Owner_142219a70
{
    uint64_t pad00[3];
    int32_t refCount;
};

struct Holder_142219a70
{
    uint64_t pad00[12];
    Owner_142219a70* second;
    Owner_142219a70* first;
};

extern void FUN_1421aca00(Owner_142219a70* owner);
extern void FUN_142219050(Holder_142219a70* holder);

void FUN_142219a70(Holder_142219a70* holder)
{
    Owner_142219a70* owner = holder->first;
    if (--owner->refCount == 0)
        FUN_1421aca00(owner);

    owner = holder->second;
    if (--owner->refCount == 0)
        FUN_1421aca00(owner);

    FUN_142219050(holder);
}
}   // namespace f4m_142219a70

// @f4 0x142219ab0
namespace f4m_142219ab0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219ab0 : public Traits {
    virtual ~TraitsSub_142219ab0();
};

TraitsSub_142219ab0::~TraitsSub_142219ab0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219ab0

// @f4 0x142219b40
namespace f4m_142219b40 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219b40 : public Traits {
    virtual ~TraitsSub_142219b40();
};

TraitsSub_142219b40::~TraitsSub_142219b40() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219b40

// @f4 0x142219bd0
namespace f4m_142219bd0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219bd0 : public Traits {
    virtual ~TraitsSub_142219bd0();
};

TraitsSub_142219bd0::~TraitsSub_142219bd0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219bd0

// @f4 0x142219c40
namespace f4m_142219c40 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219c40 : public Traits {
    virtual ~TraitsSub_142219c40();
};

TraitsSub_142219c40::~TraitsSub_142219c40() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219c40

// @f4 0x142219cb0
namespace f4m_142219cb0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219cb0 : public Traits {
    virtual ~TraitsSub_142219cb0();
};

TraitsSub_142219cb0::~TraitsSub_142219cb0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219cb0

// @f4 0x142219d30
namespace f4m_142219d30 {
struct Holder_142218d10;
void FUN_1420c6b30(uint32_t*);
void FUN_1420c6890(uint32_t*);
void FUN_142219050(Holder_142218d10*);

struct ValueHolder_142219d30 {
    uint32_t flags;
};

struct Object_142219d30 {
    uint8_t unk00[0x60];
    ValueHolder_142219d30 field60;
    uint8_t unk64[0x1c];
    ValueHolder_142219d30 field80;
};

static inline void ReleaseValue_142219d30(ValueHolder_142219d30* holder)
{
    uint32_t flags = holder->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            FUN_1420c6b30((uint32_t*)holder);
        else
            FUN_1420c6890((uint32_t*)holder);
    }
}

void FUN_142219d30(Object_142219d30* object)
{
    ReleaseValue_142219d30(&object->field80);
    ReleaseValue_142219d30(&object->field60);
    FUN_142219050((Holder_142218d10*)object);
}
}   // namespace f4m_142219d30

// @f4 0x142219da0
namespace f4m_142219da0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219da0 : public Traits {
    virtual ~TraitsSub_142219da0();
};

TraitsSub_142219da0::~TraitsSub_142219da0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219da0

// @f4 0x142219e20
namespace f4m_142219e20 {
// addr: 0x142219a70
// src: reasoned name (symbol map: ?ReleaseNode@ASStringNode@GFx@Scaleform@@QEAAXXZ,
//      ??1Event@fl_events@Instances@AS3@GFx@Scaleform@@UEAA@XZ)

struct Owner_142219a70
{
    uint64_t pad00[3];
    int32_t refCount;
};

struct Holder_142219a70
{
    uint64_t pad00[12];
    Owner_142219a70* second;
    Owner_142219a70* first;
};

extern void FUN_1421aca00(Owner_142219a70* owner);
extern void FUN_142219050(Holder_142219a70* holder);

void FUN_142219e20(Holder_142219a70* holder)
{
    Owner_142219a70* owner = holder->first;
    if (--owner->refCount == 0)
        FUN_1421aca00(owner);

    owner = holder->second;
    if (--owner->refCount == 0)
        FUN_1421aca00(owner);

    FUN_142219050(holder);
}
}   // namespace f4m_142219e20

// @f4 0x142219e60
namespace f4m_142219e60 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219e60 : public Traits {
    virtual ~TraitsSub_142219e60();
};

TraitsSub_142219e60::~TraitsSub_142219e60() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219e60

// @f4 0x142219ed0
namespace f4m_142219ed0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219ed0 : public Traits {
    virtual ~TraitsSub_142219ed0();
};

TraitsSub_142219ed0::~TraitsSub_142219ed0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219ed0

// @f4 0x142219f50
namespace f4m_142219f50 {
extern "C" void FUN_1421aca00(void* node);
extern "C" void FUN_142219050(void* self);

// A reference-counted string node: the count at +0x18.
struct TextEventStringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    int m_refCount;  // 18
};

// A text event: the string node pointer at +0x60.
struct TextEventBody {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    TextEventStringNode* m_stringNode;  // 60
};

// Drops the event's string node reference (freeing the node at zero), then runs the base destructor.
void FUN_142219f50(TextEventBody* self) {
    TextEventStringNode* node = self->m_stringNode;
    if (--node->m_refCount == 0) {
        FUN_1421aca00(node);
    }
    FUN_142219050(self);
}
}   // namespace f4m_142219f50

// @f4 0x142219f80
namespace f4m_142219f80 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219f80 : public Traits {
    virtual ~TraitsSub_142219f80();
};

TraitsSub_142219f80::~TraitsSub_142219f80() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219f80
