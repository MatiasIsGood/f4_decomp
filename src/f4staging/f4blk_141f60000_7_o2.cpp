// src/f4staging/f4blk_141f60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f670a0
namespace f4m_141f670a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f67130(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f670a0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x68);
    return mem ? FUN_141f67130(mem, arg) : 0;
}
}   // namespace f4m_141f670a0

// @f4 0x141f670f0
namespace f4m_141f670f0 {
class BSEventOnDeactivateModifier;

void FUN_1414b01e0(void* report, const char* message);

// src: RTTI (slot 13 of BSEventOnDeactivateModifier's vtable); the function's name is not known. Validates the
// modifier: reports a missing event (+0x58 is -1) and answers whether it has one.
bool FUN_141f670f0(BSEventOnDeactivateModifier* object, void* unused, void* report)
{
    const int* event = reinterpret_cast<const int*>(reinterpret_cast<char*>(object) + 0x58);
    if (*event == -1) {
        FUN_1414b01e0(report, "Event On Deactivate Modifier needs event set.");
    }
    return *event != -1;
}
}   // namespace f4m_141f670f0

// @f4 0x141f671f0
namespace f4m_141f671f0 {
// src: reasoned - Havok-style reference counted object (count in the low half of +8,
// memory size in the high half; size 0 = not heap owned, never released).
struct hkReferencedObject
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void deleteThisReferencedObject();  // 18

	union
	{
		uint32_t memSizeAndRefCount;  // 08
		struct
		{
			uint16_t referenceCount;  // 08
			uint16_t memSize;         // 0A
		};
	};

	void removeReference()
	{
		if (memSize != 0) {
			uint32_t oldValue;
			uint32_t newValue;
			do {
				oldValue = memSizeAndRefCount;
				newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
			} while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, newValue, oldValue) != oldValue);
			if ((uint16_t)newValue == 0)
				deleteThisReferencedObject();
		}
	}
};

// src: reasoned - drops the held Havok object, clears the pointer, then continues teardown.
struct HavokHolder
{
	void FUN_14171ccb0();
	void FUN_141f671f0();

	uint64_t            unk00;   // 00
	uint64_t            unk08;   // 08
	uint64_t            unk10;   // 10
	uint64_t            unk18;   // 18
	uint64_t            unk20;   // 20
	uint64_t            unk28;   // 28
	uint64_t            unk30;   // 30
	uint64_t            unk38;   // 38
	uint64_t            unk40;   // 40
	uint64_t            unk48;   // 48
	uint64_t            unk50;   // 50
	uint64_t            unk58;   // 58
	hkReferencedObject* object;  // 60
};

void HavokHolder::FUN_141f671f0()
{
	if (object)
		object->removeReference();
	object = 0;
	FUN_14171ccb0();
}
}   // namespace f4m_141f671f0

// @f4 0x141f67250
namespace f4m_141f67250 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f67250(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f67250

// @f4 0x141f67280
namespace f4m_141f67280 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f67280(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f67280

// @f4 0x141f672d0
namespace f4m_141f672d0 {
// src: PC_PDB_2019 0x141f672d0

typedef unsigned int hkUint32;

class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}
    virtual ~hkReferencedObject() {}

    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;

    void removeReference() const;

protected:
    virtual void deleteThisReferencedObject() const;

private:
    mutable hkUint32 m_memSizeAndRefCount;
};

__forceinline void hkReferencedObject::removeReference() const
{
    if (((m_memSizeAndRefCount >> 16) & 0xFFFF) == 0)
        return;

    hkUint32 oldValue;
    hkUint32 newValue;
    do
    {
        oldValue = m_memSizeAndRefCount;
        newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
    } while ((hkUint32)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newValue, (long)oldValue) != oldValue);

    if ((newValue & 0xFFFF) == 0)
        deleteThisReferencedObject();
}

class hkbNode
{
public:
    virtual ~hkbNode();
};

