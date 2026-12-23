// src/f4staging/f4blk_140730000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x140737090
namespace f4m_140737090 {
struct Slot;

void FUN_140737090(Slot** slots, uint32_t first, uint32_t last)
{
    const uint32_t count = last - first;
    if (count != 0)
    {
        const size_t index = first;
        const size_t bytes = count * sizeof(*slots);
        Slot** source = slots + index;
        memmove_s(source + 1, bytes, source, bytes);
        memmove_s(slots + (index + 8), bytes, slots + (index + 7), bytes);
    }
}
}   // namespace f4m_140737090

// @f4 0x140737170
namespace f4m_140737170 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140737170(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140737170

// @f4 0x1407371c0
namespace f4m_1407371c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407371c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407371c0

// @f4 0x140737210
namespace f4m_140737210 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned char u48;
};

extern void* DAT_142cfdc18[];
void FUN_14072e570(Object*, unsigned int, float);

Object* FUN_140737210(Object* apThis)
{
	FUN_14072e570(apThis, 0, 0.0f);
	apThis->pVtable = DAT_142cfdc18;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_140737210

// @f4 0x140737250
namespace f4m_140737250 {
// A reference-counted object: refcount at +0x08, deletion through vtable slot 1.  src: reasoned name
struct TempEffectObject
{
    virtual void Unknown00();
    virtual void DeleteThis();  // slot 1

    uint32_t m_uiRefCount;  // 0x08
};

extern "C" void FUN_141b10830(uint32_t* puiHash, uint64_t uiKey, uint32_t uiSeed);
extern "C" bool FUN_140737d30(void* pMap, void* pBuckets, uint32_t uiHash, const uint64_t* puiKey, uint8_t* pRemoved);

// The registration map and its bucket block.  src: reasoned name
extern "C" uint8_t DAT_143743bb0[];
extern "C" uint8_t* DAT_143743bd0;

// The engine's base object; a destroyed effect chains to its destructor.  src: reasoned name
class _FUN_14072e5f0
{
public:
    virtual ~_FUN_14072e5f0();
};

// A timed shader-particle effect.  src: RTTI (class key)
class BSTempEffectSPG : public _FUN_14072e5f0
{
public:
    virtual ~BSTempEffectSPG() throw();

    uint8_t m_uiUnk008[0x28];
    uint64_t m_uiKey;             // 0x30
    TempEffectObject* m_pTarget;  // 0x38
};

// Removes the effect's key from the map and releases its target.  src: reasoned name
BSTempEffectSPG::~BSTempEffectSPG() throw()
{
    uint64_t& ruiKey = m_uiKey;

    uint32_t uiHash;
    FUN_141b10830(&uiHash, ruiKey, 0);

    uint8_t bRemoved;
    FUN_140737d30(DAT_143743bb0, DAT_143743bd0, uiHash, &ruiKey, &bRemoved);

    TempEffectObject* pTarget = m_pTarget;
    if (pTarget != NULL)
    {
        if (_InterlockedDecrement((long*)&pTarget->m_uiRefCount) == 0)
            pTarget->DeleteThis();
    }
}
}   // namespace f4m_140737250

// @f4 0x1407372d0
namespace f4m_1407372d0 {
class FUN_1407372d0_Handler
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();    virtual void Handle(void* data); // 0x1e8
};

struct FUN_1407372d0_Data
{
    uint8_t                unk00[0x28];
    FUN_1407372d0_Handler* handler; // 0x28
};

// Reasoned: passes the data at 0x38 to its handler when both exist.
struct FUN_1407372d0_Object
{
    void FUN_1407372d0();

    uint8_t             unk00[0x38];
    FUN_1407372d0_Data* data; // 0x38
};

void FUN_1407372d0_Object::FUN_1407372d0()
{
    FUN_1407372d0_Data* d = data;
    if (d)
    {
        FUN_1407372d0_Handler* handler = d->handler;
        if (handler)
            handler->Handle(d);
    }
}
}   // namespace f4m_1407372d0

