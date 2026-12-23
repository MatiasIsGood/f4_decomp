#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <array>
#include <intrin.h>
#include <stdlib.h>
#include <string.h>

class NiExtraData : public NiRefObject
{
  public:
    BSFixedString m_kName;
};
class NiObjectNET : public NiRefObject
{
  public:
    BSFixedString m_kName;
    class NiTimeController* m_spControllers;
    class NiExtraDataContainer* pExtra;
    NiExtraData* GetExtraData(const BSFixedString&) const;
};
class NiAVObject : public NiObjectNET
{
  public:
    NiAVObject* parent;
    NiAVObject* GetParent() const { return parent; }
};
class NiNode : public NiAVObject
{
};
class NiDefaultAVObjectPalette;
class NiControllerSequence : public NiRefObject
{
  public:
    BSFixedString name;
    char playbackData[0x48];
    class NiControllerManager* owner;
};
class NiControllerManager
{
  public:
    char controllerData[0x50];
    NiControllerSequence** sequences;
    unsigned short capacity, size;
    char animationData[0xc0 - 0x5c];
    NiDefaultAVObjectPalette* palette;
    static NiControllerManager* GetNiControllerManager(const NiObjectNET*);
    NiControllerManager(NiAVObject*, bool);
    static void* operator new(size_t);
    bool AddSequence(NiControllerSequence*, const BSFixedString&, bool);
};
extern void RecurseAndAddObjectsToPalette(NiAVObject*, NiDefaultAVObjectPalette*);
extern void* FUN_1400030d0(size_t);
inline void* NiControllerManager::operator new(size_t n)
{
    return FUN_1400030d0(n);
}

