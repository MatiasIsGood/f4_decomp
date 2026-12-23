// src/f4staging/f4blk_1402c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1402cb080
namespace f4m_1402cb080 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAudioEffectChain factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAudioEffectChainFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x95);
}
}   // namespace f4m_1402cb080

// @f4 0x1402cb090
namespace f4m_1402cb090 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402cb090(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402cb090

// @f4 0x1402cb0a0
namespace f4m_1402cb0a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAudioEffectChain factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAudioEffectChainFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1402cb0a0

// @f4 0x1402cb0b0
namespace f4m_1402cb0b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402cb0b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402cb0b0

// @f4 0x1402cb0c0
namespace f4m_1402cb0c0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSAudioEffectChain factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSAudioEffectChainFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x75);
}
}   // namespace f4m_1402cb0c0

// @f4 0x1402cb0d0
namespace f4m_1402cb0d0 {
extern "C" uint64_t FUN_1402cb0d0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402cb0d0

// @f4 0x1402cb0f0
namespace f4m_1402cb0f0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1402cb0f0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402cb0f0

// @f4 0x1402cb100
namespace f4m_1402cb100 {
// Does nothing (an empty override or callback).
void FUN_1402cb100()
{
}
}   // namespace f4m_1402cb100

// @f4 0x1402cb110
namespace f4m_1402cb110 {
struct Object_1402cb110
{
    uint8_t unk00[0x30];
    uint64_t value; // 0x30
};

// Returns the 64-bit field at offset 0x30.
uint64_t FUN_1402cb110(const Object_1402cb110* object)
{
    return object->value;
}
}   // namespace f4m_1402cb110

// @f4 0x1402cb120
namespace f4m_1402cb120 {
// src: PC_PDB_2019 0x1402cb120
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSIAudioEffectParameters>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSIAudioEffectParameters;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436e0550;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436e0550), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1458e2bd0;
extern uint32_t DAT_1458e2cc8;
extern FactoryInstance DAT_1458e2be0;
void FUN_142b623f0();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458e2bd0;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458e2bd0, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458e2bd0;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458e2cc8 & 1))
    {
        DAT_1458e2cc8 |= 1;
        new (&DAT_1458e2be0) FactoryInstance;
        atexit(FUN_142b623f0);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458e2bd0 = 2;
    }
    return DAT_1458e2be0;
}
}   // namespace f4m_1402cb120

// @f4 0x1402cb2f0
namespace f4m_1402cb2f0 {
// The class's vtable.  src: RTTI (BGSAutoWeaponSoundDef)
extern "C" const unsigned char DAT_142c6c2b8[];

// Initialises the heap block of a BSTArray.  src: reasoned (call order and body)
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

// Initialises the element count of a BSTArray.  src: reasoned (call order and body)
extern "C" void FUN_141b10d00(BSTArrayBase* base);

// A sound descriptor: the base class of every BGSSoundDescriptorForm user.
// src: PDB 1.10.155
struct BGSSoundDescriptor
{
    void* pVTable;          // 0x00
    void* pCategory;        // 0x08
    uint32_t uiAlternateID; // 0x10
    uint32_t pad014;        // 0x14
};

// The array of per-rate-of-fire data.  src: PDB 1.10.155
struct RateOfFireDataArray
{
    BSTArrayHeapAllocator allocator; // 0x00
    BSTArrayBase base;               // 0x10
};

// src: PDB 1.10.155
struct BGSAutoWeaponSoundDef : BGSSoundDescriptor
{
    void* pBaseDescriptor;        // 0x18
    RateOfFireDataArray rateData; // 0x20

    BGSAutoWeaponSoundDef();
};

BGSAutoWeaponSoundDef::BGSAutoWeaponSoundDef()
{
    RateOfFireDataArray* pRateData = &rateData;
    BGSSoundDescriptor& head = *this;
    head.pCategory = nullptr;
    head.uiAlternateID = 0;
    head.pVTable = (void*)DAT_142c6c2b8;
    pBaseDescriptor = nullptr;
    FUN_141b10fd0(&pRateData->allocator);
    FUN_141b10d00(&pRateData->base);
}
}   // namespace f4m_1402cb2f0

