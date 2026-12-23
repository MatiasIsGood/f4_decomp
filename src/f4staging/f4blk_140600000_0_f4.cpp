// src/f4staging/f4blk_140600000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x1406009e0
namespace f4m_1406009e0 {
class TESForm {
public:
    virtual ~TESForm();
    char header[8];
    uint32_t flags, formID;
    uint16_t version;
    uint8_t type;
};
class BGSVoiceType : public TESForm {};
class BGSBodyPartData : public TESForm {};
class BGSSoundDescriptorForm : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSTextureSet : public TESForm {};
class BGSMovementType : public TESForm {};
class TESObjectWEAP : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSExplosion : public TESForm {};
class BGSDebris : public TESForm {};
class BGSImpactDataSet : public TESForm {};
class TESQuest : public TESForm {};
struct RecordFile;
struct FixedString { const char* text; };
class FixedStringBuffer260 {
public:
    char inlineBuffer[260];
    char* text;
    uint16_t length;
    uint16_t capacity;
    FixedStringBuffer260() : text(0), length(0), capacity(0) {}
    const char* Get() const { return text ? text : ""; }
};
void FUN_141b42170(FixedString*);
void FUN_141b41ca0(FixedString*);
void FUN_141b41d40(FixedString*, const char*);
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};
void FUN_141b41fc0(FixedString*, const BSFixedString&);
void FUN_141b41d70(FixedString*, const FixedString*);
void FUN_141b41e60(FixedString*);
void FUN_141b41e70(FixedString*, const char*);
void FUN_141b457e0(const char*, FixedStringBuffer260*, FixedStringBuffer260*);
void FUN_141b458a0(const char*, FixedStringBuffer260*, FixedStringBuffer260*);
void FUN_141b456b0(const char*, const char*, FixedStringBuffer260*);
int FormatFixedString260(FixedStringBuffer260*, const char*, ...);
RecordFile* FUN_140153690(TESForm*, int);
void FUN_1401549f0(uint32_t*, RecordFile*);
TESForm* FUN_140152c90(uint32_t);

template <class T> struct RaceArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* Items() const { return static_cast<T*>(data); }
    void Add(T value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t i = AddUninitialized(allocator, capacity, sizeof(T));
        if (i != uint32_t(-1)) {
            T* item = Items() + i;
            if (item) *item = value;
        }
    }
};
struct DamageEffects {
    BGSExplosion* explosion;
    BGSDebris* debris;
    BGSImpactDataSet* impacts;
    uint64_t settings;
};
struct Model;
struct ModelMethods { void* reserved[7]; const char* (*Path)(Model*); };
struct Model { ModelMethods* methods; char values[40]; };
class TESRace;
struct Component;
struct ComponentMethods { void* reserved[4]; void (*Link)(Component*, TESRace*); };
struct Component { ComponentMethods* methods; char fields[24]; };
struct FixedString;
void FUN_141b41ca0(FixedString*);
extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
struct FaceData {
    void* lists[10];
    float origin[3];
    FixedString name;
    FaceData() {
        for (unsigned i = 0; i < 10; ++i) lists[i] = 0;
        origin[0] = DAT_145c08da0;
        origin[1] = DAT_145c08da4;
        origin[2] = DAT_145c08da8;
        FUN_141b41ca0(&name);
    }
};
struct MorphPair { FixedString first,second; };
struct MorphMap;
struct MorphEntry {
    unsigned id; MorphPair* value; MorphEntry* next;
    void Set(unsigned key, MorphPair* pair, MorphEntry* link) { id=key; value=pair; next=link; }
};
struct MorphMap {
    unsigned state, capacity, freeCount, cursor;
    unsigned Size() const { return capacity - freeCount; }
    MorphEntry* sentinel; void* allocator; MorphEntry* entries;
};
struct MovementEntry { TESForm* movement; char values[112]; };
struct NamedSound { TESForm* sound; FixedString name; };
struct MorphGroup { char fields[32]; RaceArray<unsigned> indices; };

