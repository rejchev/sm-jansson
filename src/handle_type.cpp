#include "handle_type.h"

SourceMod::HandleType_t nJansson::HandleType::Register(
    const char *name,
    SourceMod::IHandleTypeDispatch *dispatch,
    const SourceMod::HandleType_t &parent,
    SourceMod::TypeAccess *access,
    SourceMod::HandleAccess *handleAccess,
    SourceMod::IdentityToken_t *identityToken) {

    SourceMod::HandleError error = SourceMod::HandleError_None;

    return g_pHandleSys->CreateType(
        name,
        dispatch,
        parent,
        access,
        handleAccess,
        identityToken,
        &error
    );
}


SourceMod::HandleType_t nJansson::HandleType::Find(const char* name) {
    SourceMod::HandleType_t type = NO_HANDLE_TYPE;

    if(!g_pHandleSys->FindHandleType(name, &type))
        type = NO_HANDLE_TYPE;

    return type;
}

const QHandleType* nJansson::HandleType::Info(const char* name) {
    QHandleType* pHandleT = nullptr;

    ((HandleSystem*) g_pHandleSys)->m_TypeLookup.retrieve(name, &pHandleT);

    return const_cast<QHandleType*>(pHandleT);
}