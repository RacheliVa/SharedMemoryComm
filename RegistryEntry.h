#pragma once

enum Status
{
    FREE,
    PENDING,
    ACTIVE
};

struct RegistryEntry
{
    int processId;
    Status status;
    int baseOffset;
    int bufferSize;
};