#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
class hkbRagdollInterface;
class hkbCharacter {
  public:
    char characterState[0x48];
    hkbRagdollInterface *m_ragdollInterface;
};
#include "hkbContext.h"
#include "BSTSingletonSDM.h"
static inline hkbRagdollInterface *GetRagdollInterface(const hkbContext &context) {
    return context.m_character->m_ragdollInterface;
}
class hknpBSWorld;
class NiAVObject;
class BShkbAnimationGraph;
struct BoneList {
    char state[0x30];
    hkArray<short> m_boneIndices;
};
class BSRagdollContactListenerModifier : public hkReferencedObject {
  public:
    char modifierState[0x68 - sizeof(hkReferencedObject)];
    BoneList *bones;
};
struct hknpBodyId {
    unsigned value;
    explicit hknpBodyId(unsigned id = 0x7fffffff) : value(id) {}
};
struct Skeleton {
    char state[0x30];
    int numBones;
};
class RagdollInstance : public hkReferencedObject {
  public:
    char ragdollState[0x18 - sizeof(hkReferencedObject)];
    hknpBSWorld *world;
    hkArray<hknpBodyId> bodies;
    char skeletonData[0x10];
    Skeleton *skeleton;
    int *boneToBody;
    hknpBodyId GetBody(short bone) const {
        int index = boneToBody[bone];
        return index != -1 ? bodies[index] : hknpBodyId();
    }
};
class hkbnpRagdollInterface {
  public:
    char interfaceState[0x18];
    RagdollInstance *ragdoll;
};
class hknpRagdollData {
  public:
    char ragdollState[0x60];
    hkArray<hkReferencedObject *> properties;
};
struct BitField {
    hkArray<unsigned> words;
    int numBits;
    // The bit field is the receiver and the call returns a result object.
    hkResult FUN_140fa0f10(int, int, int);
    void Set(int index) { words.begin()[hkLong(index) >> 5] |= 1u << (index & 31); }
};
struct ContactListenerData {
    char listenerState[0x30];
    hkRefPtr<RagdollInstance> ragdoll;
    hkRefPtr<BSRagdollContactListenerModifier> modifier;
    BitField contactBones;
};
struct ListenerArray {
    unsigned capacity;
    unsigned reserved;
    union {
        ContactListenerData *heap;
        char local[1760];
    } storage;
    ContactListenerData &operator[](unsigned index) {
        ContactListenerData *data =
            (capacity & 0x80000000) ? reinterpret_cast<ContactListenerData *>(storage.local) : storage.heap;
        return data[index];
    }
};
extern ListenerArray DAT_1437b1e70;
extern BSSpinLock DAT_145ad6af0;
extern hkClass DAT_145b06860;
// The array address is the receiver of the append call.
extern unsigned FUN_140f9f5f0(ListenerArray *);
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
struct BoneEntry {
    short from, to;
    BoneEntry *next;
};
class BoneMap : public hkReferencedObject {
  public:
    char state[0x1c - sizeof(hkReferencedObject)];
    unsigned size;
    char freeList[8];
    BoneEntry *sentinel;
    char allocator[8];
    BoneEntry *entries;
    bool GetAt(short from, short &to) const {
        unsigned hash;
        FUN_141b107a0(hash, static_cast<unsigned short>(from), 0);
        BoneEntry *found = 0;
        if (entries) {
            BoneEntry *entry = &entries[hash & (size - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->from == from) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool present = found != 0;
        if (present)
            to = found->to;
        return present;
    }
};
extern hkbnpRagdollInterface *FUN_141734f80(hkbRagdollInterface *);
extern hknpRagdollData *FUN_141736e70(const hkbnpRagdollInterface *);
extern bool FUN_140f9c720(hknpBodyId, hknpBSWorld *);
extern BShkbAnimationGraph *FUN_141627da0(const hkbContext &);
extern NiAVObject *FUN_141622180(const BShkbAnimationGraph *);
struct AttachVisitor {
    BSRagdollContactListenerModifier *listener;
    ContactListenerData *data;
    AttachVisitor(BSRagdollContactListenerModifier *owner, ContactListenerData *contact)
        : listener(owner), data(contact) {}
};
struct DetachVisitor {
    BSRagdollContactListenerModifier *listener;
    const hkbContext *context;
};
// The attachment call passes the address of the two captured pointers.
extern void FUN_140f9e2b0(NiAVObject *, const AttachVisitor &);
extern void FUN_140f9d3a0(ListenerArray *, DetachVisitor &, unsigned);
class BSIRagdollContactListenerModifierSingleton {
  public:
    virtual void ModifyListenerAttachmentImpl(const hkbContext &, BSRagdollContactListenerModifier &,
                                              bool) = 0;
};
class BSRagdollContactListenerModifierInterface
    : public BSIRagdollContactListenerModifierSingleton,
      public BSTSingletonSDM<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer> {
    virtual void ModifyListenerAttachmentImpl(const hkbContext &, BSRagdollContactListenerModifier &, bool);
};
// src: PC_PDB_2019 0x140f9beb0
void BSRagdollContactListenerModifierInterface::ModifyListenerAttachmentImpl(
    const hkbContext &arContext, BSRagdollContactListenerModifier &arListener, bool abAttach) {
    BSAutoLock<BSSpinLock> lock(DAT_145ad6af0);
    if (abAttach) {
        hkbnpRagdollInterface *interface = FUN_141734f80(GetRagdollInterface(arContext));
        if (interface && interface->ragdoll) {
            unsigned index = FUN_140f9f5f0(&DAT_1437b1e70);
            DAT_1437b1e70[index].ragdoll = interface->ragdoll;
            DAT_1437b1e70[index].modifier = &arListener;
            const hkArray<short> &bones = arListener.bones->m_boneIndices;
            int numBones = interface->ragdoll->skeleton->numBones;
            BitField *contacts = &DAT_1437b1e70[index].contactBones;
            contacts->FUN_140fa0f10(0, numBones, 0);
            hknpBSWorld *world = interface->ragdoll->world;
            BoneMap *map = 0;
            const hkArray<hkReferencedObject *> &properties = FUN_141736e70(interface)->properties;
            for (int n = 0; n < properties.getSize() && !map; ++n) {
                if (properties[n] && properties[n]->getClassType() == &DAT_145b06860)
                    map = static_cast<BoneMap *>(properties[n]);
            }
            for (const short *it = bones.begin(), *end = bones.end(); it != end; ++it) {
                short bone = *it;
                short mapped;
                if (map && map->GetAt(bone, mapped))
                    bone = mapped;
                hknpBodyId id = interface->ragdoll->GetBody(bone);
                if (FUN_140f9c720(id, world))
                    DAT_1437b1e70[index].contactBones.Set(bone);
            }
        } else {
            BShkbAnimationGraph *graph = FUN_141627da0(arContext);
            if (graph) {
                unsigned index = FUN_140f9f5f0(&DAT_1437b1e70);
                ContactListenerData &entry = DAT_1437b1e70[index];
                entry.modifier = &arListener;
                FUN_140f9e2b0(FUN_141622180(graph), AttachVisitor(&arListener, &entry));
            }
        }
    } else {
        DetachVisitor visitor = {&arListener, &arContext};
        FUN_140f9d3a0(&DAT_1437b1e70, visitor, 0);
    }
}
