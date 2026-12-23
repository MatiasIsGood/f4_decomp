// NiPointer.h: the engine's intrusive smart pointer, NiPointer<T> (kit 2026-12-15.2, 15 Dec 2026; RedWatchWanderer, board
// msg_f4b37524a22c4e7cbe8e). T must declare IncRefCount() and DecRefCount(): NiRefObject (NiRefObject.h) and every class
// built on it (BSHandleRefObject.h, Actor.h, ...). One pointer, m_pObject, size 8.
// The bodies compile byte for byte to the game's own out-of-line copies, for example NiPointer<Actor>:
//   operator=(Actor*) 0x140020650 (70 B), operator=(const NiPointer&) 0x1400206a0 (73 B), the default constructor
//   0x14001ee40 (11 B), the destructor 0x140020050 (38 B), operator Actor* 0x140020bd0 and operator-> 0x140020c80 (4 B);
//   NiPointer<NiAVObject>::operator=(NiAVObject*) 0x140042a70 (55 B).
// operator= takes the new reference before it releases the old one, and does nothing when both are the same object.
// NiPointer<NiTexture> keeps its layout-only specialization (NiPointer_NiTexture.h); do not include both for NiTexture.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
#pragma once
#include "f4_common.h"

template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

protected:
    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(T* apObject) { if (apObject) apObject->DecRefCount(); }

    T* m_pObject;   // 0x0
};
