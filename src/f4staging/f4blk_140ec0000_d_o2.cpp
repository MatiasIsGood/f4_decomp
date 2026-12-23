// src/f4staging/f4blk_140ec0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"

// @f4 0x140ecd010
namespace f4m_140ecd010 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecd010(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecd010

// @f4 0x140ecd060
namespace f4m_140ecd060 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecd060(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecd060

// @f4 0x140ecd0b0
namespace f4m_140ecd0b0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecd0b0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecd0b0

// @f4 0x140ecd100
namespace f4m_140ecd100 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecd100(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecd100

// @f4 0x140ecd150
namespace f4m_140ecd150 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecd150(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecd150

// @f4 0x140ecd1a0
namespace f4m_140ecd1a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecd1a0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecd1a0

// @f4 0x140ecd1f0
namespace f4m_140ecd1f0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecd1f0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecd1f0

// @f4 0x140ecd240
namespace f4m_140ecd240 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecd240(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecd240

// @f4 0x140ecd290
namespace f4m_140ecd290 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecd290(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecd290

// @f4 0x140ecd2e0
namespace f4m_140ecd2e0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecd2e0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecd2e0

// @f4 0x140ecd330
namespace f4m_140ecd330 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecd330(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecd330

// @f4 0x140ecd380
namespace f4m_140ecd380 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecd380(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecd380

// @f4 0x140ecd3d0
namespace f4m_140ecd3d0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecd3d0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecd3d0

// @f4 0x140ecd420
namespace f4m_140ecd420 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecd420(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecd420

// @f4 0x140ecd470
namespace f4m_140ecd470 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecd470(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecd470

// @f4 0x140ecd4c0
namespace f4m_140ecd4c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecd4c0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecd4c0

// @f4 0x140ecd510
namespace f4m_140ecd510 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecd510(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecd510

// @f4 0x140ecd560
namespace f4m_140ecd560 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecd560(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecd560

// @f4 0x140ecd5b0
namespace f4m_140ecd5b0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecd5b0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecd5b0

// @f4 0x140ecd600
namespace f4m_140ecd600 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecd600(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecd600

// @f4 0x140ecd650
namespace f4m_140ecd650 {
uint32_t FUN_140ecd650(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 40);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140ecd650

// @f4 0x140ecd6b0
namespace f4m_140ecd6b0 {
typedef uint64_t _Elem_140ecd6b0;
struct _SmallArr_140ecd6b0 {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        _Elem_140ecd6b0 inlineBuf[1];
        _Elem_140ecd6b0* heapPtr;
    };
    uint8_t pad10[0x18];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            _Elem_140ecd6b0* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey_140ecd6b0(_SmallArr_140ecd6b0* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace f4m_140ecd6b0

// @f4 0x140ecd710
namespace f4m_140ecd710 {
int32_t FUN_140ecd710(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140ecd710

// @f4 0x140ecd760
namespace f4m_140ecd760 {
struct ScrapHeap;

struct ScratchPointerArray
{
    ScrapHeap* heap;
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t FUN_140ecd760(void* const& key) const;
};

uint32_t ScratchPointerArray::FUN_140ecd760(void* const& key) const
{
    uint32_t position = UINT32_MAX;
    const uint32_t length = count;
    for (uint32_t index = 0; index < length; ++index)
    {
        if (position != UINT32_MAX)
            break;
        if (entries[index] == key)
            position = index;
    }
    return position;
}
}   // namespace f4m_140ecd760

// @f4 0x140ecd7b0
namespace f4m_140ecd7b0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex_140ecd7b0(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140ecd7b0

// @f4 0x140ecd800
namespace f4m_140ecd800 {
struct Entry
{
    void* value;
    uint8_t unknown008;
    uint8_t unknown009[0x7];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
    uint8_t unknown008;
};

int FUN_140ecd800(Container* object, SearchValue* target, unsigned int startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    unsigned int index = startIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (object->entries[index].value == target->value &&
            object->entries[index].unknown008 == target->unknown008)
            result = (int)index;
    }
    return result;
}
}   // namespace f4m_140ecd800

// @f4 0x140ecd860
namespace f4m_140ecd860 {
struct Pair_140ecd860
{
    void* object;               // 0x00
    uint8_t kind;               // 0x08
};

struct PairArray_140ecd860
{
    Pair_140ecd860* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10
};

// Returns the index of the entry equal to the key, or -1.
int FUN_140ecd860(PairArray_140ecd860* array, const Pair_140ecd860* key)
{
    int index = -1;
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != -1)
            break;
        if (array->data[i].object == key->object && array->data[i].kind == key->kind)
            index = i;
    }
    return index;
}
}   // namespace f4m_140ecd860

// @f4 0x140ecd8c0
namespace f4m_140ecd8c0 {
struct SearchEntry
{
    uint8_t unknown000[0x18];
    uint8_t key;
    uint8_t unknown019[0x7];
};

struct SearchObject
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint8_t key;
};

int FUN_140ecd8c0(SearchObject* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_140ecd8c0

// @f4 0x140ecd910
namespace f4m_140ecd910 {
uint32_t FUN_140ecd910(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140ecd910

// @f4 0x140ecd970
namespace f4m_140ecd970 {
void FUN_140ecd990(void* apA, void* apB, void* apC, void* apOut);

void FUN_140ecd970(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FUN_140ecd990(apA, apB, apC, acBuffer);
}
}   // namespace f4m_140ecd970

// @f4 0x140ecd990
namespace f4m_140ecd990 {
// src: PC_PDB_2019 0x140ecd990
// Donor: 0x1400cdf30 (FindFirstGreaterEqualSorted)

extern "C" TESObjectREFR* DAT_145aa4388;
extern "C" float FUN_14040f6f0(const TESObjectREFR* apThis, const TESObjectREFR* apTarget, bool abA, bool abB, bool abC);

struct Lambda_2a26719a3a9a1578481f7fae8dc7df56
{
    int operator()(const TESObjectREFR* apA, const TESObjectREFR* apB) const
    {
        TESObjectREFR* pPlayer = DAT_145aa4388;
        float fDistA = FUN_14040f6f0(apA, pPlayer, false, false, true);
        float fDistB = FUN_14040f6f0(apB, pPlayer, false, false, true);
        return static_cast<int>(fDistA - fDistB);
    }
};

unsigned int FUN_140ecd990(
    const BSTArray<TESObjectREFR*, BSScrapArrayAllocator>& arArray,
    TESObjectREFR* const& arValue,
    const Lambda_2a26719a3a9a1578481f7fae8dc7df56& arFunctor,
    bool& arbFoundExact)
{
    int iFound = -1;
    arbFoundExact = false;

    if (arArray.size == 0) {
        iFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;

        while (iLow <= iHigh && iFound == -1) {
            int iMid = ((iHigh - iLow) >> 1) + iLow;
            TESObjectREFR* const* pData = static_cast<TESObjectREFR* const*>(arArray.data);
            int iComp = arFunctor(arValue, pData[static_cast<unsigned int>(iMid)]);
            if (iComp > 0) {
                iLow = iMid + 1;
            } else if (iComp < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        }

        if (iFound == -1) {
            iFound = iLow;
        }
    }

    return static_cast<unsigned int>(iFound);
}
}   // namespace f4m_140ecd990

// @f4 0x140ecdba0
namespace f4m_140ecdba0 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class BGSKeyword;class TBO_InstanceData;class EffectSetting;class Actor;
class IKeywordFormBase {public:virtual ~IKeywordFormBase();virtual bool HasKeyword(const BGSKeyword*,const TBO_InstanceData*)const=0;};
class MagicItem {public:const IKeywordFormBase& Keywords()const{return *reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this)+128);}};
class ActiveEffect {public:
 MagicItem* Spell()const{return *reinterpret_cast<MagicItem*const*>(reinterpret_cast<const char*>(this)+72);}
 EffectSetting* QEffectSetting()const;
};
class ExtraDataList {public:TBO_InstanceData* GetInstanceData()const;};
class TESObjectREFR {public:ExtraDataList* ExtraData()const{return *reinterpret_cast<ExtraDataList*const*>(reinterpret_cast<const char*>(this)+256);}};
class MagicTarget {public:void Dispel(const EffectSetting*,Actor*);};
class PlayerCharacter {public:MagicTarget& Target(){return *reinterpret_cast<MagicTarget*>(reinterpret_cast<char*>(this)+272);}};
extern PlayerCharacter* DAT_145aa4388;struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct KeywordEffectDispelVisitor {
 BGSKeyword* const& keyword;TESObjectREFR* owner;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  MagicItem* item=entry.get()?entry.get()->Spell():0;
  if(item){
   TBO_InstanceData* instance=owner->ExtraData()->GetInstanceData();
   if(item->Keywords().HasKeyword(keyword,instance)){
    ActiveEffect* effect=entry.get();PlayerCharacter* player=DAT_145aa4388;
    EffectSetting* setting=effect->QEffectSetting();player->Target().Dispel(setting,0);
   }
  }
  return BSContainer::Continue;
 }
};
// src: PC_PDB_2019 0x140ecdba0
// src: reasoned name for the keyword effect callback captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<KeywordEffectDispelVisitor>(const KeywordEffectDispelVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140ecdba0

// @f4 0x140ecdc70
namespace f4m_140ecdc70 {
class TESObjectREFR;

void FUN_140ecdba0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140ecdc70();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140ecdc70()
{
    unk18++;
    FUN_140ecdba0(this);
    unk18--;
}
}   // namespace f4m_140ecdc70

// @f4 0x140ecdca0
namespace f4m_140ecdca0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The base object of an equipped item; only the form type byte is read here.
struct EquippedObject
{
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    EquippedObject* pObject;
    uint8_t pad08[0x20];
};

struct EquipVisitContext;

// Visits one equipped item that passed the form type filter.
BSContainer::ForEachResult FUN_140ec6e40(EquipVisitContext* pContext, const EquippedItem* pItem);

// The closure that forwards every equipped item of the requested form type.
struct EquippedItemTypeFilter
{
    const uint8_t* pFormType;
    EquipVisitContext* pContext;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        if (item.pObject->formType == *pFormType)
            return FUN_140ec6e40(pContext, &item);
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ecdca0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<EquippedItemTypeFilter>(const EquippedItemTypeFilter& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& item : *this)
    {
        eResult = functor(item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140ecdca0

// @f4 0x140ecdd40
namespace f4m_140ecdd40 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140ec67e0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140ecdd40(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140ec67e0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ecdd40

// @f4 0x140ecded0
namespace f4m_140ecded0 {
struct TypedFormEntry { void* form; void* owner; void* extra; void* metadata; void* state; };
struct TypedFormArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct FormVisitorValue { const float* amount; void* context; };
struct TypedFormVisitor { const unsigned char* type; FormVisitorValue*** value; };
extern void FUN_140fc7320(void* target, float amount, void* context);
// src: reasoned name; applies a supplied value to targets on matching form-type entries.
int ApplyValueToMatchingForms(TypedFormArray* array, TypedFormVisitor* visitor)
{
    TypedFormEntry* entry = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data);
    TypedFormEntry* end = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data) + array->base.size;
    for (; entry != end; ++entry) {
        if (*(static_cast<unsigned char*>(entry->form) + 0x1a) == *visitor->type) {
            void* target = *reinterpret_cast<void**>(static_cast<char*>(entry->state) + 0x28);
            if (target) {
                FormVisitorValue* value = **visitor->value;
                FUN_140fc7320(target, *value->amount, value->context);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ecded0

// @f4 0x140ecdf80
namespace f4m_140ecdf80 {
struct Item_140ecdf80
{
    char pad00[0x1a];
    uint8_t kind;               // 0x1a
};

struct Element_140ecdf80
{
    Item_140ecdf80* item;       // 0x00
    void* extra;                // 0x08
};

struct Context_140ecdf80
{
    const uint32_t* kind;       // 0x00
    int* total;                 // 0x08
};

int FUN_1401a61d0(Element_140ecdf80* e);

class Array_140ecdf80
{
public:
    Element_140ecdf80* data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Element_140ecdf80* begin() { return size == 0 ? 0 : data; }
    Element_140ecdf80* end() { return size == 0 ? 0 : data + size; }

    int FUN_140ecdf80(Context_140ecdf80* ctx);
};

int Array_140ecdf80::FUN_140ecdf80(Context_140ecdf80* ctx)
{
    Element_140ecdf80* it = begin();
    Element_140ecdf80* last = end();
    for (; it != last; ++it)
    {
        if (it->item && it->item->kind == *ctx->kind)
            *ctx->total += FUN_1401a61d0(it);
    }
    return 1;
}
}   // namespace f4m_140ecdf80
