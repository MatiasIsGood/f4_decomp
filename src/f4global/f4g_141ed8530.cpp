// src: PC_PDB_2019 0x141ed8530
#include "f4_common.h"
#include "hkPlanarPrelude.h"

extern "C" const hkVector4f DAT_143828470;

class hkbEventPayload : public hkReferencedObject {};

class hkbEventBase {
public:
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
    __forceinline hkbEventBase() : m_id(-1), m_payload() {}
};

class hkbEventProperty : public hkbEventBase {
public:
    __forceinline hkbEventProperty() : hkbEventBase() {}
};

struct hkbFootIkControlsModifier {
    struct Leg {
        hkVector4f m_groundPosition;
        hkbEventProperty m_ungroundedEvent;
        float m_verticalError;
        hkBool m_hitSomething;
        hkBool m_isPlantedMS;
        hkBool m_enabled;

        __forceinline Leg()
            : m_groundPosition(DAT_143828470),
              m_ungroundedEvent(),
              m_verticalError(0.0f),
              m_hitSomething(false),
              m_isPlantedMS(false),
              m_enabled(true) {}
    };
};

extern "C" hkContainerHeapAllocator::Allocator DAT_14382a4d0;

template <>
class hkArray<hkbFootIkControlsModifier::Leg, hkContainerHeapAllocator> : public hkArrayBase<hkbFootIkControlsModifier::Leg> {
public:
    void setSize(int size);
};

void hkArray<hkbFootIkControlsModifier::Leg, hkContainerHeapAllocator>::setSize(int size) {
    hkArrayBase<hkbFootIkControlsModifier::Leg>::_setSize(DAT_14382a4d0, size);
}
