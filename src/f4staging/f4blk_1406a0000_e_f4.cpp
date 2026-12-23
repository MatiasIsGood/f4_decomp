// src/f4staging/f4blk_1406a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"
#include "TESObjectREFR.h"

// @f4 0x1406aef50
namespace f4m_1406aef50 {
// src: PC_PDB_2019, string storage policy and members.
template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
    int SPrintF(const Character* format, ...);
    BSStringT& operator+=(const Character* text);

    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PDB 1.10.155, handle resolution and the smart pointer's ownership of the reference.
class HandleManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <>
class NiPointer<TESObjectREFR>
{
public:
    NiPointer() : m_pObject(nullptr) {}

    TESObjectREFR* getPtr() const { return m_pObject; }

private:
    TESObjectREFR* m_pObject;
};

template <class Object, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const ObjectRefHandle& handle, NiPointer<Object>& pointer);
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    explicit BSPointerHandleSmartPointer(const ObjectRefHandle& handle)
    {
        Interface::GetSmartPointer(handle, *this);
    }
};

// src: PDB 1.10.155, package data bases and object list item layout.
class AIWorldLocationContext;
class BGSPackageDataValidationContext;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class IAIWorldLocation;
class PackageLocation;
class BSFixedString;
enum PACK_INTERRUPT_TARGET : int;
enum PACK_INTERRUPT_LOCATION : int;

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const = 0;
    virtual const PackageLocation* GetAsPackageLocation() const;
    virtual bool IsRefAtLocation(AIWorldLocationContext&, TESObjectREFR*) const = 0;
};

class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void InitItem(TESForm*) = 0;
    virtual void Load(TESFile*) = 0;
    virtual void Copy(const IPackageData*) = 0;
    virtual bool Compare(const IPackageData*) const = 0;
    virtual bool Validate(BGSPackageDataValidationContext&) const = 0;
    virtual void RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION, ObjectRefHandle);
    virtual void SaveGame(BGSSaveFormBuffer*) const;
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void GetDescription(BSString&, TESForm*) const = 0;
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

class IAITarget : public IPackageDataAIWorldLocationHandle
{
};

template <class Target>
class BGSNamedPackageData : public Target
{
    // src: reasoned name, the stored name and flags share one word.
    uint64_t nameAndFlags;
};

class ObjectListItem : public IAITarget
{
public:
    ObjectRefHandle hRef;
    TESBoundObject* pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;
};

// src: PDB 1.10.155, const array iterators use null for the endpoints of an empty array.
template <class Item>
class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const Item* item) : current(item) {}

    bool operator!=(const BSTArrayConstIterator& other) const { return current != other.current; }
    const Item& operator*() const { return *current; }
    const Item* GetCurrent() const { return current; }
    void operator++() { ++current; }

private:
    const Item* current;
};

template <class Item, class Allocator>
BSTArrayConstIterator<Item> begin(const BSTArray<Item, Allocator>& array)
{
    const Item* first = nullptr;
    // Q14: initialize the first iterator before computing the last iterator.
    if (array.size)
        first = static_cast<const Item*>(array.data);
    return BSTArrayConstIterator<Item>(first);
}

template <class Item, class Allocator>
BSTArrayConstIterator<Item> end(const BSTArray<Item, Allocator>& array, const BSTArrayConstIterator<Item>& first)
{
    return BSTArrayConstIterator<Item>(
        array.size == 0 ? nullptr : first.GetCurrent() + array.size);
}

class BGSPackageDataObjectList;

class ObjectListIterInterface
{
public:
    BGSPackageDataObjectList* ObjList;
};

// src: PC_PDB_2019, object list class layout.
class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget>
{
public:
    virtual void GetDescription(BSString& arBuf, TESForm*) const;

    ObjectListIterInterface IterInterface;
    BSTArray<ObjectListItem, BSTArrayHeapAllocator> Array;
    float fRadius;
};

// src: reasoned name, releases the reference acquired while resolving a handle.
struct ObjectReferenceRelease
{
    TESObjectREFR& object;
    ~ObjectReferenceRelease() { object.DecRefCount(); }
};

// src: PC_PDB_2019 0x1406aef50
void BGSPackageDataObjectList::GetDescription(BSString& arBuf, TESForm*) const
{
    arBuf.SPrintF("radius %.3f", fRadius);
    if (Array.size == 0)
    {
        arBuf += "[Empty]";
        return;
    }

    bool first = true;
    auto item = begin(Array);
    const auto last = end(Array, item);
    for (; item != last; ++item)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref((*item).hRef);
        if (TESObjectREFR* ref = spref.getPtr())
        {
            ObjectReferenceRelease release = {*ref};
            BSString buf;
            buf.SPrintF("%c %s(%08X)", first ? ':' : ',', ref->GetFormEditorID(), ref->GetFormID());
            // Q14: retain the resolved reference and the buffer through their cleanup.
            char* text = buf.pString;
            arBuf += text ? text : "";
            first = false;
            if (text)
            {
                MemoryManager::Instance().Deallocate(text, false);
                buf.pString = nullptr;
            }
        }
    }
}
}   // namespace f4m_1406aef50
