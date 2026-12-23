// src/f4staging/f4blk_140170000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <string.h>
#include <new>

// @f4 0x140171470
namespace f4m_140171470 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140171470
{
    explicit ScopedMemoryContext_140171470(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140171470() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Target_140171470
{
    virtual void Dummy0();
};

struct Target2_140171470
{
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual Target_140171470* Get();
};

struct Item_140171470
{
    char pad[0x28];
    void* link;
    char pad2[0x134 - 0x30];
    uint16_t count;
    bool Has() const { return count > 0; }
};

struct Owner_140171470
{
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Attach(Item_140171470* item, bool flag);
};

class BGSAttachTechniquesUtil
{
public:
    class AttachTechniquesFunctor
    {
    public:
        virtual void Run();
    };
};

struct Util_140171470
{
    char pad[8];
    Owner_140171470* owner;
    void* source;

    bool FUN_140171470();
};

void FUN_140171780(Util_140171470* self, BGSAttachTechniquesUtil::AttachTechniquesFunctor* functor);
void FUN_140171610(Item_140171470* item);
void* FUN_141c0f840(Item_140171470* item);

bool Util_140171470::FUN_140171470()
{
    if (source)
    {
        ScopedMemoryContext_140171470 guard(0x5c);
        BGSAttachTechniquesUtil::AttachTechniquesFunctor functor;
        FUN_140171780(this, &functor);
        Item_140171470* item = (Item_140171470*)((Target2_140171470*)source)->Get();
        if (item && !item->link)
        {
            bool found = item->Has();
            if (!found)
                found = FUN_141c0f840(item) != 0;
            if (found)
                owner->Attach(item, true);
        }
        FUN_140171610(item);
    }
    return true;
}
}   // namespace f4m_140171470

// @f4 0x140171c30
namespace f4m_140171c30 {

// FUN_140171c30: BGSParticleArrayAttach, virtual function slot 1. Collects the emitters of
// both attach sources into a temporary policy, lets the policy finish, then releases it.

struct ArrayAllocator
{
    void* data;
    unsigned int capacity;
};

struct ArrayCount
{
    unsigned int size;
};

void FUN_141b10fd0(ArrayAllocator* a_alloc) throw();
void FUN_141b11250(ArrayAllocator* a_alloc) throw();
void FUN_141b111f0(ArrayAllocator* a_alloc) throw();
void FUN_141b10d00(ArrayCount* a_count) throw();
void FUN_141b10fc0(ArrayCount* a_count) throw();

struct EmitterArray
{
    EmitterArray() throw()
    {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&count);
    }

    ~EmitterArray() throw()
    {
        clear();
        FUN_141b10fc0(&count);
        FUN_141b11250(&alloc);
    }

    void clear() throw()
    {
        if (alloc.data) {
            FUN_141b111f0(&alloc);
            count.size = 0;
        }
    }

    ArrayAllocator alloc;
    ArrayCount count;
};

class BGSParticleArrayAttach
{
public:
    class CollectEmitterPolicy
    {
    public:
        virtual void Unk_00();
        virtual void Unk_01();
        virtual void Finish() throw();

        CollectEmitterPolicy() throw() {}

        ~CollectEmitterPolicy() throw()
        {
            for (unsigned int i = 0; i < emitters.count.size; ++i) {
                static_cast<void**>(emitters.alloc.data)[i] = 0;
            }
            emitters.clear();
        }

        EmitterArray emitters;
    };

    virtual void Unk_00();
    virtual bool FUN_140171c30(void* a_args);
};

struct PolicyRef
{
    BGSParticleArrayAttach::CollectEmitterPolicy* policy;
};

struct AttachSource
{
    unsigned char pad00[0x28];
    void* emitterRoot;
};

struct AttachArgs
{
    void* unk00;
    AttachSource* source;
    void* node;
};

void FUN_1401733a0(void* a_node, PolicyRef* a_ref) throw();
void FUN_1401732d0(void* a_root, PolicyRef* a_ref) throw();

bool BGSParticleArrayAttach::FUN_140171c30(void* a_args)
{
    AttachArgs* args = static_cast<AttachArgs*>(a_args);
    CollectEmitterPolicy policy;
    PolicyRef nodeRef = { &policy };
    FUN_1401733a0(args->node, &nodeRef);
    PolicyRef rootRef = { &policy };
    FUN_1401732d0(args->source->emitterRoot, &rootRef);
    nodeRef.policy->Finish();
    return true;
}
}   // namespace f4m_140171c30

// @f4 0x140171d70
namespace f4m_140171d70 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140171d70Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The separators between the names of the list.
extern const char DAT_142c5aa80[];

// The game setting sParticleArrayAttachExcludeList.  src: f4decomp_symbols.json
extern SettingT<GameSettingCollection> DAT_1436d8038;

// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer members)
class MemoryManager {
public:
    // A block of scrap memory freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(BSFixedString&& arString);
    ~BSFixedString();

    const char* pString;
};

// A BSTArray<BSFixedString>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown140171d70Array {
    void Clear()
    {
        if (allocator.data) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Add(BSFixedString&& item)
    {
        Unknown140171d70Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        BSFixedString* slot = static_cast<BSFixedString*>(allocator.data) + index;
        if (slot) {
            new (slot) BSFixedString(static_cast<BSFixedString&&>(item));
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The names of the nodes particle arrays are not attached to.  src: PC_PDB_2019 (BGSParticleArrayAttach::ExcludeListA)
extern Unknown140171d70Array DAT_1458d44b0;

namespace BSAttachTechniques {
// src: PC_PDB_2019 BSAttachTechniques::BSAttachTechnique
class BSAttachTechnique {
public:
    virtual ~BSAttachTechnique();
    virtual void Init();
};
}

// src: PC_PDB_2019 BGSParticleArrayAttach
class BGSParticleArrayAttach : public BSAttachTechniques::BSAttachTechnique {
public:
    virtual void Init();
};

// Rebuilds the exclude list from the game setting's names.
// src: PC_PDB_2019 0x140171d70
void BGSParticleArrayAttach::Init()
{
    const char* setting = DAT_1436d8038.uValue.str;
    uint32_t length = static_cast<uint32_t>(strlen(setting)) + 1;
    MemoryManager::AutoScrapBuffer buffer(length, 8);
    char* text = static_cast<char*>(buffer.pPtr);
    strcpy_s(text, length, setting);
    DAT_1458d44b0.Clear();
    char* ptokContext = nullptr;
    for (char* token = strtok_s(text, DAT_142c5aa80, &ptokContext); token; token = strtok_s(nullptr, DAT_142c5aa80, &ptokContext)) {
        DAT_1458d44b0.Add(BSFixedString(token));
    }
}
}   // namespace f4m_140171d70