class BSEventOnDeactivateModifier : public hkbNode
{
public:
    void* DeleteSelf(unsigned int flags);

    unsigned char m_unknown0008[0x58];      // 0x08
    hkReferencedObject* m_ref;              // 0x60
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}

    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
    unsigned char m_reserved[0x58];         // 0x00
    hkMemoryAllocator* m_heap;              // 0x58
};

extern unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

void* BSEventOnDeactivateModifier::DeleteSelf(unsigned int flags)
{
    if (m_ref != 0)
        m_ref->removeReference();

    m_ref = 0;

    hkbNode::~hkbNode();

    if ((flags & 1) != 0)
    {
        unsigned int size = 0x68;
        unsigned __int16 const allocated = *reinterpret_cast<unsigned __int16*>(reinterpret_cast<char*>(this) + 0xa);
        if (allocated != 0xffff)
            size = allocated;

        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(this, (int)size);
    }

    return this;
}
}   // namespace f4m_141f672d0

// @f4 0x141f67380
namespace f4m_141f67380 {
class hkbEventPayload;
class hkbVariableBindingSet;
class hkbBindable;

// src: RTTI for hkbNode. The suffix identifies its out-of-line constructor.
class hkbNode_FUN_1418bb520 {
protected:
    enum NodeType {
        kEventOnFalseToTrue = 0x6e
    };

    enum NodeFlag {
        kHasInternalState = 2
    };

    explicit hkbNode_FUN_1418bb520(NodeType nodeType);
    virtual ~hkbNode_FUN_1418bb520();

    uint32_t referenceCount;
    hkbVariableBindingSet* variableBindingSet;
    hkbBindable** cachedBindables;
    int32_t cachedBindableCount;
    int32_t cachedBindableCapacity;
    bool bindablesCached;
    uint64_t nodeFlags;
    uint64_t userData;
    const char* name;
    uint16_t nodeId;
    int8_t cloneState;
};

// src: RTTI
class hkbModifier : public hkbNode_FUN_1418bb520 {
protected:
    explicit hkbModifier(NodeType nodeType) : hkbNode_FUN_1418bb520(nodeType), enabled(true)
    {
    }

    bool enabled;
};

// src: reasoned name for an event identifier and its optional payload.
struct hkbEventProperty {
    hkbEventProperty()
    {
        payload = nullptr;
        id = -1;
    }

    int32_t id;
    hkbEventPayload* payload;
};

// src: RTTI
class BSEventOnFalseToTrueModifier : public hkbModifier {
public:
    BSEventOnFalseToTrueModifier();

private:
    struct EventBinding {
        EventBinding() : enabled(false), variableToTest(false)
        {
        }

        bool enabled;
        bool variableToTest;
        hkbEventProperty event;
    };

    EventBinding firstEvent;
    EventBinding secondEvent;
    EventBinding thirdEvent;
    bool firstWasTrue;
    bool secondWasTrue;
    bool thirdWasTrue;
};

BSEventOnFalseToTrueModifier::BSEventOnFalseToTrueModifier() : hkbModifier(kEventOnFalseToTrue)
{
    nodeFlags |= kHasInternalState;
    firstWasTrue = false;
    secondWasTrue = false;
    thirdWasTrue = false;
}
}   // namespace f4m_141f67380

// @f4 0x141f67400
namespace f4m_141f67400 {
// src: RTTI (BSEventOnFalseToTrueModifier : hkbModifier : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (FUN_1418bb890), sets bit 1 of the node flags
// (+0x30), clears the runtime state (+0xa0..+0xa2), and when the object is being finished, sets the node type 0x6e.

// src: Havok (hkFinishLoadedObjectFlag)
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

class hkbNode;
void FUN_1418bb890(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { FUN_1418bb890(this, flag); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x43 - 0x38];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;   // 50
};

// src: RTTI (BSEventOnFalseToTrueModifier)
class BSEventOnFalseToTrueModifier : public hkbModifier
{
public:
    BSEventOnFalseToTrueModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSEventOnFalseToTrueModifier();

