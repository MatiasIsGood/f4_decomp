// src/f4staging/f4blk_1404d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1404db040
namespace f4m_1404db040 {
struct TESObjectREFR;
struct BGSKeyword;
struct BGSLocation1404db040;

struct TESObjectREFR1404db040Vtbl {
    uint8_t pad00[0x260];
    BGSLocation1404db040* (*GetEditorLocation)(TESObjectREFR* ref);
};

struct TESObjectREFR1404db040 {
    TESObjectREFR1404db040Vtbl* vtable;
};

extern "C" BGSLocation1404db040* FUN_14037f0b0(BGSLocation1404db040* location, const BGSKeyword* filter);

namespace {

// src: PC_PDB_2019 0x1404db040
bool CompareRefFilteredEditorLocations(TESObjectREFR* apRef, TESObjectREFR* apCompRef, BGSKeyword* apFilter)
{
    bool result = false;
    if (apRef && apCompRef) {
        TESObjectREFR1404db040* ref = (TESObjectREFR1404db040*)apRef;
        BGSLocation1404db040* refLocation = ref->vtable->GetEditorLocation(apRef);
        if (refLocation) {
            BGSLocation1404db040* refFound = FUN_14037f0b0(refLocation, apFilter);
            if (refFound) {
                TESObjectREFR1404db040* compRef = (TESObjectREFR1404db040*)apCompRef;
                BGSLocation1404db040* compLocation = compRef->vtable->GetEditorLocation(apCompRef);
                if (compLocation) {
                    BGSLocation1404db040* compFound = FUN_14037f0b0(compLocation, apFilter);
                    result = refFound == compFound;
                }
            }
        }
    }
    return result;
}

}
}   // namespace f4m_1404db040

// @f4 0x1404db0e0
namespace f4m_1404db0e0 {
struct ActorBase;
struct ActorData;
struct Group;

ActorData* FUN_14040eff0(ActorBase* a_actor);           // the actor's data
Group* FUN_14037f0b0(ActorData* a_data, void* a_key);   // the group for a key

// src: reasoned - true when both actors resolve to the same group for a_key.
bool FUN_1404db0e0(ActorBase* a_first, ActorBase* a_second, void* a_key)
{
	if (a_first && a_second) {
		ActorData* firstData = FUN_14040eff0(a_first);
		if (firstData) {
			Group* group = FUN_14037f0b0(firstData, a_key);
			if (group) {
				ActorData* secondData = FUN_14040eff0(a_second);
				if (secondData)
					return group == FUN_14037f0b0(secondData, a_key);
			}
			return false;
		}
	}
	return false;
}
}   // namespace f4m_1404db0e0