// @f4 0x140737620
namespace f4m_140737620 {
struct Value0;

void FUN_141b10830(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	Value0* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	FUN_141b10830(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned __int64& arKey, Value0*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Value0
{
	char pad00[0x40];
	float f40;
	unsigned int u44;
	unsigned char u48;
};

extern HashTable0 DAT_143743ba8;

void FUN_140737620(unsigned __int64 auiArg0, float afArg1)
{
	Value0* hv0;
	bool r0 = Get(DAT_143743ba8, auiArg0, hv0);
	if (r0)
	{
	if (hv0)
	{
	hv0->f40 = afArg1;
	hv0->u44 = 0;
	hv0->u48 = 0;
	}
	}
}
}   // namespace f4m_140737620

// @f4 0x1407376d0
namespace f4m_1407376d0 {
extern "C" void FUN_14072e650(void* self);
extern "C" void FUN_140d09aa0(void* self, void* data, uint32_t count);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Src_1407376d0 {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[8];
    float f40;
    float f44;
    uint8_t b48;
};

struct Dst_1407376d0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1407376d0(Src_1407376d0* self, Dst_1407376d0* dst)
{
    FUN_14072e650(self);
    FUN_140d09aa0(dst, self->unk30, 0);

    uint32_t idx = dst->size + 4;
    float f0 = self->f40;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f0;
    dst->size = idx;

    idx += 4;
    float f1 = self->f44;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f1;
    dst->size = idx;

    uint8_t b = self->b48;
    idx += 1;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *(dst->data + dst->size) = b;
    dst->size = idx;
}
}   // namespace f4m_1407376d0

// @f4 0x140737790
namespace f4m_140737790 {
class BGSShaderParticleGeometryData : public TESForm
{
public:
    virtual ~BGSShaderParticleGeometryData();
};

struct Reader;

void FUN_14072e730();
void FUN_140d06e20(Reader* reader, void* destination, uint32_t size, uint32_t align);
void FUN_140d06bc0(Reader* reader, uint32_t* value);
TESForm* FUN_140152c90(uint32_t formID);

inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    FUN_140d06bc0(reader, &formID);
    return FUN_140152c90(formID);
}

struct ParticleLoadData_140737790
{
    uint8_t unk00[0x30];
    BGSShaderParticleGeometryData* data; 
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint8_t unk48;
};

void FUN_140737790(ParticleLoadData_140737790* output, Reader* reader)
{
    FUN_14072e730();
    output->data = dynamic_cast<BGSShaderParticleGeometryData*>(ReadForm(reader));
    FUN_140d06e20(reader, &output->unk40, 4, 4);
    FUN_140d06e20(reader, &output->unk44, 4, 4);
    return FUN_140d06e20(reader, &output->unk48, 1, 1);
}
}   // namespace f4m_140737790

// @f4 0x140737840
namespace f4m_140737840 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class BGSLoadGameBuffer;
class BSGeometry;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    bool operator!() const { return m_pObject == 0; }

    T* m_pObject;
};

// src: PC_PDB_2019
class BGSShaderParticleGeometryData
{
public:
    void CreateShaderGeometry(float afWindSpeed, float afWindAngle, NiPointer<BSGeometry>& arspGeometry) const;
};

// src: PC_PDB_2019
class Sky
{
public:
    static Sky* GetInstance();

    uint8_t pad000[0x31c];
    float fWindSpeed;           // 31c
    float fWindAngle;           // 320
};

extern float DAT_143718b98;     // wind speed scale for the particle geometry (500.0)

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

class BSTempEffectSPG;

typedef BSTScatterTableTraits<BGSShaderParticleGeometryData*, BSTempEffectSPG*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSShaderParticleGeometryData*,
                                                                                BSTempEffectSPG*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SPGEffectTraits;

