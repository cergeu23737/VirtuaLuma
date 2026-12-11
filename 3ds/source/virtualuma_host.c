#include "virtualuma_host.h"

#define VIRTUALUMA_SERVICE_NAME "vlu:U"
#define VIRTUALUMA_BRIDGE_MAGIC 0x564C554D
#define VIRTUALUMA_CAP_PLUGIN_LOADER_STATUS (1u << 1)

static Result send_command(Handle service, u32 command_id, u32* response) {
    u32* command_buffer = getThreadCommandBuffer();
    command_buffer[0] = IPC_MakeHeader(command_id, 0, 0);

    Result result = svcSendSyncRequest(service);
    if (R_FAILED(result)) {
        return result;
    }

    result = (Result)command_buffer[1];
    if (R_FAILED(result)) {
        return result;
    }

    if (response != NULL) {
        *response = command_buffer[2];
    }
    return 0;
}

Result virtualuma_host_probe(u32* protocol_version, u32* capabilities,
                             u32* plugin_loader_flags) {
    if (protocol_version == NULL || capabilities == NULL || plugin_loader_flags == NULL) {
        return (Result)-1;
    }

    *protocol_version = 0;
    *capabilities = 0;
    *plugin_loader_flags = 0;

    Result result = srvInit();
    if (R_FAILED(result)) {
        return result;
    }

    Handle service = 0;
    result = srvGetServiceHandle(&service, VIRTUALUMA_SERVICE_NAME);
    if (R_FAILED(result)) {
        srvExit();
        return result;
    }

    u32 major = 0;
    u32 minor = 0;
    u32 patch = 0;
    u32 magic = 0;

    u32* command_buffer = getThreadCommandBuffer();
    command_buffer[0] = IPC_MakeHeader(0x0001, 0, 0);
    result = svcSendSyncRequest(service);
    if (R_SUCCEEDED(result)) {
        result = (Result)command_buffer[1];
        major = command_buffer[2];
        minor = command_buffer[3];
        patch = command_buffer[4];
    }

    if (R_SUCCEEDED(result)) {
        result = send_command(service, 0x0002, capabilities);
    }
    if (R_SUCCEEDED(result)) {
        result = send_command(service, 0x0003, &magic);
    }
    if (R_SUCCEEDED(result) && magic != VIRTUALUMA_BRIDGE_MAGIC) {
        result = (Result)-1;
    }
    if (R_SUCCEEDED(result) &&
        (*capabilities & VIRTUALUMA_CAP_PLUGIN_LOADER_STATUS) != 0) {
        result = send_command(service, 0x0004, plugin_loader_flags);
    }

    if (R_SUCCEEDED(result)) {
        *protocol_version = (major << 16) | (minor << 8) | patch;
    }

    svcCloseHandle(service);
    srvExit();
    return result;
}