// @f4 0x1404db240
namespace f4m_1404db240 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404db240(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404db240

// @f4 0x1404db2c0
namespace f4m_1404db2c0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404db2c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404db2c0

// @f4 0x1404db340
namespace f4m_1404db340 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404db340(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404db340

// @f4 0x1404db3c0
namespace f4m_1404db3c0 {
extern void* DAT_1458d0800;

void FUN_14010d0b0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404db3c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14010d0b0(static_cast<char*>(DAT_1458d0800) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404db3c0

// @f4 0x1404db440
namespace f4m_1404db440 {
extern void* DAT_1458cf070;

void FUN_14010ced0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404db440(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14010ced0(static_cast<char*>(DAT_1458cf070) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404db440

// @f4 0x1404db4d0
namespace f4m_1404db4d0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404db4d0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404db4d0

// @f4 0x1404db4f0
namespace f4m_1404db4f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404db4f0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404db4f0

// @f4 0x1404db540
namespace f4m_1404db540 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1404db540(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404db540

// @f4 0x1404db590
namespace f4m_1404db590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404db590(ManagedObject* const& object)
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
}   // namespace f4m_1404db590

// @f4 0x1404db650
namespace f4m_1404db650 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404db650(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404db650

// @f4 0x1404db6a0
namespace f4m_1404db6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404db6a0(ManagedObject* const& object)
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
}   // namespace f4m_1404db6a0

// @f4 0x1404db700
namespace f4m_1404db700 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1404db700(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1404db700

// @f4 0x1404db720
namespace f4m_1404db720 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1404db720(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_1404db720

// @f4 0x1404db750
namespace f4m_1404db750 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1404db750(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1404db750

// @f4 0x1404db770
namespace f4m_1404db770 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1404db770(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_1404db770

// @f4 0x1404db810
namespace f4m_1404db810 {
class TESForm;
class FormEntryArray;

struct FormEntry1404db810 {
    TESForm* form;
};

struct FormTypeCollector1404db810 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1404db810* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1404db810(FormTypeCollector1404db810* collector, const FormEntry1404db810& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1404db810

// @f4 0x1404db850
namespace f4m_1404db850 {
void FUN_1400115b0(void* apArg1);

int FUN_1404db850(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1404db850

// @f4 0x1404db890
namespace f4m_1404db890 {
extern "C" int FUN_1401a61d0(__int64, int, int, __int64);

bool Cond_1(unsigned int v1011, unsigned int v1012)
{
    return v1011 < v1012;
}

static __forceinline void Help_1(__int64& v1009, __int64& a0, unsigned int& v1011)
{
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1011 = (unsigned int)((int)(-1));
}

static __forceinline void Help_2(unsigned int& v1011, __int64& v1006, __int64& v1015, __int64& v1013, unsigned int& v1014)
{
    v1011 = (unsigned int)(((__int64)*(__int64*)((char*)(v1006) + v1015) == v1013) ? v1014 : v1011);
    v1014 = (unsigned int)(v1014 + (unsigned int)1);
}

static __forceinline int Body(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1012;
    unsigned int v1014;
    __int64 v1013;
    __int64 v1015;
    unsigned int v1021;
    v1004 = (__int64)(*(__int64*)((unsigned char*)((__int64)(a0))));
    auto t1 = *(__int64*)((char*)((__int64)(a1)) + 8);
    v1005 = (__int64)(t1);
    v1006 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    *(__int64*)((char*)(v1004)) = (__int64)(v1005);
    {
      v1007 = (__int64)((*(__int64*)((char*)(v1004) + 8)));
    }
    v1008 = (unsigned int)((int)1);
    if (v1007 != (__int64)0) {
        v1006 = (unsigned int)(((unsigned int)(v1006) < v1008) ? v1008 : (unsigned int)(v1006));
        *(int*)((char*)(v1007) + 32) = (int)((unsigned int)(v1006));
    }
    v1010 = (__int64)(*(__int64*)((unsigned char*)((__int64)(a0))));
    Help_1(v1009, a0, v1011);
    v1012 = (unsigned int)(*(int*)((char*)(v1009) + 24));
    v1013 = (__int64)(*(__int64*)((char*)(v1010)));
    v1014 = (unsigned int)((unsigned int)0);
    if (v1012 != (unsigned int)0) {
        v1006 = (unsigned int)(v1014);
        L1404db8f0:;
        if (v1011 == (unsigned int)(-1)) {
            v1015 = (__int64)(*(__int64*)((char*)(v1009) + 8));
            Help_2(v1011, v1006, v1015, v1013, v1014);
            v1006 = (__int64)(v1006 + (__int64)8);
            if (v1014 < v1012) goto L1404db8f0;
        }
    }
    if (Cond_1(v1011, v1012)) {
        v1021 = (int)FUN_1401a61d0((__int64)(v1010), (int)((int)(v1011)), (unsigned int)((int)(v1014)), (__int64)(v1006));
        *(int*)((char*)(v1009) + 32) += (int)(v1021);
    }
    return (int)v1008;
}

int FUN_1404db890(__int64 a0, __int64 a1)
{
    int ret_p2;
    if ((__int64)(a1) != (__int64)0) {
        ret_p2 = Body(a0, a1);
    } else {
        ret_p2 = 1;
    }
    return ret_p2;
}
}   // namespace f4m_1404db890

// @f4 0x1404db950
namespace f4m_1404db950 {
extern "C" int FUN_1404b07c0(void* a1, void* a2);

struct Inner
{
    float* m_pValue;
    void* m_pKey;
};

struct Self
{
    Inner* m_p0;
};

int FUN_1404db950(Self* self, void** a2)
{
    Inner* p = self->m_p0;
    void* key = *(void**)p->m_pKey;
    int r = FUN_1404b07c0(key, *a2);
    float v = (r >= 0) ? 1.0f : 0.0f;
    *p->m_pValue = v;
    return !(v > 0.0f);
}
}   // namespace f4m_1404db950

// @f4 0x1404dbaf0
namespace f4m_1404dbaf0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1404dbaf0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1404dbaf0

// @f4 0x1404dbd60
namespace f4m_1404dbd60 {
void FUN_1404dbe10(void* apThis);

void* FUN_1404dbd60(void* apThis)
{
	FUN_1404dbe10(apThis);
	return apThis;
}
}   // namespace f4m_1404dbd60

// @f4 0x1404dbdb0
namespace f4m_1404dbdb0 {
void FUN_1404dcd60(void* object, uint64_t source, uint64_t* result);

void* FUN_1404dbdb0(void* object, uint64_t context, uint64_t mode, uint64_t source)
{
    uint64_t result;
    FUN_1404dcd60(object, source, &result);
    return object;
}
}   // namespace f4m_1404dbdb0

// @f4 0x1404dbec0
namespace f4m_1404dbec0 {
struct SearchValue
{
    void* value;
};

struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint8_t unknown010[0x60];
    uint32_t count;
};

int FUN_1404dbec0(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        void** entries;
        if (object->unknown000 & 0x80000000)
            entries = (void**)&object->data;
        else
            entries = (void**)object->data;
        if (entries[startIndex] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_1404dbec0

// @f4 0x1404dbf20
namespace f4m_1404dbf20 {
// Each element is tested against two values carried by the caller's context.
int FUN_1404dc3d0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_1404dbf20(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1404dc3d0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1404dbf20