// @f4 0x1402cb340
namespace f4m_1402cb340 {
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();

struct StoredArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

// src: RTTI (vtable ??_7BSISoundDescriptor@@6B@)
class BSISoundDescriptor
{
public:
    virtual ~BSISoundDescriptor() throw();

    char pad08[0x18];
};

// src: RTTI (vtable ??_7BGSAutoWeaponSoundDef@@6B@)
class BGSAutoWeaponSoundDef : public BSISoundDescriptor
{
public:
    virtual ~BGSAutoWeaponSoundDef() throw();

    StoredArray sounds;     // 0x20
};

BGSAutoWeaponSoundDef::~BGSAutoWeaponSoundDef() throw()
{
}
}   // namespace f4m_1402cb340

// @f4 0x1402cb3a0
namespace f4m_1402cb3a0 {
extern int DAT_1458e2cd0;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1402cb3a0()
{
    if (DAT_1458e2cd0 == 0)
    {
        FUN_141b10470(&DAT_1458e2cd0, "BGSAutoWeaponSoundDef", 0, 0);
    }
    return DAT_1458e2cd0;
}
}   // namespace f4m_1402cb3a0

// @f4 0x1402cb3e0
namespace f4m_1402cb3e0 {
struct SoundHandle;
struct SoundManager;
struct Weapon;
struct WeaponInstance;

struct WeaponInstanceView
{
    const Weapon* weapon;
    const WeaponInstance* instance;
};

struct SoundDescriptorDispatch;

struct SoundDescriptor
{
    const SoundDescriptorDispatch* dispatch;
};

struct SoundDefinition
{
    uint8_t formData[0x20];
    SoundDescriptor descriptor;
};

struct SoundParameter
{
    uint32_t nameId;
    const uint32_t* value;
};

extern uint32_t DAT_1458e2cd0;

float FUN_14034d0b0(const Weapon* weapon, const WeaponInstance* instance);
void FUN_141b10470(uint32_t* id, const char* name, uint32_t encoding, uint32_t seed);
SoundManager* FUN_141ac9a70();
bool FUN_141aca5d0(SoundManager* manager, SoundHandle* handle, SoundDescriptor* descriptor,
    float volume, uint32_t flags, const SoundParameter* parameter);

bool FUN_1402cb3e0(SoundHandle* handle, SoundDefinition* definition, float volume,
    uint32_t flags, const WeaponInstanceView& weapon)
{
    const WeaponInstance* instance = weapon.instance;
    const Weapon* baseWeapon = weapon.weapon;
    const uint32_t rate = static_cast<uint32_t>(FUN_14034d0b0(baseWeapon, instance) * 60.0f);
    if (!DAT_1458e2cd0)
        FUN_141b10470(&DAT_1458e2cd0, "BGSAutoWeaponSoundDef", 0, 0);

    const SoundParameter parameter = { DAT_1458e2cd0, &rate };
    SoundDescriptor* descriptor = definition ? &definition->descriptor : 0;
    return FUN_141aca5d0(FUN_141ac9a70(), handle, descriptor, volume, flags, &parameter);
}
}   // namespace f4m_1402cb3e0

// @f4 0x1402cb4b0
namespace f4m_1402cb4b0 {
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436e0428[];
extern uint64_t FUN_140152c90(uint32_t);
extern uint64_t FUN_140153690(uint64_t, uint32_t);
extern void FUN_1401549f0(uint64_t, uint64_t);
extern void FUN_1404be990(void);

void FUN_1402cb4b0(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  int buffer8 [2];

  FUN_1404be990();
  if (((*(int64_t *)(argument1 + 0x18) != 0) &&
      (buffer8[0] = *(int *)(argument1 + 0x18), buffer8[0] != 0)) && (argument2 != 0)) {
    value1 = FUN_140153690((uint64_t)(argument2), (uint32_t)(0xffffffff));
    FUN_1401549f0((uint64_t)(buffer8), (uint64_t)(value1));
    value1 = FUN_140152c90((uint32_t)(buffer8[0]));
    value1 = (uint64_t)__RTDynamicCast((void *)(value1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436e0428), (int)(0));
    *(uint64_t *)(argument1 + 0x18) = value1;
  }
  return;
}
}   // namespace f4m_1402cb4b0

