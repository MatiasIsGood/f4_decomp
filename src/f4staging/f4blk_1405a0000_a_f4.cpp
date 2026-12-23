// src/f4staging/f4blk_1405a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1405aa020
namespace f4m_1405aa020 {
class TESForm;

class BSFixedString
{
public:
	BSFixedString();
	BSFixedString(const char* apString);
	~BSFixedString();
	BSFixedString& operator=(BSFixedString&& arString);

	const char* pData;
};

template <class T>
class NiTMallocInterface
{
public:
	static T* Allocate(unsigned int uiNumElements) { return static_cast<T*>(malloc(sizeof(T) * uiNumElements)); }
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
	NiTLargeArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
	{
		m_uiMaxSize = uiMaxSize;
		m_uiGrowBy = uiGrowBy;
		m_uiSize = 0;
		m_uiESize = 0;
		if (m_uiMaxSize > 0)
		{
			m_pBase = TAlloc::Allocate(m_uiMaxSize);
		}
		else
		{
			m_pBase = 0;
		}
	}
	virtual ~NiTLargeArray();

	void SetSize(unsigned int uiMaxSize);
	void SetGrowBy(unsigned int uiGrowBy) { m_uiGrowBy = uiGrowBy; }

	T* m_pBase;
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	unsigned int m_uiESize;
	unsigned int m_uiGrowBy;
};

class NiFormArray : public NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >
{
public:
	virtual ~NiFormArray();
};

// The number of action animations (no symbol yet).
extern unsigned int g_1459da2b0;

struct IDLE_ANIM_ROOT
{
	IDLE_ANIM_ROOT(const char* apBehaviorGraphName);

	NiFormArray ActionAnimA;
	NiFormArray LooseAnimA;
	BSFixedString BehaviorGraphName;
};

// src: PC_PDB_2019 0x1405aa020
IDLE_ANIM_ROOT::IDLE_ANIM_ROOT(const char* apBehaviorGraphName)
{
	BehaviorGraphName = BSFixedString(apBehaviorGraphName);
	ActionAnimA.SetSize(g_1459da2b0);
	ActionAnimA.SetGrowBy(1);
	LooseAnimA.SetSize(1);
	LooseAnimA.SetGrowBy(1);
}
}   // namespace f4m_1405aa020

// @f4 0x1405aa120
namespace f4m_1405aa120 {
class TESIdleManager;
extern TESIdleManager* DAT_1458d0aa0;
struct IdleSingletonTraits {};
struct IdleSingletonStaticBuffer {};
class IdleManagerSingleton : public IdleSingletonTraits, public IdleSingletonStaticBuffer {
public:
    IdleManagerSingleton() { DAT_1458d0aa0 = reinterpret_cast<TESIdleManager*>(this); }
};
void* NiMalloc(unsigned __int64);
template<class K, class V> class NiTMapItem;
template<class T> class DFALL {};
template<class Allocator, class K, class V> class NiTMapBase {
public:
    virtual ~NiTMapBase();
    unsigned int m_uiHashSize;
    NiTMapItem<K,V>** m_ppkHashTable;
    struct AntiBloatAllocator : Allocator {
        unsigned int m_uiCount;

    } m_kAllocator;
    NiTMapBase(unsigned int hashSize) {
        m_uiHashSize = hashSize;
        m_kAllocator.m_uiCount = 0;
        m_ppkHashTable = static_cast<NiTMapItem<K,V>**>(NiMalloc(hashSize * sizeof(NiTMapItem<K,V>*)));
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(NiTMapItem<K,V>*));
    }
};
template<class K,class V> class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K,V> >,K,V> {
public:
    NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<K,V> >,K,V>(hashSize) {}
};
template<class Map,class V> class NiTStringTemplateMap : public Map {
public:
    bool m_bCopy;
    NiTStringTemplateMap(unsigned int hashSize, bool copy) : Map(hashSize), m_bCopy(copy) {}
};
template<class V> class NiTStringMap : public NiTStringTemplateMap<NiTMap<const char*,V>,V> {
public:
    NiTStringMap(unsigned int hashSize, bool copy) : NiTStringTemplateMap<NiTMap<const char*,V>,V>(hashSize,copy) {}
};
template<class V> class BSTCaseInsensitiveStringMap : public NiTStringMap<V> {
public:
    BSTCaseInsensitiveStringMap(unsigned int hashSize=37, bool copy=true) : NiTStringMap<V>(hashSize,copy) {}
    virtual ~BSTCaseInsensitiveStringMap();
};
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
template<class T> class IdleArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    IdleArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
class IDLE_ANIM_ROOT;
class TESIdleForm;
class TESIdleManager : public IdleManagerSingleton {
public:
    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> IdleArrayMap;
    IdleArray<TESIdleForm*> LoadedIdleArray;
    TESIdleManager();
};
// src: PC_PDB_2019 0x1405aa120
TESIdleManager::TESIdleManager() {}
}   // namespace f4m_1405aa120

