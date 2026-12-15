#include "handle.h"


SourceMod::Handle_t nJansson::Handle::Create(void *obj, const SourceMod::HandleSecurity *sec, const SourceMod::HandleAccess *access) {
    if(obj == nullptr)
        return BAD_HANDLE;

    SourceMod::Handle_t handle;
    SourceMod::HandleError error = SourceMod::HandleError_None;
    if((handle = g_pHandleSys->CreateHandleEx(g_jsonType, obj, sec,access, &error)) == BAD_HANDLE)
        smutils->LogError(myself, "Create security handle failed (code: %d, type: %s)", error, g_pJsonTypeName);

    if(error != HandleError_None)
        Free(handle, obj, sec);

    return handle;
}

// void *nJansson::Handle::Read(const cell_t &address, const SourceMod::HandleSecurity *sec) {
//     if(type == nullptr)
//         return nullptr;

//     void* obj;
//     HandleError error;
//     if((error = handlesys->ReadHandle(address, type->id(), sec, (void**)&obj))
//        != SourceMod::HandleError_None)
//         smutils->LogError(myself,"Read '%s' handle error (code: %d)", type->name(), error);

//     if(error != HandleError_None)
//         obj = nullptr;

//     return obj;
// }

void *nJansson::Handle::Free(const Handle_t &handle, void *obj, const SourceMod::HandleSecurity *sec) {
    if(handlesys->FreeHandle(handle, sec) == SourceMod::HandleError_None)
        return nullptr;

    if(!g_pJsonTypeDispatcher)
        return obj;

    g_pJsonTypeDispatcher->OnHandleDestroy(g_jsonType, obj);

    return nullptr;
}

nJansson::IJson* nJansson::Handle::Json(const cell_t &address, const SourceMod::HandleSecurity *sec, bool (*pFunc)(nJansson::IJS *)) {
    nJansson::IJson *obj;
    HandleError error;
    if((error = handlesys->ReadHandle(address, g_jsonType, sec, (void**)&obj)) != SourceMod::HandleError_None)
        smutils->LogError(myself,"Read '%s' handle error (code: %d)", g_pJsonTypeName, error);

    if(error != HandleError_None)
        obj = nullptr;

    return ((pFunc != nullptr && !pFunc(obj)) ? nullptr : obj);
}