// @f4 0x1402cb810
namespace f4m_1402cb810 {
extern int DAT_1458e2cd0;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1402cb810()
{
    if (DAT_1458e2cd0 == 0)
    {
        FUN_141b10470(&DAT_1458e2cd0, "BGSAutoWeaponSoundDef", 0, 0);
    }
    return DAT_1458e2cd0;
}
}   // namespace f4m_1402cb810

// @f4 0x1402cb850
namespace f4m_1402cb850 {
extern "C" float FUN_1404bf060(void* rcx);

extern "C" float DAT_142c48d68;

struct Obj_1402cb850 {
    uint8_t unk00[0x18];
    void* unk18;
};

extern "C" float FUN_1402cb850(Obj_1402cb850* self)
{
    void* ptr = self->unk18;
    if (ptr != nullptr)
    {
        return FUN_1404bf060(ptr);
    }
    return DAT_142c48d68;
}
}   // namespace f4m_1402cb850

// @f4 0x1402cb870
namespace f4m_1402cb870 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

unsigned char FUN_1404bf080(unsigned __int64);

unsigned char FUN_1402cb870(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	unsigned char r0 = FUN_1404bf080(v0);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1402cb870

// @f4 0x1402cb8a0
namespace f4m_1402cb8a0 {
struct Child_1402cb8a0
{
    bool FUN_1404bf0b0(void* arg, uint32_t depth);
};

class Owner_1402cb8a0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual bool Check(void* arg, uint32_t depth);   // slot 10

    uint8_t pad[0x10];
    Child_1402cb8a0* child;     // 0x18
};

bool Owner_1402cb8a0::Check(void* arg, uint32_t depth)
{
    if (child && depth && child->FUN_1404bf0b0(arg, depth - 1))
        return true;
    return false;
}
}   // namespace f4m_1402cb8a0

// @f4 0x1402cb8e0
namespace f4m_1402cb8e0 {
namespace BSCRC32 {
    enum ForceCaseMode { PreserveCase }; // inferred label
    unsigned GenerateCRC(unsigned&, const char* __restrict, ForceCaseMode, unsigned);
}

extern unsigned DAT_1458e2cd0; // uiAutoWeaponSoundDefKey
extern const char DAT_142c6c390[]; // "BGSAutoWeaponSoundDef"

namespace BSResource {
    struct FileID {
        unsigned uiFile;
        unsigned uiExt;
    };
    struct ID : FileID {
        unsigned uiDir;

        ID& operator=(const ID& other)
        {
            uiDir = other.uiDir;
            uint64_t file = (uint64_t(other.uiExt) << 32) | other.uiFile;
            uiFile = unsigned(file);
            uiExt = unsigned(file >> 32);
            return *this;
        }
    };
}

class BSISoundDescriptor {
public:
    struct Resolution {
        BSResource::ID File;
        unsigned uiSourceID;
    };
    struct ExtraResolutionData {
        unsigned uiTypeID;
        void* pPayload;
    };
    virtual ~BSISoundDescriptor();
    virtual bool DoResolve(Resolution&, float, ExtraResolutionData*) const;
};

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; }; // inferred member name
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class BGSSoundCategory;

class BGSSoundDescriptor : public BSISoundDescriptor {
    BGSSoundCategory* category; // inferred from InitItem
    unsigned uiUnknown10; // meaning unknown
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
    const T& GetLast() const { return (*this)[size - 1]; }
};

class BGSAutoWeaponSoundDef : public BGSSoundDescriptor {
protected:
    virtual bool DoResolve(Resolution&, float, ExtraResolutionData*) const;
private:
    struct RateOfFireData {
        unsigned rate; // inferred
        BSResource::ID file; // inferred
    };
    BGSSoundDescriptorForm* pBaseDescriptor;
    BSTArray<RateOfFireData> RateDataA;
};

