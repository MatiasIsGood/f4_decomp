// src/f4staging/f4blk_1418b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b2450
namespace f4m_1418b2450 {
// A reference-counted object: the low 16 bits of the counter word count references.
struct Referenced_1418b2450
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Destroy(); // slot 3

    void RemoveReference()
    {
        if (memSize != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = counter;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(&counter, newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0)
            {
                Destroy();
            }
        }
    }

    union
    {
        volatile long counter; // 0x08
        struct
        {
            uint16_t references; // 0x08
            uint16_t memSize;    // 0x0A, zero for objects that are never freed
        };
    };
};

struct Source_1418b2450;

Referenced_1418b2450* FUN_1418b1790(Source_1418b2450* source, void* items, uint32_t count);

struct Layout_1418b2450
{
    uint8_t  unk00[0x30];
    void*    items; // 0x30
    uint32_t count; // 0x38
};

struct Setup_1418b2450
{
    uint8_t           unk00[0x68];
    Layout_1418b2450* layout; // 0x68
};

struct Owner_1418b2450
{
    void FUN_14173ce40(Referenced_1418b2450* object);
    void FUN_1418b2450(Source_1418b2450* source);

    uint8_t          unk00[0xC8];
    Setup_1418b2450* setup; // 0xC8
};

// Builds an object from the source for this owner's layout, hands it over and drops the local reference.
void Owner_1418b2450::FUN_1418b2450(Source_1418b2450* source)
{
    const Layout_1418b2450& layout = *setup->layout;
    uint32_t count = layout.count;
    void* items = layout.items;
    Referenced_1418b2450* object = FUN_1418b1790(source, items, count);
    FUN_14173ce40(object);
    if (object)
    {
        object->RemoveReference();
    }
}
}   // namespace f4m_1418b2450

// @f4 0x1418b24e0
namespace f4m_1418b24e0 {
extern "C" void* FUN_1418b1790(void* self, void* a, uint32_t b);
extern "C" void FUN_14173cd20(void* self, void* p);

struct Cls_1418b24e0 {
    uint8_t unk00[0xc8];
    void* f0c8;
};

struct Cls_1418b24e0_ref {
    void* vtable;
    volatile long refCount;
    uint16_t unk0c;
    uint16_t unk0e;
};

extern "C" void FUN_1418b24e0(Cls_1418b24e0* self, void* a)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->f0c8) + 0x68);
    uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10);
    void* result = FUN_1418b1790(a, data, count);
    FUN_14173cd20(self, result);
    Cls_1418b24e0_ref* obj = static_cast<Cls_1418b24e0_ref*>(result);
    if (obj != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(obj) + 0xa) != 0) {
        long old;
        long val;
        do {
            old = obj->refCount;
            val = (old - 1) ^ old;
            val = (val & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&obj->refCount, val, old) != old);
        if ((val & 0xFFFF) == 0) {
            void** vt = *reinterpret_cast<void***>(obj);
            typedef void (*DtorFn)(void*);
            DtorFn dtor = reinterpret_cast<DtorFn>(vt[3]);
            dtor(obj);
        }
    }
}
}   // namespace f4m_1418b24e0