extern BSTScatterTable<SPGEffectTraits> DAT_143743bb0;     // geometry data -> its temp effect map (static)

// src: PC_PDB_2019
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void FinishLoadGame(BGSLoadGameBuffer* apBuffer);

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class BSTempEffectSPG : public BSTempEffect
{
public:
    virtual void FinishLoadGame(BGSLoadGameBuffer* apBuffer);

    BGSShaderParticleGeometryData* pSPGData;    // 30
    NiPointer<BSGeometry> spGeometry;           // 38
    float fTotalFadeTime;                       // 40
    float fFadeTime;                            // 44
    bool bFadeIn;                               // 48
};

// src: PC_PDB_2019 0x140737840
void BSTempEffectSPG::FinishLoadGame(BGSLoadGameBuffer*)
{
    DAT_143743bb0.SetAt(pSPGData, this);
    if (pSPGData && !spGeometry) {
        const float fWindAngle = Sky::GetInstance()->fWindAngle;
        pSPGData->CreateShaderGeometry(Sky::GetInstance()->fWindSpeed * DAT_143718b98, fWindAngle, spGeometry);
    }
}
}   // namespace f4m_140737840

// @f4 0x140737940
namespace f4m_140737940 {
uint64_t FUN_140128cb0();
uint64_t FUN_14038ed20(uint64_t, float, float, uint64_t);

extern float DAT_143718b98;

void FUN_140737940(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value2 != 0) {
        return;
    }
    const uint64_t callResult1 = FUN_140128cb0();
    const float value4 = *reinterpret_cast<const float*>(callResult1 + 0x320);
    const uint64_t callResult2 = FUN_140128cb0();
    const float value6 = DAT_143718b98;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const float value8 = *reinterpret_cast<const float*>(callResult2 + 0x31c);
    FUN_14038ed20(value7, (value6 * value8), value4, arg1 + 0x38);
    return;
}
}   // namespace f4m_140737940

// @f4 0x1407379b0
namespace f4m_1407379b0 {
class NiNode;

struct NiUpdateData
{
    NiUpdateData()
        : fTime(0.0f)
        , uiFlags08(0)
        , uiFlags0C(0)
        , uiFlags10(0)
        , uiFlags14(0)
        , uiFlags18(0)
    {
    }

    float fTime;
    uint32_t uiUnk04;
    uint32_t uiFlags08;
    uint32_t uiFlags0C;
    uint32_t uiFlags10;
    uint32_t uiFlags14;
    uint32_t uiFlags18;
};

void ProcessForwardableRequest(void* apObject, void* apData);

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void VFunc1B();
    virtual void VFunc1C();
    virtual void VFunc1D();
    virtual void VFunc1E();
    virtual void VFunc1F();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc2A();
    virtual void VFunc2B();
    virtual void VFunc2C();
    virtual void VFunc2D();
    virtual void VFunc2E();
    virtual void VFunc2F();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    void Update(NiUpdateData& arData)
    {
        ProcessForwardableRequest(this, &arData);
    }

    uint64_t unk08, unk10, unk18, unk20;
    NiNode* pkParent;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58;
    NiPoint3 kLocalTranslate;
};

class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(uint32_t auiIndex) const
    {
        if (static_cast<uint16_t>(auiIndex) < usSize)
            return ppBase[auiIndex];
        return nullptr;
    }

    uint64_t unk6C_0, unk6C_1, unk6C_2, unk6C_3, unk6C_4, unk6C_5, unk6C_6, unk6C_7;
    uint64_t unk6C_8, unk6C_9, unk6C_10, unk6C_11, unk6C_12, unk6C_13, unk6C_14, unk6C_15;
    uint64_t unk6C_16, unk6C_17, unk6C_18, unk6C_19, unk6C_20, unk6C_21;
    uint32_t unk124;
    NiAVObject** ppBase;
    uint16_t usAllocSize;
    uint16_t usSize;
};

class TESObjectCELL
{
public:
    NiNode* Get3D() const;