// src: PC_PDB_2019 0x1402cb8e0
bool BGSAutoWeaponSoundDef::DoResolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const
{
    if (!pBaseDescriptor || !pBaseDescriptor->DoResolve(arResolution, afDistance, apData))
        return false;
    if (apData) {
        if (!DAT_1458e2cd0)
            BSCRC32::GenerateCRC(DAT_1458e2cd0, DAT_142c6c390, BSCRC32::PreserveCase, 0);
        if (apData->uiTypeID == DAT_1458e2cd0 && 0 < RateDataA.size) {
            unsigned rate = *static_cast<const unsigned*>(apData->pPayload);
            unsigned index = 0;
            if (rate <= RateDataA[0].rate) {
                arResolution.File = RateDataA[0].file;
            } else {
                const RateOfFireData& last = RateDataA.GetLast();
                if (rate >= last.rate) {
                    arResolution.File = last.file;
                    index = RateDataA.size - 1;
                } else {
                    bool found = false;
                    for (unsigned i = 1; !found && i < RateDataA.size; ++i) {
                        if (RateDataA[i].rate >= rate) {
                            found = true;
                            int above = int(RateDataA[i].rate - rate);
                            int below = int(rate - RateDataA[i - 1].rate);
                            index = above > below ? i - 1 : i;
                            arResolution.File = RateDataA[index].file;
                        }
                    }
                }
            }
            arResolution.uiSourceID |= index << 24;
        }
    }
    return true;
}
}   // namespace f4m_1402cb8e0

// @f4 0x1402cbab0
namespace f4m_1402cbab0 {
// The argument reset.  src: traced callee
extern "C" void FUN_1402cd190(void* a1, int a2);

// The sound argument.  src: reasoned name
struct SoundArg {
    uint8_t m_pad000[8];
    void* m_pField8;   // +0x08
};

// The sound definition's virtual table; slot 1 starts the sound.  src: reasoned name
struct SoundDefVTable {
    void* m_pad000;
    bool (*m_pMethod1)(void* self, void* a2, float a3, void* a4);   // +0x08
};

// The sound definition.  src: RTTI (BGSStandardSoundDef)
struct SoundDef {
    SoundDefVTable* m_pVTable;   // +0x00
};

// Resets the argument and starts the sound.  src: reasoned name
bool FUN_1404c23f0(SoundDef* self, SoundArg* arg, void* a3)
{
    FUN_1402cd190(arg, 1);

    void* field8 = arg->m_pField8;
    return self->m_pVTable->m_pMethod1(self, field8, 0.0f, a3);
}
}   // namespace f4m_1402cbab0

// @f4 0x1402cbb00
namespace f4m_1402cbb00 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual bool unknown018();
};

struct ContainingObject
{
    uint8_t unknown000[0x20];
    Interface unknown020;
};

struct Object
{
    uint8_t unknown000[0x18];
    ContainingObject* unknown018;
};

bool FUN_1402cbb00(Object* object)
{
    ContainingObject* container = object->unknown018;
    if (container != NULL && container->unknown020.unknown018())
        return true;
    return false;
}
}   // namespace f4m_1402cbb00

// @f4 0x1402cbb30
namespace f4m_1402cbb30 {
class BGSAutoWeaponSoundDef;

// src: RTTI and CommonLibF4, BSISoundDescriptor::DoGetMultiResolves, slot 4.
extern "C" bool FUN_1402cbb30(const BGSAutoWeaponSoundDef*)
{
    return false;
}
}   // namespace f4m_1402cbb30

