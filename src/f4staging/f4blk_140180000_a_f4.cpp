// src/f4staging/f4blk_140180000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14018a690
namespace f4m_14018a690 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* apAlloc);
extern void FUN_141b10d00(BSTArrayBase* apBase);

struct NiUpdateData
{
    float fTime;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t pad1C;

    inline void Init()
    {
        unk08 = 0;
        unk10 = 0;
        unk18 = 0;
        fTime = 0.0f;
    }
};

extern BSFixedString DAT_1458d4e78;
extern BSFixedString DAT_1458d4e80;
extern uint32_t DAT_1458d4698;
extern NiUpdateData DAT_1458d4678;

class NiAVObject;
class NiNode;

extern void FUN_141b97810(NiNode* apThis, const BSFixedString& arName);
extern void FUN_141ba3be0(NiNode* apThis, NiUpdateData& arData);

template <class T>
class DecalArray
{
public:
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    inline DecalArray()
    {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

class NiNode
{
public:
    NiNode(unsigned int auiNumChildren);
    virtual ~NiNode();
    virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
    virtual void Slot09(); virtual void Slot0A(); virtual void Slot0B(); virtual void Slot0C();
    virtual void Slot0D(); virtual void Slot0E(); virtual void Slot0F(); virtual void Slot10();
    virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18();
    virtual void Slot19(); virtual void Slot1A(); virtual void Slot1B(); virtual void Slot1C();
    virtual void Slot1D(); virtual void Slot1E(); virtual void Slot1F(); virtual void Slot20();
    virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28();
    virtual void Slot29(); virtual void Slot2A(); virtual void Slot2B(); virtual void Slot2C();
    virtual void Slot2D(); virtual void Slot2E(); virtual void Slot2F(); virtual void Slot30();
    virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38();
    virtual void Slot39();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
};

class BGSDecalNode : public NiNode
{
public:
    DecalArray<void*> DecalA;
    DecalArray<uint32_t> DecalCreationFrameA;
    bool bSkinnedNode;

    BGSDecalNode(NiNode* apNode, bool abSkinnedNode);
};

// src: PC_PDB_2019 0x14018a690
BGSDecalNode::BGSDecalNode(NiNode* apNode, bool abSkinnedNode)
    : NiNode(0)
    , DecalA()
    , DecalCreationFrameA()
    , bSkinnedNode(abSkinnedNode)
{
    if (abSkinnedNode)
    {
        FUN_141b97810(this, DAT_1458d4e78);
    }
    else
    {
        FUN_141b97810(this, DAT_1458d4e80);
    }
    if (apNode)
    {
        apNode->AttachChild(reinterpret_cast<NiAVObject*>(this), true);
    }
    if ((DAT_1458d4698 & 1) == 0)
    {
        DAT_1458d4698 |= 1;
        DAT_1458d4678.Init();
    }
    FUN_141ba3be0(this, DAT_1458d4678);
}
}   // namespace f4m_14018a690

// @f4 0x14018a790
namespace f4m_14018a790 {
// PC_PDB_2019 measured layouts: Mathisto edec9b8, lane2
// library/600-decal274-layout0..3.json. Array bases use the current shared header.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    void DecRefCount() {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) DeleteThis();
    }
};
class NiObject : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* pObject;
    ~NiPointer() { T* object=pObject; if(object) object->DecRefCount(); }
    T* operator->() const { return pObject; }
};
class NiTimeController; class NiExtraDataContainer; class NiNode; class NiCollisionObject;
class NiObjectNET : public NiObject {
public: BSFixedString m_kName; NiPointer<NiTimeController> m_spControllers; NiExtraDataContainer* pExtra;
};
struct __declspec(align(16)) NiMatrix3 { float m[3][4]; };
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 center; float radius; };
template<class T,class Owner> class NiTFlags { public:T m_ulFlags; };
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal,m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64,NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType,cMeshLODFadingLevel,ucCurrentMeshLODLevel,ucPreviousMeshLODLevel;
};
template<class T> class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize,m_usSize,m_usESize,m_usGrowBy;
};
template<class T> struct BSTAtomicValue { T Value; };
class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
    virtual ~NiNode();
};
class TESObjectCELL;
class BSTempEffect : public NiObject {
public: float fLifetime; TESObjectCELL* pCell; float fAge; bool bInitialized; unsigned int uiEffectID;
};
void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b11250(BSTArrayHeapAllocator*);
// Real iterator hierarchy from PC_PDB_2019, bscore/bstarray.h:915/963.
// L0393 is an inferred/proposed lead for the nontrivial iterator lifetime.
template<class T> class BSTArrayConstIterator {
protected: const T* pCurrent;
public:
    explicit BSTArrayConstIterator(const T* value=0):pCurrent(value){}
    BSTArrayConstIterator(const BSTArrayConstIterator& other):pCurrent(other.pCurrent){}
    ~BSTArrayConstIterator() {}
    const T& operator*()const{return *pCurrent;}
    BSTArrayConstIterator& operator++(){++pCurrent;return *this;}
    bool operator!=(const BSTArrayConstIterator& other)const{return pCurrent!=other.pCurrent;}
};
template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* value=0):BSTArrayConstIterator<T>(value){}
    BSTArrayIterator(const BSTArrayIterator& other):BSTArrayConstIterator<T>(other){}
    ~BSTArrayIterator() {}
    T& operator*()const{return const_cast<T&>(*this->pCurrent);}
    BSTArrayIterator& operator++(){++this->pCurrent;return *this;}
};
template<class T,class Allocator=BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    bool empty() const { return this->size==0; }
    iterator begin() { return iterator(empty()?0:static_cast<T*>(this->data)); }
    iterator end() { return iterator(empty()?0:static_cast<T*>(this->data)+this->size); }
    ~BSTArray() {
        if (this->data) {
            T* current=static_cast<T*>(this->data);
            if (this->size) {
                size_t remaining=this->size;
                do { current->~T(); ++current; } while(--remaining);
            }
            this->Deallocate();
            this->size=0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};
class BGSDecalManager { public: void RemoveDecal(unsigned int,bool); };
extern BGSDecalManager* DAT_1458d4660;
class BGSDecalNode : public NiNode {
public:
    BSTArray<NiPointer<BSTempEffect> > DecalA;
    BSTArray<unsigned int> DecalCreationFrameA;
    bool bSkinnedNode;
    virtual ~BGSDecalNode();
};
// src: PC_PDB_2019 0x14018a790
BGSDecalNode::~BGSDecalNode() {
    for (NiPointer<BSTempEffect>& effect : DecalA)
        DAT_1458d4660->RemoveDecal(effect->uiEffectID,false);
}
static_assert(sizeof(NiObjectNET)==40,"Object NET layout");
static_assert(sizeof(NiAVObject)==288,"AV object layout");
static_assert(sizeof(NiNode)==320,"Node layout");
static_assert(offsetof(BGSDecalNode,DecalA)==320,"Decal array layout");
static_assert(offsetof(BSTempEffect,uiEffectID)==40,"Effect ID layout");
}   // namespace f4m_14018a790