namespace BSConnectPoint
{
struct ConnectData
{
    NiNode* target;
    NiNode* source;
    const char* suffix;
    unsigned id;
    NiNode* GetSource() const { return source; }
    NiNode* GetTarget() const { return target; }
    const char* GetSuffix() const { return suffix; }
    unsigned char GetIndex() const { return !suffix ? 0 : (unsigned char)_strtoi64(suffix, 0, 10); }
};
class Parent : public BSIntrusiveRefCounted
{
  public:
    BSFixedString ParentName, Name;
    float Rot[4], Pos[3], fScale;
    void ConnectChild(const ConnectData&, bool) const;
    static __forceinline void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;

static inline void ReleaseParent(const ParentPtr& handle)
{
    Parent* parent = handle.pPtr;
    if (parent && !_InterlockedDecrement(reinterpret_cast<long*>(&parent->uiRefCount)))
    {
        parent->~Parent();
        Parent::operator delete(parent);
    }
}

class Parents : public NiExtraData
{
};
class ConnectPointName;
// The caller supplies the smart pointer result in the second argument.
extern ParentPtr* FUN_141d67b50(const Parents*, ParentPtr*, const ConnectPointName&);
struct ChildNames : BSTArray<BSFixedString, BSTArrayHeapAllocator>
{
    BSFixedString* begin() const { return size == 0 ? 0 : static_cast<BSFixedString*>(data); }
    BSFixedString* end() const { return size == 0 ? 0 : static_cast<BSFixedString*>(data) + size; }
};
class Children : public NiExtraData
{
  public:
    ChildNames ChildA;
    bool bSkinned;
};
class ConnectPointName
{
  public:
    typedef std::array<char, 128> Part;
    Part name, suffix;
    __forceinline ConnectPointName(const BSFixedString& text)
    {
        const char* src = text.QString() + 2;
        char* n = &*name.begin();
        char* s = &*suffix.begin();
        unsigned part = 0;
        for (;;)
        {
            char c = *src++;
            switch (part)
            {
            case 0:
                if (c == ',' || c == '|')
                {
                    ++part;
                    continue;
                }
                *n = c;
                ++n;
                if (c && n < &*(name.end() - 1))
                    continue;
                break;
            case 1:
                *s = c;
                ++s;
                if (c && s < &*(suffix.end() - 1))
                    continue;
                break;
            }
            break;
        }
        *s = 0;
        *n = 0;
    }
    const char* GetName() const { return name.data(); }
    const char* GetSuffix() const { return suffix.data(); }
    void SetSuffix(const char* src)
    {
        // The suffix must leave space for the terminating null.
        if (src)
        {
            char* dest = suffix.data();
            while (*src && dest < suffix.data() + suffix.size())
                *dest++ = *src++;
            *dest = 0;
        }
    }
};
struct SearchChild
{
    const ConnectData& data;
    ParentPtr& parent;
    Parents*& parents;
};
class ChildOrigin : public NiRefObject
{
};
extern void FUN_141d6aef0(void*);
struct SkinAttach
{
    struct
    {
        char mapBase[8], table[0x2020];
    } KillMap;
    ChildOrigin* spOriginData;
    SkinAttach(NiNode*, NiNode*, unsigned, unsigned char);
    ~SkinAttach()
    {
        if (spOriginData)
            spOriginData->DecRefCount();
        FUN_141d6aef0(KillMap.table);
    }
};
struct FixedStringBuffer
{
    char storage[256];
    char* data;
    unsigned short length, capacity;
    __forceinline FixedStringBuffer() : data(0), length(0), capacity(0) {}
    __forceinline void Append(const char* text);
    __forceinline const char* GetString() const;
};
// The append calls pass the fixed storage and return it by reference.
extern FixedStringBuffer& FUN_141b98000(FixedStringBuffer*, const char*);
extern BSFixedString DAT_146542bc0;
extern const char DAT_142c4bb83[], DAT_142d1cbbc[], DAT_142c4c160[];
__forceinline void FixedStringBuffer::Append(const char* text)
{
    FUN_141b98000(this, text);
}
__forceinline const char* FixedStringBuffer::GetString() const
{
    return data ? data : DAT_142c4bb83;
}
extern int FUN_141d69050(SearchChild*, const BSFixedString&);
extern NiNode* FUN_141d68940(NiAVObject*);
extern bool FUN_141dcebb0(const Parent&, const ConnectData&);
void ChangeSuffix(NiNode*, const char*);

// src: PC_PDB_2019 0x141d68ae0
bool DoAttach(const ConnectData& arData, const Children& arChildren)
{
    bool attached = false;
    if (!arData.GetSource() || !arData.GetTarget())
        return false;
    Parents* pparents = static_cast<Parents*>(arData.GetTarget()->GetExtraData(DAT_146542bc0));
    if (pparents)
    {
        ParentPtr spparent = {0};
        SearchChild find = {arData, spparent, pparents};
        for (const BSFixedString& child : arChildren.ChildA)
            if (FUN_141d69050(&find, child) != 1)
                break;
        Parent* match = spparent.pPtr;
        if (match)
        {
            match->ConnectChild(arData, arChildren.bSkinned);
            attached = true;
            ChangeSuffix(arData.GetSource(), arData.GetSuffix());
            NiNode* root = FUN_141d68940(arData.GetTarget());
            if (arChildren.bSkinned && root)
            {
                unsigned char index = arData.GetIndex();
                SkinAttach(arData.GetSource(), root, arData.id, index);
                attached = true;
            }
            Parent* parent = spparent.pPtr;
            if (!_strnicmp(parent->Name.QString(), "P-Piston", 8))
            {
                const char* suffix = arData.GetSuffix();
                ConnectPointName targetName(parent->Name);
                targetName.SetSuffix(suffix);
                FixedStringBuffer targetNameText;
                targetNameText.Append(DAT_142d1cbbc);
                targetNameText.Append(targetName.GetName());
                targetNameText.Append("Target");
                targetNameText.Append(DAT_142c4c160);
                targetNameText.Append(targetName.GetSuffix());
                BSFixedString targetNameFS(targetNameText.GetString());
                Parents* parents = pparents;
                ParentPtr sptargetCP;
                FUN_141d67b50(parents, &sptargetCP, ConnectPointName(targetNameFS));
                Parent* target = sptargetCP.pPtr;
                if (target)
                {
                    FUN_141dcebb0(*target, arData);
                    if (!_InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)))
                    {
                        Parent* last = sptargetCP.pPtr;
                        last->~Parent();
                        Parent::operator delete(last);
                    }
                }
            }
            NiControllerManager* from = NiControllerManager::GetNiControllerManager(arData.GetSource());
            if (from && arData.GetTarget())
            {
                NiAVObject* root = arData.GetTarget();
                while (root && root->GetParent())
                    root = root->GetParent();
                NiControllerManager* to = NiControllerManager::GetNiControllerManager(root);
                if (!to)
                    to = new NiControllerManager(root, false);
                for (unsigned i = 0; i < from->size; ++i)
                {
                    NiControllerSequence* seq = from->sequences[i];
                    seq->owner = 0;
                    to->AddSequence(seq, seq->name, true);
                }
                if (to->palette)
                    RecurseAndAddObjectsToPalette(arData.GetSource(), to->palette);
            }
        }
        ReleaseParent(spparent);
    }
    return attached;
}
}
