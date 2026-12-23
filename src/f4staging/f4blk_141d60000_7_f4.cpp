// src/f4staging/f4blk_141d60000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>

// @f4 0x141d67440
namespace f4m_141d67440 {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};

class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

extern MemoryManager DAT_1438cc980;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState (protected)
extern unsigned DAT_1438cce00;

struct NiQuaternion {
    float w, x, y, z;
};
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiQuaternion DAT_143848c00;
extern const NiPoint3 DAT_145c08da0;

class NiExtraData {
public:
    virtual void DeleteThis();
    char extraState[16];
    void LoadBinary(NiStream& kStream) throw();
};

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return iterator(first);
    }
    iterator end() {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(data) + size;
        return iterator(last);
    }
    bool SetSize(unsigned int aiNewSize) throw();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer& operator=(T* apNew) {
        T* pOld = ptr;
        if (apNew != pOld) {
            if (apNew) _InterlockedIncrement(&apNew->refCount);
            ptr = apNew;
            if (pOld && !_InterlockedDecrement(&pOld->refCount)) {
                pOld->~T();
                T::operator delete(pOld);
            }
        }
        return *this;
    }
    T* operator->() const { return ptr; }
};

namespace BSConnectPoint {
class Parent {
public:
    long refCount;
    BSFixedString ParentName, Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
    float fScale;
    Parent() throw() : refCount(0), Rot(DAT_143848c00), Pos(DAT_145c08da0), fScale(1.0f) {}
    void LoadBinary(NiStream& arStream) throw();
    static void* operator new(size_t n) throw() {
        if (DAT_1438cce00 != 2) FUN_141b0f450((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(n, 0, false);
    }
    static void operator delete(void* p) throw() {
        if (DAT_1438cce00 != 2) FUN_141b0f450((char*)&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
    }
};

class Parents : public NiExtraData {
public:
    BSTArray<BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> pParentA;
    virtual void LoadBinary(NiStream& arStream);
};

// src: PC_PDB_2019 0x141d67440
void Parents::LoadBinary(NiStream& arStream) {
    NiExtraData::LoadBinary(arStream);
    unsigned int uiparents = 0;
    arStream.Read(uiparents);
    pParentA.SetSize(uiparents);
    for (BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>& spparent : pParentA) {
        spparent = new Parent;
        spparent->LoadBinary(arStream);
    }
}
}
}   // namespace f4m_141d67440

// @f4 0x141d677a0
namespace f4m_141d677a0 {
class BSFixedString {
public:
    BSFixedString(const char*);
    const char* data;
};
extern unsigned int DAT_1438cce00, DAT_1458d4178;
extern char DAT_1438cc980[];
extern BSFixedString DAT_146098d88, DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void DAT_142b57d10();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    static MemoryManager* GetInstance() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(uint64_t, unsigned int, bool);
};
class NiObject { public: virtual ~NiObject(); uint64_t refCount; };
class NiExtraData : public NiObject {
public:
    NiExtraData(const BSFixedString&);
    const char* name;
};
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
extern BSFixedString DAT_146542bc0;
class NiExtraDataNamed : public NiObject {};
namespace BSConnectPoint {
struct ParentArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ParentArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
class Parents : public NiExtraData {
public:
    ParentArray parents;
    Parents();
    virtual ~Parents();
    static NiObject* CreateObject();
};
}namespace BSConnectPoint {
inline Parents::Parents() : NiExtraData(DAT_146542bc0) {}
}
void FUN_141b966c0(NiExtraData*, const BSFixedString&);
// src: PC_PDB_2019 0x141d677a0
NiObject* BSConnectPoint::Parents::CreateObject() {
    void* storage = MemoryManager::GetInstance()->Allocate(sizeof(Parents), 0, false);
    Parents* node = storage ? new(storage) Parents : 0;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new(&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(DAT_142b57d10);
    }
    FUN_141b966c0(node, DAT_1458d4170);
    return node;
}
}   // namespace f4m_141d677a0

// @f4 0x141d678c0
namespace f4m_141d678c0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141d678c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
bool FUN_141b10d50(BSTArrayBase* base, Unknown141d678c0Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: PC_PDB_2019 BSFixedString
class BSFixedString {
public:
    const char* data;
};

// The name the connect point parents are stored under.
extern BSFixedString DAT_146542bc0;

// Named data attached to a scene graph object.  src: PC_PDB_2019 NiExtraData, f4decomp_symbols.json (NiExtraData ctor)
class NiExtraData {
public:
    NiExtraData(const BSFixedString& arName);
    virtual ~NiExtraData();

    uint32_t m_uiRefCount;
    BSFixedString m_kName;
};

namespace BSConnectPoint {

// A point a part attaches to its parent at.  src: PC_PDB_2019 BSConnectPoint::Parent
class Parent {
public:
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    Parent(const Parent& arParent);

    uint32_t uiRefCount;
    BSFixedString ParentName;
    BSFixedString Name;
    float Rot[4];
    float Pos[3];
    float fScale;
};

// A BSTArray<BSTSmartPointer<Parent>> on the heap allocator.
struct Unknown141d678c0Array {
    Unknown141d678c0Array()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    void Reserve(uint32_t count)
    {
        Unknown141d678c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, 8);
    }

    void Add(Parent* apParent)
    {
        Unknown141d678c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Parent** slot = static_cast<Parent**>(allocator.data) + index;
            if (slot) {
                *slot = apParent;
                if (apParent) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&apParent->uiRefCount));
                }
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The parents of a connect point set.  src: PC_PDB_2019 BSConnectPoint::Parents
class Parents : public NiExtraData {
public:
    Parents(uint32_t auiParents, const Parent* apArray);
    virtual ~Parents();

    Unknown141d678c0Array pParentA;
};

// Builds the set from auiParents copies of the parents in apArray.  src: PC_PDB_2019 0x141d678c0
Parents::Parents(uint32_t auiParents, const Parent* apArray) : NiExtraData(DAT_146542bc0)
{
    pParentA.Reserve(auiParents);
    for (uint32_t i = 0; i < auiParents; ++i) {
        pParentA.Add(new Parent(apArray[i]));
    }
}

}
}   // namespace f4m_141d678c0