    char unk58[0xa0 - 0x58];
    bool previousValue1;       // a0
    bool previousValue2;       // a1
    bool triggered;            // a2
};

BSEventOnFalseToTrueModifier::BSEventOnFalseToTrueModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), previousValue1(false), previousValue2(false), triggered(false)
{
    flags |= 2;
    if (flag.m_finishing)
        m_type = 0x6e;
}
}   // namespace f4m_141f67400

// @f4 0x141f67450
namespace f4m_141f67450 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0;
    int8_t pad8[0x8];
    Object3* m10;
    uint8_t pad18[0x8u];
    void* __restrict m20;
};

struct Object2
{
    uint8_t pad0[0xb8];
    void* mb8;
};

struct Object3
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual int32_t vf4(unsigned int);
    uint8_t pad8[0xe8];
    void* mf0;
};

struct Object4
{
    char pad0[0x58];
    unsigned char m58;
    bool m59;
    uint8_t pad5a[0x6u];
    int m60;
    uint8_t pad64[0x4];
    void* m68;
    unsigned char m70;
    unsigned char m71;
    bool pad72[0x6];
    int32_t m78;
    bool pad7c[0x4];
    void* __restrict m80;
    unsigned char m88;
    unsigned char m89;
    uint8_t pad8a[0x6];
    unsigned int m90;
    uint8_t pad94[0x4];
    void* m98;
    bool ma0;
    bool ma1;
    unsigned char ma2;
};

struct StackObj20
{
    int m0;
    bool pad4[0x4];
    void* m8;
    void* __restrict m10;
};

void* FUN_14164a090(void*, void*);

void FUN_141f67450(Object4* apArg1, Object* __restrict apArg2)
{
    StackObj20 tmp;
    void* value = apArg2->m20;
    if (apArg2->m20 == 0)
    {
        value = apArg2->m0->mb8;
    }
    Object3* value2 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        value2 = (Object3*)apArg2->m10->mf0;
    }
    if (0 != value)
    {
        if (((!apArg1->ma0 && apArg1->m58) && apArg1->m59 != 0) && apArg1->m60 != -1)
        {
            void* value3 = apArg1->m68;
            tmp.m0 = apArg1->m60;
            tmp.m10 = apArg1;
            tmp.m8 = value3;
            if (0 != value2)
            {
                auto t1 = apArg1->m60;
                int result = value2->vf4(((t1)));
                tmp.m0 = result;
            }
            FUN_14164a090(value, &tmp);
        }
        if (((0 == apArg1->ma1 && apArg1->m70 != 0) && apArg1->m71 != 0) && apArg1->m78 != -1)
        {
            tmp.m0 = apArg1->m78;
            tmp.m10 = apArg1;
            tmp.m8 = (((apArg1->m80)));
            if (value2 != 0)
            {
                tmp.m0 = (value2->vf4((((&apArg1->m78)[0]))));
            }
            FUN_14164a090(value, &tmp);
        }
        if (((apArg1->ma2 == 0 && 0 != apArg1->m88) && apArg1->m89) && apArg1->m90 != -1)
        {
            int value12;
            value12 = apArg1->m90;
            tmp.m0 = (&apArg1->m90)[0];
            tmp.m10 = apArg1;
            tmp.m8 = (apArg1->m98);
            if (value2 != 0)
            {
                tmp.m0 = (value2->vf4(value12));
            }
            FUN_14164a090(value, &tmp);
        }
    }
    apArg1->ma0 = (((apArg1->m58)) != 0 && apArg1->m59 != 0);
    apArg1->ma1 = ((apArg1->m70) && apArg1->m71);
    apArg1->ma2 = (!(apArg1->m88 != 0 && apArg1->m89 != 0) ? 0 : 1);
}
}   // namespace f4m_141f67450