// @f4 0x1405aa1b0
namespace f4m_1405aa1b0 {
// src: PC_PDB_2019 0x1405aa1b0
// TESIdleManager::~TESIdleManager

class IDLE_ANIM_ROOT;

extern "C" void* DAT_1458d0aa0;

// The shared header does not declare the array destructors yet; they are
// called through their placeholders, as the header says to.
void FUN_141b10fc0(BSTArrayBase* self);
void FUN_141b11250(BSTArrayHeapAllocator* self);

// ---- engine map types -------------------------------------------------

template <class Key, class T>
class NiTMap
{
public:
    virtual ~NiTMap();

protected:
    void* m_lists;        // +0x08
    uint32_t m_hashSize;  // +0x10
    uint32_t m_numItems;  // +0x14
    void* m_freeList;     // +0x18
    uint32_t m_numFree;   // +0x20
    uint32_t m_pad;       // +0x24
};

template <class Parent, class T>
class NiTStringTemplateMap : public Parent
{
public:
    virtual ~NiTStringTemplateMap();
};

template <class T>
class BSTCaseInsensitiveStringMap
    : public NiTStringTemplateMap<NiTMap<const char*, T>, T>
{
public:
    ~BSTCaseInsensitiveStringMap() {}
};

// ---- engine array type ------------------------------------------------

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    T* m_items;
};

// ---- the manager ------------------------------------------------------

template <class T>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM() { DAT_1458d0aa0 = 0; }
};

class TESIdleManager : public BSTSingletonSDM<TESIdleManager>
{
public:
    ~TESIdleManager();

    void DestroyRootIdleArrays();

    uint64_t unk00;                                                // +0x00
    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> idleAnimRootMap;  // +0x08
    BSTArray<IDLE_ANIM_ROOT*> idleAnimRoots;                       // +0x30
};

TESIdleManager::~TESIdleManager()
{
    DestroyRootIdleArrays();
}
}   // namespace f4m_1405aa1b0

// @f4 0x1405aa3b0
namespace f4m_1405aa3b0 {
class TESForm {
public:
    virtual ~TESForm();
    void *sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    bool GetInitialized() const { return (formFlags >> 3) & 1; }
    void InitItem();
};

class TESIdleForm : public TESForm {
public:
    bool InitParents(bool abForcePrevOnNext);
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    class iterator : public IteratorBase {
    public:
        T *current;
        iterator(T *p) : current(p) {}
        T &operator*() const { return *current; }
        iterator &operator++() {
            ++current;
            return *this;
        }
        bool operator!=(const iterator &other) const { return current != other.current; }
    };
    T *entries() const { return static_cast<T *>(data); }
    iterator begin() const { return size == 0 ? 0 : entries(); }
    iterator end() const { return size == 0 ? 0 : entries() + size; }
    T *RemoveFast(T *it, unsigned int count = 1) {
        unsigned int index = static_cast<unsigned int>(it - entries());
        unsigned int remaining = size - index - count;
        unsigned int moveCount = remaining < count ? remaining : count;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
        return size == 0 ? 0 : entries() + index;
    }
};

class TESIdleManager {
public:
    char singleton[8];
    char IdleArrayMap[0x28];
    BSTArray<TESIdleForm *> LoadedIdleArray;
    void InitLoadedIdles();
};

// src: PC_PDB_2019 0x1405aa3b0
void TESIdleManager::InitLoadedIdles() {
    BSTArray<TESIdleForm *> *pArray = &LoadedIdleArray;
    for (BSTArray<TESIdleForm *>::iterator it = pArray->begin(); pArray && it != pArray->end();) {
        TESIdleForm *pIdle = *it;
        if (pIdle && !pIdle->GetInitialized()) {
            pIdle->InitItem();
            ++it;
        } else {
            it = pArray->RemoveFast(it.current);
        }
    }
    for (BSTArray<TESIdleForm *>::iterator it = pArray->begin(); pArray && it != pArray->end();) {
        TESIdleForm *pIdle = *it;
        if (pIdle && pIdle->InitParents(false))
            it = pArray->RemoveFast(it.current);
        else
            ++it;
    }
}
}   // namespace f4m_1405aa3b0

