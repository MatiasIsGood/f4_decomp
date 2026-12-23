// Workshop_PlacementItemData.h: Workshop::PlacementItemData (shared/misc/workshop.h, struct, 0xc0)
// Prep wave, 9 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred.
// Methods: the ones the PDB links to a 1.10.163 address, declared out of line. The constructor from a reference is not
// bound in the symbol map yet: flag the claim if you need it.
// The arrays and the smart pointer are layout only (no inline clear, reset or reference counting): a function that needs
// that inline code keeps its private copies (accepted, counted as Q5 debt).
// Havok type inside (hkAabb): it uses the shared hkPlanarPrelude.h (the Havok 2014.1 SDK text). Include this header (or the
// prelude) before havok_base.h, never after it (havok_base.h then adds only what the prelude lacks; the other order is a C2011).
#pragma once
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"

class TESObjectREFR;
class hknpShape;
class bhkNPCollisionObject;

namespace Workshop
{
    struct PlacementItemData
    {
        PlacementItemData(TESObjectREFR& arPlacementItem);   // 0x140236390
        PlacementItemData();   // 0x140236410
        ~PlacementItemData();   // 0x14023a820
        void Clear();   // 0x140241160
        void Set(TESObjectREFR& arPlacementItem);   // 0x14024b8a0

        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlacementItem;   // 0x0
        BSTArray<hknpShape*, BSTArrayHeapAllocator> DropProxyA;   // 0x8
        BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator> BodyA;   // 0x20
        BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> SnapPointsA;   // 0x38
        BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> spRecenterPoint;   // 0x50
        hkAabb DropProxyExtents;   // 0x60
        float SinkDepth;   // 0x80
        float ZOffset;   // 0x84
        float IntersectTolerance;   // 0x88
        float SnapPointQueryRadius;   // 0x8c
        float ForwardCastZRot;   // 0x90
        float XYBoundOverride;   // 0x94
        float XBoundMinOverride;   // 0x98
        float XBoundMaxOverride;   // 0x9c
        float YBoundMinOverride;   // 0xa0
        float YBoundMaxOverride;   // 0xa4
        float ZBoundMinOverride;   // 0xa8
        float ZBoundMaxOverride;   // 0xac
        unsigned int DropProxyIndex;   // 0xb0
        bool AnythingIsGround;   // 0xb4
        bool ClampUp;   // 0xb5
        bool ForwardCast;   // 0xb6
        bool Recenter;   // 0xb7
        bool IgnoreSimpleIntersection;   // 0xb8
        bool AllowUnsupportedStacking;   // 0xb9
        bool IsSet;   // 0xba
        bool MustSnap;   // 0xbb
        bool StacksWhenSnapped;   // 0xbc
    };
}
