#include "jsona.h"

bool IsArray(nJansson::IJS* obj) {
    return obj != nullptr && obj->type() == nJansson::jtArray;
}

cell_t JsonArrayGetJson(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJsonArray* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    Handle_t handle;
    if((handle = nJansson::Handle::Create(json->get(params[2]), &sec)) != BAD_HANDLE && params[3] == 1)
        if(nJansson::Handle::Free(params[1], json, &sec) != nullptr)
            g_Jansson.close((nJansson::IJson*)json);

    return (cell_t) handle;
}

// param1 - this
// param2 - index
// param3 - free 'param1' handle (bool)
cell_t JsonArrayGetInt(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    nJansson::IJS* buffer;
    if((buffer = json->get(params[2])) == nullptr)
        return 0;

    long long value = 0;
    if(buffer->get(&value) && params[3] == 1)
        if(nJansson::Handle::Free(params[1], json, &sec) != nullptr)
            g_Jansson.close((nJansson::IJson*)json);

    g_Jansson.close(buffer);

    return (cell_t)value;
}

// param1 - this
// param2 - index
// param3 - free 'param1' handle (bool)
cell_t JsonArrayGetBool(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    nJansson::IJS* buffer;
    if((buffer = json->get(params[2])) == nullptr)
        return 0;

    bool value = false;
    if(buffer->get(&value) && params[3] == 1)
        if(nJansson::Handle::Free(params[1], json, &sec) != nullptr)
            g_Jansson.close((nJansson::IJson*)json);

    g_Jansson.close(buffer);

    return (cell_t)value;
}

cell_t JsonArrayGetFloat(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    nJansson::IJS* buffer;
    if((buffer = json->get(params[2])) == nullptr)
        return 0;

    double value = 0;
    if(buffer->get(&value) && params[3] == 1)
        if(nJansson::Handle::Free(params[1], json, &sec) != nullptr)
            g_Jansson.close((nJansson::IJson*)json);

    g_Jansson.close(buffer);

    return sp_ftoc((float)value);
}

cell_t JsonArrayGetString(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    nJansson::IJS* buffer;
    if((buffer = json->get(params[2])) == nullptr)
        return 0;

    const char* value;
    if((value = buffer->get()) == nullptr
    || pContext->StringToLocalUTF8(params[3], params[4], value, nullptr)) {
        g_Jansson.close(buffer);
        return 0;
    }

    g_Jansson.close(buffer);

    if(params[5] == 1 && nJansson::Handle::Free(params[1], json, &sec) != nullptr)
        g_Jansson.close((nJansson::IJson*)json);

    return 1;
}

cell_t JsonArrayGetInt64(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    nJansson::IJS* buffer;
    if((buffer = json->get(params[2])) == nullptr)
        return 0;

    long long value = 0;
    if(!buffer->get(&value)
    || pContext->StringToLocalUTF8(
            params[3],
            params[4],
            std::to_string(value).c_str(),
            nullptr)) {
        g_Jansson.close(buffer);
        return 0;
    }

    g_Jansson.close(buffer);

    if(params[5] == 1 && nJansson::Handle::Free(params[1], json, &sec) != nullptr)
        g_Jansson.close((nJansson::IJson*)json);

    return 1;
}

cell_t JsonArraySetJson(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    nJansson::IJson* buffer = nullptr;
    if(params[3] && (buffer = nJansson::Handle::Json(params[3], &sec)) == nullptr)
        return 0;

    return json->set(params[2], buffer);
}

cell_t JsonArraySetInt(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    return json->set(params[2], (long long)params[3]);
}

cell_t JsonArraySetBool(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    return json->set(params[2], (bool)params[3]);
}

cell_t JsonArraySetFloat(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    return json->set(params[2], sp_ctof(params[3]));
}

cell_t JsonArraySetInt64(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    char* value;
    pContext->LocalToString(params[3], &value);

    char* end;
    long long num = std::strtoll(value, &end, 10);

    return ((*end) ? 0 : json->set(params[2], num));
}