class TESRace : public TESForm {
public:
    char formData[0x60];
    char graphData[0x120];
    unsigned raceFlags;
    char fields1[0x34];
    unsigned raceFlags2;
    char fields2[0x2c];
    DamageEffects effects[3];
    BGSExplosion* deathExplosion;
    uint64_t effectsData;
    float defaultGraphValue;
    char fields3[0x6c];
    Model skeletons[2];
    char fields4[0x10];
    FixedString skeletonNames[2];
    BGSVoiceType* voices[2];
    BGSBodyPartData* bodyParts;
    char fields5[8];
    Component component;
    TESForm* material;
    BGSArtObject* bloodArt;
    BGSTextureSet* textures[2];
    BGSSoundDescriptorForm* sounds[2];
    FixedString slots[32];
    ActorValueInfo* slotValues[32];
    RaceArray<NamedSound> namedSounds;
    uint64_t soundData;
    TESObjectWEAP* weapon;
    TESRace* relatedRaces[2];
    TESQuest* quest;
    RaceArray<MovementEntry> movements;
    char fields6[0x20];
    MorphMap morphs;
    BGSMovementType* movementTypes[4];
    FaceData* faceData[2];
};
static_assert(offsetof(TESRace,voices)==0x368,"voice field");
static_assert(offsetof(TESRace,morphs)==0x650,"morph table");
void FUN_1406072b0(FaceData*, TESRace*, unsigned);
void FUN_140607920(FaceData*, TESRace*, unsigned);
void FUN_140605ad0(TESRace*, unsigned);
void FUN_140153d70(TESForm*, bool);
MorphPair* FUN_140604280(TESRace*, unsigned);
MorphGroup* FUN_140604520(TESRace*, unsigned, FixedString*, bool);
void FUN_141b107a0(unsigned*, unsigned, unsigned);
void FUN_14060ff40(MorphMap*);
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*);
void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;

inline TESForm* ResolveForm(TESRace* race, uint32_t id) {
    FUN_1401549f0(&id, FUN_140153690(race,-1));
    return FUN_140152c90(id);
}
inline TESForm* ResolveFormID(TESRace* race, uint32_t& id) {
    FUN_1401549f0(&id, FUN_140153690(race,-1));
    return FUN_140152c90(id);
}
template<class T> inline void Link(TESRace* race,T*& form, uint32_t& id) {
    id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(form));
    if (id) {
        FUN_1401549f0(&id,FUN_140153690(race,-1));
        form=dynamic_cast<T*>(FUN_140152c90(id));
    }
}
template<class T> inline void LinkPointer(TESRace* race,T*& form) {
    if (form) form = dynamic_cast<T*>(ResolveForm(race,static_cast<uint32_t>(reinterpret_cast<uintptr_t>(form))));
}
struct GraphID { uint64_t value; };
__declspec(align(16)) typedef __m128i LookupBounds;
struct GraphLookup {
    uint64_t state;
    void* first;
    void** tail;
    uint64_t count;
    LookupBounds bounds;
    void* current;
    unsigned index;
};
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
struct ScratchList;
void FUN_141b114b0(ScratchList*);
struct ScratchList {
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase entries;
    ScratchList() {
        allocator = 0; heap.data = 0; heap.capacity = 0;
        FUN_141b10d00(&entries);
    }
    ~ScratchList() {
        if (heap.data) { FUN_141b114b0(this); entries.size = 0; }
        FUN_141b10fc0(&entries);
    }
};
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b11250(BSTArrayHeapAllocator*);
void FUN_141b114b0(ScratchList*);

void FUN_1414a5bd0(GraphID*);
void FUN_141b13830(GraphLookup*);
void FUN_1400390c0(GraphLookup*);
extern void* DAT_1458ced70;
bool FUN_1400307b0(void*, unsigned, const int&, void*, const ScratchList&, bool, GraphID*, FixedString*, GraphLookup*);
const char* FUN_1416ab5c0();
FixedString* FUN_1416ab5b0();
struct OpenOptions {
    bool* available; FixedString type;
    OpenOptions(bool* flag, const FixedString* source) : available(flag) {
        FUN_141b41d70(&type, source);
        if (available) *available = false;
    }
};
struct GraphArchive;
void FUN_1414a6d10(const char*, GraphArchive**, unsigned, OpenOptions*);
struct GraphProperty { unsigned id; char prefix[8]; float value; char rest[24]; };
struct GraphResource;
struct GraphMethods {
    void (*Destroy)(GraphResource*,unsigned);
    void* reserved[3];
    void (*Properties)(GraphResource*,unsigned,RaceArray<GraphProperty>*);
};
struct GraphResource { GraphMethods* methods; long references; };
bool FUN_1416ab5d0(GraphID*,GraphResource**);
unsigned FUN_14069af10(unsigned,unsigned);
void FUN_1416afed0(void*);
bool FUN_141b6e100(GraphArchive*);
struct ReleaseQueue { char data[24]; };
struct ResourceManager { char header[0x22700]; ReleaseQueue queues[32]; unsigned frame; };
extern ResourceManager* DAT_1438ccfd0;
void FUN_140005280(ReleaseQueue*,GraphArchive*);