// @f4 0x1418b2570
namespace f4m_1418b2570 {
// src: PC_PDB_2019 0x1418b2570
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class HavokReference{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();PackedReferenceCount count;void Add(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct MapStorage{void*data;int count,capacity;};void*FUN_1416dc770(MapStorage*,uint64_t);void FUN_1416dcc10(MapStorage*,void*);
class hkbSymbolIdMap:public HavokReference{public:virtual void slot4();virtual int GetGlobalId(int);int*ids;void*field18;MapStorage map;};
class hkbSymbolLinker{public:void*names;int size,capacity;hkbSymbolIdMap*FUN_1418b1790(const char**,int);};
class hkbSequenceStringData{public:void*f0;void*f8;void*f10;void*f18;const char**names;int size;};
template<class T>class hkRefPtr{public:T*p;void Assign(const hkRefPtr&other){if(other.p)other.p->Add();if(p)p->Drop();p=other.p;}};
class hkbSequence{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98; hkbSequenceStringData*stringData;hkRefPtr<hkbSymbolIdMap>variableIdMap;};
class hkbBehaviorLinkingUtils{public:static void linkSequenceVariables(hkbSequence&,hkbSymbolLinker&);};
void hkbBehaviorLinkingUtils::linkSequenceVariables(hkbSequence&sequence,hkbSymbolLinker&linker){hkbSequenceStringData*strings=sequence.stringData;int originalSize=linker.size;hkRefPtr<hkbSymbolIdMap>result;result.p=linker.FUN_1418b1790(strings->names,strings->size);int newSize=linker.size;if(newSize>originalSize){for(int i=originalSize;i<newSize;++i){result.p->ids[result.p->GetGlobalId(originalSize)]=-1;FUN_1416dcc10(&result.p->map,FUN_1416dc770(&result.p->map,(uint64_t)originalSize));}}sequence.variableIdMap.Assign(result);result.p->Drop();}
}   // namespace f4m_1418b2570

// @f4 0x1418b27c0
namespace f4m_1418b27c0 {
class hkStringPtr;
class hkbSymbolLinker;
class hkbSymbolIdMap : public hkReferencedObject {};
class hkbCharacterStringData { public: char pad[0x50]; const hkStringPtr* names; int numNames; int getSize() const { return numNames; } const hkStringPtr* begin() const { return names; } };
class hkbCharacterData { public: char pad[0xb0]; hkbCharacterStringData* stringData; };

class hkbCharacterSetup;
extern hkbSymbolIdMap* FUN_1418b1790(hkbSymbolLinker* self, const hkStringPtr* symbolNames, int numSymbolNames);
extern void FUN_1418795e0(hkbCharacterSetup* self, hkbSymbolIdMap* map);

class hkbCharacterSetup { public: char pad[0x40]; hkbCharacterData* data; };
struct hkbBehaviorLinkingUtils {
    static void linkCharacterProperties(hkbCharacterSetup& characterSetup, hkbSymbolLinker& characterPropertyLinker);
};

// src: PC_PDB_2019 0x1418b27c0
void hkbBehaviorLinkingUtils::linkCharacterProperties(hkbCharacterSetup& characterSetup, hkbSymbolLinker& characterPropertyLinker)
{
    hkbCharacterStringData* sd = characterSetup.data->stringData;
    hkbSymbolIdMap* map = FUN_1418b1790(&characterPropertyLinker, sd->begin(), sd->getSize());
    FUN_1418795e0(&characterSetup, map);
    if (map) map->removeReference();
}
}   // namespace f4m_1418b27c0

// @f4 0x1418b2850
namespace f4m_1418b2850 {
class hkReferencedObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    uint16_t memSizeAndFlags;
    uint16_t referenceCount;
};

struct SourceInfo {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* data;
    uint32_t count;
};

struct SourceHolder {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    SourceInfo* info;
};

struct Builder {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fielda0;
    void* fielda8;
    void* fieldb0;
    void* fieldb8;
    void* fieldc0;
    SourceHolder* holder;
};

hkReferencedObject* FUN_1418b1790(void* arg, void* data, uint32_t count);
void FUN_14173ced0(Builder* self, hkReferencedObject* object);

// FUN_1418b2850: builds the shared object from the source data, hands it over and drops the local reference.
void FUN_1418b2850(Builder* self, void* arg)
{
    SourceInfo* info = self->holder->info;
    uint32_t count = info->count;
    void* data = info->data;
    hkReferencedObject* object = FUN_1418b1790(arg, data, count);
    FUN_14173ced0(self, object);
    if (object && object->referenceCount != 0) {
        long old;
        long updated;
        do {
            old = *(long*)&object->memSizeAndFlags;
            updated = (old & 0xffff0000) | ((old - 1) & 0xffff);
        } while (_InterlockedCompareExchange((long*)&object->memSizeAndFlags, updated, old) != old);
        if ((uint16_t)updated == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_1418b2850

// @f4 0x1418b2b40
namespace f4m_1418b2b40 {
class hkbBehaviorLinkingUtils {
public:
    static unsigned int SplitAnnotationToEventAndPayload(const char *apAnnotation, hkStringBuf &arEventName, hkStringBuf &arPayload);
};

// src: PC_PDB_2019 0x1418b2b40
unsigned int hkbBehaviorLinkingUtils::SplitAnnotationToEventAndPayload(const char *apAnnotation, hkStringBuf &arEventName, hkStringBuf &arPayload)
{
    arEventName = apAnnotation;
    unsigned int result = 0;
    int dot = arEventName.indexOf(0x2e);
    if (dot != -1) {
        int start = dot + 1;
        if (start != arEventName.getLength()) {
            arPayload = arEventName.cString();
            arPayload.chompStart(start);
            arEventName.chompEnd(arEventName.getLength() - dot);
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_1418b2b40
