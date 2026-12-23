// src/f4staging/f4blk_141cd0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSSpinLock.h"

// @f4 0x141cdf890
namespace f4m_141cdf890 {
class NiColorA
{
public:
	float r, g, b, a;
};

extern const NiColorA DAT_143848ca0; // the default sphere colour

class NiAVObject;
class NiNode;

class BSShaderUtil
{
public:
	static NiNode* GenerateSphere(float afRadius, NiColorA aColor1, NiColorA aColor2, int aiSlices, int aiStacks);
};

class BSTestObjects
{
public:
	static NiAVObject* CreateSphere(float afRadius, unsigned short aiSlices, unsigned short aiStacks, const NiColorA* apColor);
};

// src: PC_PDB_2019 0x141cdf890 (BSMain/BSTestObjects.cpp)
NiAVObject* BSTestObjects::CreateSphere(float afRadius, unsigned short aiSlices, unsigned short aiStacks, const NiColorA* apColor)
{
	const NiColorA& color = apColor ? *apColor : DAT_143848ca0;
	return (NiAVObject*)BSShaderUtil::GenerateSphere(afRadius, color, color, aiSlices, aiStacks);
}
}   // namespace f4m_141cdf890

// @f4 0x141cdfb40
namespace f4m_141cdfb40 {
namespace BSCRC32 {
    enum ForceCaseMode { kNoForceCase };
    unsigned int GenerateCRC(unsigned int& result, const char* __restrict text,
                             ForceCaseMode mode, unsigned int seed);
}

struct NiRTTI {
    const char* name;
    const NiRTTI* base;
};

extern "C" const NiRTTI DAT_145c08f38; // NiAVObject

class NiNode;
class NiAVObject;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiAVObject* AsAVObject();
    virtual NiNode* AsNode();

    static NiObject* DynamicCast(const NiRTTI* type, const NiObject* object)
    {
        if (!object)
            return 0;
        return object->IsKindOf(type) ? const_cast<NiObject*>(object) : 0;
    }

    bool IsKindOf(const NiRTTI* type) const
    {
        for (const NiRTTI* current = GetRTTI(); current; current = current->base) {
            if (current == type)
                return true;
        }
        return false;
    }
};

class NiTimeController;
class NiExtraDataContainer;

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    unsigned char pad_0028[0x128 - sizeof(NiObjectNET)];
};

class NiNode : public NiAVObject {
public:
    NiPointer<NiAVObject>* children;
    unsigned short capacity;
    unsigned short childCount;
};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, BSCRC32::kNoForceCase, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* entries;
};

template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;
    typedef HashPolicy Hasher;
    typedef Allocator Storage;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value, Functor& onPrevious);

    unsigned int pad_0000;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned char pad_0018[8];
    typename Traits::Storage storage;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::Hasher Hasher;
public:
    bool Contains(const Key& key) const
    {
        unsigned int hash = Hasher::Hash(key);
        Entry* entries = storage.entries;
        if (entries) {
            Entry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key == key)
                        return true;
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return false;
    }

    void Insert(const Key& key, const Value& value)
    {
        typename Kernel::NoOpPreviousValueFunctor onPrevious;
        unsigned int hash = Hasher::Hash(key);
        while (!SetAt(storage.entries, hash, key, value, onPrevious))
            Rehash();
    }

    // Q14: Keep the removal path inline with the name lookup.
    __forceinline void Remove(const Key& key)
    {
        unsigned int hash = Hasher::Hash(key);
        Entry* entries = storage.entries;
        if (!entries)
            return;
        Entry* entry = &entries[(capacity - 1) & hash];
        if (!entry->next)
            return;

        Entry* previous = 0;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    unsigned char* p=(unsigned char*)&next->next; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != sentinel);
    }

private:
    void Rehash();
};

class BSStreamObjectRefMap {
public:
    struct KVSPol {};
    typedef BSTScatterTableEntry<const char*, NiObjectNET*, KVSPol> Entry;
    typedef BSTScatterTableTraits<const char*, NiObjectNET*, KVSPol,
            BSTScatterTableDefaultHashPolicy<const char*>,
            BSTScatterTableHeapAllocator<Entry>, 8> Traits;

    virtual ~BSStreamObjectRefMap();
    BSTScatterTableBase<Traits> objects;
};

class BSNodeReferences;
class BSStream {
public:
    void ObjectRefRec(NiObjectNET* apObject, unsigned int aiLevels);
    unsigned char pad_0000[0x6f8];
    BSStreamObjectRefMap* pObjectRefMap;
    NiPointer<BSNodeReferences> spNodeReferences;
};