// @f4 0x141f67610
namespace f4m_141f67610 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f676b0(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f67610(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0xa8);
    return mem ? FUN_141f676b0(mem, arg) : 0;
}
}   // namespace f4m_141f67610

// @f4 0x141f67660
namespace f4m_141f67660 {
struct Report_141f67660;
void FUN_1414b01e0(Report_141f67660* report, const char* message);
int FUN_1414b0240(Report_141f67660* report);

// src: RTTI (class name)
class BSEventOnFalseToTrueModifier
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual bool FUN_141f67660(void* unused, Report_141f67660* report);

    char pad08[0x60 - 0x8];
    int event0;             // 0x60
    char pad64[0x78 - 0x64];
    int event1;             // 0x78
    char pad7c[0x90 - 0x7c];
    int event2;             // 0x90
};

bool BSEventOnFalseToTrueModifier::FUN_141f67660(void* unused, Report_141f67660* report)
{
    if (event0 == -1 && event1 == -1 && event2 == -1)
        FUN_1414b01e0(report, "At least one event has to be valid.");
    return FUN_1414b0240(report) == 0;
}
}   // namespace f4m_141f67660

// @f4 0x141f678f0
namespace f4m_141f678f0 {
// FUN_141f678f0: releases the three 16-bit-counted resources (deleting each with its last
// reference), clears them and runs the base teardown.

struct Ref16Resource
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    long refWord;
};

inline void ReleaseRef16(Ref16Resource* a_resource)
{
    if (a_resource && reinterpret_cast<unsigned short*>(&a_resource->refWord)[1] != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = a_resource->refWord;
            newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
        } while (_InterlockedCompareExchange(&a_resource->refWord, newValue, oldValue) != oldValue);
        if (static_cast<unsigned short>(newValue) == 0) {
            a_resource->DeleteThis();
        }
    }
}

struct Ref16Ptr
{
    void Reset()
    {
        ReleaseRef16(ptr);
        ptr = 0;
    }

    Ref16Resource* ptr;
};

struct Ref16ResourceSet
{
    void FUN_141f678f0();
    void FUN_14171ccb0();

    unsigned char pad00[0x68];
    Ref16Ptr third;
    unsigned char pad70[0x10];
    Ref16Ptr second;
    unsigned char pad88[0x10];
    Ref16Ptr first;
};

void Ref16ResourceSet::FUN_141f678f0()
{
    first.Reset();
    second.Reset();
    third.Reset();
    FUN_14171ccb0();
}
}   // namespace f4m_141f678f0

// @f4 0x141f679f0
namespace f4m_141f679f0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f679f0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f679f0

// @f4 0x141f67a20
namespace f4m_141f67a20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f67a20(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f67a20

// @f4 0x141f67a70
namespace f4m_141f67a70 {
void FUN_141f678f0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSEventOnFalseToTrueModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSEventOnFalseToTrueModifier(void* object, uint32_t flags) {
    FUN_141f678f0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f67a70

// @f4 0x141f67ad0
namespace f4m_141f67ad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    int m58; // +0x58
};

extern unsigned char DAT_142ea4de8[];
void FUN_1418bb520(void*, int);

void* FUN_141f67ad0(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x6f);
    apArg1->m50 = 1;
    (&apArg1->m30)[0] |= 2;
    (&apArg1->m58)[0] = 0;
    (&apArg1->m0)[0] = DAT_142ea4de8;
    return apArg1;
}
}   // namespace f4m_141f67ad0

