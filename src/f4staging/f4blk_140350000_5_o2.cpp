// src/f4staging/f4blk_140350000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiTransform.h"
#include "BSFixedString.h"
#include "NiPointer_NiTexture.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x140355040
namespace f4m_140355040 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140355040(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140355040

// @f4 0x140355090
namespace f4m_140355090 {
uint64_t FUN_1403564d0();
uint64_t FUN_140355450(uint64_t, uint64_t);

uint64_t FUN_140355090(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = FUN_1403564d0();
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arg2;
    const uint64_t callResult2 = FUN_140355450(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_140355090

// @f4 0x1403550d0
namespace f4m_1403550d0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1403539d0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1403550d0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1403539d0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1403550d0

// @f4 0x140355150
namespace f4m_140355150 {
bool FUN_140568cd0(void* obj, uint32_t type);

struct SmallArray {
    uint32_t capacity;
    uint32_t pad4;
    union {
        void** heap;
        void* local[1];
    };
    uint32_t count;

    bool empty() const {
        return count == 0;
    }
    void** data() {
        return (capacity & 0x80000000) ? local : heap;
    }
    void** begin() {
        return empty() ? nullptr : data();
    }
    void** end() {
        return empty() ? nullptr : data() + count;
    }
};

int FUN_140355150(SmallArray* arr, bool** out)
{
    void** it = arr->begin();
    void** end = arr->end();
    int result = 1;
    while (it != end) {
        void* item = *it;
        **out = item && FUN_140568cd0(item, 0x11);
        result = (**out == false);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140355150

// @f4 0x140355210
namespace f4m_140355210 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer

struct BGSModTemplateItem;  // src: PDB 1.10.155

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>  src: PDB 1.10.155
class ModItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSModTemplateItem** begin() const
    {
        BGSModTemplateItem** p;
        if (size == 0)
            p = nullptr;
        else
            p = static_cast<BGSModTemplateItem**>(data);
        return p;
    }

    BGSModTemplateItem** end() const
    {
        BGSModTemplateItem** p;
        if (size == 0)
            p = nullptr;
        else
            p = static_cast<BGSModTemplateItem**>(data) + size;
        return p;
    }
};

// The closure captured by the HasObject lambda.  src: PDB 1.10.155
struct HasObjectFunctor {
    bool* bresult;  // +0x00
    void* context;  // +0x08
};

// BGSMod::Container::ForEachPropertyMod  src: PDB 1.10.155
BSContainer::ForEachResult FUN_1403564d0(void* container, HasObjectFunctor* functor);

// BGSMod::Container::ForEachAttachmentMod  src: PDB 1.10.155
void FUN_140355450(void* container, void** functorPtr);

// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::ForEach<<lambda_6f21784653a1b39cf7874370a81a1852> >  // src: PC_PDB_2019 0x140355210
BSContainer::ForEachResult FUN_140355210(ModItemArray* array, const HasObjectFunctor* functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSModTemplateItem** it = array->begin(), **itEnd = array->end(); it != itEnd; ++it)
    {
        HasObjectFunctor arFunctor = *functor;
        char* container = reinterpret_cast<char*>(*it) + 0x10;
        if (FUN_1403564d0(container, &arFunctor) == BSContainer::kContinue)
        {
            void* arFunctorPtr = &arFunctor;
            FUN_140355450(container, &arFunctorPtr);
        }
        result = *functor->bresult ? BSContainer::kStop : BSContainer::kContinue;
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140355210

// @f4 0x1403552e0
namespace f4m_1403552e0 {
// Each element is tested against two values carried by the caller's context.
int FUN_140355540(void* element, void* first, void* second);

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
int FUN_1403552e0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140355540(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1403552e0

// @f4 0x140355360
namespace f4m_140355360 {
struct Object_140355360;
struct Object2_140355360;
struct Object3_140355360;

struct Object_140355360
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2_140355360
{
    Object3_140355360* m0; // +0x0
    void* m8; // +0x8
};

struct Object3_140355360
{
    unsigned char m0; // +0x0
};

unsigned char FUN_14035af70(void*, void*, void*);

int FUN_140355360(Object_140355360* apArg1, Object2_140355360* apArg2)
{
    void* value;
    if (apArg1->m18 == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->m8;
    }
    void* value2;
    if (apArg1->m18 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)apArg1->m8 + ((unsigned __int64)(unsigned int)apArg1->m18) * 8;
    }
    void* value7 = value;
    if ((void*)value != (void*)value2)
    {
        void* cur = value;
        void* value6;
        do
        {
            int value5;
            if ((FUN_14035af70(apArg2->m8, cur, cur)) == 0 && apArg2->m0->m0 == 0)
            {
                value5 = 0;
            }
            else
            {
                value5 = 1;
            }
            value6 = apArg2->m0;
            apArg2->m0->m0 = value5;
            cur = (uint8_t*)cur + 0x8;
        } while (((void*)(cur)) != (void*)value2);
        value7 = cur;
    }
    return 1;
}
}   // namespace f4m_140355360

// @f4 0x1403553f0
namespace f4m_1403553f0 {
struct Target_1403553f0;
struct Object_1403553f0;

// The arguments handed to the visitor.
struct Arguments_1403553f0
{
    bool*             flag;   // 0x00
    Object_1403553f0* object; // 0x08
};

void FUN_140355d50(Target_1403553f0* target, Arguments_1403553f0** arguments);

// Visits the target with the object and the flag.
void FUN_1403553f0(Target_1403553f0* target, Object_1403553f0* object, bool flag)
{
    Arguments_1403553f0 arguments;
    arguments.flag = &flag;
    arguments.object = object;
    Arguments_1403553f0* pointer = &arguments;
    FUN_140355d50(target, &pointer);
}
}   // namespace f4m_1403553f0

// @f4 0x140355420
namespace f4m_140355420 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140355c80(void* object, Holder** holder);

void FUN_140355420(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140355c80(object, &holderPtr);
}
}   // namespace f4m_140355420

// @f4 0x140355450
namespace f4m_140355450 {
class BGSMod;

// Header of one packed section: 24-bit byte size, 8-bit section type (0xFF ends the table).
struct SectionHeader
{
    uint32_t size : 24;
    uint32_t type : 8;
};

// One attachment: the mod attached at this point.
struct AttachmentRecord
{
    BGSMod* mod;
    uint64_t unk08;
};

struct AttachmentRange
{
    AttachmentRange(AttachmentRecord* r, uint32_t n) : records(r), count(n) {}

    AttachmentRecord* records;
    uint32_t count;
};

// The visitor passed down the attachment tree (one captured pointer).
struct ModVisitor
{
    void* capture;
};

struct ModContainer
{
    uint8_t* data;          // 00
    uint32_t headerOffset;  // 08

    AttachmentRange GetAttachments() const
    {
        const uint8_t* base = data;
        if (base)
        {
            const SectionHeader* header = reinterpret_cast<const SectionHeader*>(base + headerOffset);
            if (header)
            {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 2; ++i)
                {
                    uint8_t type = header->type;
                    if (type == 0)
                        return AttachmentRange(reinterpret_cast<AttachmentRecord*>(data + offset), header->size / 16);
                    if (type == 0xFF)
                        break;
                    offset += header->size;
                    ++header;
                }
            }
        }
        return AttachmentRange(0, 0);
    }

    int FUN_1403564d0(ModVisitor visitor);
    int FUN_140355450(const ModVisitor& visitor);
};

class BGSMod
{
public:
    uint8_t unk00[0x88];
    ModContainer container;     // 88
};

int ModContainer::FUN_140355450(const ModVisitor& visitor)
{
    AttachmentRange range = GetAttachments();
    int result = 1;
    for (uint32_t i = 0; result == 1 && i < range.count; ++i)
    {
        BGSMod* mod = range.records[i].mod;
        if (mod)
        {
            void* capture = visitor.capture;
            ModContainer& child = mod->container;
            ModVisitor first = { capture };
            result = child.FUN_1403564d0(first);
            if (result == 1)
            {
                ModVisitor copy = { capture };
                result = child.FUN_140355450(copy);
            }
        }
    }
    return result;
}
}   // namespace f4m_140355450

// @f4 0x140355540
namespace f4m_140355540 {
struct ArrayAllocator // src: reasoned
{
    void* data;
    uint32_t capacity;
};

template <class T>
struct ArrayContainer : ArrayAllocator // src: reasoned
{
    uint32_t size;

    bool empty() const
    {
        return size == 0;
    }

    T* begin() const
    {
        return empty() ? nullptr : static_cast<T*>( data );
    }

    T* end() const
    {
        return empty() ? nullptr : ( static_cast<T*>( data ) + size );
    }
};

struct ConditionNode // src: reasoned
{
    uint64_t unk00[4];
    ArrayContainer<ConditionNode*> children;
    uint32_t flags;
    uint32_t unk3C;
    void* target;

    bool IsEnabled() const
    {
        return ( ( flags >> 1 ) & 1 ) == 0;
    }

    int FUN_140355540( void* arg2, void*** arg3 );
};

int ConditionNode::FUN_140355540( void* arg2, void*** arg3 )
{
    if ( !children.empty() )
    {
        if ( IsEnabled() )
        {
            int status = 1;
            ConditionNode** it = children.begin();
            ConditionNode** last = children.end();
            while ( it != last )
            {
                status = ( *it )->FUN_140355540( arg2, arg3 );
                if ( status != 1 )
                {
                    break;
                }
                ++it;
            }
            return status;
        }
        return 1;
    }
    return ( target != **arg3 ) ? 1 : 0;
}
}   // namespace f4m_140355540

// @f4 0x140355610
namespace f4m_140355610 {
namespace BSContainer {
enum ForEachResult : int { Stop, Continue };
}

class NiNode;
template<> class NiPointer<NiNode> {
public:
    NiNode* m_pObject;
};
class BSFlattenedBoneTree {
public:
    struct FlattenedBone {
        NiTransform Local, World;
        short iParent, iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
    };

    char nodeState[0x140];
    int iBoneCount, iExpandedBoneCount;
    FlattenedBone* pBoneA;

    template<class F>
    BSContainer::ForEachResult ForEachChild(int aBoneIndex, const F& arFunctor) const;
};

// The callback captures an output index, the tree to search, and the requested bone name.
struct FindNamedBone {
    int& result;
    const BSFlattenedBoneTree* tree;
    const BSFixedString& name;
    BSContainer::ForEachResult operator()(int child) const;
};

template<> BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild(int, const FindNamedBone&) const;

static __forceinline int FindDescendant(const BSFlattenedBoneTree* tree, int child, const BSFixedString& name) {
    if (tree->pBoneA[child].Name.pData == name.pData)
        return child;
    int found = -1;
    FindNamedBone search = {found, tree, name};
    tree->ForEachChild(child, search);
    return found;
}

__forceinline BSContainer::ForEachResult FindNamedBone::operator()(int child) const {
    result = FindDescendant(tree, child, name);
    return result < 0 ? BSContainer::Continue : BSContainer::Stop;
}

// src: PC_PDB_2019 0x140355610
template<> BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild(int aBoneIndex, const FindNamedBone& arFunctor) const {
    const FlattenedBone& parent = pBoneA[aBoneIndex];
    int count = parent.uiChildCount;
    BSContainer::ForEachResult result = BSContainer::Continue;
    if (count) {
        short child = parent.iFirstChild;
        for (int i = 0; i < count; ++i) {
            const FlattenedBone& bone = pBoneA[child];
            result = arFunctor(child);
            if (result == BSContainer::Stop)
                break;
            child = bone.iNextSibling;
        }
    }
    return result;
}
}   // namespace f4m_140355610

// @f4 0x140355730
namespace f4m_140355730 {
struct Component;
struct ComponentValue;

struct ComponentVtable
{
    void* reserved00;
    void* reserved08;
    void* reserved10;
    void* reserved18;
    void* reserved20;
    void* reserved28;
    ComponentValue* (*getValue)(Component* component);
};

struct Component
{
    const ComponentVtable* vtable;
};

struct ComponentCollection
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    uint64_t reservedd8;
    uint64_t reservede0;
    uint64_t reservede8;
    uint64_t reservedf0;
    uint64_t reservedf8;
    uint64_t reserved100;
    uint64_t reserved108;
    uint64_t reserved110;
    uint64_t reserved118;
    uint64_t reserved120;
    Component** entries;
    uint16_t capacity;
    uint16_t size;
};

struct ValueSearch
{
    bool* found;
};

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

inline VisitResult VisitComponent(Component* component, const ValueSearch* search)
{
    if (component->vtable->getValue(component))
    {
        *search->found = true;
        return Stop;
    }
    return Continue;
}

VisitResult FUN_140355730(ComponentCollection* collection, const ValueSearch* search)
{
    VisitResult result = Continue;
    for (uint32_t index = 0; result == Continue && index < collection->size; ++index)
    {
        Component* component = collection->entries[index];
        if (component)
        {
            result = VisitComponent(component, search);
        }
    }
    return result;
}
}   // namespace f4m_140355730

// @f4 0x1403557a0
namespace f4m_1403557a0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct TESLeveledList {
    bool HasObject(uint32_t formID);
};

struct TESForm {
    void* vtable;          // 0x00
    uint32_t flags;        // 0x08
    uint32_t refCount;     // 0x0C
    uint32_t unk10;        // 0x10
    uint32_t formID;       // 0x14
    uint16_t unk18;        // 0x18
    uint8_t formType;      // 0x1A
    uint8_t unk1B;         // 0x1B
    uint8_t unk1C[0x4C];   // 0x1C
};

struct TESLevItem : TESForm {
    TESLeveledList leveledList;  // 0x68
};

struct TESContainerEntry {
    uint64_t unk00;  // 0x00
    TESForm* form;   // 0x08
};

class TESContainer {
public:
    template <class Func>
    BSContainer::ForEachResult ForEachContainerObject(Func const& arFunc);

    void* vtable;                 // 0x00
    TESContainerEntry** entries;  // 0x08
    uint32_t size;                // 0x10
};

struct FindObjectFunc {
    uint32_t* formID;

    BSContainer::ForEachResult operator()(TESForm* form) const {
        return (form->formID == *formID
                || (form->formType == 0x38
                    && static_cast<TESLevItem*>(form)->leveledList.HasObject(*formID)))
                   ? BSContainer::kStop
                   : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1403557a0
template <class Func>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(Func const& arFunc)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < size; ++i) {
        result = arFunc(entries[i]->form);
        if (result == BSContainer::kStop)
            i = size;
    }
    return result;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<FindObjectFunc>(FindObjectFunc const&);
}   // namespace f4m_1403557a0

// @f4 0x140355830
namespace f4m_140355830 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1403537c0(void* context, void* item);

void FUN_140355830(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1403537c0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140355830

// @f4 0x1403558a0
namespace f4m_1403558a0 {
enum ENUM_FORM_ID {};
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:unsigned FormID()const{return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this)+20);}};
class TESNPC:public TESForm {};class TESObjectWEAP:public TESForm {};
namespace WeaponUtils {bool HasObject(TESNPC&,unsigned);}
class WeaponOwnerMatch {public:TESNPC*& found;TESObjectWEAP*const& weapon;};template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(reinterpret_cast<const char*>(this)+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x1403558a0
// lambda_8c043d9193f81a921979c7ae59cfeb7c capture equivalent WeaponOwnerMatch.
template<>void TESDataHandler::ForEachFormOfType<WeaponOwnerMatch>(ENUM_FORM_ID type,const WeaponOwnerMatch&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  TESNPC*npc=static_cast<TESNPC*>(form);
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(npc){
   functor.found=WeaponUtils::HasObject(*npc,functor.weapon->FormID())?npc:0;
   result=static_cast<BSContainer::ForEachResult>(functor.found==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace f4m_1403558a0

// @f4 0x140355940
namespace f4m_140355940 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1403530f0(void* context, void* item);

void FUN_140355940(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1403530f0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140355940

// @f4 0x140355a60
namespace f4m_140355a60 {
// TESDataHandler::ForEachFormOfType<<lambda_f4cfbecd6b50c89926aaa3e725d0cecb> >
// src: PC_PDB_2019 0x140355a60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
enum ENUM_FORM_ID { kNONE = 0 };

class TESForm
{
public:
    char pad[0x14];
    unsigned int formID; // +0x14
};
class TESNPC : public TESForm {};

namespace WeaponUtils { bool HasObject(TESNPC& arNPC, unsigned int auiFormID); }

struct FormArray_140355a60
{
    TESForm** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    TESForm** begin() { return uiSize == 0 ? NULL : pData; }
    TESForm** end() { return uiSize == 0 ? NULL : pData + uiSize; }
};

// lambda: [&pResult, &pWeapon](TESForm* apForm)
struct Lambda_140355a60
{
    TESNPC*& rpResult;
    TESForm& rWeapon;
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        TESNPC* pNPC = static_cast<TESNPC*>(apForm);
        if (pNPC)
        {
            rpResult = WeaponUtils::HasObject(*pNPC, rWeapon.formID) ? pNPC : 0;
            return (BSContainer::ForEachResult)(rpResult == 0);
        }
        return BSContainer::kContinue;
    }
};

class TESDataHandler
{
public:
    char pad[0x68];
    FormArray_140355a60 formArrays[200]; // +0x68

    void FUN_140355a60(ENUM_FORM_ID aeType, const Lambda_140355a60& arFunc);
};

void TESDataHandler::FUN_140355a60(ENUM_FORM_ID aeType, const Lambda_140355a60& arFunc)
{
    FormArray_140355a60& kArray = formArrays[aeType];
    for (TESForm** it = kArray.begin(), **last = kArray.end(); it != last; ++it)
    {
        if (arFunc(*it) == BSContainer::kStop)
            break;
    }
}
}   // namespace f4m_140355a60

// @f4 0x140355b10
namespace f4m_140355b10 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140355b10Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BGSKeyword::GetIndexForTypedKeyword)
class BGSKeyword {
public:
    enum KeywordType {
        KT_6 = 6
    };

    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

// A BSScrapArray<const BGSKeyword*>.
class Unknown140355b10KeywordArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const BGSKeyword* const& item)
    {
        Unknown140355b10Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(const BGSKeyword*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            const BGSKeyword** slot = static_cast<const BGSKeyword**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// The capture of the lambda: the list filled.
struct Unknown140355b10Lambda {
    Unknown140355b10KeywordArray& rKeywords;
};

// Adds the keyword to the list when it is a typed keyword of type 6.
inline void Unknown140355b10Visit(const Unknown140355b10Lambda& arFunc, const BGSKeyword* apKeyword)
{
    if (apKeyword && BGSKeyword::GetIndexForTypedKeyword(apKeyword, BGSKeyword::KT_6) != 0xffff) {
        arFunc.rKeywords.Add(apKeyword);
    }
}

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 BGSKeywordForm
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual BGSKeyword* Unknown38() const;

    // Calls the function on every keyword of the form and then on the extra keyword.  src: PC_PDB_2019 0x140355b10
    void FUN_140355b10(const Unknown140355b10Lambda& arFunc) const;

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

void BGSKeywordForm::FUN_140355b10(const Unknown140355b10Lambda& arFunc) const
{
    for (uint32_t i = 0; i < uiNumKeywords; ++i) {
        Unknown140355b10Visit(arFunc, pKeywordsA[i]);
    }
    Unknown140355b10Visit(arFunc, Unknown38());
}
}   // namespace f4m_140355b10

// @f4 0x140355c40
namespace f4m_140355c40 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140355d50(void* owner, void* value);

void FUN_140355c40(void* owner, void* value)
{
    void* saved = value;
    FUN_140355d50(owner, &saved);
}
}   // namespace f4m_140355c40

// @f4 0x140355c60
namespace f4m_140355c60 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140355c80(void* owner, void* value);

void FUN_140355c60(void* owner, void* value)
{
    void* saved = value;
    FUN_140355c80(owner, &saved);
}
}   // namespace f4m_140355c60

// @f4 0x140355c80
namespace f4m_140355c80 {
void* FUN_14003ca20(uint32_t formId);

struct RecordTable_140355c80 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140355c80 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_140355c80 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_140355c80* table;   
};

int FUN_140354630(void* context, void* record, TableEntry_140355c80* entry);

void FUN_140355c80(void* object, void* contextPtr)
{
    TableOwner_140355c80* owner = (TableOwner_140355c80*)object;
    void** context = (void**)contextPtr;
    RecordTable_140355c80* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140355c80* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140355c80*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140355c80* entry = &entries[index];
        void* record = FUN_14003ca20(entry->formId);
        if (record != 0)
        {
            if (FUN_140354630(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140355c80

// @f4 0x140355d50
namespace f4m_140355d50 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* FUN_14003ca20(uint32_t id);
extern int FUN_1403543d0(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void FUN_140355d50(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = FUN_14003ca20(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!FUN_1403543d0(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_140355d50

// @f4 0x140355e40
namespace f4m_140355e40 {
struct Item {
    uint8_t pad0[0x14];
    int id;
};

struct Entry {
    Item* item;
    uint64_t a;
    uint64_t b;
};

struct Tree {
    uint8_t pad0[0x18];
    Entry* entries;
    uint8_t pad20[0x9];
    uint8_t count;
};

Tree* FUN_14015d1b0(Item* item);
int FUN_140355e40(Tree* tree, int** key);

int FUN_140355e40(Tree* tree, int** key)
{
    int result = 1;
    for (uint32_t i = 0; i < tree->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = tree->entries[i].item;
        if (item)
        {
            Tree* sub = FUN_14015d1b0(item);
            if (sub)
            {
                result = FUN_140355e40(sub, key);
            }
            else
            {
                result = (tree->entries[i].item->id != **key) ? 1 : 0;
            }
        }
    }
    return result;
}
}   // namespace f4m_140355e40