// @f4 0x1402cbb40
namespace f4m_1402cbb40 {
void FUN_1402cbb40(int64_t *argument1,uint64_t argument2,uint32_t argument3,uint32_t *argument4)



{

  uint32_t *destination1;

  uint32_t *destination2;

  uint64_t value3;

  

  destination1 = (uint32_t *)((argument2 & 0xffffffff) * 0x10 + *argument1);

  if (argument3 != 0) {

    destination2 = destination1 + 3;

    value3 = (uint64_t)argument3;

    do {

      if (destination1 != (uint32_t *)0x0) {

        *destination1 = *argument4;

        destination2[-2] = argument4[1];

        destination2[-1] = argument4[2];

        *destination2 = argument4[3];

      }

      destination1 = destination1 + 4;

      destination2 = destination2 + 4;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}
}   // namespace f4m_1402cbb40

// @f4 0x1402cbb90
namespace f4m_1402cbb90 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_1402cbb90(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xd8) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_1402cbb90

// @f4 0x1402cbc20
namespace f4m_1402cbc20 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1402ccc60(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1402cbc20(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1402ccc60(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1402cbc20

// @f4 0x1402cbd90
namespace f4m_1402cbd90 {
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Hash of a 32-bit key.
inline uint32_t Hash(uint32_t key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

struct HashEntry;
struct MapValue;

// Hash map keyed by 32-bit values with its buckets at 0xd8.
struct HashMap
{
    uint8_t header[0xd8];
    HashEntry* entries;  // 0xd8

    bool FUN_1402cbc20(HashEntry* buckets, uint32_t hash, const uint32_t* key, MapValue* value, void* extra);
    void FUN_1402ccea0();
    void FUN_1402cbd90(const uint32_t* key, MapValue* value, void* extra);
};

// Inserts the key, growing the table until the insert succeeds.
void HashMap::FUN_1402cbd90(const uint32_t* key, MapValue* value, void* extra)
{
    uint32_t hash = Hash(*key);
    while (!FUN_1402cbc20(entries, hash, key, value, extra))
        FUN_1402ccea0();
}
}   // namespace f4m_1402cbd90

// @f4 0x1402cbe30
namespace f4m_1402cbe30 {
class BGSSoundDescriptor;
class BGSAutoWeaponSoundDef;

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

// Registry that maps keys to the factories creating products of one base type.
template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void FUN_1402cd100(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_1402ccd30();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::FUN_1402ccd30()->factories.FUN_1402cd100(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, BGSSoundDescriptor>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, BGSSoundDescriptor>, Manager>(key)
    {
    }

    AutoRegisterCreator* FUN_1402cbe30(const uint32_t& key);
};

typedef AutoRegisterCreator<BGSAutoWeaponSoundDef, BSTCreateFactoryManager<uint32_t, BGSSoundDescriptor, 8> >
    AutoWeaponSoundCreator;

// Constructs the creator for automatic-weapon sound descriptors and registers it under key.
template <>
AutoWeaponSoundCreator* AutoWeaponSoundCreator::FUN_1402cbe30(const uint32_t& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1402cbe30

// @f4 0x1402cbe80
namespace f4m_1402cbe80 {
class BGSSoundDescriptor;
class BGSAutoWeaponSoundDef;

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

// Registry that maps keys to the factories creating products of one base type.
template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void FUN_1402cd100(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_1402ccd30();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}
    AutoRegisterFactory* FUN_1402cbe80(const uint32_t& key);

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::FUN_1402ccd30()->factories.FUN_1402cd100(key, this);
    }
};

typedef AutoRegisterFactory<
    BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>,
    BSTCreateFactoryManager<uint32_t, BGSSoundDescriptor, 8>
> AutoWeaponSoundFactory;

template <>
AutoWeaponSoundFactory* AutoWeaponSoundFactory::FUN_1402cbe80(const uint32_t& key)
{
    this->AutoWeaponSoundFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_1402cbe80

// @f4 0x1402cbed0
namespace f4m_1402cbed0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402cbed0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402cbed0

// @f4 0x1402cbef0
namespace f4m_1402cbef0 {
void FUN_141b10d00(BSTArrayBase* base);

// A BSTArray with a 24-byte inline buffer (BSTSmallArray layout: the capacity's high bit marks inline storage).
// src: reasoned name
struct BSTSmallArray24 {
    BSTSmallArray24();

    uint32_t capacity;
    uint64_t inlineBuffer[3];
    BSTArrayBase base;
};

BSTSmallArray24::BSTSmallArray24()
{
    capacity = 0x80000000;
    FUN_141b10d00(&base);
}
}   // namespace f4m_1402cbef0