// @f4 0x141f67b10
namespace f4m_141f67b10 {
// src: RTTI (??_7BSGetTimeStepModifier@@6B@ at DAT_142ea4de8, the vtable installed here).
extern const void* const DAT_142ea4de8;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void FUN_1418bb890(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSGetTimeStepModifier: the modifier with nothing of its own touched here.
struct GetTimeStepModifier_141f67b10 : HavokModifierBase
{
	GetTimeStepModifier_141f67b10* FUN_141f67b10(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
GetTimeStepModifier_141f67b10* GetTimeStepModifier_141f67b10::FUN_141f67b10(HavokFinishLoadingFlag a_flag)
{
	FUN_1418bb890(this, a_flag);
	m_flags |= 2;
	m_vtable = &DAT_142ea4de8;
	if (a_flag.m_finishing)
		m_type = 0x6f;
	return this;
}
}   // namespace f4m_141f67b10

// @f4 0x141f67b50
namespace f4m_141f67b50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f67bb0(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f67b50(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x60);
    return mem ? FUN_141f67bb0(mem, arg) : 0;
}
}   // namespace f4m_141f67b50

// @f4 0x141f67ba0
namespace f4m_141f67ba0 {
// BSGetTimeStepModifier: 6 bytes, virtual function slot 8.
// src: RTTI (type descriptor and vtable for this class)

class BSGetTimeStepModifier
{
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    float unk58;

    void FUN_141f67ba0(float a, float b);
};

void BSGetTimeStepModifier::FUN_141f67ba0(float a, float b)
{
    unk58 = b;
}
}   // namespace f4m_141f67ba0

// @f4 0x141f67bb0
namespace f4m_141f67bb0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
};

extern void* DAT_142def588[];
extern void* DAT_142ea4de8[];
void FUN_1418bb5a0();

Object* FUN_141f67bb0(Object* apThis, Arg1* apArg1)
{
	FUN_1418bb5a0();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea4de8;
	unsigned int v0 = apArg1->u58;
	apThis->u30 = apThis->u30 | 2;
	apThis->u58 = v0;
	return apThis;
}
}   // namespace f4m_141f67bb0

