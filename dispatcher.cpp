#include "dispatcher.h"

void CJsonTypeDispatcher::OnHandleDestroy(SourceMod::HandleType_t type, void* object) {
    g_Jansson.close(static_cast<nJansson::IJson *>(object));
}