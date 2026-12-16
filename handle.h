#ifndef SM_JANSSON_HANDLE_H
#define SM_JANSSON_HANDLE_H

#include <smsdk_ext.h>

#include <public/IJansson.h>

#include "handle_type.h"

namespace nJansson {

    namespace Handle {
        SourceMod::Handle_t Create(void*, const SourceMod::HandleSecurity*, const SourceMod::HandleAccess* = nullptr);

        void* Free(const SourceMod::Handle_t&, void *, const SourceMod::HandleSecurity*);

        IJson* Json(const cell_t&, const SourceMod::HandleSecurity*, bool (*)(nJansson::IJS*) = nullptr);
    }

}

#endif //SM_JANSSON_HANDLES_H