// @f4 0x141f67c10
namespace f4m_141f67c10 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f67c10(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f67c10

// @f4 0x141f67c40
namespace f4m_141f67c40 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f67c40(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f67c40

// @f4 0x141f67c90
namespace f4m_141f67c90 {
void FUN_14171ccb0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSGetTimeStepModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSGetTimeStepModifier(void* object, uint32_t flags) {
    FUN_14171ccb0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 96 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f67c90

// @f4 0x141f67cf0
namespace f4m_141f67cf0 {
// src: RTTI (BSIStateManagerModifier : hkbModifier, BSIStateManagerModifier::BSIStateManagerStateListener) and
// Havok's class shape. Constructor: the node part for node type 0x72, modifier enabled, state 0, an empty state
// array, the embedded state listener pointing back at this modifier, and bits 0-1 of the node flags at +0x30 set.

class hkbNode;
void FUN_1418bb520(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { FUN_1418bb520(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// The state-manager interface part (no virtual functions of its own in this layout).
struct BSIStateManagerData141f67cf0
{
    BSIStateManagerData141f67cf0() : stateID(0) {}

    int32_t stateID;   // 00
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray141f67cf0
{
    hkArray141f67cf0() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkReferencedObject)
class __declspec(novtable) hkReferencedObject141f67cf0
{
public:
    hkReferencedObject141f67cf0() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject141f67cf0();

    uint32_t m_memSizeAndRefCount;   // 08
};

class BSIStateManagerModifier;

// src: RTTI (BSIStateManagerModifier)
class BSIStateManagerModifier : public hkbModifier, public BSIStateManagerData141f67cf0
{
public:
    // src: RTTI (BSIStateManagerModifier::BSIStateManagerStateListener)
    class BSIStateManagerStateListener : public hkReferencedObject141f67cf0
    {
    public:
        BSIStateManagerStateListener() {}
        virtual ~BSIStateManagerStateListener();

        BSIStateManagerModifier* modifier;   // 10
    };

    BSIStateManagerModifier();
    virtual ~BSIStateManagerModifier();

    hkArray141f67cf0<void*> states;              // 60
    BSIStateManagerStateListener listener;       // 70
};

BSIStateManagerModifier::BSIStateManagerModifier() : hkbModifier(0x72)
{
    flags |= 3;
    listener.modifier = this;
}
}   // namespace f4m_141f67cf0

// @f4 0x141f67d60
namespace f4m_141f67d60 {
// src: RTTI (BSIStateManagerModifier, BSIStateManagerModifier::BSIStateManagerStateListener) and Havok's
// serialization shape: the hkFinishLoadedObjectFlag constructor. Rebuilds the node part (FUN_1418bb890), the
// embedded state listener pointing back at this modifier, sets bits 0-1 of the node flags (+0x30), and when the
// object is being finished, the node type 0x72 (+0x43).

// src: Havok (hkFinishLoadedObjectFlag)
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

class hkbNode;
void FUN_1418bb890(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { FUN_1418bb890(this, flag); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x43 - 0x38];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;   // 50
};

// The state-manager interface part (no virtual functions of its own in this layout).
struct BSIStateManagerData141f67d60
{
    BSIStateManagerData141f67d60(hkFinishLoadedObjectFlag flag) {}

    int32_t stateID;   // 00
};

// src: Havok (hkArray<T>; the finish constructor leaves it as loaded)
template <class T>
struct hkArray141f67d60
{
    hkArray141f67d60(hkFinishLoadedObjectFlag flag) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkReferencedObject)
class __declspec(novtable) hkReferencedObject141f67d60
{
public:
    hkReferencedObject141f67d60() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject141f67d60();

    uint32_t m_memSizeAndRefCount;   // 08
};

class BSIStateManagerModifier;

// src: RTTI (BSIStateManagerModifier)
class BSIStateManagerModifier : public hkbModifier, public BSIStateManagerData141f67d60
{
public:
    // src: RTTI (BSIStateManagerModifier::BSIStateManagerStateListener)
    class BSIStateManagerStateListener : public hkReferencedObject141f67d60
    {
    public:
        BSIStateManagerStateListener() : modifier(0) {}
        virtual ~BSIStateManagerStateListener();

        BSIStateManagerModifier* modifier;   // 10
    };

    BSIStateManagerModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSIStateManagerModifier();

    hkArray141f67d60<void*> states;              // 60
    BSIStateManagerStateListener listener;       // 70
};

BSIStateManagerModifier::BSIStateManagerModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), BSIStateManagerData141f67d60(flag), states(flag)
{
    flags |= 3;
    listener.modifier = this;
    if (flag.m_finishing)
        m_type = 0x72;
}
}   // namespace f4m_141f67d60

// @f4 0x141f67e30
namespace f4m_141f67e30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f68130(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f67e30(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x88);
    return mem ? FUN_141f68130(mem, arg) : 0;
}
}   // namespace f4m_141f67e30

// @f4 0x141f67fe0
namespace f4m_141f67fe0 {
void* FUN_141f67fe0(void* value)
{
    return value;
}
}   // namespace f4m_141f67fe0

// @f4 0x141f67ff0
namespace f4m_141f67ff0 {
extern "C" void* FUN_14173d880(void* a, void* b);
extern "C" void FUN_141f68060(void* self, void* a, void* b);

struct Cls_141f67ff0 {
    uint8_t unk00[0x10];
    void* ptr10;
};

struct Cls_141f67ff0_b {
    void* ptr00;
    void* ptr08;
};

extern "C" void FUN_141f67ff0(Cls_141f67ff0* self, Cls_141f67ff0_b* b, void* d)
{
    void* rcx = b->ptr08;
    if (rcx == nullptr) {
        rcx = *reinterpret_cast<void**>(static_cast<uint8_t*>(b->ptr00) + 0x80);
    }
    void* rdx = self->ptr10;
    if (rdx != nullptr && rcx != nullptr) {
        void* rax = FUN_14173d880(rcx, rdx);
        if (rax != nullptr && *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(rax) + 0x42) == 2) {
            FUN_141f68060(rax, b, d);
        }
    }
}
}   // namespace f4m_141f67ff0