inline unsigned HashKey(unsigned key) {
    unsigned hash;
    FUN_141b107a0(&hash,key,0);
    return hash;
}

void FUN_1406009e0(TESRace* race) {
    if ((bool)((race->flags >> 3) & 1)) return;
    for (unsigned i=0;i<32;++i) FUN_141b42170(&race->slots[i]);
    uint32_t voice1ID, bodyID, materialID, movementID, entryID, soundID;
    LinkPointer(race,race->voices[0]);
    if (race->voices[1]) { voice1ID=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(race->voices[1])); race->voices[1]=dynamic_cast<BGSVoiceType*>(ResolveFormID(race,voice1ID)); }
    if (race->bodyParts) {
        Link(race,race->bodyParts,bodyID);
    }
    if (race->material) {
        materialID=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(race->material));
        TESForm* form=ResolveFormID(race,materialID);
        if (form && form->type==0x66) race->material=form;
        else race->material=0;
    }
    uint32_t assetID;
    Link(race,race->sounds[0],assetID);
    Link(race,race->sounds[1],assetID);
    Link(race,race->bloodArt,assetID);
    Link(race,race->textures[0],assetID);
    Link(race,race->textures[1],assetID);
    if (race->faceData[0]) {
        FUN_1406072b0(race->faceData[0],race,0);
        FUN_140607920(race->faceData[0],race,0);
    }
    if (race->faceData[1]) {
        FUN_1406072b0(race->faceData[1],race,1);
        FUN_140607920(race->faceData[1],race,1);
    }
    for (unsigned i=0;i<4;++i) {
        Link(race,race->movementTypes[i],movementID);
    }
    for (unsigned i=0, count=race->movements.size; i<count; ++i) {
        RaceArray<MovementEntry>& a=race->movements;
        entryID=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a.Items()[i].movement)); TESForm* f=ResolveFormID(race,entryID);
        if (f && f->type==0x83) a.Items()[i].movement=f;
        else {
            unsigned tail=a.size-i-1;
            unsigned n=tail<1?tail:1;
            a.MoveItems(a.data,i,a.size-n,n,sizeof(MovementEntry));
            --a.size; --i; --count;
        }
    }
    for (unsigned i=0, count=race->namedSounds.size; i<count; ++i) {
        RaceArray<NamedSound>& a=race->namedSounds;
        soundID=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a.Items()[i].sound)); TESForm* f=ResolveFormID(race,soundID);
        if (f && f->type==0x7c) a.Items()[i].sound=f;
        else {
            unsigned tail=a.size-i-1;
            unsigned n=tail<1?tail:1;
            FUN_141b41e60(&a.Items()[i].name);
            a.MoveItems(a.data,i,a.size-n,n,sizeof(NamedSound));
            --a.size; --i; --count;
        }
    }
    uint32_t formID;
    Link(race,race->weapon,formID);
    for (unsigned sex=0;sex<2;++sex) {
        FixedStringBuffer260 directory,filename,stem,extension;
        int which = (bool)((race->raceFlags2 >> 9) & 1) ? 0 : (int)sex;
        Model& skeleton=race->skeletons[which];
        FUN_141b457e0(skeleton.methods->Path(&skeleton),&directory,&filename);
        FUN_141b458a0(filename.Get(),&stem,&extension);
        FUN_141b41fc0(&race->skeletonNames[sex],BSFixedString(stem.Get()));
    }
    Link(race,race->relatedRaces[0],formID);
    Link(race,race->relatedRaces[1],formID);
    for (unsigned i=0;i<32;++i) Link(race,race->slotValues[i],formID);
    Link(race,race->effects[1].explosion,formID);
    Link(race,race->effects[1].debris,formID);
    Link(race,race->effects[1].impacts,formID);
    Link(race,race->effects[2].explosion,formID);
    Link(race,race->effects[2].debris,formID);
    Link(race,race->effects[2].impacts,formID);
    Link(race,race->effects[0].explosion,formID);
    Link(race,race->effects[0].debris,formID);
    Link(race,race->effects[0].impacts,formID);
    Link(race,race->deathExplosion,formID);
    MorphMap* map;
    if ((bool)((race->raceFlags >> 1) & 1) && (map = &race->morphs, map->Size() == 0)) {
        if (!race->faceData[0]) {
            if (DAT_1438cce00!=2) FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
            void* storage = FUN_141b0efd0(&DAT_1438cc980,sizeof(FaceData),0,false);
            race->faceData[0] = storage ? new (storage) FaceData() : 0;
        }
        if (!race->faceData[1]) {
            if (DAT_1438cce00!=2) FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
            void* storage = FUN_141b0efd0(&DAT_1438cc980,sizeof(FaceData),0,false);
            race->faceData[1] = storage ? new (storage) FaceData() : 0;
        }
        const char* names[18][2] = {
            {"NoseShort", "NoseLong"},
            {"NoseDown", "NoseUp"},
            {"JawUp", "JawDown"},
            {"JawNarrow", "JawWide"},
            {"JawBack", "JawForward"},
            {"CheeksDown", "CheeksUp"},
            {"CheeksIn", "CheeksOut"},
            {"EyesMoveDown", "EyesMoveUp"},
            {"EyesMoveIn", "EyesMoveOut"},
            {"BrowDown", "BrowUp"},
            {"BrowIn", "BrowOut"},
            {"BrowBack", "BrowForward"},
            {"LipMoveDown", "LipMoveUp"},
            {"LipMoveIn", "LipMoveOut"},
            {"ChinThin", "ChinWide"},
            {"ChinMoveUp", "ChinMoveDown"},
            {"Overbite", "Underbite"},
            {"EyesBack", "EyesForward"},
        };
        const char** name = &names[0][1];
        for (unsigned i=0; i<18; ++i, name += 2) {
            MorphPair* pair=FUN_140604280(race,i);
            FUN_141b41e70(&pair->first,name[-1]);
            FUN_141b41e70(&pair->second,name[0]);
            unsigned bucket = HashKey(i);
            for (;;) {
                MorphEntry* entries = map->entries;
                if (entries) {
                    unsigned limit = map->capacity - 1;
                    uint64_t slot = bucket;
                    slot &= limit;
                    MorphEntry* head = &entries[slot];
                    if (!head->next) {
                        head->Set(i,pair,map->sentinel);
                        --map->freeCount;
                        goto inserted;
                    }
                    uint64_t again = bucket;
                    again &= limit;
                    MorphEntry* it=&entries[again];
                    unsigned mask = map->capacity - 1;
                    do {
                        if (it->id==i) { it->value=pair; goto inserted; }
                        it=it->next;
                    } while (it!=map->sentinel);
                    unsigned freeCount = map->freeCount;
                    MorphEntry* hole = 0;
                    if (freeCount) {
                        do {
                            map->cursor = (map->cursor - 1) & mask;
                            MorphEntry* candidate = &entries[map->cursor];
                            if (!candidate->next) hole = candidate;
                        } while (!hole);
                        map->freeCount = freeCount - 1;
                        unsigned prior = HashKey(head->id);
                        MorphEntry* leader = &entries[(uint64_t)prior & (map->capacity - 1)];
                        if (head==leader) {
                            hole->Set(i,pair,head->next);
                            head->next=hole;
                        } else {
                            while(leader->next!=head) leader=leader->next;
                            memcpy_s(hole,sizeof(*hole),head,sizeof(*head));
                            leader->next=hole;
                            head->Set(i,pair,map->sentinel);
                        }
                        goto inserted;
                    }
                }
                FUN_14060ff40(map);
            }
        inserted:;
        }
        FixedString region;
        FUN_141b41ca0(&region);
        FUN_141b41e70(&region,"Eyes");
        MorphGroup* maleEyes=FUN_140604520(race,0,&region,true);
        maleEyes->indices.Add(17);
        maleEyes->indices.Add(7);
        maleEyes->indices.Add(8);
        maleEyes->indices.Add(5);
        maleEyes->indices.Add(6);
        MorphGroup* femaleEyes=FUN_140604520(race,1,&region,true);
        femaleEyes->indices.Add(17);
        femaleEyes->indices.Add(7);
        femaleEyes->indices.Add(8);
        femaleEyes->indices.Add(5);
        femaleEyes->indices.Add(6);
        FUN_141b41e70(&region,"Nose");
        MorphGroup* maleNose=FUN_140604520(race,0,&region,true);
        maleNose->indices.Add(1);
        maleNose->indices.Add(0);
        MorphGroup* femaleNose=FUN_140604520(race,1,&region,true);
        femaleNose->indices.Add(1);
        femaleNose->indices.Add(0);
        FUN_141b41e70(&region,"Brow");
        MorphGroup* maleBrow=FUN_140604520(race,0,&region,true);
        maleBrow->indices.Add(11);
        maleBrow->indices.Add(9);
        maleBrow->indices.Add(10);
        MorphGroup* femaleBrow=FUN_140604520(race,1,&region,true);
        femaleBrow->indices.Add(11);
        femaleBrow->indices.Add(9);
        femaleBrow->indices.Add(10);
        FUN_141b41e70(&region,"Lip");
        MorphGroup* maleLip=FUN_140604520(race,0,&region,true);
        maleLip->indices.Add(16);
        maleLip->indices.Add(15);
        maleLip->indices.Add(14);
        maleLip->indices.Add(4);
        maleLip->indices.Add(2);
        maleLip->indices.Add(3);
        maleLip->indices.Add(13);
        maleLip->indices.Add(12);
        MorphGroup* femaleLip=FUN_140604520(race,1,&region,true);
        femaleLip->indices.Add(16);
        femaleLip->indices.Add(15);
        femaleLip->indices.Add(14);
        femaleLip->indices.Add(4);
        femaleLip->indices.Add(2);
        femaleLip->indices.Add(3);
        femaleLip->indices.Add(13);
        femaleLip->indices.Add(12);
        FUN_141b41e60(&region);
    }
    GraphID graph;
    FUN_1414a5bd0(&graph);
    FixedString graphName;
    FUN_141b41ca0(&graphName);
    GraphLookup lookup;
    FUN_141b13830(&lookup);
    lookup.first=0; lookup.tail=&lookup.first; lookup.count=0;
    lookup.bounds = _mm_setzero_si128(); lookup.current=0; lookup.index=0;
    char* graphData = race->graphData;
    bool found = FUN_1400307b0(DAT_1458ced70, race->formID, 0, graphData, ScratchList(), false, &graph, &graphName, &lookup)
        || FUN_1400307b0(DAT_1458ced70, race->formID, 1, graphData, ScratchList(), false, &graph, &graphName, &lookup);
    if (found) {
        FixedStringBuffer260 filename,path;
        FormatFixedString260(&filename,"%llu.txt",graph.value);
        const char* leaf=filename.Get();
        FUN_141b456b0(FUN_1416ab5c0(),leaf,&path);
        GraphArchive* archive=0;
        bool available=false;
        OpenOptions options(&available, FUN_1416ab5b0());
        FUN_1414a6d10(path.Get(),&archive,0,&options);
        FUN_141b41e60(&options.type);
        GraphResource* resource=0;
        if (FUN_1416ab5d0(&graph,&resource)) {
            RaceArray<GraphProperty> properties;
            FUN_141b10fd0(&properties);
            FUN_141b10d00(&properties);
            resource->methods->Properties(resource,0,&properties);
            unsigned key=FUN_14069af10(0,0);
            unsigned count=properties.size;
            GraphProperty* items=properties.Items();
            unsigned index=uint32_t(-1);
            for (unsigned i=0; i<count && index==uint32_t(-1); ++i)
                if (key==items[i].id) index=i;
            race->defaultGraphValue=index<uint32_t(-1) ? items[index].value : 0.0f;
            if (properties.data) {
                for (unsigned i=0; i<count; ++i) FUN_1416afed0(items[i].prefix);
                properties.Deallocate(); properties.size=0;
            }
            FUN_141b10fc0(&properties);
            FUN_141b11250(&properties);
        }
        GraphResource* held=resource;
        if (held && !_InterlockedDecrement(&held->references)) held->methods->Destroy(held,1);
        GraphArchive* kept=archive;
        if (kept) {
            ResourceManager* manager=DAT_1438ccfd0;
            if (FUN_141b6e100(kept)) { const unsigned& previous=manager->frame+31; FUN_140005280(&manager->queues[previous%32],kept); }
        }
    }
    if ((bool)((race->raceFlags >> 1) & 1) && (bool)((race->raceFlags2 >> 18) & 1)) {
        FUN_140605ad0(race,0);
        FUN_140605ad0(race,1);
    }
    Link(race,race->quest,formID);
    race->component.methods->Link(&race->component,race);
    FUN_140153d70(race,true);
    FUN_1400390c0(&lookup);
    FUN_141b41e60(&graphName);
}
}   // namespace f4m_1406009e0