// src: PC_PDB_2019 0x141cdfb40
void BSStream::ObjectRefRec(NiObjectNET* apObject, unsigned int aiLevels)
{
    // Q14: Keep the node pointer separate from the value passed to the table by reference.
    NiObjectNET* original = apObject;
    if (!pObjectRefMap)
        return;

    if (original->GetName().QString()) {
        if (aiLevels & 0x80) {
            if (!pObjectRefMap->objects.Contains(original->GetName().QString()))
                pObjectRefMap->objects.Insert(original->GetName().QString(), apObject);
        } else {
            pObjectRefMap->objects.Remove(original->GetName().QString());
        }
    }

    // Only scene nodes can contribute child references.
    if (aiLevels & 0x1f) {
        NiAVObject* avObject = static_cast<NiAVObject*>(NiObject::DynamicCast(&DAT_145c08f38, original));
        if (avObject) {
            NiNode* node = original->AsNode();
            if (node && (aiLevels & 1)) {
                unsigned int i = node->childCount;
                while (i) {
                    NiAVObject* child = node->children[--i];
                    if (child && (!(aiLevels & 3) || child->AsNode()))
                        ObjectRefRec(child, aiLevels);
                }
            }
        }
    }
}
}   // namespace f4m_141cdfb40

// @f4 0x141cdfdf0
namespace f4m_141cdfdf0 {
// The object being reset; its spin lock sits at +0x3a8.
struct Self
{
    unsigned char pad3a8[0x3a8];
    BSSpinLock field3a8;      // 0x3a8
};

extern "C" void FUN_141bb94c0(void* self);
extern "C" void FUN_141bbb870(void* self);

// Resets the sub-object, clears the lock and tears the rest down.
extern "C" void FUN_141cdfdf0(Self* self)
{
    FUN_141bb94c0(self);
    memset(&self->field3a8, 0, sizeof(self->field3a8));
    FUN_141bbb870(self);
}
}   // namespace f4m_141cdfdf0

// @f4 0x141cdfe20
namespace f4m_141cdfe20 {
struct NiBinaryStream {
    virtual ~NiBinaryStream() throw();
};

NiBinaryStream* FUN_141b405a0(const char* apName, int aeMode, uint32_t auiFlags) throw();
void FUN_142971810(char* apPath) throw();

struct NiStream {
    virtual bool FUN_141bb97e0(NiBinaryStream* apStream) throw();
    uint8_t pad8[0x200];
    char m_acFileName[0x104];
};

struct BSStream : NiStream {
    bool FUN_141cdfe20(const char* apFileName, NiBinaryStream* apStream);
};

struct OwnedStream {
    NiBinaryStream* p;
    OwnedStream() : p(0) {}
    ~OwnedStream() throw() {
        if (p) {
            delete p;
        }
    }
};

bool BSStream::FUN_141cdfe20(const char* apFileName, NiBinaryStream* apStream)
{
    OwnedStream pOwnedStream;
    if (!apStream)
    {
        apStream = FUN_141b405a0(apFileName, 0, 0x2800);
        if (apStream)
        {
            pOwnedStream.p = apStream;
        }
    }
    bool result = false;
    if (apStream)
    {
        if (apFileName)
        {
            strcpy_s(m_acFileName, 0x104, apFileName);
            FUN_142971810(m_acFileName);
        }
        result = NiStream::FUN_141bb97e0(apStream);
    }
    return result;
}
}   // namespace f4m_141cdfe20

// @f4 0x141cdfee0
namespace f4m_141cdfee0 {
void FUN_141cdfe20(void*, void*, int);

void FUN_141cdfee0(void* apArg1, void* apArg2)
{
    FUN_141cdfe20(apArg1, apArg2, 0);
}
}   // namespace f4m_141cdfee0

// @f4 0x141cdfef0
namespace f4m_141cdfef0 {
// A data source that can be deleted through its virtual destructor.
class Source {
public:
    virtual ~Source() throw();
};

Source* FUN_141b405a0(const char* name, int mode, int flags) throw();

// Owns a source and deletes it when it goes out of scope.
struct SourceHolder {
    SourceHolder(Source* source) throw() : source(source) {}
    ~SourceHolder() throw() { delete source; }

    Source* source;
};

// src: RTTI
class BSStream {
public:
    virtual void Unk00() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual bool FUN_141cdfef0(const char* name) throw();

    bool FUN_141bb9830(Source* source) throw();
};

// Opens the named source and reads from it; the source is closed on the way out.
bool BSStream::FUN_141cdfef0(const char* name) throw()
{
    SourceHolder holder(FUN_141b405a0(name, 1, 0x2800));
    if (holder.source) {
        return FUN_141bb9830(holder.source);
    }
    return false;
}
}   // namespace f4m_141cdfef0