cell_t JsonArraySetString(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    char* value;
    pContext->LocalToString(params[3], &value);

    return json->set(params[2], value);
}

cell_t JsonArrayPushJson(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    nJansson::IJson* buffer = nullptr;
    if(params[2] && (buffer = nJansson::Handle::Json(params[2], &sec)) == nullptr)
        return 0;

    return json->push(buffer);
}

cell_t JsonArrayPushInt(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    return json->push((long long)params[2]);
}

cell_t JsonArrayPushBool(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    return json->push((bool)params[2]);
}

cell_t JsonArrayPushFloat(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    return json->push(sp_ctof(params[2]));
}

cell_t JsonArrayPushString(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    char* value;
    pContext->LocalToString(params[2], &value);

    return json->push(value);
}

cell_t JsonArrayPushInt64(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    char* value;
    pContext->LocalToString(params[2], &value);

    char* end;
    long long num = std::strtoll(value, &end, 10);

    return ((*end) ? 0 : json->push(num));
}

cell_t JsonArrayGetType(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return nJansson::jtInvalid;

    return json->type(params[2]);
}

// 1 - this
// 2 - another array obj
// 3 - freeAnotherObj
cell_t JsonArrayExtend(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJS* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    nJansson::IJS* buffer;
    if((buffer = nJansson::Handle::Json(params[2], &sec, IsArray)) == nullptr)
        return 0;

    if(!json->extend(buffer))
        return 0;

    if(params[3] == 1 && nJansson::Handle::Free(params[2], buffer, &sec) != nullptr)
        g_Jansson.close((nJansson::IJson*) buffer);

    return 1;
}

cell_t JsonArrayRemove(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJSA* json;
    if((json = nJansson::Handle::Json(params[1], &sec, IsArray)) == nullptr)
        return 0;

    return json->remove(params[2]);
}

cell_t JsonArrayGetSize(IPluginContext *pContext, const cell_t *params) {
    HandleSecurity sec {pContext->GetIdentity(), myself->GetIdentity()};

    nJansson::IJS* json;
    if((json = nJansson::Handle::Json(params[1], &sec)) == nullptr)
        return 0;

    return (cell_t)json->size();
}

const sp_nativeinfo_t JSON_ARRAY_NATIVES[] =
{
        {"JsonArray.Get",          JsonArrayGetJson    },
        {"JsonArray.GetString",    JsonArrayGetString  },
        {"JsonArray.GetBool",      JsonArrayGetBool    },
        {"JsonArray.GetInt",       JsonArrayGetInt     },
        {"JsonArray.GetFloat",     JsonArrayGetFloat   },
        { "JsonArray.GetInt64", JsonArrayGetInt64 },

        {"JsonArray.Set",          JsonArraySetJson    },
        {"JsonArray.SetString",    JsonArraySetString  },
        {"JsonArray.SetBool",      JsonArraySetBool    },
        {"JsonArray.SetInt",       JsonArraySetInt     },
        {"JsonArray.SetFloat",     JsonArraySetFloat   },
        { "JsonArray.SetInt64", JsonArraySetInt64 },

        {"JsonArray.Push",          JsonArrayPushJson    },
        {"JsonArray.PushString",    JsonArrayPushString  },
        {"JsonArray.PushBool",      JsonArrayPushBool    },
        {"JsonArray.PushInt",       JsonArrayPushInt     },
        {"JsonArray.PushFloat",     JsonArrayPushFloat   },
        { "JsonArray.PushInt64", JsonArrayPushInt64 },

        {"JsonArray.GetType",      JsonArrayGetType    },
        {"JsonArray.Extend",       JsonArrayExtend     },
        {"JsonArray.Remove",       JsonArrayRemove     },
        {"JsonArray.Size.get",       JsonArrayGetSize     },
        {nullptr, nullptr}
};