    NiAVObject* GetChildNode(uint32_t auiIndex) const
    {
        NiNode* pNode = Get3D();
        return pNode ? pNode->GetAt(auiIndex) : nullptr;
    }
};

struct TES
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    TESObjectCELL* pInteriorCell;
};

struct Main
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    NiAVObject* pWorldCamera;
};

extern TES* DAT_145aa4388;
extern Main* DAT_145aa4358;

class BSGeometry : public NiAVObject
{
};

class BGSShaderParticleGeometryData;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class BSTempEffect
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
};

class BSTempEffectSPG : public BSTempEffect
{
protected:
    void KeepVisible();

    BGSShaderParticleGeometryData* pSPGData;
    NiPointer<BSGeometry> spGeometry;
    float fTotalFadeTime;
    float fFadeTime;
    bool bFadeIn;
};

// Reattaches the particle geometry to the active cell node if needed, moves it to the camera position, and updates it.
// src: PC_PDB_2019 0x1407379b0
void BSTempEffectSPG::KeepVisible()
{
    NiAVObject* pChild = DAT_145aa4388->pInteriorCell->GetChildNode(4);
    if (pChild != spGeometry->pkParent)
    {
        pChild->AttachChild(spGeometry, true);
    }

    BSGeometry* pGeom = spGeometry;
    pGeom->kLocalTranslate = DAT_145aa4358->pWorldCamera->kLocalTranslate;
    NiUpdateData updatedata;
    pGeom->Update(updatedata);
}
}   // namespace f4m_1407379b0

// @f4 0x140737a80
namespace f4m_140737a80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140737a80(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140737a80

// @f4 0x140737b00
namespace f4m_140737b00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140737b00(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140737b00

// @f4 0x140737bd0
namespace f4m_140737bd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140737bd0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140737bd0

// @f4 0x140737c20
namespace f4m_140737c20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140737c20(ManagedObject* const& object)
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
}   // namespace f4m_140737c20

// @f4 0x140737ca0
namespace f4m_140737ca0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140737ca0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140737ca0

// @f4 0x140737cc0
namespace f4m_140737cc0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140737cc0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140737cc0

// @f4 0x140737cf0
namespace f4m_140737cf0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140737cf0: hash a 64-bit value with the supplied seed.
uint32_t FUN_140737cf0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140737cf0

// @f4 0x140737d10
namespace f4m_140737d10 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140737d10(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140737d10

// @f4 0x140737d30
namespace f4m_140737d30 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140737d30(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140737d30

// @f4 0x140737e00
namespace f4m_140737e00 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_140737e00(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_140737e00(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140737e00

// @f4 0x140737e70
namespace f4m_140737e70 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* block, bool aligned);

// One slot of a hash table: key, value and the chain link (null when the slot is empty).
struct HashEntry
{
    void* key;
    void* value;
    HashEntry* next;
};

// A hash table whose slots live in one heap block.
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;

    void FUN_140737e70(void (*destroy)(void** key, void** value), bool release);
};

// Runs destroy on every used slot and empties it; with release, frees the slot block as well.
void HashTable::FUN_140737e70(void (*destroy)(void** key, void** value), bool release)
{
    HashEntry* entry = entries;
    if (entry)
    {
        uint32_t count = capacity;
        while (count)
        {
            --count;
            if (entry->next)
            {
                destroy(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release)
        {
            HashEntry* block = entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, false);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace f4m_140737e70

// @f4 0x140737f30
namespace f4m_140737f30 {
// src: RTTI
class BGSShaderParticleGeometryData : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSShaderParticleGeometryData; returns whether the read worked.
bool FUN_140737f30(Reader* reader, BGSShaderParticleGeometryData** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSShaderParticleGeometryData*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140737f30

// @f4 0x140737f90
namespace f4m_140737f90 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_1407387e0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140737f90(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140737f90(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_1407387e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140737f90
