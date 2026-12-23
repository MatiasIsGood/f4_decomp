// src/f4staging/f4blk_1418b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418b9610
namespace f4m_1418b9610 {
class hkaSkeleton : public hkReferencedObject {};
class hkaAnimation : public hkReferencedObject {};
class hkaAnimationBinding : public hkReferencedObject {};
class hkaBoneAttachment : public hkReferencedObject {};
class hkaMeshBinding : public hkReferencedObject {};

// src: PC_PDB_2019 0x1418b9610
class hkaAnimationContainer : public hkReferencedObject {
public:
    hkArray<hkRefPtr<hkaSkeleton> > m_skeletons;
    hkArray<hkRefPtr<hkaAnimation> > m_animations;
    hkArray<hkRefPtr<hkaAnimationBinding> > m_bindings;
    hkArray<hkRefPtr<hkaBoneAttachment> > m_attachments;
    hkArray<hkRefPtr<hkaMeshBinding> > m_skins;
};

template<class T> void cleanupLoadedObject(void *p) { static_cast<T *>(p)->T::~T(); }
template void cleanupLoadedObject<hkaAnimationContainer>(void *);
}   // namespace f4m_1418b9610