// @f4 0x1405aa690
namespace f4m_1405aa690 {
extern void FUN_141b3d920(void*);
template<class T>class NiTMallocInterface {};
template<class T,class A>class NiTLargeArray {public:virtual ~NiTLargeArray(){FUN_141b3d920(data);}T* data;unsigned int capacity,size,filled,growth;T FUN_1401e21e0(unsigned int);};
struct String {void* field0;void FUN_141b41e60();~String(){FUN_141b41e60();}};
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
struct Value {NiTLargeArray<TESForm*,NiTMallocInterface<TESForm*>> first,second;String name;static void operator delete(void* p){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);DAT_1438cc980.Deallocate(p,false);}};
struct Node {Node* next;unsigned __int64 key;Value* value;};
struct Map {virtual void slot0();virtual unsigned int Hash(unsigned __int64)const;unsigned int buckets;Node** table;unsigned int count;Node* First()const{for(unsigned int i=0;i<buckets;++i)if(table[i])return table[i];return 0;}void Next(Node*& pos,Value*& value)const{Node* item=pos;value=item->value;if(item->next){pos=item->next;return;}unsigned int i=Hash(item->key);for(++i;i<buckets;++i){item=table[i];if(item){pos=item;return;}}pos=0;}void FUN_1405adfb0();};
struct OwnedPointers:BSTArrayHeapAllocator,BSTArrayBase {TESForm** begin(){if(!size)return 0;return (TESForm**)data;}TESForm** end(){if(!size)return 0;return (TESForm**)data+size;}void Clear(){for(TESForm** p=begin(),**last=end();p!=last;++p)if(*p)delete *p;if(data){Deallocate();size=0;}}};
struct Owner {void* field0;Map map;void* field28;OwnedPointers extras;void FUN_1405aa690();};
void Owner::FUN_1405aa690(){Node* pos=map.First();while(pos){Value* value;map.Next(pos,value);if(value){unsigned int count=value->first.size;for(unsigned int i=0;i<count;++i){TESForm* form=value->first.FUN_1401e21e0(i);if(form)delete form;}count=value->second.size;for(unsigned int i=0;i<count;++i){TESForm* form=value->second.FUN_1401e21e0(i);if(form)delete form;}delete value;}}extras.Clear();map.FUN_1405adfb0();}
}   // namespace f4m_1405aa690

// @f4 0x1405aad20
namespace f4m_1405aad20 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    ~BSFixedString();
    const char* QString() const;

    const char* data;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405aad20Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1405aad20Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1405aad20 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:

    explicit BSScrapArray(uint32_t count)
    {
        heap = nullptr;
        data = nullptr;
        capacity = 0;
        FUN_141b10d00(this);
        Unknown1405aad20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(T));
    }
    ~BSScrapArray()
    {
        T* items = static_cast<T*>(data);
        if (items) {
            DestroyItems(items, size);
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = 0xffffffff;
        for (int i = 0; static_cast<uint32_t>(i) < size; ++i) {
            if (index != 0xffffffff) {
                break;
            }
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }


    uint32_t Add(const T& item)
    {
        Unknown1405aad20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
        return index;
    }
};

class IDLE_ANIM_ROOT;

// A placed reference.  src: RTTI
class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4A0();

    // Fills overrides with the names of the reference's idle overrides.
    virtual bool Unk4A8(BSScrapArray<BSFixedString>& overrides) const;
};

// The idle animation trees.  src: PC_PDB_2019 0x1405aad20
class TESIdleManager {
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* name) const;
    bool GetIdleAnimRootOverrides(const TESObjectREFR& arRefr, BSScrapArray<IDLE_ANIM_ROOT*>& arOverrideA) const;
};

// Collects the idle trees named by the reference's overrides into arOverrideA (each once); true when any was found.
// src: PC_PDB_2019 0x1405aad20
bool TESIdleManager::GetIdleAnimRootOverrides(const TESObjectREFR& arRefr, BSScrapArray<IDLE_ANIM_ROOT*>& arOverrideA) const
{
    BSScrapArray<BSFixedString> idleOverrideA(16);
    bool result = false;
    if (arRefr.Unk4A8(idleOverrideA)) {
        for (uint32_t i = 0; i < idleOverrideA.size; ++i) {
            IDLE_ANIM_ROOT* root = GetIdleAnimRoot(idleOverrideA[i].QString());
            if (root) {
                result = arOverrideA.GetItemIndex(root) != 0xffffffff || arOverrideA.Add(root) != 0xffffffff || result;
            }
        }
    }
    return result;
}
}   // namespace f4m_1405aad20
