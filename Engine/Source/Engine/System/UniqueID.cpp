#include <Engine/System/UniqueID.hpp>
#pragma comment(lib, "rpcrt4.lib") 
#include <windows.h>
#include <rpcdce.h>
#include <iostream>

std::string UID::Generate()
{
    UUID uuid;
    RPC_CSTR  uuid_str;
    std::string uuid_out;

    if (UuidCreate(&uuid) != RPC_S_OK) {
        std::cout << "couldn't create uuid\nError code" << GetLastError() << std::endl;
        return "";
    }

    if (UuidToStringA(&uuid, &uuid_str) != RPC_S_OK) {
        std::cout << "couldn't convert uuid to string\nError code" << GetLastError() << std::endl;
        return "";
    }

    uuid_out = (char*)uuid_str;
    RpcStringFreeA(&uuid_str);
    return uuid_out;
}