// @f4 0x141d67a30
namespace f4m_141d67a30 {
class BSFixedString {
public:
    const char* QString() const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
    T* pointer;

public:
    BSTSmartPointer(const BSTSmartPointer& other);
    ~BSTSmartPointer();
};

namespace BSConnectPoint {
class Parent;
typedef BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;

class ConnectPointName {
    char pointName[128];
    char parentName[128];

public:
    explicit ConnectPointName(const char* name)
    {
        const char* source = name + 2;
        char* point = pointName;
        char* parent = parentName;
        enum Part { kPoint, kParent };
        unsigned int part = kPoint;
        for (;;) {
            const char ch = *source++;
            switch (part) {
            case kPoint:
                if (ch == ',' || ch == '|') {
                    part = kParent;
                    continue;
                }
                *point++ = ch;
                if (ch != '\0' && point < pointName + sizeof(pointName) - 1)
                    continue;
                break;
            case kParent:
                *parent++ = ch;
                if (ch != '\0' && parent < parentName + sizeof(parentName) - 1)
                    continue;
                break;
            }
            break;
        }
        *parent = '\0';
        *point = '\0';
    }

    void SetParentName(const char* overrideName)
    {
        char* dest = parentName;
        while (*overrideName && dest < parentName + sizeof(parentName))
            *dest++ = *overrideName++;
        *dest = '\0';
    }
};

class Parents {
public:
    ParentPtr FindMatch(const BSFixedString& name, const char* parentName) const;
    ParentPtr FindMatch(const ConnectPointName& name) const;
};

// src: PC_PDB_2019 0x141d67a30
ParentPtr Parents::FindMatch(const BSFixedString& name, const char* parentName) const
{
    ConnectPointName match(name.QString());
    if (parentName)
        match.SetParentName(parentName);
    return FindMatch(match);
}
}
}   // namespace f4m_141d67a30

// @f4 0x141d67b50
namespace f4m_141d67b50 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString() throw();
    const char* QString() const throw();
};
class NiExtraData {
public:
    char pad[0x18];
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned*) throw();
extern void FUN_141b0f2e0(void*, void*, bool) throw();

namespace BSConnectPoint {
class Parent {
public:
    long refCount;
    BSFixedString ParentName, Name;
    static void operator delete(void* p) throw() {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, p, false);
    }
};
}
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw() { T* p = ptr; if (p && !_InterlockedDecrement(&p->refCount)) delete p; }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& r) throw() {
        T* p = r.ptr;
        T* old = ptr;
        if (p != old) {
            if (p) _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && !_InterlockedDecrement(&old->refCount)) delete old;
        }
        return *this;
    }
};
template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() const { return !size ? 0 : static_cast<T*>(this->data); }
    T* end() const { return !size ? 0 : static_cast<T*>(this->data) + size; }
};
namespace BSConnectPoint {
typedef BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;
class ConnectPointName {
public:
    char name[128], suffix[128];
    __forceinline ConnectPointName(const BSFixedString& text) throw() {
        const char* src = text.QString() + 2;
        char* n = name;
        char* s = suffix;
        unsigned part = 0;
        for (;;) {
            char c = *src++;
            switch (part) {
            case 0:
                if (c == ',' || c == '|') { ++part; continue; }
                *n++ = c;
                if (c && n < name + 127) continue;
                break;
            case 1:
                *s++ = c;
                if (c && s < suffix + 127) continue;
                break;
            }
            break;
        }
        *s = 0;
        *n = 0;
    }
};
class Parents : public NiExtraData {
public:
    BSTArray<ParentPtr> pParentA;
    ParentPtr FindMatch(const ConnectPointName& arName) const;
};

// src: PC_PDB_2019 0x141d67b50
ParentPtr Parents::FindMatch(const ConnectPointName& arName) const {
    ParentPtr spResult;
    for (ParentPtr* it = pParentA.begin(), *e = pParentA.end(); it != e; ++it) {
        ConnectPointName searchName((*it).ptr->Name);
        bool bSuffix = true;
        if (searchName.suffix[0] && arName.suffix[0])
            bSuffix = _stricmp(searchName.suffix, arName.suffix) == 0;
        if (bSuffix && strcmp(searchName.name, arName.name) == 0) {
            spResult = *it;
            break;
        }
    }
    return spResult;
}
}
}   // namespace f4m_141d67b50
