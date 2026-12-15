#include "extension.h"

CJanssonExtension g_JanssonExtension;
CJsonTypeDispatcher g_jsonTypeDispatcher;

SourceMod::HandleType_t g_jsonType;
SourceMod::IHandleTypeDispatch* g_pJsonTypeDispatcher;
SourceMod::TypeAccess* g_pJsonTypeAccess;
SourceMod::HandleAccess* g_pJsonHandleAccess;
SourceMod::IdentityToken_t* g_pJsonIdentityToken;
bool g_bJsonTypeOwner;
const char* g_pJsonTypeName;

nJansson::Jansson g_Jansson;

SMEXT_LINK(&g_JanssonExtension)

bool CJanssonExtension::SDK_OnLoad(char *error, size_t maxlength, bool late)
{
    g_bJsonTypeOwner = true;
    g_pJsonTypeName = "Json";
    g_pJsonTypeDispatcher = &g_jsonTypeDispatcher;
    g_pJsonIdentityToken = myself->GetIdentity();

    if((g_jsonType = nJansson::HandleType::Register(
        g_pJsonTypeName,
        g_pJsonTypeDispatcher,
        0,
        g_pJsonTypeAccess,
        g_pJsonHandleAccess,
        g_pJsonIdentityToken
    )) == NO_HANDLE_TYPE) {

        SourceMod::HandleType_t type;
        if((type = nJansson::HandleType::Find(g_pJsonTypeName)) == NO_HANDLE_TYPE)
            return false;
        
        const QHandleType* pTypeInfo;
        if((pTypeInfo = nJansson::HandleType::Info(g_pJsonTypeName)) == nullptr)
            return false;

        g_jsonType = type;
        g_pJsonTypeDispatcher = pTypeInfo->dispatch;
        g_pJsonTypeAccess = (SourceMod::TypeAccess*)&(pTypeInfo->typeSec);
        g_pJsonHandleAccess = (SourceMod::HandleAccess*)&(pTypeInfo->hndlSec);
        g_pJsonIdentityToken = pTypeInfo->typeSec.ident;
        g_bJsonTypeOwner = false;
    }

	sharesys->AddNatives(myself, JSON_NATIVES);
    sharesys->AddNatives(myself, JSON_OBJECT_NATIVES);
    sharesys->AddNatives(myself, JSON_ARRAY_NATIVES);
	sharesys->RegisterLibrary(myself, "jansson");

	return sharesys->AddInterface(myself, &g_Jansson);
}

void CJanssonExtension::SDK_OnUnload() {
    // pass
}

void CJanssonExtension::SDK_OnAllLoaded() {
    // pass
}